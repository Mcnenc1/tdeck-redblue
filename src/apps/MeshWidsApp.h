#pragma once
#include "App.h"
// Mesh WIDS (Blue, novel #1) — the detection board. Shows the shared Alerts
// bus: local detections (deauth, rogue AP, BLE stalk) plus "net:" alerts
// relayed in over LoRa from peer nodes. Severity-colored, newest first.
class MeshWidsApp : public App {
public:
    const char* name()  const override { return "Mesh WIDS"; }
    const char* icon()  const override { return "*"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::None; }
    void draw(Canvas& cv) override;
};
