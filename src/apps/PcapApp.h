#pragma once
#include "App.h"
#include "core/WifiMonitor.h"
#include "core/Pcap.h"

// PCAP Capture (Blue / forensics) — dump live 802.11 traffic to the SD card as
// a Wireshark-compatible .pcap (radiotap: channel + RSSI per frame). Scans all
// channels by default; lock to one (1-0) for a clean single-channel capture.
class PcapApp : public App {
public:
    const char* name()  const override { return "PCAP Capture"; }
    const char* icon()  const override { return "*"; }
    Team        team()  const override { return Team::Blue; }
    uint8_t     radios()const override { return (uint8_t)Radio::WiFi; }

    void onEnter() override {
        WifiMon::begin();
        WifiMon::setHop(true);
        started_ = Pcap::begin();      // false if no SD card
    }
    void onExit() override {
        Pcap::end();
        WifiMon::stop();
    }
    void tick() override {
        WifiMon::tick();
        Pcap::tick();
    }
    void onEvent(const InputEvent& e) override {
        if (e.key >= '1' && e.key <= '9') WifiMon::setChannel(e.key - '0');
        else if (e.key == '0')            WifiMon::setChannel(10);
        else if (e.key == 'h' || e.key == 'H') WifiMon::setHop(true);
        else if (e.dy != 0 && !WifiMon::hopping()) {
            uint8_t ch = WifiMon::currentChannel();
            if (e.dy < 0 && ch < 13) ch++;
            if (e.dy > 0 && ch > 1)  ch--;
            WifiMon::setChannel(ch);
        }
    }
    void draw(Canvas& cv) override;
private:
    bool started_ = false;
};
