#pragma once
#include "App.h"
#include "core/DirectionFinder.h"
// Fox Hunt (Recon) — RSSI direction finding. Primary target: 915 MHz LoRa/mesh
// nodes via a directional Yagi on the SMA port. RSSI meter, compass ring (real
// heading with a Grove QMC5883L), warmer/colder cue.
class FoxHuntApp : public App {
public:
    const char* name()  const override { return "Fox Hunt"; }
    const char* icon()  const override { return "<>"; }
    Team        team()  const override { return Team::Recon; }
    uint8_t     radios()const override { return (uint8_t)Radio::LoRa; }
private:
    DirectionFinder df_;
    // TODO(Phase 2): target picker, heading log, triangulation export.
};
