# T-Deck Sentinel

A handheld **blue-team wireless IDS and RF-defense** tool for the **LilyGo T-Deck**.
It listens for attacks on the air around you, flags them, and helps you **hunt down
the source** — all on a pocketable device with a fast, themeable UI.

> This is the defensive counterpart to offensive kits (Bruce / Marauder / etc.):
> run the attack on one device, and Sentinel detects it, logs it, and direction-finds
> the attacker. It is detection + defense only — it sends no attacks.

## Apps

**Detection (WIDS)**
- **WiFi Sniff** — promiscuous channel-hopping scan: live AP list (SSID / channel / RSSI), frame counters
- **Attack Watch** — deauth/disassoc flood detection that **scans all channels automatically** (~120 ms/channel, ~1.5 s full sweep) and calls out the attacked channel + source MAC; lock-to-channel live rate for pinning one attacker
- **PCAP Capture** — dump live 802.11 traffic to the SD card as a **Wireshark-compatible `.pcap`** with radiotap (channel + RSSI per frame); lock-free ring fills from the WiFi task, drains to SD on the main loop; scan-all or single-channel
- **Rogue AP** — baseline-aware evil-twin detection (known SSID from an unknown BSSID)
- **BLE Stalk** — persistent-follower / BLE-spam detection with allowlisting

**RF defense**
- **Jam Watch** — sub-GHz noise-floor monitor (SX1262): rolling graph + baseline, alarms on jamming / RF interference

**Hunt the attacker**
- **Fox Hunt** — RSSI direction finding (peak-hold + optional QMC5883L compass) to walk toward a transmitter

**System**
- **Mesh WIDS** — detection dashboard: every alert, severity-ranked, newest first
- **Settings** — 5 themes (Matrix Green / Black Ops Red / Sunset Orange / Mono Dark / Light)

## Interaction
Swipe (touch) or roll the trackball to move through the carousel; QWERTY for in-app
controls (e.g. number keys lock Attack Watch / PCAP to a channel, `h` = scan all). Trackball click = back.

## Hardware
- LilyGo T-Deck (ESP32-S3, 16 MB / 8 MB PSRAM)
- 915 MHz antenna (sub-GHz sensing / jam watch); directional Yagi for Fox Hunt
- Optional QMC5883L magnetometer (Grove I²C) for compass bearings in Fox Hunt

## Build / flash
```bash
pio run -e tdeck -t upload
```
Or grab the CI-built `firmware-merged.bin` from the latest green **build-firmware**
run (Actions → Artifacts) and flash at `0x0` with esptool-js.

## Scope
Recon + detection + defense only. No deauth/beacon/portal/spam attack modules —
by design. Pair with your existing offensive tools for a full lab loop.

## Layout
```
src/
  main.cpp            board bring-up, app registry
  config/pins.h       T-Deck pin map
  ui/theme.*          5-palette theme system
  core/Display.*      LovyanGFX + off-screen canvas
  core/Input.*        trackball + QWERTY -> events
  core/Launcher.*     carousel shell, radio arbitration
  core/WifiMonitor.*  promiscuous capture core
  core/BleScan.*      NimBLE scan core
  core/Lora.*         SX1262 (Fox Hunt RSSI + Jam Watch)
  core/DirectionFinder.*  RSSI DF engine
  core/Alerts.*       shared detection bus
  apps/*              one module per tool
```
