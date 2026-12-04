#include "core/Lora.h"
#include "config/pins.h"
#include "config/lora_cfg.h"
#include <RadioLib.h>

namespace Lora {

static SX1262 radio = new Module(BOARD_LORA_CS, BOARD_LORA_INT, BOARD_LORA_RST, BOARD_LORA_BUSY);
static bool     s_ok = false;
static volatile bool s_rxFlag = false;
static int      s_rxCount = 0;
static char     s_lastRx[64] = {0};
static float    s_lastPktRssi = -127;

static void IRAM_ATTR onDio1() { s_rxFlag = true; }

bool begin(float /*freqMHz*/) {
    if (s_ok) { radio.startReceive(); return true; }
    // Full MeshCore US/TN preset. Try with a TCXO (1.6 V, RadioLib default);
    // if the board has no TCXO, retry on the crystal (tcxoVoltage = 0).
    int st = radio.begin(LORA_FREQ, LORA_BW, LORA_SF, LORA_CR,
                         RADIOLIB_SX126X_SYNC_WORD_PRIVATE, LORA_PWR, LORA_PREAMBLE, 1.6f);
    if (st != RADIOLIB_ERR_NONE)
        st = radio.begin(LORA_FREQ, LORA_BW, LORA_SF, LORA_CR,
                         RADIOLIB_SX126X_SYNC_WORD_PRIVATE, LORA_PWR, LORA_PREAMBLE, 0.0f);
    if (st != RADIOLIB_ERR_NONE) { s_ok = false; return false; }

    radio.setDio2AsRfSwitch(true);          // antenna TX/RX switch via DIO2
    radio.setDio1Action(onDio1);
    radio.startReceive();
    s_ok = true;
    return true;
}

void poll() {
    if (!s_ok || !s_rxFlag) return;
    s_rxFlag = false;
    String in;
    int st = radio.readData(in);
    if (st == RADIOLIB_ERR_NONE) {
        strncpy(s_lastRx, in.c_str(), sizeof(s_lastRx) - 1);
        s_lastRx[sizeof(s_lastRx) - 1] = 0;
        s_lastPktRssi = radio.getRSSI();
        s_rxCount++;
    }
    radio.startReceive();
}

bool send(const char* msg) {
    if (!s_ok) return false;
    int st = radio.transmit((uint8_t*)msg, strlen(msg));
    radio.startReceive();
    return st == RADIOLIB_ERR_NONE;
}

int   rxCount() { return s_rxCount; }
const char* lastRx() { return s_lastRx; }
float rssi() { return s_ok ? radio.getRSSI(false) : -127; }   // instantaneous
float lastPacketRssi() { return s_lastPktRssi; }
bool  present() { return s_ok; }

} // namespace Lora
