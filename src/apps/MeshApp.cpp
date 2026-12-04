#include "apps/MeshApp.h"
#include "core/Lora.h"
#include "ui/theme.h"
#include <string.h>
#include <stdlib.h>

void MeshApp::runCommand(const char* c) {
    if (!strncmp(c, "/add ", 5) && c[5]) {
        int i = MeshNet::addChannel(c + 5);
        if (i >= 0) MeshNet::setActiveChannel(i);
    } else if (!strncmp(c, "/ch ", 4)) {
        MeshNet::setActiveChannel(atoi(c + 4));
    } else if (!strcmp(c, "/rpt")) {
        MeshNet::setRepeater(!MeshNet::repeater());
    }
}

void MeshApp::onEvent(const InputEvent& e) {
    if (!e.key) return;
    if (e.key == '\r' || e.key == '\n') {
        if (clen_ > 0) {
            if (compose_[0] == '/') runCommand(compose_);
            else MeshNet::sendText(compose_);
            compose_[0] = 0; clen_ = 0;
        }
    } else if (e.key == 8 || e.key == 127) {
        if (clen_ > 0) compose_[--clen_] = 0;
    } else if (e.key >= 32 && e.key < 127 && clen_ < (int)sizeof(compose_) - 1) {
        compose_[clen_++] = e.key; compose_[clen_] = 0;
    }
}

void MeshApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    // header: #channel  nodes  tx/rx
    cv.setTextSize(2);
    cv.setTextColor(theme::rgb565(p.accent));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 4);
    cv.printf("#%s", MeshNet::channelName(MeshNet::activeChannel()));

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(Lora::present() ? p.textDim : p.warn));
    cv.setCursor(display::W - 150, theme::STATUSBAR_H + 10);
    if (Lora::present())
        cv.printf("nodes %d tx%lu rx%lu%s", MeshNet::nodeCount(),
                  (unsigned long)MeshNet::txCount(), (unsigned long)MeshNet::rxValid(),
                  MeshNet::repeater() ? " RPT" : "");
    else cv.print("no radio");

    // messages for the active channel
    int y = theme::STATUSBAR_H + 30, rowH = 16;
    int maxRows = (display::H - y - 24) / rowH;
    int n = MeshNet::msgCount();
    int start = n > maxRows ? n - maxRows : 0;
    for (int i = start; i < n; ++i) {
        const auto& m = MeshNet::msg(i);
        cv.setTextColor(theme::rgb565(m.mine ? p.accent : p.text));
        cv.setCursor(theme::PAD, y + (i - start) * rowH);
        if (m.mine) cv.printf("> %s", m.text);
        else        cv.printf("%04X: %s", m.src, m.text);
    }

    // compose
    cv.drawFastHLine(0, display::H - 22, display::W, theme::rgb565(p.grid));
    cv.setTextColor(theme::rgb565(p.text));
    cv.setCursor(theme::PAD, display::H - 15);
    cv.printf("%s_", compose_[0] ? compose_ : "/add name  /ch N  /rpt");
}
