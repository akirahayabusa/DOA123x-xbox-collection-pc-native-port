**简体中文** | [English](README.en.md)

> **本项目已停止更新。** 它已和忍者龙剑传移植合并为 **XBOX OG NINJA×DOA PC Launcher**：
> 下载在 [xbox-og-ninja-x-doa-pc-launcher-release](https://github.com/akirahayabusa/xbox-og-ninja-x-doa-pc-launcher-release/releases/latest)，
> 源码在 [xbox-og-ninja-x-doa-pc-native-port](https://github.com/akirahayabusa/xbox-og-ninja-x-doa-pc-native-port)。
> 新启动器的「安装」页可以从本移植的文件夹迁移设定、存档和已装的游戏。这里的 1.1.0 仍可下载，但不再修改。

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

**需要自备游戏。** 目前支持美版零售原版光盘镜像，以及欧版、日版、亚洲版《死或生 3》（见「支持的版本」）；其他日版、欧版和改过的镜像不能用。这里不含任何游戏程序和数据，也不含 Microsoft XDK 的代码。

## 截图

在本移植里运行时截的图。单机画面是 2880×1440 渲染后缩小。

**死或生 1 终极版**（4:3）

街机模式 · 百人组手

<p>
<img src="docs/screenshots/doa/doa1_arcade.jpg" alt="街机模式" width="49.6%">
<img src="docs/screenshots/doa/doa1_kumite.jpg" alt="百人组手" width="49.6%">
</p>

**死或生 2 终极版**（16:9）

剧情模式 · TAG 对战

<p>
<img src="docs/screenshots/doa/doa2_story.jpg" alt="剧情模式" width="49.6%">
<img src="docs/screenshots/doa/doa2_tag.jpg" alt="TAG 对战" width="49.6%">
</p>

**死或生 3**（16:9）

剧情模式 · 场地

<p>
<img src="docs/screenshots/doa/doa3_story.jpg" alt="剧情模式" width="49.6%">
<img src="docs/screenshots/doa/doa3_stage.jpg" alt="场地" width="49.6%">
</p>

**死或生 沙滩排球**（16:9）

比赛 · 假期

<p>
<img src="docs/screenshots/doa/doax_match.jpg" alt="比赛" width="49.6%">
<img src="docs/screenshots/doa/doax_vacation.jpg" alt="假期" width="49.6%">
</p>

**联网对战**（死或生 2 终极版，Insignia）：和异地朋友对战，对方也用本移植；右上角是对手的玩家代号。

对战 · 对战中打开好友列表

<p>
<img src="docs/screenshots/doa/doa2_online_fight.jpg" alt="联网对战" width="49.6%">
<img src="docs/screenshots/doa/doa2_online_friends.jpg" alt="对战中的好友列表" width="49.6%">
</p>

模式选单的 DOA ONLINE · DOA ONLINE 主菜单

<p>
<img src="docs/screenshots/doa/doa2_online_mode.jpg" alt="DOA ONLINE" width="49.6%">
<img src="docs/screenshots/doa/doa2_online_menu.jpg" alt="DOA ONLINE 主菜单" width="49.6%">
</p>

建房 · 大厅（名字右边的扬声器图标：插着耳机，可以语音聊天）

<p>
<img src="docs/screenshots/doa/doa2_online_create.jpg" alt="建房" width="49.6%">
<img src="docs/screenshots/doa/doa2_online_lobby.jpg" alt="大厅" width="49.6%">
</p>

## 功能

**游戏**

- 一个启动器玩全部四作，从你自己的光盘镜像安装，随时切换。终极版装任意一张光盘，1 和 2 都能玩。
- 四作的全部单人和对战模式。
- 四作共用存档，和原机一样，DOA2U 能找到 DOA3、DOAX 的存档；存档可以备份、还原、导入。
- 英语和日语（游戏本身带有的语言）。

**联网对战**

- DOA1U、DOA2U 通过 [Insignia](https://insignia.live) 联网：登录、快速匹配、条件搜房、建房对战、好友、世界排行，和原机、xemu 玩家一起玩。
  DOA3 和 DOAX 原版就没有联网功能。
- 语音聊天：电脑的麦克风和扬声器当 Xbox 耳机用，可以选用哪个麦克风和输出设备。
- 自动开端口：联网时请路由器（UPnP）把 Xbox Live 端口转到这台电脑；同一个路由器后面的两台电脑也能互相连上。
- 启动器里完成联网准备：新建并注册主机、从《忍者龙剑传 黑之章》移植或 xemu 导入主机和账号、打开 Xbox Live 仪表盘、选择 DNS、检查网络。
- 游戏更新：第一次登录时 Insignia 要求的标题更新由游戏自己下载安装，之后自动运行更新后的版本。启动器「安装」页也能从别的玩家导出的文件夹安装、导出给别人，或卸载回光盘原版。

**画面**

- 高分辨率渲染，最高可到原版的数倍；FXAA、MSAA、各向异性过滤。
- 窗口、无边框、真全屏；16:9 和 4:3；亮度和伽马调节。
- 60 帧原速，低延迟呈现；预备好着色器，减少第一次进场景的卡顿。

**声音**

- 立体声、杜比环绕和多声道输出。

**操作**

- 最多四位玩家，每个手柄一位：Xbox、PlayStation、Switch Pro、Joy-Con 和 DirectInput 手柄，带震动。
- 1P 和 2P 的手柄按钮分别可改，一键交换；启动器实时显示哪个手柄是几 P。
- 一个键盘也能两个人玩，1P 用 WASD，2P 用方向键，按键可改。

## 未来计划

- **局域网联机**：不用 Insignia 账号、不连外网，同一局域网（或 ZeroTier、Tailscale 一类虚拟局域网）里的玩家直接对战；
  在启动器里和 Insignia 模式自由切换。
- **超宽屏**：16:10、21:9 等画面比例。
- **画面还原**：逐场景和原机对照，修正差异。
- **场地混响**：按游戏原版的音效程序还原各场地的混响。

## 使用

1. 下载 **[doa-pc-1.1.0-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.1.0-win32.zip)**（5 MB），解压到一个能写入的文件夹（不要放在 `Program Files`）。
2. 运行 `Dead or Alive PC Launcher.exe`，左上角选游戏。
3. 在「安装」页选你自己的原版光盘镜像（`.iso`，见「支持的版本」）。终极版有两张光盘，装任意一张，DOA1U 和 DOA2U 就都能玩。
4. 按「开始游戏」。`Alt+Enter` 切换窗口和全屏。

系统要求：64 位 Windows 10 / 11，支持 Direct3D 9 的显卡和较新的驱动。每张光盘约需 4 GB 空间。

### 联网

1. 启动器「联网」页打开「联网」。主机三选一：在黑之章移植里联网玩过就「从黑之章导入」；在 xemu 里注册过就「从 xemu 导入」；
   都没有就「新建主机」，再按「注册步骤」在移植版里注册 Insignia。
2. **联网对战时请关掉代理软件（Clash 等）的 TUN 模式**：开着 TUN 时游戏的连接会被分到不同线路，加入房间会失败；DNS 也会被截走。
   一定要开 TUN 时，DNS 选「本地 InsigniaDNS.exe」（DNS 旁的「?」有说明），并在代理规则里让游戏程序直连。按「检查网络」确认。
3. 进游戏：MODE SELECT（1 代在标题菜单）选「DOA ONLINE」，选玩家代号登录。第一次登录按提示安装游戏更新，约 1 分钟。
4. 同一台主机不要同时在两处联网（例如黑之章和死或生同时开）。和同一路由器后面的电脑对战时，Windows 防火墙第一次询问时请允许。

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

**目前支持美版零售原版光盘镜像，以及欧版、日版、亚洲版《死或生 3》。** 程序按 `default.xbe` 的 SHA-256 识别，下表以外的版本（其他日版、欧版、改过的镜像）不运行。

| 光盘 | `default.xbe` 的 SHA-256 |
|---|---|
| 终极版，其中一张 | `07e468c8e535696e69764404427729a11b41fe21233695bb227bcb1ff97fa288` |
| 终极版，另一张 | `7d449965fd0a46f64befaad699efea62ccb3b7c9f700497ff6eea726390aad2e` |
| 死或生 3 | `e523dd15d0765899a43a1824c023e0219d129e9a8b41e8213e4e645755d2bfa3` |
| 死或生 3 欧版（Europe, Australia；英日德法西意六种语言） | `2d1b63b072fdefcd97174afeb28a111ce9443633f3f2a12122a8dea3fca037ab` |
| 死或生 3 日版（Japan；英日德法西意六种语言） | `469cb086048020d04fbc45b05fd5c470b479f06013d77d736c0ea11df5de85df` |
| 死或生 3 亚洲版（Asia, Korea；英法德西意五种语言） | `c7a0371905698076e1a70854a46b042cd302c833b742f41b4d368f02671e390e` |
| 死或生 沙滩排球 | `053d44e885fa33c1d15d909a533f39dfbd976e97eeaf67e4fdef8438ea7e5c54` |

欧版《死或生 3》的存档和美版分开（标题 ID 不同），日版、亚洲版和美版共用存档（标题 ID 相同，和原机一样）；欧、日、亚洲版的游戏语言跟「显示」页的「系统语言」走，可以选德语、法语、西班牙语和意大利语。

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
