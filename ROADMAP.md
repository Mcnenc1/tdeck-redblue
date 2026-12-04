# Roadmap

Build order, so each stage produces something runnable.

## Phase 0 — Shell (in progress)
- [x] Project + board bring-up (power rail, SPI, I²C)
- [x] 5-palette theme system (NVS-persisted)
- [x] App framework + radio arbitration
- [x] App modules stubbed
- [x] Display (LovyanGFX ST7789 + GT911) + off-screen canvas
- [x] Input: trackball + QWERTY + touch -> unified events
- [x] Carousel nav with eased slides + status bar
- [x] Live theme switching from Settings
- [ ] On-device pass: verify panel invert/offset, GT911 addr, trackball pins

## Phase 1 — Mesh
- [ ] Integrate MeshCore on the SX1262
- [ ] Node/repeater list, channels, QWERTY message entry
- [ ] Shared **alert bus** (apps publish detections to the mesh)

## Phase 2 — Recon
- [ ] WiFi Sniff: promiscuous capture, channel heatmap, PCAP to SD
- [ ] BLE enumeration
- [ ] Fox Hunt: DF engine + RSSI meter/compass; QMC5883L support

## Phase 3 — Blue team
- [ ] Deauth Watch: flood detection + alert
- [ ] Deauth **locate** (novel #2): DF handoff to point at source
- [ ] Rogue AP: environment baseline + anomaly alerts
- [ ] BLE Stalk (novel #3): persistence scoring + allowlist
- [ ] Mesh WIDS (novel #1): detection schema, dedup, multi-node cross-locate

## Phase 4 — Multi-band (stretch)
- [ ] External 5/6 GHz sensor node (Pi + monitor adapter / OpenWRT)
- [ ] Sensor → T-Deck feed over Wi-Fi/serial/LoRa; fold into Mesh WIDS

## Known constraints
- ESP32-S3 Wi-Fi is **2.4 GHz only**; no cellular radio.
- Directional DF is practical on **915 MHz LoRa** (SMA port); 2.4 GHz is
  gradient-only (internal antenna).
- Verify `config/pins.h` against your board's LilyGo `utilities.h`.
