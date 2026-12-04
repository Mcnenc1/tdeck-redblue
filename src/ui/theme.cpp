#include "theme.h"
#include <Preferences.h>

namespace theme {

static Id        g_id = Id::MatrixGreen;
static Preferences g_prefs;

void set(Id id) {
    if (id >= Id::COUNT) id = Id::MatrixGreen;
    g_id = id;
    g_prefs.begin("ui", false);
    g_prefs.putUChar("theme", (uint8_t)id);
    g_prefs.end();
    // TODO: notify LVGL to re-skin active widgets (style refresh).
}

Id currentId() { return g_id; }

const Palette& cur() { return PALETTES[(int)g_id]; }

// Call once at boot (before first draw) to restore the saved theme.
void loadSaved() {
    g_prefs.begin("ui", true);
    g_id = (Id)g_prefs.getUChar("theme", (uint8_t)Id::MatrixGreen);
    g_prefs.end();
    if (g_id >= Id::COUNT) g_id = Id::MatrixGreen;
}

} // namespace theme
