#include "apps/JammingApp.h"
#include "core/Alerts.h"
#include "ui/theme.h"

void JammingApp::tick() {
    Lora::poll();
    if (millis() - lastSample_ > 60) {       // ~16 Hz sampling
        lastSample_ = millis();
        ring_[head_] = (int8_t)Lora::rssi();
        head_ = (head_ + 1) % N;
        if (filled_ < N) filled_++;
    }
}

void JammingApp::draw(Canvas& cv) {
    const auto& p = theme::cur();

    if (!Lora::present()) {
        cv.fillSprite(theme::rgb565(p.bg));
        cv.setTextColor(theme::rgb565(p.accent)); cv.setTextSize(2);
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 8); cv.print("Jam Watch");
        cv.setTextColor(theme::rgb565(p.warn)); cv.setTextSize(1);
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 36); cv.print("LoRa radio not detected");
        cv.setTextColor(theme::rgb565(p.accentDim));
        cv.setCursor(theme::PAD, display::H - 14); cv.print("click = back");
        return;
    }

    // stats over the window
    int n = filled_;
    int cur = ring_[(head_ - 1 + N) % N];
    int minv = 127, maxv = -127;
    for (int i = 0; i < n; ++i) { int v = ring_[i]; if (v < minv) minv = v; if (v > maxv) maxv = v; }
    // jamming = noise floor lifted well above the quiet baseline
    bool jam = n > 20 && (cur - minv) > 18 && (maxv - minv) > 18;

    if (jam && millis() - lastAlert_ > 8000) {
        lastAlert_ = millis();
        Alerts::publish(2, "Jamming? floor %ddBm (base %d)", cur, minv);
    }

    cv.fillSprite(theme::rgb565(jam ? p.alert : p.bg));

    cv.setTextColor(theme::rgb565(jam ? p.bg : p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 4);
    cv.print(jam ? "!! JAMMING?" : "Jam Watch");

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(jam ? p.bg : p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 26);
    cv.printf("now %ddBm  quiet %ddBm  loud %ddBm", cur, minv, maxv);

    // rolling graph: map -120..-20 dBm -> graph height
    int gx = theme::PAD, gy = theme::STATUSBAR_H + 40, gw = display::W - 2*theme::PAD, gh = 90;
    cv.drawRect(gx, gy, gw, gh, theme::rgb565(jam ? p.bg : p.grid));
    auto mapY = [&](int dbm){ float f = (dbm + 120) / 100.0f; if (f<0) f=0; if (f>1) f=1; return gy + gh - (int)(f*gh); };
    for (int i = 1; i < n; ++i) {
        int a = (head_ - n + i - 1 + 2*N) % N;
        int b = (head_ - n + i     + 2*N) % N;
        int x0 = gx + (i-1)*gw/N, x1 = gx + i*gw/N;
        cv.drawLine(x0, mapY(ring_[a]), x1, mapY(ring_[b]), theme::rgb565(jam ? p.bg : p.accent));
    }

    cv.setTextColor(theme::rgb565(jam ? p.bg : p.accentDim));
    cv.setCursor(theme::PAD, display::H - 14);
    cv.print("sub-GHz noise floor   click = back");
}
