#pragma once
#include "App.h"
#include "core/BleScan.h"
// BLE Stalk Detect (Blue, novel #3) — flags unknown BLE devices that persist
// near you over time (the AirTag-follower problem). A device seen for longer
// than FOLLOW and across many sightings, not allowlisted, is a suspected
// follower. 'c' clears the table.
class BleStalkApp : public App {
public:
    const char* name()  const override { return "BLE Stalk"; }
    const char* icon()  const override { return "B"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::BLE; }

    void onEnter() override { BleScan::begin(); }
    void onExit()  override { BleScan::stop(); }
    void tick()    override;
    void onEvent(const InputEvent& e) override { if (e.key=='c'||e.key=='C') BleScan::clear(); }
    void draw(Canvas& cv) override;
private:
    uint32_t lastAlert_ = 0;
};
