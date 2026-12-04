#pragma once
// ============================================================================
//  LilyGo T-Deck / T-Deck Plus pin map
//  Source of truth: LilyGo's official `utilities.h`
//  (https://github.com/Xinyuan-LilyGO/T-Deck). Verify against your board
//  revision before first flash — a wrong pin here is the #1 cause of a black
//  screen or a dead radio.
// ============================================================================

// Master peripheral power rail — MUST be driven HIGH early in setup() or the
// display, radio and SD card stay powered off. This is the classic T-Deck gotcha.
#define BOARD_POWERON       10

// Shared SPI bus (display + LoRa + SD all live here)
#define BOARD_SPI_SCK       40
#define BOARD_SPI_MOSI      41
#define BOARD_SPI_MISO      38

// Display (ST7789, 320x240)
#define BOARD_TFT_CS        12
#define BOARD_TFT_DC        11
#define BOARD_TFT_BL        42

// SD card
#define BOARD_SDCARD_CS     39

// LoRa radio (SX1262) — used by the MeshCore app
#define BOARD_LORA_CS        9
#define BOARD_LORA_INT      45   // DIO1
#define BOARD_LORA_BUSY     13
#define BOARD_LORA_RST      17

// I2C (keyboard + Grove external bus)
#define BOARD_I2C_SDA       18
#define BOARD_I2C_SCL        8
#define BOARD_KEYBOARD_ADDR 0x55

// Trackball
#define BOARD_TBALL_UP       3
#define BOARD_TBALL_DOWN    15
#define BOARD_TBALL_LEFT     1
#define BOARD_TBALL_RIGHT    2
#define BOARD_TBALL_CLICK    0   // shared with BOOT

// Audio (I2S mic/speaker)
#define BOARD_I2S_WS         5
#define BOARD_I2S_BCK        7
#define BOARD_I2S_DOUT       6

// Battery sense
#define BOARD_BAT_ADC        4
