// ============================================================================
//  R1b integration entry point (env: tdeck_rb) — our green UI on MeshCore's
//  build base (espressif32 6.11.0). Stage 1a: prove the UI core compiles/boots
//  on this platform. Mesh engine + full app set are layered in next stages.
// ============================================================================
#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include "config/pins.h"
#include "ui/theme.h"
#include "core/Launcher.h"
#include "apps/SettingsApp.h"

static Launcher    launcher;
static SettingsApp appSettings;

static void boardPowerOn() {
    pinMode(BOARD_POWERON, OUTPUT);
    digitalWrite(BOARD_POWERON, HIGH);
    delay(50);
}

void setup() {
    Serial.begin(115200);
    boardPowerOn();
    Wire.begin(BOARD_I2C_SDA, BOARD_I2C_SCL);
    SPI.begin(BOARD_SPI_SCK, BOARD_SPI_MISO, BOARD_SPI_MOSI);
    theme::loadSaved();
    launcher.begin();
    launcher.registerApp(&appSettings);     // stage 1a: UI only; apps added next
}

void loop() {
    launcher.tick();
}
