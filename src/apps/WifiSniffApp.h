#pragma once
#include "App.h"
// WiFi Sniff (Recon, passive) — 2.4 GHz only. Channel/airtime analyzer,
// network + client enumeration, monitor-mode capture to PCAP on SD.
class WifiSniffApp : public App {
public:
    const char* name()  const override { return "WiFi Sniff"; }
    const char* icon()  const override { return "W"; }
    Team        team()  const override { return Team::Recon; }
    uint8_t     radios()const override { return (uint8_t)Radio::WiFi; }
    // TODO(Phase 2): promiscuous mode, channel hop, PCAP writer, heatmap.
};
