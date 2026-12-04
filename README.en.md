[简体中文](README.md) | **English**

# Dead or Alive · native PC port (test version)

An unofficial native Windows port of the four Dead or Alive games for the original Xbox:

| | Game | Picture |
|---|---|---|
| DOA1U | Dead or Alive 1 Ultimate | 4:3 |
| DOA2U | Dead or Alive 2 Ultimate | 16:9 / 4:3 |
| DOA3 | Dead or Alive 3 | 16:9 / 4:3 |
| DOAX | Dead or Alive Xtreme Beach Volleyball | 16:9 / 4:3 |

The program reads your own copy of the game and runs its original x86 code directly on the PC; the Xbox kernel, Direct3D 8, DirectSound and
controllers are implemented anew. It is not an emulator, and it changes no game file on disk.

**You need your own copy of the games.** There is no game program or data here, and no code from the Microsoft XDK.

## What works

- High rendering resolutions, FXAA / MSAA, anisotropic filtering; window, borderless and exclusive fullscreen.
- A player for each controller, up to four; player 1's and player 2's buttons can be changed apart and the two swapped with one click; the
  launcher shows which controller is whose.
- Two players on one keyboard: player 1 on WASD, player 2 on the arrow keys; the keys can be changed.
- The launcher installs the games from disc images and looks after the saves (backup, restore, import). Chinese and English.
- The four games share one folder of saves as on the console, so DOA2U finds DOA3's and DOAX's.

## This is a test version

- All four games can be played and every mode was entered, but **none has been played to the end**, and the pictures were not compared one by
  one with the console's.
- The reverb is approximate and nobody has listened through the sound yet; **real controllers were hardly tested**: please report wrong buttons
  or rumble.
- **Online play is not supported yet.**
- Only the US images listed below are supported.
- Tested on one PC with Windows 11 and an RTX 3060. Integrated graphics, AMD cards and Windows 10 were not tested.

## How to use

1. Download **[doa-pc-0.1.0-t1-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-0.1.0-t1-win32.zip)** (5 MB) and unpack it to a folder that can be written
   to (not `Program Files`).
2. Run `Dead or Alive PC Launcher.exe` and choose the game at the top left.
3. On the Install page choose your own disc image (`.iso`). Ultimate has two discs; with either one installed both DOA1U and DOA2U can be played.
4. Press Play. `Alt+Enter` switches between window and fullscreen.

Requirements: 64-bit Windows 10 / 11, a graphics card with Direct3D 9 and a recent driver. Each disc takes about 4 GB.

### Default keys

| | Directions | X Y A B | Triggers | Start |
|---|---|---|---|---|
| Player 1 | W S A D | J K L I | U O | Enter |
| Player 2 | arrow keys | number pad 1 2 3 5 (or `,` `.` `/` `;`) | number pad 4 6 (or `[` `]`) | number pad + (or `'`) |

Ordinary keyboards miss keys when many are held at once; for two players, at least one controller is better.

### Files

| Place | What |
|---|---|
| `hayabusa.ini` | the game settings |
| `launcher.ini` | the launcher's settings and where the games are installed |
| `savedata\` | the saves, in the Xbox's own format; a copy of the folder is a backup |
| `logs\` | a log for each game |
| `cache\` | the shader cache; it can be deleted and is made again |

## Supported versions

The program knows a game by the SHA-256 of its `default.xbe`; other versions do not run.

| Disc | SHA-256 of `default.xbe` |
|---|---|
| Ultimate, one disc | `07e468c8e535696e69764404427729a11b41fe21233695bb227bcb1ff97fa288` |
| Ultimate, the other | `7d449965fd0a46f64befaad699efea62ccb3b7c9f700497ff6eea726390aad2e` |
| Dead or Alive 3 | `e523dd15d0765899a43a1824c023e0219d129e9a8b41e8213e4e645755d2bfa3` |
| Dead or Alive Xtreme Beach Volleyball | `053d44e885fa33c1d15d909a533f39dfbd976e97eeaf67e4fdef8438ea7e5c54` |

## Reporting problems

Please open an [issue](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/issues): which game, where, what you did and what you saw, with that
game's log from `logs\`, and a screenshot for a wrong picture. The log holds the Windows version, the graphics card and folder paths; if a path
has your name in it you can change it before posting.

Please do not ask for or share game images here.

## Antivirus programs

The program puts the game's code into memory and runs it, which a few antivirus engines may flag wrongly. All of the source is here; you can build
it yourself.

## Building

Visual Studio 2017 or later (x86 C++ tools) and CMake; the programs are 32-bit:

```
cmake -S loader -B build -G "Visual Studio 15 2017" -A Win32
cmake --build build --config RelWithDebInfo --target doa launcher_doa
```

This makes `Dead or Alive.exe`, `Dead or Alive PC Launcher.exe` and `blackrt.dll`; put the four files of `seed_doa\` and `launcher_doa\art\*.jpg`
(in a folder `art\`) beside them. `tools\make_doa_release.ps1 -Bin build\RelWithDebInfo` makes the zip.

CMake downloads the source of SDL3 3.4.18 (checked by its SHA-256); with an unpacked copy use `-DNGB_SDL3_DIR=<path>`.

| Place | What |
|---|---|
| `loader/` | the loader: kernel, Direct3D 8 → 9, DirectSound, input |
| `launcher_doa/` | Dead or Alive's launcher |
| `seed_doa/` | made ahead against stutter at a first visit: shaders, draw states, texture sizes and where the games' vertex programs are (not the programs) |
| `launcher/`, `seed/`, `project/`, `notes/` and others | parts of the Ninja Gaiden port and of black-pc, which the loader comes from |

The loader is that of the [Ninja Gaiden Black port](https://github.com/akirahayabusa/ngb-pc-native-port); the repository keeps the whole history.

## Legal

This project is not affiliated with or endorsed by Koei Tecmo, Team NINJA or Microsoft. Dead or Alive is a trademark of Koei Tecmo; Xbox is a
trademark of Microsoft. The repository contains no game program or data and no code from the Microsoft Xbox Development Kit. Please use your own
legally obtained copies of the games.

The exception is a few pictures: the launcher's backgrounds are screenshots of the games running in this port, and `launcher/art/` and
`docs/screenshots/` have pictures of Ninja Gaiden. Their copyright is Koei Tecmo's; they serve only as the interface and description of this
non-commercial fan port (see the folders' `SOURCES.md`). There are also the author's own two payment codes.

This is free software under the GNU General Public License, version 2 or (at your option) any later version; see [LICENSE](LICENSE).

## Thanks

- [black-pc](https://github.com/Spark198rus/black-pc) (Spark198rus): where the loader began, a native port of BLACK.
- [xemu](https://github.com/xemu-project/xemu) and [Cxbx-Reloaded](https://github.com/Cxbx-Reloaded/Cxbx-Reloaded): how the hardware behaves.
- [XbSymbolDatabase](https://github.com/Cxbx-Reloaded/XbSymbolDatabase): recognising the XDK's library functions.
- [SDL](https://github.com/libsdl-org/SDL): PlayStation, Switch and other controllers.

Author: bilibili [哈雅布撒](https://space.bilibili.com/20292587)
