#pragma once

#include "common.h"

class Xbe;

// Fill the XBE's kernel thunk table (already mapped) with HLE implementations or logging stubs.
bool kernel_resolve_thunks(const Xbe &xbe);
struct BuildProfile;
bool install_save_console_id(const BuildProfile &profile); // the MAC address Dead or Alive 2 Ultimate encrypts its saves with
const char *kernel_export_name(uint32_t ordinal);
