#pragma once
// The controllers connected now and whose they would be in a game started now: the Controls page shows them live. Read and
// assigned by the game program's own code (loader/src/input/sdlpad.cpp, ports.cpp).
#include <cstdint>
#include <string>
#include <vector>

namespace pads {

struct Pad {
    int player;        // 1 .. 4; 0: more pads than players
    bool xbox;         // read through XInput (no name): number is its Windows slot, 1 .. 4
    int number;
    std::wstring name; // the others' names
    uint32_t held;     // the inputs held, bits in keys.cpp's order (A .. right stick click, the D-pad); kStick: a stick pushed
};
constexpr uint32_t kStick = 1u << 31;

void start(int virtual_pads = 0); // the first time the page is shown; virtual_pads: tests (sdlpad.h)
std::vector<Pad> poll(bool each, bool swap); // hayabusa.ini pad_ports, pad_swap; in the players' order

} // namespace pads
