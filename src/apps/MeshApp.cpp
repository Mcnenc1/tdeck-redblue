#include "apps/MeshApp.h"
#include "core/Alerts.h"
#include "ui/theme.h"
#include <string.h>

void MeshApp::pushMsg(const char* s) {
    if (nMsgs_ < RING) { strncpy(msgs_[nMsgs_], s, 47); msgs_[nMsgs_][47]=0; nMsgs_++; }
    else { for (int i=0;i<RING-1;++i) memcpy(msgs_[i], msgs_[i+1], 48);
           strncpy(msgs_[RING-1], s, 47); msgs_[RING-1][47]=0; }
}

void MeshApp::tick() {
    Lora::poll();

    // inbound: new packet?
    if (Lora::rxCount() != seenRx_) {
        seenRx_ = Lora::rxCount();
        const char* rx = Lora::lastRx();
        if (!strncmp(rx, "WIDS:", 5)) {
            Alerts::publish(1, "net:%s", rx + 5);   // remote detection -> bus (net: = don't rebroadcast)
            char line[48]; snprintf(line, sizeof line, "[net] %s", rx + 5);
            pushMsg(line);
        } else {
            char line[48]; snprintf(line, sizeof line, "< %s", rx);
            pushMsg(line);
        }
    }

    // outbound: broadcast new LOCAL alerts (skip ones that came from the net)
    if (Alerts::count() > 0) {
        const auto& a = Alerts::at(0);
        if (a.t_ms > lastAlertMs_) {
            lastAlertMs_ = a.t_ms;
            if (strncmp(a.text, "net:", 4)) {
                char out[56]; snprintf(out, sizeof out, "WIDS:%s", a.text);
                Lora::send(out);
            }
        }
    }
}

void MeshApp::onEvent(const InputEvent& e) {
    if (!e.key) return;
    if (e.key == '\r' || e.key == '\n') {
        if (clen_ > 0) {
            char line[48]; snprintf(line, sizeof line, "> %s", compose_);
            pushMsg(line);
            Lora::send(compose_);
            compose_[0] = 0; clen_ = 0;
        }
    } else if (e.key == 8 || e.key == 127) {        // backspace
        if (clen_ > 0) compose_[--clen_] = 0;
    } else if (e.key >= 32 && e.key < 127 && clen_ < (int)sizeof(compose_) - 1) {
        compose_[clen_++] = e.key; compose_[clen_] = 0;
    }
}

void MeshApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 6);
    cv.print("Mesh");

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(Lora::present() ? p.textDim : p.warn));
    cv.setCursor(theme::PAD + 90, theme::STATUSBAR_H + 12);
    cv.printf(Lora::present() ? "LoRa 915  rx %d" : "no radio", Lora::rxCount());

    int y = theme::STATUSBAR_H + 34;
    for (int i = 0; i < nMsgs_; ++i) {
        bool mine = msgs_[i][0] == '>';
        cv.setTextColor(theme::rgb565(mine ? p.accent : p.text));
        cv.setCursor(theme::PAD, y + i*18);
        cv.print(msgs_[i]);
    }

    // compose line
    cv.drawFastHLine(0, display::H - 22, display::W, theme::rgb565(p.grid));
    cv.setTextColor(theme::rgb565(p.text));
    cv.setCursor(theme::PAD, display::H - 15);
    cv.printf("> %s_", compose_);
}
