// The two players' keys (loader/src/input/padkeys.cpp) alone, with a keyboard of its own in place of Windows':
//   cl /nologo /EHsc /std:c++17 /D_USER32_ /DGetAsyncKeyState=test_key /I loader\src tools\padkeys_test.cpp
//      loader\src\input\padkeys.cpp && padkeys_test
#include "input/bindings.h"
#include "input/padkeys.h"

#include <windows.h>

#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <string>

static bool g_down[256];
SHORT WINAPI test_key(int k) { return g_down[k & 255] ? (SHORT)0x8000 : 0; }
bool running_doa() { return true; }
namespace bindings { // not under test: a key is its number
std::string key_ini(uint16_t k) { return k ? std::to_string(k) : ""; }
uint16_t key_from_ini(const std::string &s) { return (uint16_t)atoi(s.c_str()); }
} // namespace bindings

static int g_failed;
static void check(const char *what, int got, int want)
{
    if (got != want) g_failed++;
    printf("%s  %s: 0x%x%s\n", got == want ? "ok  " : "FAIL", what, got, got == want ? "" : " (wrong)");
}

static padkeys::Pad press(int player, std::initializer_list<int> keys, bool focus = true, padkeys::Pad pad = {})
{
    memset(g_down, 0, sizeof g_down);
    for (int k : keys) g_down[k] = true;
    padkeys::apply_player(player, pad, focus);
    return pad;
}

int main()
{
    const std::initializer_list<int> both = {'W', 'D', 'J', VK_DOWN, VK_LEFT, VK_NUMPAD3};
    padkeys::Pad p1 = press(0, both), p2 = press(1, both);
    check("both at once: player 1 up and right", p1.buttons, 0x1 | 0x8);
    check("player 1 X", p1.analog[2], 255);
    check("player 1 not A", p1.analog[0], 0);
    check("player 2 down and left", p2.buttons, 0x2 | 0x4);
    check("player 2 A", p2.analog[0], 255);
    check("player 2 not X", p2.analog[2], 0);
    check("players 3 and 4 have no keys", press(2, both).buttons | press(3, both).buttons, 0);
    check("left and right together: neither", press(0, {'A', 'D', 'W'}).buttons, 0x1);
    check("no focus: no keys", press(0, {'W'}, false).buttons, 0);
    check("Alt+Enter is not START", press(0, {VK_MENU, VK_RETURN}).buttons, 0);
    check("Enter is player 1's START", press(0, {VK_RETURN}).buttons, 0x10);
    check("Enter is not player 2's", press(1, {VK_RETURN}).buttons, 0);
    padkeys::Pad pad = {};
    pad.buttons = 0x4, pad.analog[3] = 200, pad.lx = -20000;
    pad = press(0, {'J'}, true, pad);
    check("a pad on the same port stays: D-pad", pad.buttons, 0x4);
    check("its Y", pad.analog[3], 200);
    check("its stick", pad.lx, -20000);
    check("with the key's X", pad.analog[2], 255);

    padkeys::load_ini("kp2_a", "81"); // Q
    check("black.ini: player 2's A on Q", press(1, {'Q'}).analog[0], 255);
    check("the old key is free", press(1, {VK_NUMPAD3}).analog[0], 0);
    check("player 1's keys are as before", press(0, {'L'}).analog[0], 255);

    // no key twice, within a player or between them
    char name[32];
    FILE *f = tmpfile();
    padkeys::save_ini(f);
    rewind(f);
    int used[256] = {}, twice = 0;
    char line[128];
    while (fgets(line, sizeof line, f)) {
        int a = 0, b = 0;
        if (strncmp(line, "kp", 2) || sscanf(line, "%31s = %d,%d", name, &a, &b) < 2) continue;
        for (int k : {a, b})
            if (k && used[k & 255]++) twice++, printf("      key %d again at %s\n", k, name);
    }
    check("keys used twice", twice, 0);
    printf(g_failed ? "%d FAILED\n" : "all passed\n", g_failed);
    return g_failed != 0;
}
