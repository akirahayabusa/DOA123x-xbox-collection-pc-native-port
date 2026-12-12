[简体中文](README.md) | **English**

> **This project is no longer updated.** It has merged with the Ninja Gaiden port into **XBOX OG NINJA×DOA PC Launcher**:
> downloads in [xbox-og-ninja-x-doa-pc-launcher-release](https://github.com/akirahayabusa/xbox-og-ninja-x-doa-pc-launcher-release/releases/latest),
> source in [xbox-og-ninja-x-doa-pc-native-port](https://github.com/akirahayabusa/xbox-og-ninja-x-doa-pc-native-port).
> The new launcher's Install page moves the settings, saves and installed games over from this port's folder. 1.1.0 stays available here but will not change.

# Dead or Alive · native PC port

An unofficial native Windows port of the four Dead or Alive games for the original Xbox:

| | Game | Picture |
|---|---|---|
| DOA1U | Dead or Alive 1 Ultimate | 4:3 |
| DOA2U | Dead or Alive 2 Ultimate | 16:9 / 4:3 |
| DOA3 | Dead or Alive 3 | 16:9 / 4:3 |
| DOAX | Dead or Alive Xtreme Beach Volleyball | 16:9 / 4:3 |

The program reads your own copy of the game and runs its original x86 code directly on the PC; the Xbox kernel, Direct3D 8, DirectSound and
controllers are implemented anew. It is not an emulator, and it changes no game file on disk.

**You need your own copy of the games.** The original US retail disc images are supported, and Dead or Alive 3's European, Japanese and Asian discs (see "Supported versions"); other Japanese and European images and modified ones do not run. There is no game program or data here, and no code from the Microsoft XDK.

## Screenshots

Taken in this port. The single-player ones were rendered at 2880×1440 and scaled down.

**Dead or Alive 1 Ultimate** (4:3)

Arcade · Kumite

<p>
<img src="docs/screenshots/doa/doa1_arcade.jpg" alt="Arcade" width="49.6%">
<img src="docs/screenshots/doa/doa1_kumite.jpg" alt="Kumite" width="49.6%">
</p>

**Dead or Alive 2 Ultimate** (16:9)

Story · Tag battle

<p>
<img src="docs/screenshots/doa/doa2_story.jpg" alt="Story" width="49.6%">
<img src="docs/screenshots/doa/doa2_tag.jpg" alt="Tag battle" width="49.6%">
</p>

**Dead or Alive 3** (16:9)

Story · A stage

<p>
<img src="docs/screenshots/doa/doa3_story.jpg" alt="Story" width="49.6%">
<img src="docs/screenshots/doa/doa3_stage.jpg" alt="A stage" width="49.6%">
</p>

**Dead or Alive Xtreme Beach Volleyball** (16:9)

A match · The vacation

<p>
<img src="docs/screenshots/doa/doax_match.jpg" alt="A match" width="49.6%">
<img src="docs/screenshots/doa/doax_vacation.jpg" alt="The vacation" width="49.6%">
</p>

**Online fights** (Dead or Alive 2 Ultimate, Insignia): a fight with a friend elsewhere, also on this port; the opponent's gamertag at the top right.

A fight · The friends list opened in a fight

<p>
<img src="docs/screenshots/doa/doa2_online_fight.jpg" alt="An online fight" width="49.6%">
<img src="docs/screenshots/doa/doa2_online_friends.jpg" alt="The friends list in a fight" width="49.6%">
</p>

DOA ONLINE in the mode menu · The DOA ONLINE menu

<p>
<img src="docs/screenshots/doa/doa2_online_mode.jpg" alt="DOA ONLINE" width="49.6%">
<img src="docs/screenshots/doa/doa2_online_menu.jpg" alt="The DOA ONLINE menu" width="49.6%">
</p>

Hosting · The lobby (the speaker icon by the name: a headset, voice chat)

<p>
<img src="docs/screenshots/doa/doa2_online_create.jpg" alt="Hosting" width="49.6%">
<img src="docs/screenshots/doa/doa2_online_lobby.jpg" alt="The lobby" width="49.6%">
</p>

## Features

**Games**

- One launcher for all four games, installed from your own disc images, switched at any time. With either disc of Ultimate both 1 and 2 can be played.
- All single-player and versus modes of the four games.
- The games share their saves as on the console, so DOA2U finds DOA3's and DOAX's; saves can be backed up, restored and imported.
- English and Japanese (the languages the games have).

**Online play**

- DOA1U and DOA2U over [Insignia](https://insignia.live): sign-in, quick match, OptiMatch, hosting, friends and world rankings, together with players
  on the console and in xemu. DOA3 and DOAX never had online play.
- Voice chat: the PC's microphone and speakers as the Xbox headset, with a choice of microphone and output device.
- The port opened by itself: while online the router (UPnP) is asked to forward Xbox Live's port to this PC; two PCs behind one router reach each other too.
- Getting ready in the launcher: make and register a console, import the console and accounts from the Ninja Gaiden Black port or xemu, open the
  Xbox Live dashboard, choose DNS, check the network.
- The title update Insignia asks for at the first sign-in is downloaded and installed by the game itself; the updated games run from then on. The launcher's Install page also installs it from a folder another player exported, exports it, or uninstalls it to go back to the disc's programs.

**Picture**

- Rendering at several times the original resolution; FXAA, MSAA, anisotropic filtering.
- Window, borderless and exclusive fullscreen; 16:9 and 4:3; brightness and gamma.
- The original speed at 60 frames a second, low-latency presentation; shaders made ahead, against stutter at a first visit to a scene.

**Sound**

- Stereo, Dolby Surround and multichannel output.

**Controls**

- Up to four players, one for each controller: Xbox, PlayStation, Switch Pro, Joy-Con and DirectInput controllers, with rumble.
- Player 1's and player 2's buttons changed apart and swapped with one click; the launcher shows live which controller is whose.
- Two players on one keyboard, player 1 on WASD and player 2 on the arrow keys; the keys can be changed.

## Future plan

- **LAN play**: fights between players on one LAN (or a virtual LAN such as ZeroTier or Tailscale), without an Insignia account or the internet;
  switched with Insignia in the launcher.
- **Wide screens**: 16:10, 21:9 and other shapes.
- **The picture**: matched to the console's scene by scene.
- **Stage reverb**: each stage's reverb from the games' own effect programs.

## How to use

1. Download **[doa-pc-1.1.0-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.1.0-win32.zip)** (5 MB) and unpack it to a folder that can be written
   to (not `Program Files`).
2. Run `Dead or Alive PC Launcher.exe` and choose the game at the top left.
3. On the Install page choose your own original disc image (`.iso`; see "Supported versions"). Ultimate has two discs; with either one installed both DOA1U and DOA2U can be played.
4. Press Play. `Alt+Enter` switches between window and fullscreen.

Requirements: 64-bit Windows 10 / 11, a graphics card with Direct3D 9 and a recent driver. Each disc takes about 4 GB.

### Online play

1. On the launcher's Online page switch Online on. For the console, one of three: played online in the Ninja Gaiden Black port, From Black; registered
   in xemu, Import; neither, New console and then How to register, to register with Insignia in the port.
2. **Turn a proxy's (Clash etc.) TUN mode off for online fights**: with TUN on the game's connections go out different ways and joining a match fails;
   DNS is captured too. If TUN must stay on, choose Local InsigniaDNS.exe for DNS (the "?" by DNS explains) and let the game programs go direct in the
   proxy's rules. Then Check network.
3. In the game: MODE SELECT (1 Ultimate: the title menu) → DOA ONLINE → your gamertag. At the first sign-in install the title update as asked, about a minute.
4. One console must not be online in two places at once (Ninja Gaiden Black and Dead or Alive, say). Fighting a PC behind the same router, allow the
   game when Windows Firewall first asks.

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

**The original US retail disc images are supported, and Dead or Alive 3's European, Japanese and Asian discs.** The program knows a game by the SHA-256 of its `default.xbe`; versions not in the table (other Japanese and European images, modified ones) do not run.

| Disc | SHA-256 of `default.xbe` |
|---|---|
| Ultimate, one disc | `07e468c8e535696e69764404427729a11b41fe21233695bb227bcb1ff97fa288` |
| Ultimate, the other | `7d449965fd0a46f64befaad699efea62ccb3b7c9f700497ff6eea726390aad2e` |
| Dead or Alive 3 | `e523dd15d0765899a43a1824c023e0219d129e9a8b41e8213e4e645755d2bfa3` |
| Dead or Alive 3, European (Europe, Australia; English, Japanese, German, French, Spanish, Italian) | `2d1b63b072fdefcd97174afeb28a111ce9443633f3f2a12122a8dea3fca037ab` |
| Dead or Alive 3, Japanese (the same six languages) | `469cb086048020d04fbc45b05fd5c470b479f06013d77d736c0ea11df5de85df` |
| Dead or Alive 3, Asian (Asia, Korea; English, French, German, Spanish, Italian) | `c7a0371905698076e1a70854a46b042cd302c833b742f41b4d368f02671e390e` |
| Dead or Alive Xtreme Beach Volleyball | `053d44e885fa33c1d15d909a533f39dfbd976e97eeaf67e4fdef8438ea7e5c54` |

The European Dead or Alive 3 keeps its saves apart from the US disc's (another title id), the Japanese and Asian ones share them (the same title id, as on the console); their language follows Console language on the Display page, where German, French, Spanish and Italian can be chosen.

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

This makes a program for each game (`Dead or Alive 1 Ultimate.exe`, `Dead or Alive 2 Ultimate.exe`, `Dead or Alive 3.exe`, `Dead or Alive Xtreme Beach Volleyball.exe`), `Dead or Alive PC Launcher.exe` and `hayabusa.dll`; put the four files of `seed_doa\` and `launcher_doa\art\*.jpg`
(in a folder `art\`) beside them. `tools\make_doa_release.ps1 -Bin build\RelWithDebInfo` makes the zip.

CMake downloads the source of SDL3 3.4.18 (checked by its SHA-256); with an unpacked copy use `-DNGB_SDL3_DIR=<path>`.

| Place | What |
|---|---|
| `loader/` | the loader: kernel, Direct3D 8 → 9, DirectSound, input |
| `launcher_doa/` | Dead or Alive's launcher |
| `seed_doa/` | made ahead against stutter at a first visit: shaders, draw states, texture sizes and where the games' vertex programs are (not the programs) |
| `launcher/`, `seed/`, `project/`, `notes/` and others | parts of the Ninja Gaiden port, which the loader comes from |

The loader is that of the [Ninja Gaiden Black port](https://github.com/akirahayabusa/ngb-pc-native-port); the repository keeps the whole history.

## Legal

This project is not affiliated with or endorsed by Koei Tecmo, Team NINJA or Microsoft. Dead or Alive is a trademark of Koei Tecmo; Xbox is a
trademark of Microsoft. The repository contains no game program or data and no code from the Microsoft Xbox Development Kit. Please use your own
legally obtained copies of the games.

The exception is a few pictures: the launcher's backgrounds are screenshots of the games running in this port, and `launcher/art/` and
`docs/screenshots/` have pictures of Ninja Gaiden. Their copyright is Koei Tecmo's; they serve only as the interface and description of this
non-commercial fan port (see the folders' `SOURCES.md`). There are also the author's own two payment codes.

This is free software under the GNU General Public License, version 2 or (at your option) any later version; see [LICENSE](LICENSE). The loader was first based on [black-pc](https://github.com/Spark198rus/black-pc) (GPL-2.0-or-later).

## Thanks

- [black-pc](https://github.com/Spark198rus/black-pc) (Spark198rus): where this port's loader began, a native port of BLACK.
- [xemu](https://github.com/xemu-project/xemu) and [Cxbx-Reloaded](https://github.com/Cxbx-Reloaded/Cxbx-Reloaded): how the hardware behaves.
- [XbSymbolDatabase](https://github.com/Cxbx-Reloaded/XbSymbolDatabase): recognising the XDK's library functions.
- [SDL](https://github.com/libsdl-org/SDL): PlayStation, Switch and other controllers.

Author: bilibili [哈雅布撒](https://space.bilibili.com/20292587)
