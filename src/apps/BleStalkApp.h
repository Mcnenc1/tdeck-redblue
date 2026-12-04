#pragma once
#include "App.h"
// BLE Stalk Detect (Blue, novel #3) — anti-stalking. Flags unknown BLE beacons
// that persist near you across time and locations (the AirTag-follower problem),
// with allowlisting for your own devices. Always-on, dedicated hardware.
class BleStalkApp : public App {
public:
    const char* name()  const override { return "BLE Stalk"; }
    const char* icon()  const override { return "B"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::BLE; }
    // TODO(Phase 3): rolling-MAC handling, persistence scoring, allowlist.
};
