**简体中文** | [English](README.en.md)

# 死或生 · PC 原生移植

初代 Xbox 上四部《死或生》的非官方 Windows 原生移植：

| | 游戏 | 画面 |
|---|---|---|
| DOA1U | 死或生 1 终极版（Dead or Alive 1 Ultimate） | 4:3 |
| DOA2U | 死或生 2 终极版（Dead or Alive 2 Ultimate） | 16:9 / 4:3 |
| DOA3 | 死或生 3（Dead or Alive 3） | 16:9 / 4:3 |
| DOAX | 死或生 沙滩排球（Dead or Alive Xtreme Beach Volleyball） | 16:9 / 4:3 |

程序读取你自己的游戏，把原版 x86 代码直接放在 PC 上运行；Xbox 的内核、Direct3D 8、DirectSound 和手柄部分在 PC 上重新实现。
不是模拟器，也不在磁盘上修改游戏文件。

**需要自备游戏。** 目前只支持美版零售原版光盘镜像（见「支持的版本」），日版、欧版和改过的镜像都不能用。这里不含任何游戏程序和数据，也不含 Microsoft XDK 的代码。

## 截图

在本移植里运行时截的图，2880×1440 渲染后缩小。死或生 1 终极版是 4:3 游戏。

<p>
<img src="docs/screenshots/doa/doa1_arcade.jpg" alt="死或生 1 终极版 街机模式" width="42.6%">
<img src="docs/screenshots/doa/doa2_story.jpg" alt="死或生 2 终极版 剧情模式" width="56.8%">
</p>
<p>
<img src="docs/screenshots/doa/doa2_tag.jpg" alt="死或生 2 终极版 TAG 对战" width="49.6%">
<img src="docs/screenshots/doa/doa3_story.jpg" alt="死或生 3 剧情模式" width="49.6%">
</p>
<p>
<img src="docs/screenshots/doa/doa3_stage.jpg" alt="死或生 3 场地" width="49.6%">
<img src="docs/screenshots/doa/doax_match.jpg" alt="死或生 沙滩排球 比赛" width="49.6%">
</p>
<p>
<img src="docs/screenshots/doa/doa1_kumite.jpg" alt="死或生 1 终极版 百人组手" width="42.6%">
<img src="docs/screenshots/doa/doax_vacation.jpg" alt="死或生 沙滩排球 假期" width="56.8%">
</p>

## 正式版功能

下面是正式版的完整功能。标「开发中」的还不在目前的版本里，会在后续版本陆续加入。

**游戏**

- 一个启动器玩全部四作，从你自己的光盘镜像安装，随时切换。终极版装任意一张光盘，1 和 2 都能玩。
- 四作的全部单人和对战模式。
- 四作共用存档，和原机一样，DOA2U 能找到 DOA3、DOAX 的存档；存档可以备份、还原、导入。
- 英语和日语（游戏本身带有的语言）。

**联网对战（开发中）**

