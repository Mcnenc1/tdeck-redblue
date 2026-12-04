# T-Deck Red/Blue

A dual-radio handheld security multitool for the **LilyGo T-Deck / T-Deck Plus** —
a fast, themeable launcher that unifies a **MeshCore LoRa mesh UI** with a suite of
**reconnaissance and defensive (blue-team) RF tools**, driven by the T-Deck's
touchscreen, trackball, and QWERTY keyboard.

> Built because the existing all-in-one firmwares treat the T-Deck as a
> second-class port — clunky full-screen redraws, generic D-pad input, a
> monolithic design. This is purpose-built for the T-Deck: a double-buffered
> off-screen sprite (LovyanGFX) for flicker-free navigation, a swipe carousel,
> QWERTY hotkeys, and an app framework that keeps the mesh stack and the tool
> suite cleanly separated by radio.

## Architecture: two radios, no collisions

| Radio | Owner | Used for |
|---|---|---|
| **SX1262 (sub-GHz LoRa)** | Mesh app | Mesh messaging, node/repeater discovery, alert bus |
| **ESP32-S3 (2.4 GHz Wi-Fi / BLE)** | Tool apps | Scanning, monitoring, detection, direction finding |

A launcher arbitrates ownership: one app active at a time, each declaring the
radios it needs. (Note: ESP32-S3 is **2.4 GHz only** — 5 GHz/6 GHz coverage is
planned via an external sensor node that reports back over the mesh.)

## Interaction

- **Swipe carousel** — touch (GT911) or trackball to move left/right across apps
- **QWERTY power layer** — type-to-search, single-key hotkeys, mesh text entry
- **5 themes** — Matrix Green · Black Ops Red · Sunset Orange · Mono Dark · Light

## App suite

| App | Team | Radio | Notes |
|---|---|---|---|
| Mesh | Utility | LoRa | MeshCore UI + alert bus |
| WiFi Sniff | Recon | Wi-Fi | channel/airtime analyzer, PCAP to SD |
| Fox Hunt | Recon | LoRa | RSSI DF, Yagi + optional magnetometer |
| Deauth Watch | Blue | Wi-Fi | deauth-flood detect **+ locate source** ¹ |
| Rogue AP | Blue | Wi-Fi | baseline-aware evil-twin detection |
| Mesh WIDS | Blue | (mesh) | **distributed WIDS, cross-locate over LoRa** ¹ |
| BLE Stalk | Blue | BLE | persistent-follower / anti-stalk detection ¹ |
| Settings | Utility | — | theme, region, radios, identity |

¹ Novel tools — see ROADMAP.

## Scope & ethics

Defense- and analysis-oriented: recon + **detection**, the skills that matter for
a SOC / blue-team role. It deliberately omits deauth, beacon/SSID spam, BLE spam,
and credential-harvesting ("evil portal") modules.

## Hardware

- LilyGo T-Deck / T-Deck Plus (ESP32-S3FN16R8, 16 MB / 8 MB PSRAM)
- Region-matched LoRa antenna (US: 902–928 MHz); directional **915 MHz Yagi** for fox hunt
- Optional: **QMC5883L** magnetometer on the Grove I²C bus (compass bearings)

## Build

```bash
pio run -e tdeck -t upload
pio device monitor            # 115200
```

Set region in `platformio.ini` (`-DREGION_US915`).

## Layout

```
src/
  main.cpp              board bring-up, app registry
  config/pins.h         T-Deck pin map (verify vs LilyGo utilities.h)
  ui/theme.*            5-palette theme system (NVS-persisted)
  core/Display.*        LovyanGFX ST7789 + GT911 + off-screen canvas
  core/Input.*          trackball + QWERTY -> unified event stream
  core/Launcher.*       carousel shell, input routing, radio arbitration
  core/DirectionFinder  shared RSSI DF (fox hunt + deauth-locate)
  apps/App.*            app interface + placeholder renderer
  apps/*.h              one module per tool
```

See **[ROADMAP.md](ROADMAP.md)** for build order and status.
