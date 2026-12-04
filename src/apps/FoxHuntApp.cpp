#include "apps/FoxHuntApp.h"
#include "ui/theme.h"
#include <math.h>

void FoxHuntApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 6);
    cv.print("Fox Hunt");

    if (!Lora::present()) {
        cv.setTextSize(1);
        cv.setTextColor(theme::rgb565(p.warn));
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 34);
        cv.print("LoRa radio not detected");
        cv.setTextColor(theme::rgb565(p.accentDim));
        cv.setCursor(theme::PAD, display::H - 14);
        cv.print("click = back");
        return;
    }

    int rssi = last_.rssi;
    int peak = df_.peakRssi();

    // live RSSI, large
    cv.setTextColor(theme::rgb565(p.text));
    cv.setTextSize(6);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 34);
    cv.printf("%d", rssi);
    cv.setTextSize(2); cv.print(" dBm");

    // bar meter: map -120..-30 dBm -> 0..width
    int bx = theme::PAD, by = theme::STATUSBAR_H + 96, bw = display::W - 2*theme::PAD, bh = 16;
    float frac = (rssi + 120) / 90.0f; if (frac<0) frac=0; if (frac>1) frac=1;
    cv.drawRoundRect(bx, by, bw, bh, 3, theme::rgb565(p.grid));
    cv.fillRoundRect(bx+1, by+1, (int)((bw-2)*frac), bh-2, 3, theme::rgb565(p.accent));
    // peak marker
    float pf = (peak + 120) / 90.0f; if (pf<0) pf=0; if (pf>1) pf=1;
    int px = bx + 1 + (int)((bw-2)*pf);
    cv.drawFastVLine(px, by-3, bh+6, theme::rgb565(p.warn));

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(p.textDim));
    cv.setCursor(theme::PAD, by + 26);
    cv.printf("peak %d dBm", peak);

    // heading (if magnetometer present)
    cv.setCursor(theme::PAD, by + 42);
    if (df_.hasMagnetometer() && !isnan(last_.heading))
        cv.printf("heading %.0f deg   peak@ %.0f", last_.heading, df_.peakHeading());
    else
        cv.print("no magnetometer (sweep manually)");

    cv.setTextColor(theme::rgb565(p.accentDim));
    cv.setCursor(theme::PAD, display::H - 14);
    cv.print("r = reset peak   click = back");
}
