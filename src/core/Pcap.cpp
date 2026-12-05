#include "core/Pcap.h"
#include "core/WifiMonitor.h"
#include "config/pins.h"
#include <SPI.h>
#include <SD.h>
#include <FS.h>
#include <esp_heap_caps.h>

namespace Pcap {

// ---- capture tuning --------------------------------------------------------
static constexpr uint16_t SNAP     = 256;      // bytes captured per frame (hdr-rich)
static constexpr uint32_t RING_CAP = 32768;    // ring size, MUST be power of two
static constexpr uint32_t RING_MASK = RING_CAP - 1;
static constexpr uint8_t  RT_LEN   = 15;       // our radiotap header length

// ring record on the wire: [u32 tsMs][u16 caplen][u16 origlen][u8 ch][s8 rssi][frame...]
static constexpr uint32_t REC_HDR = 10;

static uint8_t*  s_ring = nullptr;
static volatile uint32_t s_head = 0;           // producer (WiFi task) writes
static volatile uint32_t s_tail = 0;           // consumer (loop) writes

static File      s_file;
static bool      s_active = false;
static bool      s_sdOk   = false;
static char      s_name[24] = {0};
static uint32_t  s_pkts = 0, s_drops = 0, s_bytes = 0;
static uint32_t  s_lastFlush = 0;

// ---- ring helpers ----------------------------------------------------------
static inline uint32_t ringUsed() { return (s_head - s_tail) & RING_MASK; }
static inline uint32_t ringFree() { return RING_CAP - 1 - ringUsed(); }

static inline uint32_t ringWrite(uint32_t pos, const uint8_t* src, uint32_t n) {
    for (uint32_t i = 0; i < n; ++i) { s_ring[pos] = src[i]; pos = (pos + 1) & RING_MASK; }
    return pos;
}
static inline uint32_t ringRead(uint32_t pos, uint8_t* dst, uint32_t n) {
    for (uint32_t i = 0; i < n; ++i) { dst[i] = s_ring[pos]; pos = (pos + 1) & RING_MASK; }
    return pos;
}

// ---- the tap: runs in the WiFi task. Copy fast, publish atomically, return --
static void tap(const uint8_t* data, uint16_t len, int8_t rssi, uint8_t ch) {
    if (!s_ring) return;
    uint16_t cap = len > SNAP ? SNAP : len;
    uint32_t total = REC_HDR + cap;
    if (ringFree() < total) { s_drops++; return; }

    uint32_t ts = millis();
    uint8_t hdr[REC_HDR];
    hdr[0]=ts; hdr[1]=ts>>8; hdr[2]=ts>>16; hdr[3]=ts>>24;
    hdr[4]=cap; hdr[5]=cap>>8;
    hdr[6]=len; hdr[7]=len>>8;
    hdr[8]=ch;  hdr[9]=(uint8_t)rssi;

    uint32_t pos = s_head;                      // write without moving head yet
    pos = ringWrite(pos, hdr, REC_HDR);
    pos = ringWrite(pos, data, cap);
    s_head = pos;                               // single store publishes the record
}

// ---- pcap / radiotap formatting -------------------------------------------
static void writeGlobalHeader() {
    uint8_t g[24];
    uint32_t magic = 0xa1b2c3d4;
    g[0]=magic; g[1]=magic>>8; g[2]=magic>>16; g[3]=magic>>24;
    g[4]=2; g[5]=0; g[6]=4; g[7]=0;             // version 2.4
    for (int i=8;i<16;i++) g[i]=0;              // thiszone + sigfigs
    uint32_t snap = SNAP + RT_LEN;
    g[16]=snap; g[17]=snap>>8; g[18]=snap>>16; g[19]=snap>>24;
    uint32_t net = 127;                         // LINKTYPE_IEEE802_11_RADIOTAP
    g[20]=net; g[21]=net>>8; g[22]=net>>16; g[23]=net>>24;
    s_file.write(g, 24);
}

// build our fixed 15-byte radiotap header (Flags|Channel|dBm Antenna Signal)
static void buildRadiotap(uint8_t* rt, uint8_t ch, int8_t rssi) {
    rt[0]=0; rt[1]=0;                           // version, pad
    rt[2]=RT_LEN; rt[3]=0;                      // it_len
    uint32_t present = (1u<<1)|(1u<<3)|(1u<<5); // Flags, Channel, Antenna signal
    rt[4]=present; rt[5]=present>>8; rt[6]=present>>16; rt[7]=present>>24;
    rt[8]=0x00;                                 // Flags
    rt[9]=0x00;                                 // pad for 2-byte align of Channel
    uint16_t freq = 2412 + (ch >= 1 && ch <= 13 ? (ch-1)*5 : 0);
    rt[10]=freq; rt[11]=freq>>8;
    rt[12]=0x80; rt[13]=0x00;                   // channel flags: 2 GHz
    rt[14]=(uint8_t)rssi;                       // dBm antenna signal
}

// ---- lifecycle -------------------------------------------------------------
bool begin() {
    if (s_active) return true;
    s_pkts = s_drops = s_bytes = 0; s_head = s_tail = 0;

    if (!s_ring) {
        s_ring = (uint8_t*)heap_caps_malloc(RING_CAP, MALLOC_CAP_SPIRAM);
        if (!s_ring) s_ring = (uint8_t*)malloc(RING_CAP);
        if (!s_ring) return false;
    }

    s_sdOk = SD.begin(BOARD_SDCARD_CS, SPI);
    if (!s_sdOk) return false;

    for (int i = 0; i < 10000; ++i) {           // first free /capNNNN.pcap
        snprintf(s_name, sizeof(s_name), "/cap%04d.pcap", i);
        if (!SD.exists(s_name)) break;
    }
    s_file = SD.open(s_name, FILE_WRITE);
    if (!s_file) { s_sdOk = false; return false; }

    writeGlobalHeader();
    s_file.flush();
    s_lastFlush = millis();
    WifiMon::setRawTap(&tap);
    s_active = true;
    return true;
}

void end() {
    if (!s_active) return;
    WifiMon::setRawTap(nullptr);
    tick();                                     // drain whatever is left
    if (s_file) { s_file.flush(); s_file.close(); }
    s_active = false;
}

void tick() {
    if (!s_ring || !s_file) return;
    uint8_t frame[SNAP];
    uint8_t out[16 + RT_LEN + SNAP];
    uint32_t budget = 48;                        // cap work per loop to keep UI smooth

    while (budget-- && ringUsed() >= REC_HDR) {
        uint32_t pos = s_tail;
        uint8_t h[REC_HDR];
        pos = ringRead(pos, h, REC_HDR);
        uint32_t ts     = h[0] | (h[1]<<8) | (h[2]<<16) | ((uint32_t)h[3]<<24);
        uint16_t caplen = h[4] | (h[5]<<8);
        uint16_t origlen= h[6] | (h[7]<<8);
        uint8_t  ch     = h[8];
        int8_t   rssi   = (int8_t)h[9];
        if (caplen > SNAP) { s_tail = s_head; break; }   // corrupt -> resync
        pos = ringRead(pos, frame, caplen);
        s_tail = pos;                            // consume record

        // per-packet pcap record header
        uint32_t incl = RT_LEN + caplen;
        uint32_t orig = RT_LEN + origlen;
        uint32_t sec  = ts / 1000, usec = (ts % 1000) * 1000;
        out[0]=sec; out[1]=sec>>8; out[2]=sec>>16; out[3]=sec>>24;
        out[4]=usec; out[5]=usec>>8; out[6]=usec>>16; out[7]=usec>>24;
        out[8]=incl; out[9]=incl>>8; out[10]=incl>>16; out[11]=incl>>24;
        out[12]=orig; out[13]=orig>>8; out[14]=orig>>16; out[15]=orig>>24;
        buildRadiotap(out + 16, ch, rssi);
        memcpy(out + 16 + RT_LEN, frame, caplen);

        uint32_t n = 16 + RT_LEN + caplen;
        s_file.write(out, n);
        s_bytes += n;
        s_pkts++;
    }

    if (millis() - s_lastFlush > 1000) { s_file.flush(); s_lastFlush = millis(); }
}

bool        active()       { return s_active; }
bool        sdReady()      { return s_sdOk; }
const char* filename()     { return s_name; }
uint32_t    packets()      { return s_pkts; }
uint32_t    dropped()      { return s_drops; }
uint32_t    bytesWritten() { return s_bytes; }

} // namespace Pcap
