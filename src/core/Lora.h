#pragma once
#include <Arduino.h>

// ============================================================================
//  Lora — shared SX1262 (RadioLib) access for the Mesh app and the Fox Hunt
//  DF engine. Raw LoRa messaging (send / receive / RSSI), NOT the MeshCore
//  protocol — two units running this firmware will talk to each other.
//  One owner at a time (launcher guarantees it).
// ============================================================================

namespace Lora {

bool  begin(float freqMHz = 915.0);   // init once; idempotent. false if radio absent
void  poll();                          // service RX; call each loop
bool  send(const char* msg);           // transmit, then return to RX
int   rxCount();                       // messages received since begin
const char* lastRx();                  // newest received text
float rssi();                          // instantaneous channel RSSI (dBm)
float lastPacketRssi();                // RSSI of the last received packet
bool  present();                       // radio initialized OK

} // namespace Lora
