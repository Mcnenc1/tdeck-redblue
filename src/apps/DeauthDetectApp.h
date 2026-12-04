#pragma once
#include "App.h"
#include "core/WifiMonitor.h"
#include "core/DirectionFinder.h"
// Deauth Watch + Locate (Blue, novel #2) — detect 802.11 deauth/disassoc
// floods and raise a mesh alert. (Locate mode hands the source RSSI to the DF
// engine; on 2.4 GHz that's gradient-only — see DirectionFinder notes.)
class DeauthDetectApp : public App {
public:
    const char* name()  const override { return "Deauth Watch"; }
    const char* icon()  const override { return "!"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::WiFi; }

    void onEnter() override { WifiMon::begin(); }      // scan ALL channels by default
    void onExit()  override { WifiMon::stop(); }
    void tick()    override;
    void onEvent(const InputEvent& e) override {
        if (e.key >= '1' && e.key <= '9') { WifiMon::setChannel(e.key - '0'); }  // lock for live rate
        else if (e.key == '0')            { WifiMon::setChannel(10); }
        else if (e.key == 'h' || e.key == 'H') WifiMon::setHop(true);            // back to scan-all
    }
    void draw(Canvas& cv) override;
private:
    uint32_t lastAlert_ = 0;
    float    peak_ = 0;
};
