// The Xbox pad's inputs as hayabusa.ini / black.ini name them, and Dead or Alive's two keyboard players' default keys:
// one list for the game program (input/padkeys.cpp) and the launcher's Controls page (launcher_doa keys.cpp), so the page
// shows and writes what the game reads.
#pragma once

#include <windows.h>

#include <cstdint>

namespace padlayout {

// The pad inputs, in the order of the ini files and the launcher's Controls page
enum Input {
    kA, kB, kX, kY, kBlack, kWhite, kLT, kRT, kStart, kBack, kLThumb, kRThumb,
    kDUp, kDDown, kDLeft, kDRight,
    kLUp, kLDown, kLLeft, kLRight, kRUp, kRDown, kRLeft, kRRight,
    kInputs
};
constexpr int kButtons = kDUp; // A .. RThumb: the inputs a PC pad button can be remapped to

// kb_<name>, kp1_<name>, kp2_<name>, padmap_<name>, pad1_<name> .. pad4_<name>
inline constexpr const char *kInputNames[kInputs] = {
    "a",     "b",     "x",      "y",      "black", "white", "lt",    "rt",
    "start", "back",  "lthumb", "rthumb", "dup",   "ddown", "dleft", "dright",
    "lup",   "ldown", "lleft",  "lright", "rup",   "rdown", "rleft", "rright"};

// Dead or Alive Ultimate, players 1 and 2 (the user, 2026-12-04: W S A D and the arrow keys). They press the D-pad,
// which a fighting game reads without a dead zone. Player 1's buttons are under the right hand, in the pad's places
// (J K over L I: X Y A B); player 2's are the number pad's, with keys beside Enter for keyboards that have none.
// Two keys an input at most; 0 none.
inline constexpr uint16_t kPlayerKeys[2][kInputs][2] = {
    {{'L', 0}, {'I', 0}, {'J', 0}, {'K', 0}, {'H', 0}, {'N', 0}, {'U', 0}, {'O', 0},
     {VK_RETURN, 'B'}, {VK_BACK, 'V'}, {0, 0}, {0, 0},
     {'W', 0}, {'S', 0}, {'A', 0}, {'D', 0}},
    {{VK_NUMPAD3, VK_OEM_2}, {VK_NUMPAD5, VK_OEM_1}, {VK_NUMPAD1, VK_OEM_COMMA}, {VK_NUMPAD2, VK_OEM_PERIOD},
     {VK_NUMPAD7, 0}, {VK_NUMPAD8, 0}, {VK_NUMPAD4, VK_OEM_4}, {VK_NUMPAD6, VK_OEM_6},
     {VK_ADD, VK_OEM_7}, {VK_SUBTRACT, 0}, {0, 0}, {0, 0},
     {VK_UP, 0}, {VK_DOWN, 0}, {VK_LEFT, 0}, {VK_RIGHT, 0}}};

} // namespace padlayout
