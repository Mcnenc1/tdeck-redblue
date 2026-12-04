#include "core/Input.h"
#include "config/pins.h"
#include <Wire.h>

namespace {
    // Trackball: each direction pin pulses LOW as the ball rolls that way.
    // We count falling edges between polls. (TUNE debounce on device.)
    volatile int s_up = 0, s_down = 0, s_left = 0, s_right = 0;

    void IRAM_ATTR isrUp()    { s_up++; }
    void IRAM_ATTR isrDown()  { s_down++; }
    void IRAM_ATTR isrLeft()  { s_left++; }
    void IRAM_ATTR isrRight() { s_right++; }

    int takeAndReset(volatile int& c) { noInterrupts(); int v = c; c = 0; interrupts(); return v; }
}

namespace Input {

void begin() {
    pinMode(BOARD_TBALL_UP,    INPUT_PULLUP);
    pinMode(BOARD_TBALL_DOWN,  INPUT_PULLUP);
    pinMode(BOARD_TBALL_LEFT,  INPUT_PULLUP);
    pinMode(BOARD_TBALL_RIGHT, INPUT_PULLUP);
    pinMode(BOARD_TBALL_CLICK, INPUT_PULLUP);
    attachInterrupt(BOARD_TBALL_UP,    isrUp,    FALLING);
    attachInterrupt(BOARD_TBALL_DOWN,  isrDown,  FALLING);
    attachInterrupt(BOARD_TBALL_LEFT,  isrLeft,  FALLING);
    attachInterrupt(BOARD_TBALL_RIGHT, isrRight, FALLING);
    // Wire is begun in main (shared with display touch + keyboard).
    Wire.setTimeOut(15);   // keep a non-ACKing keyboard from stalling the UI loop
}

InputEvent poll() {
    InputEvent e;

    int up = takeAndReset(s_up), dn = takeAndReset(s_down);
    int lf = takeAndReset(s_left), rt = takeAndReset(s_right);
    e.dx = rt - lf;
    e.dy = dn - up;

    static bool wasDown = false;
    bool pressed = (digitalRead(BOARD_TBALL_CLICK) == LOW);
    if (pressed && !wasDown) e.click = true;   // edge
    wasDown = pressed;

    // Keyboard: poll the C3 at most ~every 60 ms so a missing/slow keyboard
    // can't stall the render loop (was the main source of UI lag).
    static uint32_t lastKb = 0;
    if (millis() - lastKb > 60) {
        lastKb = millis();
        if (Wire.requestFrom((int)BOARD_KEYBOARD_ADDR, 1) > 0) {
            char c = Wire.read();
            if (c) e.key = c;
        }
    }
    return e;
}

} // namespace Input
