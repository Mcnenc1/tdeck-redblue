#pragma once
#include <Arduino.h>
#include "core/Display.h"
#include "core/Input.h"

// ============================================================================
//  App — the contract every tool implements. The launcher owns a list of
//  these; exactly one is "active" at a time. Each app declares which radio(s)
//  it needs so the launcher can arbitrate (MeshCore owns the SX1262; WiFi
//  tools own the ESP32 radio — never both on the same silicon at once).
// ============================================================================

enum class Radio : uint8_t {
    None = 0, WiFi = 1 << 0, BLE = 1 << 1, LoRa = 1 << 2,
};

enum class Team : uint8_t { Utility, Recon, Blue };  // launcher grouping + color

class App {
public:
    virtual ~App() = default;

    // Metadata (shown on the carousel)
    virtual const char* name()  const = 0;
    virtual const char* icon()  const { return "?"; }
    virtual Team        team()  const { return Team::Utility; }
    virtual uint8_t     radios()const { return (uint8_t)Radio::None; }

    // Lifecycle (default no-ops; override as modules are built)
    virtual void onEnter() {}
    virtual void onExit()  {}
    virtual void tick()    {}
    virtual void onEvent(const InputEvent&) {}

    // Render into the shared off-screen canvas. Base draws a titled placeholder
    // so every app shows something even before its internals exist.
    virtual void draw(Canvas& cv);
};
