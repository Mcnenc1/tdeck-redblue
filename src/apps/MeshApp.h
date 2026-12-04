#pragma once
#include "App.h"
#include "core/MeshNet.h"
// Mesh — channel chat over our MeshNet layer. Type to chat on the active
// channel. Commands: "/add NAME" new channel, "/ch N" switch, "/rpt" toggle
// repeater. Nodes and radio settings live in their own apps.
class MeshApp : public App {
public:
    const char* name()  const override { return "Mesh"; }
    const char* icon()  const override { return "#"; }
    Team        team()  const override { return Team::Utility; }
    uint8_t     radios()const override { return (uint8_t)Radio::LoRa; }

    void onEnter() override { MeshNet::begin("tdeck"); }
    void tick()    override { MeshNet::tick(); }
    void onEvent(const InputEvent& e) override;
    void draw(Canvas& cv) override;
private:
    char compose_[40] = {0};
    int  clen_ = 0;
    void runCommand(const char* c);
};
