# 死或生 · PC 原生移植 1.0.1

**下载：** [doa-pc-1.0.1-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.0.1-win32.zip)

联网对战的改进版。

## 这次更新对你有什么影响

| 改动 | 你会看到 |
|---|---|
| 自动开端口（UPnP） | 联网时移植版请家里的路由器把 Xbox Live 端口转到这台电脑，退出游戏时撤掉；异地对手更容易连进来。端口已被家里别的设备占用（比如另一台电脑的 Windows Xbox 网络服务）时不动它，改用下一个空端口。开着代理的 TUN 也能找到路由器。「联网」页可以关 |
| 同一个路由器后面的两台电脑 | 以前两台都用同一个虚拟地址，会把对方当成自己、加入不了；现在用各自电脑的局域网地址 |
| 对战时请关掉代理的 TUN | 开着 Clash 等代理软件的 TUN 模式时，游戏到 Insignia 和到对手的连接被分到不同线路，加入房间会失败。启动器 DNS 旁的「?」写了说明 |
| 选择麦克风和语音输出设备 | 「联网」页「语音聊天」下的两个下拉框（1.0.0 已有） |

**从 1.0.0 升级：** 解压到原来的文件夹覆盖即可，设置、存档、主机和账号都保留。

## 请先知道

**目前只支持美版零售原版光盘镜像**，日版、欧版和改过的镜像都不能用。

| | 现状 |
|---|---|
| 联网 | 和异地朋友完整打过 DOA2U 对战（关掉 TUN 后）。同一路由器后两台电脑对战、语音互相听到、DOA1U 对战还没测过，欢迎回报 |
| 自动开端口 | 在一台华为路由器上测过：增加、改用下一个端口、退出撤掉都正常。路由器没有 UPnP 或关着时不影响别的 |
| 防火墙 | 第一次联网时 Windows 防火墙询问是否允许游戏联网，请允许 |
| 画面、声音 | DOA2U 的光晕和原机有差别（在查）；混响是近似的 |
| 测试环境 | 一台 Windows 11 笔记本（RTX 3060 和 Intel Iris Xe 都试过） |

遇到问题请开 Issue：哪一作、在哪里、看到什么，附上 `logs\` 里那个游戏的日志和截图。请不要在这里索要或分享游戏镜像。

源码就在本仓库，GPL-2.0-or-later。

作者：bilibili [哈雅布撒](https://space.bilibili.com/20292587)

---

# Dead or Alive · native PC port 1.0.1

**Download:** [doa-pc-1.0.1-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.0.1-win32.zip)

Online play, improved.

## What this update changes for you

| Change | What you see |
|---|---|
| The port opened by itself (UPnP) | While online the port asks your home router to forward Xbox Live's port to this PC, and takes it away when the game ends, so opponents elsewhere reach you more easily. A port another device of your home holds (e.g. another PC's Windows Xbox networking) is left alone and the next free one used. It finds the router with a proxy's TUN on too. It can be switched off on the Online page |
| Two PCs behind one router | They used to share one virtual address, took each other for themselves and could not join; each now uses its own PC's LAN address |
| Turn a proxy's TUN off for fights | With Clash or another proxy in TUN mode the game's connections to Insignia and to the opponent go out different ways and joining fails; the "?" by DNS in the launcher explains |
| Microphone and voice output choice | the two lists under Voice chat on the Online page (already in 1.0.0) |

**From 1.0.0:** unpack over the old folder; settings, saves, console and accounts stay.

## Please know first

**Only the original US retail disc images are supported for now**; Japanese, European and modified images do not run.

| | State |
|---|---|
| Online play | whole DOA2U fights with a friend elsewhere were played (with TUN off). Two PCs behind one router, hearing each other's voice and DOA1U fights are not tested yet: reports welcome |
| The port opened by itself | tested on a Huawei router: adding, moving to the next port and taking it away at exit all work. A router without UPnP, or with it off, changes nothing else |
| Firewall | allow the game when Windows Firewall first asks |
| Picture and sound | 2 Ultimate's glow differs from the console's (being looked at); the reverb is approximate |
| Tested on | one Windows 11 laptop (RTX 3060 and Intel Iris Xe both tried) |

Please open an issue for problems: which game, where, what you saw, with that game's log from `logs\` and a screenshot. Please do not ask for or share
game images here.

The source is in this repository, GPL-2.0-or-later.

Author: bilibili [哈雅布撒](https://space.bilibili.com/20292587)
