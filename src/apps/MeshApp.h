#pragma once
#include "App.h"
#include "core/Lora.h"
// Mesh — raw-LoRa messaging on the SX1262 (not the MeshCore protocol; two units
// on this firmware talk to each other). Type on the QWERTY, Enter sends. Also
// the mesh bridge: local detections go out over LoRa, and inbound "WIDS:"
// alerts are fed to the shared Alerts bus for Mesh WIDS.
class MeshApp : public App {
public:
    const char* name()  const override { return "Mesh"; }
    const char* icon()  const override { return "#"; }
    Team        team()  const override { return Team::Utility; }
    uint8_t     radios()const override { return (uint8_t)Radio::LoRa; }

    void onEnter() override { Lora::begin(915.0); }
    void tick()    override;
    void onEvent(const InputEvent& e) override;
    void draw(Canvas& cv) override;
private:
    static constexpr int RING = 6;
    char     msgs_[RING][48];
    int      nMsgs_ = 0;
    char     compose_[40] = {0};
    int      clen_ = 0;
    int      seenRx_ = 0;
    uint32_t lastAlertMs_ = 0;
    void pushMsg(const char* s);
};
