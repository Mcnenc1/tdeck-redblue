// ============================================================================
//  T-Deck Red/Blue — dual-radio handheld security multitool
//  Entry point: bring up the board, register all apps, run the launcher.
// ============================================================================
#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include "config/pins.h"
#include "ui/theme.h"
#include "core/Launcher.h"

#include "apps/MeshApp.h"
#include "apps/WifiSniffApp.h"
#include "apps/FoxHuntApp.h"
#include "apps/DeauthDetectApp.h"
#include "apps/RogueApApp.h"
#include "apps/MeshWidsApp.h"
#include "apps/BleStalkApp.h"
#include "apps/SettingsApp.h"

Launcher launcher;

// App instances (static so they live for the program's lifetime)
static MeshApp         appMesh;
static WifiSniffApp    appWifi;
static FoxHuntApp      appFox;
static DeauthDetectApp appDeauth;
static RogueApApp      appRogue;
static MeshWidsApp     appWids;
static BleStalkApp     appBle;
static SettingsApp     appSettings;

static void boardPowerOn() {
    // Most important line on this board: without it, display/LoRa/SD stay dark.
    pinMode(BOARD_POWERON, OUTPUT);
    digitalWrite(BOARD_POWERON, HIGH);
    delay(50);
}

void setup() {
    Serial.begin(115200);
    boardPowerOn();

    Wire.begin(BOARD_I2C_SDA, BOARD_I2C_SCL);
    SPI.begin(BOARD_SPI_SCK, BOARD_SPI_MISO, BOARD_SPI_MOSI);

    theme::loadSaved();         // restore last theme before first draw
    launcher.begin();           // display/LVGL + touch/trackball/keyboard

    // Carousel order, left -> right
    launcher.registerApp(&appMesh);
    launcher.registerApp(&appWifi);
    launcher.registerApp(&appFox);
    launcher.registerApp(&appDeauth);
    launcher.registerApp(&appRogue);
    launcher.registerApp(&appWids);
    launcher.registerApp(&appBle);
    launcher.registerApp(&appSettings);
}

void loop() {
    launcher.tick();
}
