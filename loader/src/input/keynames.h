// A key's name in hayabusa.ini / black.ini, one table for the game program and the launcher (which compiles this file too):
// what one writes the other reads, mouse buttons and the wheel included.
#pragma once

#include <cstdint>
#include <string>

namespace keynames {

// A key: a Windows virtual-key code (mouse buttons are VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1/2), or one of these
enum : uint16_t { kNone = 0, kWheelUp = 0x100, kWheelDown = 0x101 };
constexpr uint16_t kLast = kWheelDown;

std::string ini(uint16_t key);             // "Space", "J", "LShift", "F5", "Num3", "Mouse1", "WheelUp", "0xBA"; "none" for none
uint16_t from_ini(const std::string &name); // and back, case-blind; 0 for "none", "" or a name it does not know

} // namespace keynames
