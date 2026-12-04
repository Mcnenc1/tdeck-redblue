#pragma once
#include <Arduino.h>

// ============================================================================
//  MeshNet — our own lightweight mesh layer over Lora (raw SX1262). MeshCore-
//  style UX (channels, node adverts, flood relay) but our own simple wire
//  format: units running THIS firmware mesh together. Not the MeshCore protocol.
//
//  Wire (text):  MCX|<type>|<src>|<msgid>|<hop>|<chanHash>|<payload>
//    type 'M' = channel message (payload = text)
//    type 'A' = node advert     (payload = name;lat;lon)
// ============================================================================

namespace MeshNet {

constexpr int MAX_CH   = 8;
constexpr int MAX_NODE = 48;
constexpr int MSG_RING = 10;
constexpr int MAX_HOP  = 8;

struct Node {
    uint16_t id;
    char     name[16];
    int8_t   rssi;
    uint8_t  hops;
    uint32_t lastHeard;
    float    lat, lon;
    bool     hasPos;
};
struct Msg { uint16_t src; char text[40]; uint32_t t; int8_t rssi; bool mine; };

void begin(const char* myName);
void tick();                         // poll radio, process rx, advert, expire

// channels
int  channelCount();
const char* channelName(int i);
int  addChannel(const char* name);   // returns index or -1
void setActiveChannel(int i);
int  activeChannel();

// messaging on the active channel
bool sendText(const char* text);
int  msgCount();                     // for active channel
const Msg& msg(int i);               // 0 = oldest in ring

// nodes
int  nodeCount();
const Node& node(int i);

// self / mode
uint16_t myId();
const char* myName();
void setRepeater(bool on);
bool repeater();
uint32_t txCount();
uint32_t rxValid();

} // namespace MeshNet
