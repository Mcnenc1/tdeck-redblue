#include "core/BleScan.h"
#include <NimBLEDevice.h>
#include <string.h>

namespace BleScan {

static Dev   s_dev[MAX_DEV];
static int   s_count = 0;
static bool  s_inited = false;
static NimBLEScan* s_scan = nullptr;

static void upsert(const char* addr, const char* name, int8_t rssi) {
    for (int i = 0; i < s_count; ++i) {
        if (!strcmp(s_dev[i].addr, addr)) {
            s_dev[i].rssi = rssi; s_dev[i].last = millis(); s_dev[i].hits++;
            if (name && name[0] && !s_dev[i].name[0]) { strncpy(s_dev[i].name, name, 19); s_dev[i].name[19]=0; }
            return;
        }
    }
    if (s_count >= MAX_DEV) return;
    Dev& d = s_dev[s_count++];
    strncpy(d.addr, addr, 17); d.addr[17] = 0;
    d.name[0] = 0;
    if (name) { strncpy(d.name, name, 19); d.name[19] = 0; }
    d.rssi = rssi; d.first = d.last = millis(); d.hits = 1; d.allow = false;
}

class ScanCB : public NimBLEScanCallbacks {        // NimBLE 2.x API
    void onResult(const NimBLEAdvertisedDevice* d) override {
        upsert(d->getAddress().toString().c_str(),
               d->haveName() ? d->getName().c_str() : "",
               (int8_t)d->getRSSI());
    }
};
static ScanCB s_cb;

void begin() {
    if (!s_inited) {
        NimBLEDevice::init("");
        s_scan = NimBLEDevice::getScan();
        s_scan->setScanCallbacks(&s_cb, false);
        s_scan->setActiveScan(true);
        s_scan->setInterval(100);
        s_scan->setWindow(99);
        s_inited = true;
    }
    s_scan->start(0, false);            // 0 == scan continuously
}

void stop() { if (s_scan) s_scan->stop(); }
int  count() { return s_count; }
Dev& dev(int i) { return s_dev[i]; }
void clear() { s_count = 0; }

} // namespace BleScan
