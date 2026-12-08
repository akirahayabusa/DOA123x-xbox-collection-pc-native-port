// Programs built with an XDK before 4361: Dead or Alive 3 (D3D8 1.0.3925, October 2001; its European and Japanese discs
// 1.0.4134, February 2002).
// See d3d_oldxdk.cpp.
#pragma once

#include <cstdint>

namespace xd3d {

// The library's own state tables in the program, in the old order; null for a program of a later XDK.
extern uint32_t *g_old_render_state, *g_old_texture_state;

void old_xdk_install(uint32_t d3d8_build);                    // install_d3d_hooks: after g_layout is the program's
void old_xdk_sync_out();                                      // the tables below -> the program's, all of them
void old_xdk_stored(uint32_t state);                          // a render state written to render_state()
void old_xdk_stored_texture(uint32_t stage, uint32_t type);   // the same for texture_state()
void old_xdk_sync_in_slow();
bool old_xdk_mask_bins(); // DirectSound's mix bins are a bit mask (3925), not structures

// Before anything reads render_state(): what the program wrote itself (the "simple" states, written inline)
inline void old_xdk_sync_in()
{
    if (g_old_render_state) old_xdk_sync_in_slow();
}

} // namespace xd3d
