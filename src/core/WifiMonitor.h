#pragma once
#include <Arduino.h>

// ============================================================================
//  WifiMonitor — shared 2.4 GHz promiscuous-capture core (esp_wifi). One owner
//  at a time (the launcher guarantees only one WiFi app is active). Hops
//  channels, maintains an AP table, and counts deauth/disassoc frames.
//  Read by WifiSniff, Deauth Watch, and Rogue AP.
// ============================================================================

namespace WifiMon {

constexpr int MAX_APS = 48;

struct AP {
    uint8_t  bssid[6];
    char     ssid[33];
    uint8_t  channel;
    int8_t   rssi;
    uint32_t lastSeen;
};

void begin();          // promiscuous on, hopping enabled by default
void stop();           // promiscuous off
void tick();           // call each loop: advances channel hop (if hopping)

void setChannel(uint8_t ch);   // lock to one channel (stops hopping) — for Deauth Watch
void setHop(bool on);          // resume/stop channel hopping
bool hopping();

// Raw-frame tap for PCAP logging. Runs in the WiFi task — keep it fast and
// non-blocking (copy and return). nullptr detaches.
typedef void (*RawTap)(const uint8_t* data, uint16_t len, int8_t rssi, uint8_t channel);
void setRawTap(RawTap fn);

int        apCount();
const AP&  ap(int i);

// Deauth/disassoc telemetry
uint32_t   deauthTotal();                 // cumulative since begin()
uint32_t   deauthOnChannel(uint8_t ch);   // cumulative per channel (1-13)
uint32_t   deauthRecent(uint8_t ch);      // ~last 5s per channel (live bars)
uint8_t    hotChannel();                  // channel with most recent deauths (0 = none)
float      hotRate();                     // approx deauth/s on the hot channel
float      deauthPerSec();                // rolling ~3s rate (all channels)
const uint8_t* lastDeauthSrc();           // 6 bytes, source of most recent

uint8_t    currentChannel();
uint32_t   frameTotal();                  // all frames seen

} // namespace WifiMon
