#pragma once
#include "App.h"
#include "core/WifiMonitor.h"
#include "core/DirectionFinder.h"
// Deauth Watch + Locate (Blue, novel #2) — detect 802.11 deauth/disassoc
// floods and raise a mesh alert. (Locate mode hands the source RSSI to the DF
// engine; on 2.4 GHz that's gradient-only — see DirectionFinder notes.)
class DeauthDetectApp : public App {
public:
    const char* name()  const override { return "Attack Watch"; }
    const char* icon()  const override { return "!"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::WiFi; }

    // Scan ALL channels by default — finds the attack wherever it is.
    void onEnter() override { WifiMon::begin(); WifiMon::setHop(true); peak_ = 0; }
    void onExit()  override { WifiMon::stop(); }
    void tick()    override;
    void onEvent(const InputEvent& e) override {
        // Optional: lock onto one channel to pin a single attacker (for fox-hunt/DF).
        if (e.key >= '1' && e.key <= '9') { WifiMon::setChannel(e.key - '0'); peak_ = 0; }
        else if (e.key == '0')            { WifiMon::setChannel(10);          peak_ = 0; }
        else if (e.key == 'h' || e.key == 'H') { WifiMon::setHop(true); peak_ = 0; }   // back to scan-all
        else if (e.dy != 0 && !WifiMon::hopping()) {        // trackball nudges locked channel
            uint8_t ch = WifiMon::currentChannel();
            if (e.dy < 0 && ch < 13) ch++;
            if (e.dy > 0 && ch > 1)  ch--;
            WifiMon::setChannel(ch); peak_ = 0;
        }
    }
    void draw(Canvas& cv) override;
private:
    uint32_t lastAlert_ = 0;
    float    peak_ = 0;
};
