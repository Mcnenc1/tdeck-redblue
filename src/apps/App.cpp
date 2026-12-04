#include "apps/App.h"
#include "ui/theme.h"

// Default placeholder screen: title + "module stub" note, themed.
void App::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(3);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 20);
    cv.print(name());

    cv.setTextColor(theme::rgb565(p.textDim));
    cv.setTextSize(1);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 56);
    cv.print("module stub - internals land in a later phase");

    cv.setTextColor(theme::rgb565(p.accentDim));
    cv.setCursor(theme::PAD, display::H - 16);
    cv.print("click = back to menu");
}
