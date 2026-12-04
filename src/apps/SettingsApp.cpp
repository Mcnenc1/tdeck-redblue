#include "apps/SettingsApp.h"

void SettingsApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(3);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 16);
    cv.print("Settings");

    cv.setTextSize(2);
    cv.setTextColor(theme::rgb565(p.text));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 60);
    cv.print("Theme: ");
    cv.setTextColor(theme::rgb565(p.accent));
    cv.print(p.name);

    // Swatch row of all palettes, current one outlined
    int x = theme::PAD, y = theme::STATUSBAR_H + 96, s = 26;
    for (int i = 0; i < (int)theme::Id::COUNT; ++i) {
        const auto& pi = theme::PALETTES[i];
        cv.fillRoundRect(x, y, s, s, 4, theme::rgb565(pi.accent));
        if (i == (int)theme::currentId())
            cv.drawRoundRect(x - 2, y - 2, s + 4, s + 4, 5, theme::rgb565(p.text));
        x += s + 8;
    }

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(p.textDim));
    cv.setCursor(theme::PAD, y + s + 14);
    cv.print("enter / space: next theme   |   click: back");
}
