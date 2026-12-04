#pragma once
// ============================================================================
//  LoRa RF preset — MeshCore USA/Canada (Tennessee) parameters.
//  Frequency, bandwidth and spreading factor MUST match the rest of the mesh
//  exactly to demodulate; coding rate is read from each packet header so it
//  need not match. (Source: MeshCore USA/Canada preset, CR raised to 8.)
//
//  NOTE: this firmware speaks raw LoRa, not the MeshCore *protocol*. These
//  params put it on the same channel/air config as the TN mesh and let two
//  units of THIS firmware talk; decoding live MeshCore packets needs the
//  MeshCore protocol layer on top.
// ============================================================================

#define LORA_FREQ      910.525f   // MHz  (must match mesh)
#define LORA_BW        62.5f      // kHz  (must match mesh)
#define LORA_SF        7          //      (must match mesh)
#define LORA_CR        8          // 4/8  (header-carried; need not match)
#define LORA_PWR       22         // dBm  (SX1262 max; per-node, need not match)
#define LORA_PREAMBLE  16         // symbols
