#include "core/WifiMonitor.h"
#include <WiFi.h>
#include "esp_wifi.h"

namespace WifiMon {

static AP        s_aps[MAX_APS];
static int       s_apCount = 0;
static volatile uint32_t s_frames = 0;
static volatile uint32_t s_deauth = 0;
static uint8_t   s_lastDeauthSrc[6] = {0};
static uint8_t   s_channel = 1;
static bool      s_running = false;
static bool      s_hop = true;

// rolling deauth timestamps for a ~3s rate
static uint32_t  s_dRing[64];
static volatile uint8_t s_dHead = 0;
static volatile uint32_t s_deauthByCh[14] = {0};   // per-channel cumulative
static volatile uint32_t s_mgmtSub[16] = {0};      // mgmt subtype histogram (debug)

static void addr_cpy(uint8_t* d, const uint8_t* s) { for (int i=0;i<6;i++) d[i]=s[i]; }
static bool addr_eq(const uint8_t* a, const uint8_t* b){ for(int i=0;i<6;i++) if(a[i]!=b[i]) return false; return true; }

static void upsertAP(const uint8_t* bssid, const char* ssid, int8_t rssi) {
    for (int i = 0; i < s_apCount; ++i) {
        if (addr_eq(s_aps[i].bssid, bssid)) {
            s_aps[i].rssi = rssi; s_aps[i].channel = s_channel; s_aps[i].lastSeen = millis();
            if (ssid && ssid[0]) strncpy(s_aps[i].ssid, ssid, 32);
            return;
        }
    }
    if (s_apCount >= MAX_APS) return;
    AP& a = s_aps[s_apCount++];
    addr_cpy(a.bssid, bssid);
    a.rssi = rssi; a.channel = s_channel; a.lastSeen = millis();
    a.ssid[0] = 0;
    if (ssid) strncpy(a.ssid, ssid, 32), a.ssid[32] = 0;
}

static void snifferCb(void* buf, wifi_promiscuous_pkt_type_t type) {
    const wifi_promiscuous_pkt_t* p = (const wifi_promiscuous_pkt_t*)buf;
    const uint8_t* d = p->payload;
    int8_t rssi = p->rx_ctrl.rssi;
    s_frames++;

    uint8_t ftype   = (d[0] >> 2) & 0x3;
    uint8_t subtype = (d[0] >> 4) & 0xF;
    if (ftype != 0) return;                       // management only
    s_mgmtSub[subtype]++;                          // histogram (debug)

    const uint8_t* src   = d + 10;                // addr2
    const uint8_t* bssid = d + 16;                // addr3

    if (subtype == 8 || subtype == 5) {           // beacon / probe-resp
        char ssid[33] = {0};
        uint8_t tagLen = d[37];                    // tag0 = SSID
        if (d[36] == 0 && tagLen <= 32) { memcpy(ssid, d + 38, tagLen); ssid[tagLen] = 0; }
        upsertAP(bssid, ssid, rssi);
    } else if (subtype == 12 || subtype == 10) {  // deauth / disassoc
        s_deauth++;
        if (s_channel <= 13) s_deauthByCh[s_channel]++;
        addr_cpy(s_lastDeauthSrc, src);
        s_dRing[s_dHead] = millis();
        s_dHead = (s_dHead + 1) & 63;
    }
}

void begin() {
    if (s_running) return;
    s_apCount = 0; s_frames = 0; s_deauth = 0; s_dHead = 0; s_hop = true;
    for (int i = 0; i < 14; ++i) s_deauthByCh[i] = 0;
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    esp_wifi_set_promiscuous(true);
    // capture management frames (beacons + deauth/disassoc) and data — same as
    // the known-good sniffers (Marauder / Ghost ESP) do.
    wifi_promiscuous_filter_t filt = {};
    filt.filter_mask = WIFI_PROMIS_FILTER_MASK_MGMT | WIFI_PROMIS_FILTER_MASK_DATA;
    esp_wifi_set_promiscuous_filter(&filt);
    esp_wifi_set_promiscuous_rx_cb(&snifferCb);
    esp_wifi_set_channel(s_channel, WIFI_SECOND_CHAN_NONE);
    s_running = true;
}

void setChannel(uint8_t ch) {
    if (ch < 1) ch = 1; if (ch > 13) ch = 13;
    s_channel = ch; s_hop = false;
    if (s_running) esp_wifi_set_channel(s_channel, WIFI_SECOND_CHAN_NONE);
}
void setHop(bool on) { s_hop = on; }
bool hopping() { return s_hop; }

void stop() {
    if (!s_running) return;
    esp_wifi_set_promiscuous(false);
    WiFi.mode(WIFI_MODE_NULL);
    s_running = false;
}

void tick() {
    if (!s_running) return;

    static uint32_t lastDbg = 0;                   // serial frame-type histogram
    if (millis() - lastDbg > 2000) {
        lastDbg = millis();
        Serial.printf("[WifiMon] ch=%d frames=%lu beacon=%lu probe=%lu DEAUTH=%lu disassoc=%lu\n",
                      s_channel, (unsigned long)s_frames,
                      (unsigned long)s_mgmtSub[8], (unsigned long)s_mgmtSub[5],
                      (unsigned long)s_mgmtSub[12], (unsigned long)s_mgmtSub[10]);
    }

    if (!s_hop) return;                            // dwell when hopping disabled
    static uint32_t last = 0;
    if (millis() - last > 350) {                   // channel hop
        last = millis();
        s_channel++; if (s_channel > 13) s_channel = 1;
        esp_wifi_set_channel(s_channel, WIFI_SECOND_CHAN_NONE);
    }
}

int        apCount() { return s_apCount; }
const AP&  ap(int i) { return s_aps[i]; }
uint32_t   deauthTotal() { return s_deauth; }
uint32_t   deauthOnChannel(uint8_t ch) { return (ch <= 13) ? s_deauthByCh[ch] : 0; }
const uint8_t* lastDeauthSrc() { return s_lastDeauthSrc; }
uint8_t    currentChannel() { return s_channel; }
uint32_t   frameTotal() { return s_frames; }

float deauthPerSec() {
    uint32_t now = millis(), n = 0;
    for (int i = 0; i < 64; ++i) if (s_dRing[i] && now - s_dRing[i] < 3000) n++;
    return n / 3.0f;
}

} // namespace WifiMon
