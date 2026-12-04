#include "core/Launcher.h"
#include "core/Display.h"
#include "core/Input.h"
#include "ui/theme.h"

using display::canvas;

namespace {
    uint16_t teamColor(Team t) {
        const auto& p = theme::cur();
        switch (t) {
            case Team::Recon: return theme::rgb565(p.info);
            case Team::Blue:  return theme::rgb565(p.accent);
            default:          return theme::rgb565(p.accentDim);
        }
    }
    const char* teamLabel(Team t) {
        switch (t) { case Team::Recon: return "RECON";
                     case Team::Blue:  return "BLUE";
                     default:          return "SYS"; }
    }
    float animOffset = 0.f;   // eases to 0 after a carousel move
}

void Launcher::begin() {
    display::begin();
    Input::begin();
}

void Launcher::registerApp(App* a) { if (a) apps_.push_back(a); }

void Launcher::next() {
    if (apps_.empty()) return;
    focus_ = (focus_ + 1) % apps_.size();
    animOffset = (float)display::W;        // slide in from the right
}
void Launcher::prev() {
    if (apps_.empty()) return;
    focus_ = (focus_ - 1 + apps_.size()) % apps_.size();
    animOffset = -(float)display::W;
}

void Launcher::open() {
    if (apps_.empty()) return;
    active_ = apps_[focus_];
    radiosInUse_ = active_->radios();
    active_->onEnter();
}
void Launcher::home() {
    if (active_) { active_->onExit(); active_ = nullptr; radiosInUse_ = 0; }
}

void Launcher::tick() {
    InputEvent e = Input::poll();

    // Touch: tap to open on carousel; swipe to move
    int tx = 0, ty = 0;
    static int downX = 0, lastX = 0; static bool wasTouch = false;
    bool touching = display::touch(tx, ty);
    bool tap = false; int swipe = 0;
    if (touching) { if (!wasTouch) downX = tx; lastX = tx; }
    if (!touching && wasTouch) {             // release: decide tap vs swipe
        int d = lastX - downX;
        if (abs(d) > 40) swipe = (d < 0) ? +1 : -1;
        else tap = true;
    }
    wasTouch = touching;

    if (active_) {
        // Back to the carousel: trackball click, swipe-back, or esc/backtick.
        if (e.click || e.key == 27 || e.key == '`' || swipe < 0) {
            home();
            drawCarousel();
            drawStatusBar();
            display::flush();
            return;
        }
        active_->onEvent(e);
        active_->tick();
        active_->draw(canvas);
        drawStatusBar();
        display::flush();
        return;
    }

    // --- Carousel navigation ---
    if (e.dx > 0 || e.key == 'd' || swipe > 0) next();
    else if (e.dx < 0 || e.key == 'a' || swipe < 0) prev();
    else if (e.key >= '1' && e.key <= '9') {           // number-key jump
        size_t i = e.key - '1';
        if (i < apps_.size()) { focus_ = i; animOffset = 0; }
    }
    if (e.click || tap || e.key == '\r' || e.key == '\n') open();

    drawCarousel();
    drawStatusBar();
    display::flush();
}

void Launcher::drawCarousel() {
    const auto& p = theme::cur();
    canvas.fillSprite(theme::rgb565(p.bg));
    if (apps_.empty()) return;

    animOffset *= 0.72f;                      // ease toward settled
    if (fabsf(animOffset) < 1.f) animOffset = 0;

    const int cw = 180, ch = 120;
    const int cx = display::W / 2;
    const int cy = display::H / 2 + 6;
    const int stride = cw + 28;

    // draw focused card + its neighbors (so you see what's left/right)
    for (int rel = -1; rel <= 1; ++rel) {
        int idx = ((focus_ + rel) % (int)apps_.size() + apps_.size()) % apps_.size();
        App* a = apps_[idx];
        int x = cx + rel * stride - (int)animOffset;
        int w = cw, h = ch;
        bool focused = (rel == 0);
        if (!focused) { w -= 24; h -= 24; }  // neighbors smaller

        int left = x - w / 2, top = cy - h / 2;
        canvas.fillRoundRect(left, top, w, h, theme::RADIUS, theme::rgb565(p.surface));
        canvas.drawRoundRect(left, top, w, h, theme::RADIUS,
                             focused ? teamColor(a->team()) : theme::rgb565(p.grid));

        // icon (shown on every card)
        canvas.setTextColor(teamColor(a->team()));
        canvas.setTextSize(focused ? 4 : 2);
        canvas.setCursor(left + 12, top + 12);
        canvas.print(a->icon());

        // Name + team label ONLY on the focused card. Neighbor cards are
        // partly off-screen, and drawing their text at negative x mangles it.
        if (focused) {
            canvas.setTextColor(theme::rgb565(p.text));
            canvas.setTextSize(2);
            canvas.setCursor(left + 12, top + h - 40);
            canvas.print(a->name());

            canvas.setTextColor(teamColor(a->team()));
            canvas.setTextSize(1);
            canvas.setCursor(left + 12, top + h - 16);
            canvas.print(teamLabel(a->team()));
        }
    }

    // page dots
    int dots = apps_.size();
    int dx0 = cx - (dots * 10) / 2;
    for (int i = 0; i < dots; ++i) {
        uint16_t c = (i == focus_) ? theme::rgb565(p.accent) : theme::rgb565(p.grid);
        canvas.fillCircle(dx0 + i * 10 + 4, display::H - 12, 3, c);
    }
}

void Launcher::drawStatusBar() {
    const auto& p = theme::cur();
    canvas.fillRect(0, 0, display::W, theme::STATUSBAR_H, theme::rgb565(p.surface));
    canvas.drawFastHLine(0, theme::STATUSBAR_H, display::W, theme::rgb565(p.grid));

    canvas.setTextSize(1);
    canvas.setTextColor(theme::rgb565(p.accent));
    canvas.setCursor(theme::PAD, 7);
    canvas.print("T-DECK R/B");

    // active radios
    canvas.setTextColor(theme::rgb565(p.textDim));
    char r[16]; int n = 0;
    r[0] = 0;
    if (radiosInUse_ & (uint8_t)Radio::LoRa) r[n++] = 'L';
    if (radiosInUse_ & (uint8_t)Radio::WiFi) r[n++] = 'W';
    if (radiosInUse_ & (uint8_t)Radio::BLE)  r[n++] = 'B';
    r[n] = 0;
    canvas.setCursor(display::W / 2 - 10, 7);
    canvas.print(n ? r : "idle");

    // theme name, right-aligned-ish
    canvas.setTextColor(theme::rgb565(p.textDim));
    canvas.setCursor(display::W - 96, 7);
    canvas.print(p.name);
}
