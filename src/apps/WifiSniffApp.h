#pragma once
#include "App.h"
#include "core/WifiMonitor.h"
// WiFi Sniff (Recon, passive) — 2.4 GHz only. Promiscuous channel-hopping
// scan: live AP list (SSID / channel / RSSI) and frame counters.
class WifiSniffApp : public App {
public:
    const char* name()  const override { return "WiFi Sniff"; }
    const char* icon()  const override { return "W"; }
    Team        team()  const override { return Team::Recon; }
    uint8_t     radios()const override { return (uint8_t)Radio::WiFi; }

    void onEnter() override { WifiMon::begin(); scroll_ = 0; }
    void onExit()  override { WifiMon::stop(); }
    void tick()    override { WifiMon::tick(); }
    void onEvent(const InputEvent& e) override {
        if (e.dy > 0) scroll_++;
        else if (e.dy < 0 && scroll_ > 0) scroll_--;
    }
    void draw(Canvas& cv) override;
private:
    int scroll_ = 0;
};
