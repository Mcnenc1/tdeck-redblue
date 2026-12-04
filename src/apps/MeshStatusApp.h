#pragma once
#include "App.h"
// Mesh (MeshCore) — live status from the real MeshCore engine running under our
// UI: our node ID, nodes heard, messages received. Proof we're on the mesh.
// Reads telemetry globals published by the integration main.
class MeshStatusApp : public App {
public:
    const char* name()  const override { return "Mesh"; }
    const char* icon()  const override { return "#"; }
    Team        team()  const override { return Team::Utility; }
    uint8_t     radios()const override { return (uint8_t)Radio::LoRa; }
    void draw(Canvas& cv) override;
};
