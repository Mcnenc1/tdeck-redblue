#include "apps/DeauthDetectApp.h"
#include "core/Alerts.h"
#include "ui/theme.h"

static constexpr float ALERT_RATE = 5.0f;   // deauth/disassoc per second -> flood

void DeauthDetectApp::tick() {
    WifiMon::tick();

    // In scan mode we judge by the hottest channel; locked mode by the live rate.
    float r = WifiMon::hopping() ? WifiMon::hotRate() : WifiMon::deauthPerSec();
    if (r > peak_) peak_ = r;

    if (r >= ALERT_RATE && millis() - lastAlert_ > 5000) {
        lastAlert_ = millis();
        const uint8_t* s = WifiMon::lastDeauthSrc();
        uint8_t ch = WifiMon::hopping() ? WifiMon::hotChannel() : WifiMon::currentChannel();
        Alerts::publish(2, "Deauth flood ch%d %.0f/s %02X%02X%02X", ch, r, s[3], s[4], s[5]);
    }
}

void DeauthDetectApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    bool hopping = WifiMon::hopping();

    uint8_t hot   = WifiMon::hotChannel();
    float   hotR  = WifiMon::hotRate();
    bool    attack = hopping ? (hot && hotR >= ALERT_RATE)
                             : (WifiMon::deauthPerSec() >= ALERT_RATE);

    cv.fillSprite(theme::rgb565(attack ? p.alert : p.bg));

    // ---- title ----
    cv.setTextColor(theme::rgb565(attack ? p.bg : p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 4);
    cv.print("Attack Watch");

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(attack ? p.bg : p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 26);
    cv.printf("deauths:%lu  frames:%lu  APs:%d",
              (unsigned long)WifiMon::deauthTotal(),
              (unsigned long)WifiMon::frameTotal(), WifiMon::apCount());

    if (hopping) {
        // ---- banner ----
        cv.setTextColor(theme::rgb565(attack ? p.bg : p.text));
        cv.setTextSize(2);
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 40);
        if (attack) {
            cv.printf("! DEAUTH CH%d", hot);
            cv.setTextSize(1);
            cv.setCursor(theme::PAD, theme::STATUSBAR_H + 60);
            cv.printf("%.0f/s  src %02X:%02X:%02X", hotR,
                      WifiMon::lastDeauthSrc()[3], WifiMon::lastDeauthSrc()[4],
                      WifiMon::lastDeauthSrc()[5]);
        } else if (hot) {
            cv.printf("deauth ch%d", hot);
        } else {
            cv.setTextColor(theme::rgb565(p.textDim));
            cv.print("all clear");
        }

        // ---- live per-channel bars (recent activity, not cumulative) ----
        uint32_t maxc = 1;
        for (int ch = 1; ch <= 13; ++ch) { uint32_t c = WifiMon::deauthRecent(ch); if (c > maxc) maxc = c; }
        int y0 = theme::STATUSBAR_H + 76, bw = 18, gap = 4, h = 56;
        for (int ch = 1; ch <= 13; ++ch) {
            uint32_t c = WifiMon::deauthRecent(ch);
            int bh = (int)((float)c / maxc * h);
            int x = theme::PAD + (ch - 1) * (bw + gap);
            uint16_t col = c == 0 ? theme::rgb565(p.grid)
                         : theme::rgb565(ch == hot ? p.alert : p.warn);
            cv.fillRect(x, y0 + (h - bh), bw, (bh < 1 ? 1 : bh), col);
            cv.setTextColor(theme::rgb565(ch == WifiMon::currentChannel() ? p.accent
                                         : (c > 0 ? p.text : p.textDim)));
            cv.setCursor(x + 2, y0 + h + 4);
            cv.printf("%d", ch);
        }
        cv.setTextColor(theme::rgb565(attack ? p.bg : p.accentDim));
        cv.setCursor(theme::PAD, display::H - 14);
        cv.print("scanning 1-13   1-0=lock chan   click=back");
    } else {
        // ---- locked to one channel: big live rate (for pinning one attacker) ----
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
        cv.print("h = scan all channels   click = back");
    }
}
