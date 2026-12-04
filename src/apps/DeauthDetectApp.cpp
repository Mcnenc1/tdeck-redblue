#include "apps/DeauthDetectApp.h"
#include "core/Alerts.h"
#include "ui/theme.h"

static constexpr float ALERT_RATE = 5.0f;   // deauth/disassoc per second -> flood

void DeauthDetectApp::tick() {
    WifiMon::tick();
    float r = WifiMon::deauthPerSec();
    if (r > peak_) peak_ = r;
    if (r >= ALERT_RATE && millis() - lastAlert_ > 5000) {
        lastAlert_ = millis();
        const uint8_t* s = WifiMon::lastDeauthSrc();
        Alerts::publish(2, "Deauth flood %.0f/s %02X%02X%02X", r, s[3], s[4], s[5]);
    }
}

void DeauthDetectApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    float r = WifiMon::deauthPerSec();
    bool flood = r >= ALERT_RATE;

    cv.fillSprite(theme::rgb565(flood ? p.alert : p.bg));

    cv.setTextColor(theme::rgb565(flood ? p.bg : p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 6);
    cv.print(flood ? "!! DEAUTH FLOOD" : "Deauth Watch");

    // big rate
    cv.setTextColor(theme::rgb565(flood ? p.bg : p.text));
    cv.setTextSize(6);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 40);
    cv.printf("%.0f", r);
    cv.setTextSize(2);
    cv.print(" /s");

    const uint8_t* s = WifiMon::lastDeauthSrc();
    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(flood ? p.bg : p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 100);
    if (WifiMon::hopping()) cv.print("listening: ALL channels (hop)");
    else                    cv.printf("listening: channel %d  (press 1-9/0)", WifiMon::currentChannel());
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 114);
    cv.printf("total %lu   peak %.0f/s", (unsigned long)WifiMon::deauthTotal(), peak_);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 128);
    cv.printf("last src %02X:%02X:%02X:%02X:%02X:%02X", s[0],s[1],s[2],s[3],s[4],s[5]);

    cv.setTextColor(theme::rgb565(flood ? p.bg : p.accentDim));
    cv.setCursor(theme::PAD, display::H - 14);
    cv.print("1-9/0 = channel   h = scan all   click = back");
}
