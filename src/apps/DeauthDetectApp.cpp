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
    bool hopping = WifiMon::hopping();
    uint32_t total = WifiMon::deauthTotal();
    bool any = total > 0;

    cv.fillSprite(theme::rgb565(any && !hopping && WifiMon::deauthPerSec() >= ALERT_RATE ? p.alert : p.bg));

    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 4);
    cv.print("Deauth Watch");

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 26);
    cv.printf("deauths:%lu  frames:%lu  APs:%d",
              (unsigned long)total, (unsigned long)WifiMon::frameTotal(), WifiMon::apCount());

    if (hopping) {
        // per-channel bars across 1-13 (shows where the attack is, no tuning)
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 40);
        cv.print("scanning all channels:");
        uint32_t maxc = 1;
        for (int ch = 1; ch <= 13; ++ch) { uint32_t c = WifiMon::deauthOnChannel(ch); if (c > maxc) maxc = c; }
        int y0 = theme::STATUSBAR_H + 54, bw = 18, gap = 4, h = 70;
        for (int ch = 1; ch <= 13; ++ch) {
            uint32_t c = WifiMon::deauthOnChannel(ch);
            int bh = (int)((float)c / maxc * h);
            int x = theme::PAD + (ch - 1) * (bw + gap);
            uint16_t col = c > 0 ? theme::rgb565(c > 20 ? p.alert : p.warn) : theme::rgb565(p.grid);
            cv.fillRect(x, y0 + (h - bh), bw, bh, col);
            cv.setTextColor(theme::rgb565(c > 0 ? p.text : p.textDim));
            cv.setCursor(x + 2, y0 + h + 4);
            cv.printf("%d", ch);
        }
        cv.setTextColor(theme::rgb565(p.accentDim));
        cv.setCursor(theme::PAD, display::H - 14);
        cv.print("bars = deauths/channel   1-0 = lock   click = back");
    } else {
        // locked to one channel: live rate
        float r = WifiMon::deauthPerSec();
        bool flood = r >= ALERT_RATE;
        cv.setTextColor(theme::rgb565(flood ? p.bg : p.text));
        cv.setTextSize(6);
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 44);
        cv.printf("%.0f", r);
        cv.setTextSize(2); cv.print(" /s");

        const uint8_t* s = WifiMon::lastDeauthSrc();
        cv.setTextSize(1);
        cv.setTextColor(theme::rgb565(flood ? p.bg : p.textDim));
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 112);
        cv.printf("channel %d (locked)   peak %.0f/s", WifiMon::currentChannel(), peak_);
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 126);
        cv.printf("last src %02X:%02X:%02X:%02X:%02X:%02X", s[0],s[1],s[2],s[3],s[4],s[5]);
        cv.setTextColor(theme::rgb565(flood ? p.bg : p.accentDim));
        cv.setCursor(theme::PAD, display::H - 14);
        cv.print("h = scan all   click = back");
    }
}
