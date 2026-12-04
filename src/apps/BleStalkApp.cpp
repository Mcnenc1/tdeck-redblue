#include "apps/BleStalkApp.h"
#include "core/Alerts.h"
#include "ui/theme.h"

static constexpr uint32_t FOLLOW_MS = 5UL * 60 * 1000;  // 5 min persistence
static constexpr uint16_t FOLLOW_HITS = 10;

static bool isFollower(const BleScan::Dev& d) {
    return !d.allow && d.hits >= FOLLOW_HITS && (millis() - d.first) > FOLLOW_MS;
}

void BleStalkApp::tick() {
    int n = BleScan::count(), followers = 0;
    for (int i=0;i<n;++i) if (isFollower(BleScan::dev(i))) followers++;
    if (followers && millis()-lastAlert_ > 10000) {
        lastAlert_ = millis();
        Alerts::publish(2, "BLE follower x%d near you", followers);
    }
}

void BleStalkApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    int n = BleScan::count(), followers = 0;
    for (int i=0;i<n;++i) if (isFollower(BleScan::dev(i))) followers++;

    cv.setTextColor(theme::rgb565(followers ? p.alert : p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 6);
    cv.print(followers ? "!! FOLLOWER" : "BLE Stalk");

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 28);
    cv.printf("devices %d   followers %d", n, followers);

    // list: followers first, then strongest others
    int y = theme::STATUSBAR_H + 46, rowH = 18;
    int maxRows = (display::H - y - 20) / rowH, shown = 0;
    for (int pass = 0; pass < 2 && shown < maxRows; ++pass) {
        for (int i = 0; i < n && shown < maxRows; ++i) {
            const auto& d = BleScan::dev(i);
            bool f = isFollower(d);
            if ((pass == 0) != f) continue;          // pass 0 = followers
            uint32_t ageS = (millis() - d.first) / 1000;
            cv.setTextColor(theme::rgb565(f ? p.alert : p.text));
            cv.setCursor(theme::PAD, y + shown*rowH);
            cv.printf("%-12s %4ds x%-3d %d", d.name[0]?d.name:d.addr, (int)ageS, d.hits, d.rssi);
            shown++;
        }
    }

    cv.setTextColor(theme::rgb565(p.accentDim));
    cv.setCursor(theme::PAD, display::H - 14);
    cv.print("c = clear   click = back");
}
