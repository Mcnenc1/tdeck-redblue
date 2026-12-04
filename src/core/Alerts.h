#pragma once
#include <Arduino.h>

// ============================================================================
//  Alerts — a tiny shared bus. Detectors (deauth, rogue AP, BLE stalk) publish
//  short strings here; the Mesh app broadcasts them over LoRa and Mesh WIDS
//  displays/aggregates them. Fixed ring buffer, no heap.
// ============================================================================

namespace Alerts {
    struct Alert { char text[48]; uint32_t t_ms; uint8_t sev; }; // sev: 0 info,1 warn,2 alert
    constexpr int CAP = 16;

    void   publish(uint8_t sev, const char* fmt, ...);
    int    count();                 // number held (<= CAP)
    const  Alert& at(int i);        // 0 == newest
    uint32_t lastMs();              // when the newest arrived
}