- DOA1U、DOA2U 通过 [Insignia](https://insignia.live) 联网：登录、大厅、匹配和对战，和原机玩家一起玩。DOA3 和 DOAX 原版就没有联网功能。

**画面**

- 高分辨率渲染，最高可到原版的数倍；FXAA、MSAA、各向异性过滤。
- 窗口、无边框、真全屏；16:9 和 4:3；亮度和伽马调节。
- 60 帧原速，低延迟呈现；预备好着色器，减少第一次进场景的卡顿。
- 16:10、21:9 等超宽屏（开发中）。
- 逐场景对照原机的画面还原（开发中）。

**声音**

- 立体声、杜比环绕和多声道输出。
- 按原版音效程序还原各场地的混响（开发中）。

**操作**

- 最多四位玩家，每个手柄一位：Xbox、PlayStation、Switch Pro、Joy-Con 和 DirectInput 手柄，带震动。
- 1P 和 2P 的手柄按钮分别可改，一键交换；启动器实时显示哪个手柄是几 P。
- 一个键盘也能两个人玩，1P 用 WASD，2P 用方向键，按键可改。

## 使用

1. 下载 **[doa-pc-0.1.0-t2-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-0.1.0-t2-win32.zip)**（5 MB），解压到一个能写入的文件夹（不要放在 `Program Files`）。
2. 运行 `Dead or Alive PC Launcher.exe`，左上角选游戏。
3. 在「安装」页选你自己的美版零售原版光盘镜像（`.iso`）。终极版有两张光盘，装任意一张，DOA1U 和 DOA2U 就都能玩。
4. 按「开始游戏」。`Alt+Enter` 切换窗口和全屏。

系统要求：64 位 Windows 10 / 11，支持 Direct3D 9 的显卡和较新的驱动。每张光盘约需 4 GB 空间。

### 默认按键

| | 方向 | X Y A B | 扳机 | Start |
|---|---|---|---|---|
| 1P | W S A D | J K L I | U O | 回车 |
| 2P | 方向键 | 小键盘 1 2 3 5（或 `,` `.` `/` `;`） | 小键盘 4 6（或 `[` `]`） | 小键盘 +（或 `'`） |

普通键盘同时按下很多键时可能漏键，两个人玩建议至少一人用手柄。

### 文件

| 位置 | 内容 |
|---|---|
| `hayabusa.ini` | 游戏设置 |
| `launcher.ini` | 启动器设置和游戏安装位置 |
| `savedata\` | 存档（Xbox 原格式），复制整个文件夹就是备份 |
| `logs\` | 每个游戏的日志 |
| `cache\` | 着色器缓存，可以删除，会自动重建 |

## 支持的版本

**目前只支持美版零售原版光盘镜像。** 程序按 `default.xbe` 的 SHA-256 识别，下表以外的版本（日版、欧版、改过的镜像）不运行。

| 光盘 | `default.xbe` 的 SHA-256 |
|---|---|
| 终极版，其中一张 | `07e468c8e535696e69764404427729a11b41fe21233695bb227bcb1ff97fa288` |
| 终极版，另一张 | `7d449965fd0a46f64befaad699efea62ccb3b7c9f700497ff6eea726390aad2e` |
| 死或生 3 | `e523dd15d0765899a43a1824c023e0219d129e9a8b41e8213e4e645755d2bfa3` |
| 死或生 沙滩排球 | `053d44e885fa33c1d15d909a533f39dfbd976e97eeaf67e4fdef8438ea7e5c54` |

## 反馈问题

请到 [Issues](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/issues) 说明：哪一作、在什么地方、做了什么、看到什么，
并附上 `logs\` 里那个游戏的日志，画面问题请附截图。日志里有 Windows 版本、显卡型号和文件夹路径；路径里若有你的名字，发之前可以改掉。

请不要在这里索要或分享游戏镜像。

## 杀毒软件

程序会把游戏代码放进内存直接运行，少数杀毒引擎可能误报。源码全部公开，可以自己构建。

## 构建

需要 Visual Studio 2017 或更新版本（x86 C++ 工具）和 CMake，产出 32 位程序：

```
cmake -S loader -B build -G "Visual Studio 15 2017" -A Win32
cmake --build build --config RelWithDebInfo --target doa launcher_doa
```

得到每一作的程序（`Dead or Alive 1 Ultimate.exe`、`Dead or Alive 2 Ultimate.exe`、`Dead or Alive 3.exe`、`Dead or Alive Xtreme Beach Volleyball.exe`）、`Dead or Alive PC Launcher.exe` 和 `hayabusa.dll`；把 `seed_doa\` 里的四个文件和 `launcher_doa\art\*.jpg`
（放进 `art\`）复制到旁边即可使用。`tools\make_doa_release.ps1 -Bin build\RelWithDebInfo` 直接做成压缩包。

配置时 CMake 会下载 SDL3 3.4.18 的源码（校验 SHA-256）；已有解压好的源码时用 `-DNGB_SDL3_DIR=<路径>`。

| 位置 | 内容 |
|---|---|
| `loader/` | 加载器：内核、Direct3D 8 → 9、DirectSound、输入 |
| `launcher_doa/` | 死或生的启动器 |
| `seed_doa/` | 预备资料：着色器、绘制状态、贴图尺寸、游戏顶点程序的位置（不含程序本身），减少第一次进场景的卡顿 |
| `launcher/`、`seed/`、`project/`、`notes/` 等 | 加载器所来自的忍者龙剑传移植的部分 |

加载器和[忍者龙剑传 黑之章的移植](https://github.com/akirahayabusa/ngb-pc-native-port)同源，仓库保留了完整的提交历史。

## 法律声明

本项目与 Koei Tecmo、Team NINJA 及 Microsoft 无关，也未获其认可。Dead or Alive 是 Koei Tecmo 的商标，Xbox 是 Microsoft 的商标。
仓库不含游戏程序或数据，也不含 Microsoft Xbox 开发包的代码。请使用自己合法取得的游戏。

例外是几张图片：启动器的背景图是在本移植里运行游戏时截的图，`launcher/art/` 和 `docs/screenshots/` 里有忍者龙剑传的图，版权都属于 Koei Tecmo，
只用于这个非商业粉丝移植的界面和说明，出处见各文件夹的 `SOURCES.md`。另有作者本人的两张收款码。

本项目是自由软件，以 GNU 通用公共许可证第 2 版或（由你选择）任何更新的版本发布，见 [LICENSE](LICENSE)。加载器最早基于 [black-pc](https://github.com/Spark198rus/black-pc)（GPL-2.0-or-later）。

## 致谢

- [black-pc](https://github.com/Spark198rus/black-pc)（Spark198rus）：本移植加载器的起点，《黑煞》（BLACK）的原生移植。
- [xemu](https://github.com/xemu-project/xemu)、[Cxbx-Reloaded](https://github.com/Cxbx-Reloaded/Cxbx-Reloaded)：硬件行为的参考。
- [XbSymbolDatabase](https://github.com/Cxbx-Reloaded/XbSymbolDatabase)：识别 XDK 库函数。
- [SDL](https://github.com/libsdl-org/SDL)：PlayStation、Switch 等手柄。

作者：bilibili [哈雅布撒](https://space.bilibili.com/20292587)
