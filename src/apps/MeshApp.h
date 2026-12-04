#pragma once
#include "App.h"
// Mesh — MeshCore LoRa UI (SX1262). Channels, node/repeater discovery, map,
// QWERTY message entry, and an alert bus other apps publish to (e.g. Mesh WIDS).
class MeshApp : public App {
public:
    const char* name()  const override { return "Mesh"; }
    const char* icon()  const override { return "#"; }
    Team        team()  const override { return Team::Utility; }
    uint8_t     radios()const override { return (uint8_t)Radio::LoRa; }
    // TODO(Phase 1): claim SX1262, integrate MeshCore, publishAlert(const char*).
};
