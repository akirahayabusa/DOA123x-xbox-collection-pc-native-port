# 死或生 · PC 原生移植 0.1.0-t2（测试版）

**下载：** [doa-pc-0.1.0-t2-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-0.1.0-t2-win32.zip)

## 这次更新对你有什么影响

| 改动 | 你会看到 |
|---|---|
| 每一作一个游戏程序 | `Dead or Alive 1 Ultimate.exe`、`Dead or Alive 2 Ultimate.exe`、`Dead or Alive 3.exe`、`Dead or Alive Xtreme Beach Volleyball.exe`，双击哪个就开哪一作，可以各自建快捷方式；启动器照常用 |
| 运行库改名 | `blackrt.dll` 改名为 `hayabusa.dll` |
| 四个手柄都能改键 | 「控制」页：1P、2P 键盘，1P～4P 手柄各一页 |
| 固定游戏时钟 | 「开始游戏」下面的开关（和忍者龙剑传 黑之章 2.3.1.2 一样），建议关 |
| CPU 核心分配 | 开始页：单核（默认）或自动分配（实验性） |
| 更多图形设置 | 阴影质量、影子柔化（只对沙滩排球有作用）、填补模型接缝、特效保持原始分辨率（死或生 2 终极版的光晕）、编译预算（实验性） |

**从 0.1.0-t1 升级：** 解压到原来的文件夹覆盖即可，设置、存档、已装的游戏都保留。之后可以删掉旧的 `Dead or Alive.exe` 和 `blackrt.dll`（新版本不再用它们）。

## 怎么开始（第一次用）

1. 下载上面的压缩包，解压到能写入的文件夹（不要放在 `Program Files`）。
2. 运行 `Dead or Alive PC Launcher.exe`，左上角选游戏，在「安装」页选你自己的美版零售原版光盘镜像，再按「开始游戏」。终极版装任意一张光盘，1 和 2 都能玩。

## 请先知道

**目前只支持美版零售原版光盘镜像**，日版、欧版和改过的镜像都不能用。


| | 现状 |
|---|---|
| 进度 | 四作的各个模式都进去打过，没有完整通关过 |
| 画面 | 没有逐个和原机对照；阴影质量在沙滩排球上的画面差别还没有对照验证 |
| 声音 | 还没有人仔细听过一遍，混响是近似的 |
| 手柄 | 真手柄测试得很少；3P、4P 只用模拟手柄试过 |
| 联网对战 | 还不支持 |
| 测试环境 | 只有一台 Windows 11、RTX 3060；核显、AMD、Windows 10 没有测过 |

遇到问题请开 Issue：哪一作、在哪里、看到什么，附上 `logs\` 里那个游戏的日志和截图。请不要在这里索要或分享游戏镜像。

源码就在本仓库，GPL-2.0-or-later。

作者：bilibili [哈雅布撒](https://space.bilibili.com/20292587)

---

# Dead or Alive · native PC port 0.1.0-t2 (test version)

**Download:** [doa-pc-0.1.0-t2-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-0.1.0-t2-win32.zip)

## What this update changes for you

| Change | What you see |
|---|---|
| A program for each game | `Dead or Alive 1 Ultimate.exe`, `Dead or Alive 2 Ultimate.exe`, `Dead or Alive 3.exe`, `Dead or Alive Xtreme Beach Volleyball.exe`: each starts its own game and can have its own shortcut; the launcher works as before |
| The runtime renamed | `blackrt.dll` is now `hayabusa.dll` |
| All four controllers' buttons | the Controls page: player 1 and 2 keys, a page for each of the four controllers |
| Fixed game clock | the switch under Play (as in Ninja Gaiden Black 2.3.1.2); best off |
| CPU cores | on the Start page: one core (default) or automatic (experimental) |
| More graphics settings | shadow quality and soft shadows (Xtreme Beach Volleyball only), fill model seams, effects at Xbox size (2 Ultimate's glow), compile budget (experimental) |

**From 0.1.0-t1:** unpack over the old folder; settings, saves and installed games stay. The old `Dead or Alive.exe` and `blackrt.dll` can then be
deleted (no longer used).

## How to start (first time)

1. Download the zip above and unpack it to a folder that can be written to (not `Program Files`).
2. Run `Dead or Alive PC Launcher.exe`, choose the game at the top left, choose your own original US retail disc image on the Install page, then press Play. With
   either disc of Ultimate installed both 1 and 2 can be played.

## Please know first

**Only the original US retail disc images are supported for now**; Japanese, European and modified images do not run.


| | State |
|---|---|
| Progress | every mode of the four games was entered and played; none was played to the end |
| Picture | not compared one by one with the console; shadow quality's effect in Xtreme Beach Volleyball not compared yet |
| Sound | nobody has listened through it yet; the reverb is approximate |
| Controllers | real ones were hardly tested; players 3 and 4 only with virtual controllers |
| Online play | not supported yet |
| Tested on | one PC with Windows 11 and an RTX 3060; not on integrated graphics, AMD cards or Windows 10 |

Please open an issue for problems: which game, where, what you saw, with that game's log from `logs\` and a screenshot. Please do not ask for or share
game images here.

The source is in this repository, GPL-2.0-or-later.

Author: bilibili [哈雅布撒](https://space.bilibili.com/20292587)
