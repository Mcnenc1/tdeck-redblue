#pragma once
#include <cstdint>

// ============================================================================
//  Theme system. One active Palette drives every app's colors so the whole
//  device reads as one system. Switchable from Settings; persisted to NVS.
//
//  Colors are 24-bit RGB; convert to RGB565 at the draw site (helper below).
// ============================================================================

namespace theme {

struct Palette {
    const char* name;
    uint32_t bg;         // app background
    uint32_t surface;    // raised panels / cards
    uint32_t grid;       // dividers / chart gridlines
    uint32_t accent;     // primary accent (selection, active app)
    uint32_t accentDim;  // secondary / inactive
    uint32_t text;       // primary text
    uint32_t textDim;    // labels / captions
    uint32_t warn;       // amber-class "watch"
    uint32_t alert;      // "detection fired"
    uint32_t info;       // passive / info
};

enum class Id : uint8_t {
    MatrixGreen = 0,
    BlackOpsRed,
    SunsetOrange,
    MonoDark,      // black bg, white lettering
    Light,         // light mode
    COUNT
};

// The five palettes, indexed by Id.
inline const Palette PALETTES[(int)Id::COUNT] = {
    // name            bg        surface   grid      accent    accentDim text      textDim   warn      alert     info
    { "Matrix Green",  0x0A0F0A, 0x12201A, 0x1E3A2A, 0x39FF7A, 0x1F8F47, 0xDFF5E6, 0x6FA583, 0xFFC24B, 0xFF5C5C, 0x4BC8FF },
    { "Black Ops Red", 0x0C0707, 0x1E1111, 0x3A1E1E, 0xFF3B3B, 0x8F2020, 0xF5E6E6, 0xA58383, 0xFFB24B, 0xFF7A7A, 0xFF8C4B },
    { "Sunset Orange", 0x120A05, 0x241408, 0x3A2A14, 0xFF8A3D, 0xB35A1E, 0xFBEFE3, 0xC8A07F, 0xFFD24B, 0xFF5C5C, 0xFFB24B },
    { "Mono Dark",     0x000000, 0x141414, 0x2A2A2A, 0xFFFFFF, 0x9A9A9A, 0xFFFFFF, 0xB0B0B0, 0xCFCFCF, 0xFFFFFF, 0xD0D0D0 },
    { "Light",         0xF4F6F4, 0xFFFFFF, 0xD8E0D8, 0x1F8F47, 0x39A85F, 0x0A1410, 0x4A6655, 0xB07A00, 0xC02020, 0x1673A8 },
};

// Active palette ------------------------------------------------------------
void     loadSaved();       // restore saved theme from NVS (call once at boot)
void     set(Id id);        // switch + persist to NVS
Id       currentId();
const Palette& cur();       // active palette

// Helper: 24-bit RGB -> 16-bit RGB565 for TFT_eSPI / LVGL
constexpr uint16_t rgb565(uint32_t c) {
    return (uint16_t)(((c >> 19) & 0x1F) << 11 |
                      ((c >> 10) & 0x3F) << 5  |
                      ((c >> 3)  & 0x1F));
}

// Metrics
constexpr int RADIUS = 6, PAD = 8, STATUSBAR_H = 22;

} // namespace theme
