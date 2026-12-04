# 死或生 · PC 原生移植 0.1.0-t1（第一个测试版）

初代 Xbox 上的四部《死或生》在 Windows 上原生运行：**死或生 1 终极版、死或生 2 终极版、死或生 3、死或生 沙滩排球**。
不是模拟器。需要你自己的美版光盘镜像，这里不提供。

## 怎么开始

1. 下载 `doa-pc-0.1.0-t1-win32.zip`，解压到能写入的文件夹（不要放在 `Program Files`）。
2. 运行 `Dead or Alive PC Launcher.exe`，左上角选游戏，在「安装」页选镜像，再按「开始游戏」。终极版装任意一张光盘，1 和 2 都能玩。

`-symbols.zip` 只用来分析崩溃，不用下载。

## 有什么

- 高分辨率、抗锯齿、窗口 / 无边框 / 真全屏；16:9 和 4:3（死或生 1 终极版是 4:3 游戏）。
- 每个手柄一位玩家，1P、2P 的按钮分别可改，可一键交换；一个键盘也能两个人玩（WASD 和方向键）。
- 存档备份、还原、导入；中英文启动器。
- 带着预备好的着色器，减少第一次进场景的卡顿。

## 请先知道

| | 现状 |
|---|---|
| 进度 | 四作的各个模式都进去打过，没有完整通关过 |
| 画面 | 没有逐个和原机对照 |
| 声音 | 还没有人仔细听过一遍，混响是近似的 |
| 手柄 | 真手柄测试得很少，按键或震动不对请反馈 |
| 联网对战 | 还不支持 |
| 测试环境 | 只有一台 Windows 11、RTX 3060；核显、AMD、Windows 10 没有测过 |

遇到问题请开 Issue：哪一作、在哪里、看到什么，附上 `logs\` 里那个游戏的日志和截图。请不要在这里索要或分享游戏镜像。

源码就在本仓库，GPL-2.0-or-later。

作者：bilibili [哈雅布撒](https://space.bilibili.com/20292587)

---

# Dead or Alive · native PC port 0.1.0-t1 (the first test version)

The four Dead or Alive games of the original Xbox, native on Windows: **Dead or Alive 1 Ultimate, 2 Ultimate, 3 and Xtreme Beach Volleyball**.
Not an emulator. You need your own US disc images; none are provided here.

## How to start

1. Download `doa-pc-0.1.0-t1-win32.zip` and unpack it to a folder that can be written to (not `Program Files`).
2. Run `Dead or Alive PC Launcher.exe`, choose the game at the top left, choose your image on the Install page, then press Play. With either disc of
   Ultimate installed both 1 and 2 can be played.

`-symbols.zip` is only for reading crash reports; you do not need it.

## What is in it

- High resolutions, anti-aliasing, window / borderless / exclusive fullscreen; 16:9 and 4:3 (1 Ultimate is a 4:3 game).
- A player for each controller, player 1's and 2's buttons changed apart and swapped with one click; two players on one keyboard (WASD and the
  arrow keys).
- Backup, restore and import of saves; a launcher in Chinese and English.
- Shaders made ahead, against stutter at a first visit.

## Please know first

| | State |
|---|---|
| Progress | every mode of the four games was entered and played; none was played to the end |
| Picture | not compared one by one with the console |
| Sound | nobody has listened through it yet; the reverb is approximate |
| Controllers | real ones were hardly tested: please report wrong buttons or rumble |
| Online play | not supported yet |
| Tested on | one PC with Windows 11 and an RTX 3060; not on integrated graphics, AMD cards or Windows 10 |

Please open an issue for problems: which game, where, what you saw, with that game's log from `logs\` and a screenshot. Please do not ask for or share
game images here.

The source is in this repository, GPL-2.0-or-later.

Author: bilibili [哈雅布撒](https://space.bilibili.com/20292587)
