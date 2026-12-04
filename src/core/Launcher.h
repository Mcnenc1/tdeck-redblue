#pragma once
#include <Arduino.h>
#include <vector>
#include "apps/App.h"

// ============================================================================
//  Launcher — the green shell. A horizontal CAROUSEL of apps: swipe the touch
//  screen or roll the trackball left/right to move between them; the QWERTY is
//  the power layer (hotkeys + search). Exactly one app is active; the launcher
//  arbitrates radio ownership so two apps never fight over the same silicon.
//
//  Smoothness (the anti-Bruce goal) lives here: render via LVGL into an
//  off-screen buffer and push only dirty regions — never full-screen clears
//  on every input event. Carousel moves are animated slides, not page-flips.
// ============================================================================

class Launcher {
public:
    void begin();          // display + LVGL + touch/trackball/keyboard; restore theme; register apps
    void tick();           // main loop step

    void registerApp(App* app);
    void next();           // carousel -> right
    void prev();           // carousel -> left
    void open();           // enter the focused app (claim radios)
    void home();           // back to carousel (release radios)

private:
    // Input routing
    void onTouch(int x, int y, int dx, int dy, bool tap);  // GT911
    void onTrackball(int dx, int dy, bool click);
    void onKey(char c);    // QWERTY hotkeys + search/text entry

    // Render
    void drawStatusBar();  // battery, active radios, mesh status, theme-tinted clock
    void drawCarousel();   // app cards, colored by Team, animated slide

    std::vector<App*> apps_;
    int     focus_   = 0;       // carousel cursor
    App*    active_  = nullptr; // nullptr == on the carousel
    uint8_t radiosInUse_ = 0;
    bool    searching_ = false; // QWERTY search overlay open
};
