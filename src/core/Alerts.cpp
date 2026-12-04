#include "core/Alerts.h"
#include <stdarg.h>

namespace Alerts {

static Alert    s_buf[CAP];
static int      s_count = 0;
static uint32_t s_last = 0;

void publish(uint8_t sev, const char* fmt, ...) {
    // shift down (newest at 0)
    for (int i = (s_count < CAP ? s_count : CAP - 1); i > 0; --i) s_buf[i] = s_buf[i - 1];
    Alert& a = s_buf[0];
    a.sev = sev;
    a.t_ms = millis();
    va_list ap; va_start(ap, fmt);
    vsnprintf(a.text, sizeof(a.text), fmt, ap);
    va_end(ap);
    if (s_count < CAP) s_count++;
    s_last = a.t_ms;
}

int count() { return s_count; }
const Alert& at(int i) { return s_buf[i]; }
uint32_t lastMs() { return s_last; }

} // namespace Alerts
