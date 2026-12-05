#include "apps/PcapApp.h"
#include "ui/theme.h"

void PcapApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    // ---- title ----
    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 4);
    cv.print("PCAP Capture");

    // ---- no SD card ----
    if (!Pcap::sdReady()) {
        cv.setTextSize(2);
        cv.setTextColor(theme::rgb565(p.alert));
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 54);
        cv.print("Insert SD card");
        cv.setTextSize(1);
        cv.setTextColor(theme::rgb565(p.textDim));
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 84);
        cv.print("FAT32-formatted microSD required.");
        cv.setCursor(theme::PAD, theme::STATUSBAR_H + 98);
        cv.print("Reopen the app once a card is in.");
        cv.setTextColor(theme::rgb565(p.accentDim));
        cv.setCursor(theme::PAD, display::H - 14);
        cv.print("click = back");
        return;
    }

    // ---- REC indicator (blinks) ----
    bool blink = (millis() / 500) & 1;
    cv.fillCircle(display::W - theme::PAD - 6, theme::STATUSBAR_H + 14, 6,
                  theme::rgb565(blink ? p.alert : p.grid));
    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(p.textDim));
    cv.setCursor(display::W - theme::PAD - 44, theme::STATUSBAR_H + 10);
    cv.print("REC");

    // ---- file + counters ----
    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(p.text));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 34);
    cv.printf("file: %s", Pcap::filename());

    cv.setTextSize(3);
    cv.setTextColor(theme::rgb565(p.accent));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 52);
    cv.printf("%lu", (unsigned long)Pcap::packets());
    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(p.textDim));
    cv.print(" pkts");

    float kb = Pcap::bytesWritten() / 1024.0f;
    cv.setTextColor(theme::rgb565(p.text));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 90);
    if (kb >= 1024.0f) cv.printf("size: %.1f MB", kb / 1024.0f);
    else               cv.printf("size: %.0f KB", kb);

    // dropped frames = SD couldn't keep up; warn if nonzero
    uint32_t drops = Pcap::dropped();
    cv.setTextColor(theme::rgb565(drops ? p.warn : p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 104);
    cv.printf("dropped: %lu", (unsigned long)drops);

    // ---- channel status ----
    cv.setTextColor(theme::rgb565(p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 124);
    if (WifiMon::hopping()) cv.printf("scanning 1-13 (now ch%d)", WifiMon::currentChannel());
    else                    cv.printf("locked ch%d", WifiMon::currentChannel());

    cv.setTextColor(theme::rgb565(p.accentDim));
    cv.setCursor(theme::PAD, display::H - 14);
    cv.print("1-0=lock chan   h=scan all   click=back");
}
