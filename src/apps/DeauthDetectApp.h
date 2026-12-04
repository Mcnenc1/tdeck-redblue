#pragma once
#include "App.h"
#include "core/DirectionFinder.h"
// Deauth Watch + Locate (Blue, novel #2) — detect 802.11 deauth/disassoc
// floods, then hand off to the DF engine to point at the source. Raises a
// mesh alert on trigger.
class DeauthDetectApp : public App {
public:
    const char* name()  const override { return "Deauth Watch"; }
    const char* icon()  const override { return "!"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::WiFi; }
private:
    DirectionFinder df_;
    // TODO(Phase 3): per-BSSID deauth-rate detector, threshold+alert, locate mode.
};
