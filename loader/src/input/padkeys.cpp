#include "input/padkeys.h"

#include "game_features.h"
#include "input/bindings.h"

#include <windows.h>

#include <cstring>
#include <string>

namespace padkeys {

namespace {

const char *const kIni[kInputs] = {"a",     "b",      "x",     "y",      "black", "white", "lt",     "rt",
                                   "start", "back",   "lthumb", "rthumb", "dup",   "ddown", "dleft",  "dright",
                                   "lup",   "ldown",  "lleft", "lright", "rup",   "rdown", "rleft",  "rright"};

// Default keys (the user's layout can replace any of them from the launcher's Controls page)
const uint16_t kDefaults[kInputs][2] = {
    {'L', 0}, {'I', 0}, {'J', 0}, {'K', 0}, {'Z', 0}, {'X', 0}, {'O', 0}, {'Q', 0},
    {'B', 0}, {'V', 0}, {'C', 0}, {'N', 0},
    {'T', 0}, {'G', 0}, {'F', 0}, {'H', 0},
    {'W', 0}, {'S', 0}, {'A', 0}, {'D', 0}, {VK_UP, 0}, {VK_DOWN, 0}, {VK_LEFT, 0}, {VK_RIGHT, 0}};

// Dead or Alive Ultimate, players 1 and 2 (the user, 2026-12-04: W S A D and the arrow keys). They press the D-pad,
// which a fighting game reads without a dead zone. Player 1's buttons are under the right hand, in the pad's places
// (J K over L I: X Y A B); player 2's are the number pad's, with keys beside Enter for keyboards that have none.
const uint16_t kPlayerDefaults[2][kInputs][2] = {
    {{'L', 0}, {'I', 0}, {'J', 0}, {'K', 0}, {'H', 0}, {'N', 0}, {'U', 0}, {'O', 0},
     {VK_RETURN, 'B'}, {VK_BACK, 'V'}, {0, 0}, {0, 0},
     {'W', 0}, {'S', 0}, {'A', 0}, {'D', 0}},
    {{VK_NUMPAD3, VK_OEM_2}, {VK_NUMPAD5, VK_OEM_1}, {VK_NUMPAD1, VK_OEM_COMMA}, {VK_NUMPAD2, VK_OEM_PERIOD},
     {VK_NUMPAD7, 0}, {VK_NUMPAD8, 0}, {VK_NUMPAD4, VK_OEM_4}, {VK_NUMPAD6, VK_OEM_6},
     {VK_ADD, VK_OEM_7}, {VK_SUBTRACT, 0}, {0, 0}, {0, 0},
     {VK_UP, 0}, {VK_DOWN, 0}, {VK_LEFT, 0}, {VK_RIGHT, 0}}};

uint16_t g_keys[kInputs][2];
uint16_t g_player_keys[2][kInputs][2];
int g_map[kButtons]; // the PC pad button each game button comes from (kA..kRThumb); its own by default
int g_player_map[kPadPlayers][kButtons]; // the same for each player's pad
bool g_ready;

void ensure_defaults()
{
    if (g_ready) return;
    g_ready = true;
    memcpy(g_keys, kDefaults, sizeof g_keys);
    memcpy(g_player_keys, kPlayerDefaults, sizeof g_player_keys);
    for (int i = 0; i < kButtons; i++) {
        g_map[i] = i;
        for (auto &m : g_player_map) m[i] = i;
    }
}

int input_named(const char *s)
{
    for (int i = 0; i < kInputs; i++)
        if (_stricmp(s, kIni[i]) == 0) return i;
    return -1;
}

// Whether a pad button (kA..kRThumb) is pressed in a pad state
bool button_down(const Pad &p, int b)
{
    static const uint16_t kBits[4] = {0x10, 0x20, 0x40, 0x80}; // START BACK LTHUMB RTHUMB
    return b < kStart ? p.analog[b] > 30 : (p.buttons & kBits[b - kStart]) != 0;
}

uint8_t b_value(const Pad &p, int b) { return b < kStart ? p.analog[b] : 255; } // how far a button is pressed

void press_button(Pad &p, int b, bool down, uint8_t analog = 255)
{
    static const uint16_t kBits[4] = {0x10, 0x20, 0x40, 0x80};
    if (b < kStart) p.analog[b] = down ? analog : 0;
    else if (down) p.buttons |= kBits[b - kStart];
    else p.buttons &= (uint16_t)~kBits[b - kStart];
}

bool held(const uint16_t (&keys)[2])
{
    for (uint16_t k : keys)
        if (k && (GetAsyncKeyState(k) & 0x8000)) return true;
    return false;
}

void remap(Pad &pad, const int (&map)[kButtons]) // the PC pad's buttons: game button i reads PC button map[i]
{
    Pad pc = pad;
    for (int i = 0; i < kButtons; i++)
        if (map[i] != i) press_button(pad, i, button_down(pc, map[i]), b_value(pc, map[i]));
}

void press_keys(Pad &pad, const uint16_t (&keys)[kInputs][2])
{
    // a button, trigger or D-pad direction pressed; a stick pushed fully to that side (opposite keys cancel)
    for (int i = 0; i < kButtons; i++)
        if (held(keys[i])) press_button(pad, i, true);
    static const uint16_t kDpad[4] = {0x1, 0x2, 0x4, 0x8}; // up down left right
    for (int i = 0; i < 4; i++)
        if (held(keys[kDUp + i])) pad.buttons |= kDpad[i];
    auto stick = [](int16_t &v, bool neg, bool pos) {
        if (neg != pos) v = pos ? 32767 : -32768;
    };
    stick(pad.lx, held(keys[kLLeft]), held(keys[kLRight]));
    stick(pad.ly, held(keys[kLDown]), held(keys[kLUp]));
    stick(pad.rx, held(keys[kRLeft]), held(keys[kRRight]));
    stick(pad.ry, held(keys[kRDown]), held(keys[kRUp]));
}

// The keys count: the game window has focus, and no Windows shortcut is being pressed (Alt+Tab, Alt+Enter: Tab and Enter
// would press Back and A)
bool keys_live(bool focus) { return focus && !(GetAsyncKeyState(VK_MENU) & 0x8000); }

} // namespace

const char *ini_name(int input) { return input >= 0 && input < kInputs ? kIni[input] : ""; }

bool load_ini(const char *key, const char *value)
{
    ensure_defaults();
    const int player = !strncmp(key, "kp1_", 4) ? 0 : !strncmp(key, "kp2_", 4) ? 1 : -1;
    if (player >= 0 || !strncmp(key, "kb_", 3)) {
        int i = input_named(key + (player >= 0 ? 4 : 3));
        if (i < 0) return true; // a line this build does not know
        uint16_t *keys = player >= 0 ? g_player_keys[player][i] : g_keys[i];
        std::string v = value;
        size_t comma = v.find(',');
        keys[0] = bindings::key_from_ini(v.substr(0, comma));
        keys[1] = comma == std::string::npos ? 0 : bindings::key_from_ini(v.substr(comma + 1));
        return true;
    }
    if (!strncmp(key, "padmap_", 7)) {
        int i = input_named(key + 7), from = input_named(value);
        if (i >= 0 && i < kButtons && from >= 0 && from < kButtons) g_map[i] = from;
        return true;
    }
    const int pad = !strncmp(key, "pad", 3) && key[3] >= '1' && key[3] < '1' + kPadPlayers && key[4] == '_' ? key[3] - '1' : -1;
    if (pad >= 0) {
        int i = input_named(key + 5), from = input_named(value);
        if (i >= 0 && i < kButtons && from >= 0 && from < kButtons) g_player_map[pad][i] = from;
        return true;
    }
    return false;
}

void save_ini(FILE *f)
{
    ensure_defaults();
    auto save = [&](const char *prefix, const uint16_t (&keys)[kInputs][2]) {
        for (int i = 0; i < kInputs; i++) {
            std::string v = bindings::key_ini(keys[i][0]);
            if (keys[i][1]) v += "," + bindings::key_ini(keys[i][1]);
            fprintf(f, "%s%s = %s\n", prefix, kIni[i], v.c_str());
        }
    };
    save("kb_", g_keys);
    if (running_doa()) { // only there: the other games' files stay as they were
        save("kp1_", g_player_keys[0]);
        save("kp2_", g_player_keys[1]);
    }
    for (int i = 0; i < kButtons; i++)
        if (g_map[i] != i) fprintf(f, "padmap_%s = %s\n", kIni[i], kIni[g_map[i]]);
    for (int p = 0; p < kPadPlayers && running_doa(); p++)
        for (int i = 0; i < kButtons; i++)
            if (g_player_map[p][i] != i) fprintf(f, "pad%d_%s = %s\n", p + 1, kIni[i], kIni[g_player_map[p][i]]);
}

void apply(Pad &pad, bool focus)
{
    ensure_defaults();
    remap(pad, g_map);
    if (keys_live(focus)) press_keys(pad, g_keys);
}

void apply_player(int player, Pad &pad, bool focus)
{
    ensure_defaults();
    if (player < 0 || player >= kPadPlayers) return;
    remap(pad, g_player_map[player]);
    if (player > 1 || !keys_live(focus)) return; // the keyboard is players 1's and 2's
    Pad keys = {};
    press_keys(keys, g_player_keys[player]);
    // left with right, or up with down, is neither: a D-pad cannot press both
    if ((keys.buttons & 0x3) == 0x3) keys.buttons &= ~0x3;
    if ((keys.buttons & 0xC) == 0xC) keys.buttons &= ~0xC;
    pad.buttons |= keys.buttons;
    for (int i = 0; i < 8; i++)
        if (keys.analog[i]) pad.analog[i] = keys.analog[i];
    if (keys.lx || keys.ly) pad.lx = keys.lx, pad.ly = keys.ly;
    if (keys.rx || keys.ry) pad.rx = keys.rx, pad.ry = keys.ry;
}

} // namespace padkeys
