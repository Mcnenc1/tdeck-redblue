#include "apps/MeshWidsApp.h"
#include "core/Alerts.h"
#include "ui/theme.h"

void MeshWidsApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 6);
    cv.print("Mesh WIDS");

    int n = Alerts::count();
    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 28);
    cv.printf("%d detections (local + mesh)", n);

    int y = theme::STATUSBAR_H + 46, rowH = 20;
    int maxRows = (display::H - y - 16) / rowH;
    for (int i = 0; i < n && i < maxRows; ++i) {
        const auto& a = Alerts::at(i);
        uint16_t c = a.sev >= 2 ? theme::rgb565(p.alert)
                   : a.sev == 1 ? theme::rgb565(p.warn)
                                : theme::rgb565(p.info);
        uint32_t ageS = (millis() - a.t_ms) / 1000;
        cv.setTextColor(c);
        cv.setCursor(theme::PAD, y + i*rowH);
        cv.printf("%3lus  %s", (unsigned long)ageS, a.text);
    }

    if (!n) {
        cv.setTextColor(theme::rgb565(p.accent));
        cv.setCursor(theme::PAD, y);
        cv.print("all clear - no detections");
    }

    cv.setTextColor(theme::rgb565(p.accentDim));
    cv.setCursor(theme::PAD, display::H - 14);
    cv.print("click = back");
}
