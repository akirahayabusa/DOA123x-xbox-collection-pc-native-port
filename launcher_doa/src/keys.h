#pragma once
// Keys on the Controls page: how a key box shows a key, and the key a Windows key message names. A key's hayabusa.ini name
// (loader input/keynames.h) and the pad inputs with the players' default keys (loader input/padlayout.h) are the game
// program's own files, compiled here too, so what the page writes the game reads.
#include "input/keynames.h"
#include "input/padlayout.h"

#include <windows.h>

#include <cstdint>
#include <string>

namespace keys {

std::wstring display(uint16_t vk);          // what the key box shows
uint16_t from_message(WPARAM vk, LPARAM lp); // a WM_KEYDOWN / WM_SYSKEYDOWN key, Shift / Ctrl / Alt as left or right

} // namespace keys
