#pragma once
#include <Arduino.h>

// ============================================================================
//  DirectionFinder — shared RSSI direction-finding engine.
//  Used by the Fox Hunt app (hunt a LoRa node) AND by the Deauth detector's
//  "locate source" mode (hunt the 2.4 GHz attacker).
//
//  Hardware reality on the T-Deck:
//   - The swappable SMA antenna is the SX1262 (sub-GHz LoRa) one, so a
//     directional Yagi gives true bearing only for 915 MHz targets.
//   - 2.4 GHz (Wi-Fi/BLE) uses the internal PCB antenna -> RSSI-gradient DF
//     only (move and compare), no sharp bearing.
//   - Optional QMC5883L magnetometer on the Grove I2C bus adds a real compass
//     heading to each RSSI peak for logging / triangulation.
// ============================================================================

enum class DFBand : uint8_t { LoRa915, WiFi24, BLE24 };

struct DFReading {
    int16_t  rssi;        // dBm
    float    heading;     // degrees, NAN if no magnetometer
    uint32_t t_ms;
    bool     peak;        // local maximum since last reset
};

class DirectionFinder {
public:
    void begin(DFBand band);
    void setTarget(const uint8_t mac[6]);   // Wi-Fi/BLE: lock a device
    void setTargetNode(uint32_t nodeId);    // LoRa: lock a mesh node
    bool hasMagnetometer() const { return mag_; }

    DFReading sample();      // one RSSI (+heading) reading
    void      reset();       // clear peak tracking
    int16_t   peakRssi() const { return peak_; }
    float     peakHeading() const { return peakHeading_; }

private:
    DFBand  band_ = DFBand::LoRa915;
    bool    mag_  = false;        // QMC5883L present?
    int16_t peak_ = -127;
    float   peakHeading_ = NAN;
    // TODO: smoothing (EMA), "warmer/colder" haptic+audio cue, heading log ring.
};
