#include "core/DirectionFinder.h"
#include "core/Lora.h"
#include <Wire.h>
#include <math.h>

static constexpr uint8_t QMC_ADDR = 0x0D;   // QMC5883L on the Grove I2C bus

static bool qmcProbe() {
    Wire.beginTransmission(QMC_ADDR);
    return Wire.endTransmission() == 0;
}
static void qmcInit() {
    Wire.beginTransmission(QMC_ADDR); Wire.write(0x0B); Wire.write(0x01); Wire.endTransmission(); // reset
    Wire.beginTransmission(QMC_ADDR); Wire.write(0x09); Wire.write(0x1D); Wire.endTransmission(); // cont,200Hz,8G,512
}
static float qmcHeading() {
    Wire.beginTransmission(QMC_ADDR); Wire.write(0x00); Wire.endTransmission(false);
    Wire.requestFrom((int)QMC_ADDR, 6);
    if (Wire.available() < 6) return NAN;
    int16_t x = Wire.read() | (Wire.read() << 8);
    int16_t y = Wire.read() | (Wire.read() << 8);
    (void)(Wire.read() | (Wire.read() << 8));   // z
    float h = atan2f((float)y, (float)x) * 180.0f / PI;
    if (h < 0) h += 360.0f;
    return h;
}

void DirectionFinder::begin(DFBand band) {
    band_ = band;
    if (band == DFBand::LoRa915) Lora::begin(915.0);
    mag_ = qmcProbe();
    if (mag_) qmcInit();
    reset();
}

void DirectionFinder::setTarget(const uint8_t[6]) {}     // reserved (WiFi/BLE MAC lock)
void DirectionFinder::setTargetNode(uint32_t) {}         // reserved (mesh node lock)

DFReading DirectionFinder::sample() {
    DFReading r;
    r.t_ms = millis();
    r.rssi = (band_ == DFBand::LoRa915) ? (int16_t)Lora::rssi() : 0;
    r.heading = mag_ ? qmcHeading() : NAN;
    r.peak = false;
    if (r.rssi > peak_) { peak_ = r.rssi; peakHeading_ = r.heading; r.peak = true; }
    return r;
}

void DirectionFinder::reset() { peak_ = -127; peakHeading_ = NAN; }
