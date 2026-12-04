#pragma once
#include <Arduino.h>

// ============================================================================
//  Input — unifies the T-Deck's three input methods into one event stream:
//   - Trackball: 4 directional GPIOs (pulse on roll) + click
//   - QWERTY keyboard: ESP32-C3 companion over I2C @ 0x55 (one ASCII byte)
//   - Touch is read by the Launcher directly from display::touch()
//
//  Call Input::begin() once, then Input::poll() each loop.
// ============================================================================

struct InputEvent {
    int  dx = 0;        // trackball horizontal steps (+right / -left)
    int  dy = 0;        // trackball vertical steps  (+down  / -up)
    bool click = false; // trackball press
    char key = 0;       // ASCII from keyboard, 0 if none
    bool any() const { return dx || dy || click || key; }
};

namespace Input {
    void begin();
    InputEvent poll();
}
