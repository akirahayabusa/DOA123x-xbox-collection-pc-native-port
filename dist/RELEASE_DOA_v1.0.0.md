# 死或生 · PC 原生移植 1.0.0

**下载：** [doa-pc-1.0.0-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.0.0-win32.zip)

## 这次更新对你有什么影响

| 改动 | 你会看到 |
|---|---|
| Insignia 联网对战 | DOA1U、DOA2U 的「DOA ONLINE」能用了：登录、快速匹配、条件搜房、建房、好友、世界排行、个人战绩 |
| 启动器「联网」页 | 联网开关；新建并注册主机、从《忍者龙剑传 黑之章》移植或 xemu 导入主机和账号、Xbox Live 仪表盘；DNS 选择和网络检查；注册步骤说明 |
| 游戏更新 | 第一次登录时 Insignia 要求安装标题更新：按 A，游戏自己下载安装（约 1 分钟），之后自动运行更新后的版本 |
| 语音聊天 | 电脑的麦克风和扬声器当 Xbox 耳机；「联网」页可以关掉，也可以选用哪个麦克风和输出设备 |
| 同一路由器后的玩家 | 游戏在网络里用这台电脑的局域网地址，同一个家里的两台电脑可以互相找到 |

**从 0.1.0 升级：** 解压到原来的文件夹覆盖即可，设置、存档、已装的游戏都保留。

## 怎么开始（第一次用）

1. 下载上面的压缩包，解压到能写入的文件夹（不要放在 `Program Files`）。
2. 运行 `Dead or Alive PC Launcher.exe`，左上角选游戏，在「安装」页选你自己的美版零售原版光盘镜像，再按「开始游戏」。终极版装任意一张光盘，1 和 2 都能玩。
3. 联网：见 README 的「联网」一节，或启动器「联网」页的「注册步骤」。

## 请先知道

**目前只支持美版零售原版光盘镜像**，日版、欧版和改过的镜像都不能用。

| | 现状 |
|---|---|
| 联网 | 登录、各个联网菜单、建房、搜房都实测过；和异地朋友完整打过对战（2026-12-07）。**对战时请关掉代理软件的 TUN 模式**，开着时加入房间会失败 |
| 语音 | 耳机能被游戏识别，录音和播放的数据按时流动；和对手互相听到还没有测过 |
| 同一主机 | 同一台主机（同一套主机文件）不要同时在两处联网，例如黑之章和死或生同时开 |
| 防火墙 | 和同一路由器后面的电脑对战时，Windows 防火墙第一次询问请允许 |
| 画面、声音 | 没有逐个和原机对照；混响是近似的 |
| 测试环境 | 只有一台 Windows 11、RTX 3060；核显、AMD、Windows 10 没有测过 |

遇到问题请开 Issue：哪一作、在哪里、看到什么，附上 `logs\` 里那个游戏的日志和截图。请不要在这里索要或分享游戏镜像。

源码就在本仓库，GPL-2.0-or-later。

作者：bilibili [哈雅布撒](https://space.bilibili.com/20292587)

---

# Dead or Alive · native PC port 1.0.0

**Download:** [doa-pc-1.0.0-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.0.0-win32.zip)

## What this update changes for you

| Change | What you see |
|---|---|
| Online play over Insignia | DOA ONLINE in DOA1U and DOA2U works: sign-in, quick match, OptiMatch, hosting, friends, world rankings, your record |
| The launcher's Online page | the online switch; make and register a console, import the console and accounts from the Ninja Gaiden Black port or xemu, the Xbox Live dashboard; DNS choice and a network check; how to register |
| Title update | at the first sign-in Insignia asks for the title update: press A and the game downloads and installs it (about a minute); the updated games run from then on |
| Voice chat | the PC's microphone and speakers as the Xbox headset; on the Online page it can be switched off, and the microphone and output device chosen |
| Players behind one router | the game takes the PC's LAN address on the network, so two PCs in one home find each other |

**From 0.1.0:** unpack over the old folder; settings, saves and installed games stay.

## How to start (first time)

1. Download the zip above and unpack it to a folder that can be written to (not `Program Files`).
2. Run `Dead or Alive PC Launcher.exe`, choose the game at the top left, choose your own original US retail disc image on the Install page, then press Play. With
   either disc of Ultimate installed both 1 and 2 can be played.
3. Online play: see "Online play" in the README, or How to register on the launcher's Online page.

## Please know first

**Only the original US retail disc images are supported for now**; Japanese, European and modified images do not run.

| | State |
|---|---|
| Online play | sign-in, every online menu, hosting and searching were tested; whole fights with a friend elsewhere were played (2026-12-07). **Turn a proxy's TUN mode off for fights**: with it on, joining a match fails |
| Voice | the game finds the headset and the audio moves in time; hearing each other was not tested yet |
| One console | one console (one set of console files) must not be online in two places at once, e.g. Ninja Gaiden Black and Dead or Alive together |
| Firewall | fighting a PC behind the same router, allow the game when Windows Firewall first asks |
| Picture and sound | not compared one by one with the console; the reverb is approximate |
| Tested on | one PC with Windows 11 and an RTX 3060; not on integrated graphics, AMD cards or Windows 10 |

Please open an issue for problems: which game, where, what you saw, with that game's log from `logs\` and a screenshot. Please do not ask for or share
game images here.

The source is in this repository, GPL-2.0-or-later.

Author: bilibili [哈雅布撒](https://space.bilibili.com/20292587)
