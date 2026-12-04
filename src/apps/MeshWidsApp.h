#pragma once
#include "App.h"
// Mesh WIDS (Blue, novel #1 — the standout) — distributed wireless IDS. Each
// node runs the local detectors and publishes detections over MeshCore; peers
// cross-reference the same event by RSSI across locations to cross-locate a
// rogue transmitter. A handheld WIDS that triangulates over LoRa.
class MeshWidsApp : public App {
public:
    const char* name()  const override { return "Mesh WIDS"; }
    const char* icon()  const override { return "*"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::None; } // subscribes via Mesh app
    // TODO(Phase 3): detection schema, dedup, multi-node RSSI cross-locate map.
};
