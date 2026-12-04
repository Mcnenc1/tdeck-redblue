#pragma once
#include "App.h"
#include "core/WifiMonitor.h"
// Rogue AP / Evil-Twin Detect (Blue) — learns a trusted baseline of SSID->BSSID
// for a few seconds, then flags any AP advertising a known SSID from an unknown
// BSSID (the classic evil-twin signature). Press 'r' to re-learn.
class RogueApApp : public App {
public:
    const char* name()  const override { return "Rogue AP"; }
    const char* icon()  const override { return "@"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::WiFi; }

    void onEnter() override;
    void onExit()  override { WifiMon::stop(); }
    void tick()    override;
    void onEvent(const InputEvent& e) override { if (e.key=='r'||e.key=='R') relearn(); }
    void draw(Canvas& cv) override;
private:
    static constexpr int MAXT = 48;
    struct T { char ssid[33]; uint8_t bssid[6]; };
    T        trusted_[MAXT];
    int      nTrusted_ = 0;
    uint32_t learnUntil_ = 0;
    void relearn();
    bool known(const char* ssid, const uint8_t* bssid) const;
    bool ssidKnown(const char* ssid) const;
};
