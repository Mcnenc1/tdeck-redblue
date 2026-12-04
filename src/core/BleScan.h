#pragma once
#include <Arduino.h>

// ============================================================================
//  BleScan — continuous BLE advertisement scanner (NimBLE). Maintains a table
//  of seen devices with first/last-seen timestamps and sighting counts, which
//  the BLE-stalk detector uses to score persistent followers.
// ============================================================================

namespace BleScan {

constexpr int MAX_DEV = 80;

struct Dev {
    char     addr[18];     // "aa:bb:cc:dd:ee:ff"
    char     name[20];
    int8_t   rssi;
    uint32_t first;
    uint32_t last;
    uint16_t hits;
    bool     allow;        // allowlisted (your own device)
};

void begin();              // init NimBLE (once) + start continuous scan
void stop();               // stop scan
int  count();
Dev& dev(int i);
void clear();

} // namespace BleScan
