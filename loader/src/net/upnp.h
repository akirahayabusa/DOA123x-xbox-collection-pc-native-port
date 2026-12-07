// Online play: the home router (UPnP Internet Gateway Device) asked to forward the Xbox Live port to this PC, so peers
// elsewhere can reach it without the player opening the port by hand. A small client of its own (net/upnp.cpp).
#pragma once

#include <cstdint>

// Ask the router, on a thread of its own (finding it takes seconds), to forward UDP external_port to this PC's
// pc_ip:host_port (host byte order). Nothing when hayabusa.ini / black.ini online_upnp = 0 or pc_ip is 0.
void upnp_forward(uint16_t external_port, uint32_t pc_ip, uint16_t host_port);

// At exit: the forwarding made by this run taken away again; waits at most wait_ms (for the router, or a forward
// still being made)
void upnp_close(unsigned wait_ms);
