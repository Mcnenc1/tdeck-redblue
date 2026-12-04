#include "apps/MeshStatusApp.h"
#include "ui/theme.h"

// published by the integration main (MeshCore engine)
extern volatile uint32_t g_mesh_nodes;
extern volatile uint32_t g_mesh_msgs;
extern char              g_mesh_id[9];

void MeshStatusApp::draw(Canvas& cv) {
    const auto& p = theme::cur();
    cv.fillSprite(theme::rgb565(p.bg));

    cv.setTextColor(theme::rgb565(p.accent));
    cv.setTextSize(2);
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 8);
    cv.print("Mesh (MeshCore)");

    cv.setTextSize(2);
    cv.setTextColor(theme::rgb565(p.text));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 44);
    cv.printf("node  %s", g_mesh_id);

    uint32_t nodes = g_mesh_nodes;
    cv.setTextColor(theme::rgb565(nodes ? p.accent : p.textDim));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 74);
    cv.printf("nodes heard: %lu", (unsigned long)nodes);

    cv.setTextColor(theme::rgb565(p.text));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 100);
    cv.printf("messages: %lu", (unsigned long)g_mesh_msgs);

    cv.setTextSize(1);
    cv.setTextColor(theme::rgb565(nodes ? p.accent : p.warn));
    cv.setCursor(theme::PAD, theme::STATUSBAR_H + 130);
    cv.print(nodes ? "ON THE MESH - hearing nodes" : "listening... no nodes yet");

    cv.setTextColor(theme::rgb565(p.accentDim));
    cv.setCursor(theme::PAD, display::H - 14);
    cv.print("engine: MeshCore (headless)   click = back");
}
