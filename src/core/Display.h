#pragma once
#include <LovyanGFX.hpp>

// ============================================================================
//  Display — LovyanGFX driver for the T-Deck's ST7789 (320x240) + GT911 touch,
//  plus a full-screen off-screen Canvas (sprite) for flicker-free rendering.
//  Everything draws into `canvas`, then one push to the panel per frame.
//
//  NOTE: panel invert/offset and the GT911 I2C address vary slightly by board
//  revision — if colors look wrong or touch is offset, tune the marked values.
// ============================================================================

using Canvas = LGFX_Sprite;

class LGFX_TDeck : public lgfx::LGFX_Device {
    lgfx::Panel_ST7789  panel_;
    lgfx::Bus_SPI       bus_;
    lgfx::Light_PWM     light_;
    lgfx::Touch_GT911   touch_;
public:
    LGFX_TDeck();
};

namespace display {
    extern LGFX_TDeck gfx;      // the panel
    extern Canvas     canvas;   // off-screen framebuffer (allocated in PSRAM)

    void begin();               // backlight, rotation, allocate canvas
    void flush();               // push canvas -> panel
    bool touch(int& x, int& y); // current touch point; false if none
    constexpr int W = 320, H = 240;
}
