#pragma once
#include "App.h"
#include "ui/theme.h"
// Settings — theme switch (cycles the 5 palettes), region, radio toggles,
// identity, device info. Live, NVS-persisted theme change.
class SettingsApp : public App {
public:
    const char* name()  const override { return "Settings"; }
    const char* icon()  const override { return "="; }
    Team        team()  const override { return Team::Utility; }
    uint8_t     radios()const override { return (uint8_t)Radio::None; }

    void onEvent(const InputEvent& e) override {
        // Click or Enter cycles to the next theme (live + saved).
        if (e.click || e.key == '\r' || e.key == '\n') {
            int n = ((int)theme::currentId() + 1) % (int)theme::Id::COUNT;
            theme::set((theme::Id)n);
        }
    }
    void draw(Canvas& cv) override;
};
