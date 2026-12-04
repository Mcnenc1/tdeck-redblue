#pragma once
#include "App.h"
// Rogue AP / Evil-Twin Detect (Blue) — baseline-aware. Learns a trusted
// environment (BSSID, channel, cipher, beacon interval, tagged params) and
// alerts only on real anomalies, cutting the false positives of naive SSID
// matching.
class RogueApApp : public App {
public:
    const char* name()  const override { return "Rogue AP"; }
    const char* icon()  const override { return "@"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::WiFi; }
    // TODO(Phase 3): baseline store, fingerprint diff, beacon-flood detector.
};
