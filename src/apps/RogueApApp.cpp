#include "apps/RogueApApp.h"
#include "core/Alerts.h"
#include "ui/theme.h"
#include <string.h>

void RogueApApp::onEnter() { WifiMon::begin(); relearn(); }

void RogueApApp::relearn() { nTrusted_ = 0; learnUntil_ = millis() + 12000; }

bool RogueApApp::known(const char* ssid, const uint8_t* b) const {
    for (int i=0;i<nTrusted_;++i)
        if (!strcmp(trusted_[i].ssid, ssid) && !memcmp(trusted_[i].bssid, b, 6)) return true;
    return false;
}
bool RogueApApp::ssidKnown(const char* ssid) const {
    for (int i=0;i<nTrusted_;++i) if (!strcmp(trusted_[i].ssid, ssid)) return true;
    return false;
}

void RogueApApp::tick() {
    WifiMon::tick();
    if (millis() < learnUntil_) {                 // learning: absorb current APs
        int n = WifiMon::apCount();
        for (int i=0;i<n && nTrusted_<MAXT;++i) {
            const auto& a = WifiMon::ap(i);
            if (!a.ssid[0]) continue;
            if (!known(a.ssid, a.bssid)) {
                strncpy(trusted_[nTrusted_].ssid, a.ssid, 32);
                trusted_[nTrusted_].ssid[32]=0;
                memcpy(trusted_[nTrusted_].bssid, a.bssid, 6);
                nTrusted_++;
            }
        }
        return;
    }
    // armed: alert on known SSID from unknown BSSID
    static uint32_t lastAlert = 0;
    int n = WifiMon::apCount();
    for (int i=0;i<n;++i) {
        const auto& a = WifiMon::ap(i);
        if (a.ssid[0] && ssidKnown(a.ssid) && !known(a.ssid, a.bssid)) {
            if (millis()-lastAlert>5000) {
                lastAlert=millis();
                Alerts::publish(2,"Evil twin: %s", a.ssid);
            }
            break;
        }
    }
}

void RogueApApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));
    bool learning = millis() < learnUntil_;

    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 6);
    cv.print("Rogue AP");

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(learning ? p.warn : p.accentDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 28);
    if (learning) cv.printf("LEARNING baseline... %ds", (int)((learnUntil_-millis())/1000)+1);
    else          cv.printf("ARMED   trusted APs: %d", nTrusted_);

    // suspects
    int y = theme::STATUSBAR_H + 48, shown = 0;
    if (!learning) {
        int n = WifiMon::apCount();
        for (int i=0;i<n;++i) {
            const auto& a = WifiMon::ap(i);
            if (a.ssid[0] && ssidKnown(a.ssid) && !known(a.ssid, a.bssid)) {
                cv.setTextColor(theme::rgb565(p.alert));
                cv.setCursor(theme::PAD, y + shown*20);
                cv.printf("%-14s %02X%02X%02X", a.ssid, a.bssid[3],a.bssid[4],a.bssid[5]);
                if (++shown >= 6) break;
            }
        }
        if (!shown) {
            cv.setTextColor(theme::rgb565(p.accent));
            cv.setCursor(theme::PAD, y);
            cv.print("no evil twins detected");
        }
    }

    cv.setTextColor(theme::rgb565(p.accentDim));
    cv.setCursor(theme::PAD, display::H - 14);
    cv.print("r = re-learn   click = back");
}
