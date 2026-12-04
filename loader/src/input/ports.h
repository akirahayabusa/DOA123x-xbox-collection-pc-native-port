// A controller port for each player (Dead or Alive Ultimate: versus and tag play on one PC). Ninja Gaiden's and BLACK's
// programs have one player: there every PC pad feeds port 0 (input/xinput.cpp), as before.
//
// - Each PC pad gets a port when it is first seen, the lowest one free; the first is player 1. Unplugged, it gives the port
//   back, and plugged in again it takes the lowest free one: its own, when only it was gone.
// - The keyboard is two players' at once, with keys of their own (input/padkeys.h), on ports 0 and 1 beside their pads.
//   So those two ports always have a controller; 2 and 3 have one while a pad is there.
// - The game is told of changes as XAPI tells it (XGetDevices 0x3B9913, XGetDeviceChanges 0x3B9935 in DOA2.xbe).
// - black.ini pad_swap: the first pad is player 2 and the second player 1 (the launcher's "swap"); the keyboard's two stay.
// Only the assignment is here, no device is read: the rules can be tested alone (tools/ports_test.cpp), and Dead or Alive's
// launcher shows who is who with this same file.
#pragma once

#include <cstdint>

namespace ports {

constexpr int kPorts = 4;
constexpr int kXInput = 4, kSdl = 8, kSources = kXInput + kSdl; // sources: XInput slots 0-3, then the SDL pads' slots
constexpr uint32_t kKeyboardPorts = 0x3;

// The pads there now (bit = source): assigns and frees ports; not each: all are player 1's. Game thread, before the
// functions below.
void update(uint32_t present, bool each = true, bool swap = false);
int port_of(int source);   // -1: none (no pad, or more than four); any thread
uint32_t connected();      // ports with a controller

uint32_t get_devices();                                  // XGetDevices: the ports now; their changes count as told
bool get_changes(uint32_t *insertions, uint32_t *removals); // XGetDeviceChanges: what changed since it was last told

} // namespace ports
