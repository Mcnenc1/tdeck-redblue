#pragma once
#include "App.h"
#include "core/DirectionFinder.h"
#include "core/Lora.h"
// Fox Hunt (Recon) — RSSI direction finding on 915 MHz LoRa. Sweep a
// directional antenna; peak RSSI = bearing. Shows live RSSI, peak-hold, a
// bar meter and (with a Grove QMC5883L) a compass heading. 'r' resets peak.
class FoxHuntApp : public App {
public:
    const char* name()  const override { return "Fox Hunt"; }
    const char* icon()  const override { return "<>"; }
    Team        team()  const override { return Team::Recon; }
    uint8_t     radios()const override { return (uint8_t)Radio::LoRa; }

    void onEnter() override { df_.begin(DFBand::LoRa915); }
    void tick()    override { Lora::poll(); last_ = df_.sample(); }
    void onEvent(const InputEvent& e) override { if (e.key=='r'||e.key=='R') df_.reset(); }
    void draw(Canvas& cv) override;
private:
    DirectionFinder df_;
    DFReading       last_{};
};
