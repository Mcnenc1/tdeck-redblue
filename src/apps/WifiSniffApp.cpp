#include "apps/WifiSniffApp.h"
#include "ui/theme.h"

void WifiSniffApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    // header
    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 6);
    cv.print("WiFi Sniff");

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 28);
    cv.printf("ch %2d  APs %d  frames %lu",
              WifiMon::currentChannel(), WifiMon::apCount(),
              (unsigned long)WifiMon::frameTotal());

    // AP rows
    int y = theme::STATUSBAR_H + 46;
    const int rowH = 20, maxRows = (display::H - y - 20) / rowH;
    int n = WifiMon::apCount();
    for (int r = 0; r < maxRows; ++r) {
        int i = scroll_ + r;
        if (i >= n) break;
        const auto& a = WifiMon::ap(i);

        // signal-tinted RSSI
        uint16_t c = a.rssi > -60 ? theme::rgb565(p.accent)
                   : a.rssi > -75 ? theme::rgb565(p.warn)
                                  : theme::rgb565(p.textDim);
        cv.setTextColor(theme::rgb565(p.text));
        cv.setCursor(theme::PAD, y + r * rowH);
        cv.printf("%-17s", a.ssid[0] ? a.ssid : "<hidden>");
        cv.setTextColor(c);
        cv.setCursor(theme::PAD + 108, y + r * rowH);
        cv.printf("c%-2d %ddBm", a.channel, a.rssi);
    }

    cv.setTextColor(theme::rgb565(p.accentDim));
    cv.setCursor(theme::PAD, display::H - 14);
    cv.print("roll = scroll   click = back");
}
