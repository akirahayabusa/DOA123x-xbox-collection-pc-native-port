// The key names and the pad layout the game program and the launcher share (loader/src/input/keynames.cpp, padlayout.h):
// every key's name reads back as that key (mouse buttons and the wheel too), case-blind; "none", "" and an unknown name
// are no key; each input named once; each player's default keys named and not used twice.
#include "input/keynames.h"
#include "input/padlayout.h"

#include <cctype>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>

static int g_failed;

static void check(bool ok, const char *what, long detail)
{
    if (!ok) g_failed++, printf("FAIL  %s (%ld)\n", what, detail);
}

int main()
{
    for (unsigned k = 1; k <= keynames::kLast; k++) {
        const std::string n = keynames::ini((uint16_t)k);
        check(!n.empty() && n != "none", "a key has a name", (long)k);
        check(keynames::from_ini(n) == k, "its name reads back as it", (long)k);
        std::string lower = n, upper = n;
        for (char &c : lower) c = (char)tolower((unsigned char)c);
        for (char &c : upper) c = (char)toupper((unsigned char)c);
        check(keynames::from_ini(lower) == k && keynames::from_ini(upper) == k, "case-blind", (long)k);
    }
    for (int k : {(int)VK_LBUTTON, (int)VK_RBUTTON, (int)VK_MBUTTON, (int)VK_XBUTTON1, (int)VK_XBUTTON2, (int)keynames::kWheelUp,
                  (int)keynames::kWheelDown})
        check(keynames::ini((uint16_t)k).compare(0, 2, "0x") != 0, "a mouse button or the wheel has a word for a name", k);
    check(keynames::ini(0) == "none", "no key is \"none\"", 0);
    check(keynames::from_ini("none") == 0 && keynames::from_ini("") == 0 && keynames::from_ini("NoSuchKey") == 0,
          "none, empty and unknown are no key", 0);

    std::set<std::string> names;
    for (int i = 0; i < padlayout::kInputs; i++) check(names.insert(padlayout::kInputNames[i]).second, "an input named once", i);
    for (int p = 0; p < 2; p++) {
        std::set<int> used;
        for (int i = 0; i < padlayout::kInputs; i++)
            for (int s = 0; s < 2; s++) {
                const uint16_t k = padlayout::kPlayerKeys[p][i][s];
                if (!k) continue;
                check(used.insert(k).second, "a player's default key used once", p * 1000 + i);
                check(keynames::from_ini(keynames::ini(k)) == k, "a default key has a name", k);
            }
    }
    printf(g_failed ? "%d failed\n" : "all passed\n", g_failed);
    return g_failed ? 1 : 0;
}
