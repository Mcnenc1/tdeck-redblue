#pragma once
#include "App.h"
#include "core/Lora.h"
// Jamming / RF-interference monitor (Blue) — watches the sub-GHz noise floor on
// the SX1262 and alarms when it spikes above the learned baseline (the signature
// of a jammer flooding the band). Rolling graph + baseline + alert.
// (Note: not EMP — no device survives an actual EMP; this detects RF jamming.)
class JammingApp : public App {
public:
    const char* name()  const override { return "Jam Watch"; }
    const char* icon()  const override { return "~"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::LoRa; }

    void onEnter() override { Lora::begin(); head_ = 0; filled_ = 0; }
    void tick()    override;
    void draw(Canvas& cv) override;
private:
    static constexpr int N = 120;
    int8_t   ring_[N] = {0};
    int      head_ = 0, filled_ = 0;
    uint32_t lastSample_ = 0, lastAlert_ = 0;
};
