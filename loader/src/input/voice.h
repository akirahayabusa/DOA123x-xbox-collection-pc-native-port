// The Xbox Communicator (voice headset) for online play: the PC's microphone and speakers (docs/10 of the DOA port).
#pragma once

#include <cstdint>

namespace voice {
// After XInitDevices: report a communicator on player 1's port when the build has one (its profile's voice types),
// voice is on (hayabusa.ini voice) and the PC has a microphone. Logs why not otherwise.
void devices_ready();
} // namespace voice

// XVoiceCreateMediaObjectEx (XPP): the communicator's microphone or headphone as an XMediaObject
long __stdcall XVoiceCreateMediaObjectEx(void *device_type, uint32_t port, uint32_t max_attached, const void *wave_format,
                                         void *callback, void *context, void **media_object);
