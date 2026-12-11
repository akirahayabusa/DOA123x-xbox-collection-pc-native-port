#pragma once

#include "common.h"

class Xbe;

// Map the XBE over black.exe's own image (which owns the XBE's address range). Copies the headers and
// preloaded sections; inserted-file sections are loaded later by XeLoadSection.
bool image_map(const Xbe &xbe);
const Xbe *image_xbe();

// Telling return addresses on a stack apart, by the program running (no build's addresses written in):
// the game's own code, its first section up to the first library section the port replaces (D3D);
bool in_game_code(uint32_t addr);
// and anything of the XBE's image, its libraries' code too, which spans these.
bool in_xbe_image(uint32_t addr);
uint32_t xbe_image_begin();
uint32_t xbe_image_end();
// A value on a stack that is a return address: the bytes before it are a call (rel32, through a register or memory).
// Reads up to 7 bytes before addr: the caller makes sure they are mapped (in_game_code / in_xbe_image of addr - 7).
bool follows_call(uint32_t addr);
