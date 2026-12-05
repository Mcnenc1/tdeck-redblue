// ============================================================================
//  T-Deck Sentinel — handheld blue-team WIDS / RF defense multitool
//  Entry point: bring up the board, register apps, run the launcher.
// ============================================================================
#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include "config/pins.h"
#include "ui/theme.h"
#include "core/Launcher.h"

#include "apps/WifiSniffApp.h"
#include "apps/DeauthDetectApp.h"
#include "apps/PcapApp.h"
#include "apps/RogueApApp.h"
#include "apps/BleStalkApp.h"
#include "apps/JammingApp.h"
#include "apps/FoxHuntApp.h"
#include "apps/MeshWidsApp.h"
#include "apps/SettingsApp.h"

Launcher launcher;

// App instances (static so they live for the program's lifetime)
static WifiSniffApp    appWifi;
static DeauthDetectApp appDeauth;
static PcapApp         appPcap;     // forensic capture to SD (Wireshark)
static RogueApApp      appRogue;
static BleStalkApp     appBle;
static JammingApp      appJam;
static FoxHuntApp      appFox;      // DF "head-hunt" the attacker
static MeshWidsApp     appWids;     // detection dashboard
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
    launcher.begin();           // display + touch/trackball/keyboard

    // Carousel order, left -> right: detect -> hunt -> dashboard -> settings
    launcher.registerApp(&appWifi);
    launcher.registerApp(&appDeauth);
    launcher.registerApp(&appPcap);
    launcher.registerApp(&appRogue);
    launcher.registerApp(&appBle);
    launcher.registerApp(&appJam);
    launcher.registerApp(&appFox);
    launcher.registerApp(&appWids);
    launcher.registerApp(&appSettings);
}

void loop() {
    launcher.tick();
}
