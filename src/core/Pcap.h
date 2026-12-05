#pragma once
#include <Arduino.h>

// ============================================================================
//  Pcap — Wireshark-compatible packet capture to the SD card.
//
//  Design: WifiMonitor's sniffer callback runs in the WiFi task and must never
//  block, so it only copies each frame into a lock-free ring (single producer).
//  The main loop drains the ring to the SD card in tick() (single consumer).
//  Files are standard libpcap with a radiotap header per frame, so Wireshark
//  shows channel + RSSI. Link type: LINKTYPE_IEEE802_11_RADIOTAP (127).
// ============================================================================

namespace Pcap {

bool begin();            // mount SD, open a new /capNNNN.pcap, attach the tap
void end();              // flush + close + detach
void tick();             // drain ring -> SD (call every loop while active)

bool        active();
bool        sdReady();
const char* filename();
uint32_t    packets();      // frames written to the file
uint32_t    dropped();      // frames lost to ring overflow (SD too slow)
uint32_t    bytesWritten(); // payload bytes on card

} // namespace Pcap
