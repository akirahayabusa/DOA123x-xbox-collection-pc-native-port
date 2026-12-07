# 死或生 · PC 原生移植 1.0.2

**下载：** [doa-pc-1.0.2-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.0.2-win32.zip)

启动器「安装」页可以安装、导出、卸载游戏更新；自动开端口（UPnP）的小修正。

## 这次更新对你有什么影响

| 改动 | 你会看到 |
|---|---|
| 不再占用这台电脑自己的端口转发 | 1.0.1 只要路由器上的转发指向这台电脑就当作是自己的，会删掉这台电脑上别的程序（比如 Windows 的 Xbox 网络服务 Teredo）开的 UDP 3074 转发，换成移植版的。现在只认移植版自己开的转发，别的程序开的都不动，改用下一个空端口 |
| 日志更清楚 | 3074–3079 在路由器上全被占用时，日志里写明「没有转发」 |
| 游戏更新挪到「安装」页 | 选 1、2 Ultimate 时，「安装」页多一张「游戏更新（可选）」卡片：从别的玩家导出的文件夹安装（先核对版本）、导出给别人、卸载回光盘原版。在游戏里登录 Insignia 时自动安装照旧。「联网」页原来的更新状态行移到这里 |

**从 1.0.0 / 1.0.1 升级：** 解压到原来的文件夹覆盖即可，设置、存档、主机和账号都保留。

## 请先知道

**目前只支持美版零售原版光盘镜像**，日版、欧版和改过的镜像都不能用。

| | 现状 |
|---|---|
| 联网 | 和异地朋友完整打过 DOA2U 对战（关掉 TUN 后）。同一路由器后两台电脑对战、语音互相听到、DOA1U 对战还没测过，欢迎回报 |
| 自动开端口 | 1.0.1 在一台华为路由器上测过增加、改用下一个端口、退出撤掉。这次改的判断还没在路由器上复测 |
| 防火墙 | 第一次联网时 Windows 防火墙询问是否允许游戏联网，请允许 |
| 画面、声音 | DOA2U 的光晕和原机有差别（在查）；混响是近似的 |
| 测试环境 | 一台 Windows 11 笔记本（RTX 3060 和 Intel Iris Xe 都试过） |

遇到问题请开 Issue：哪一作、在哪里、看到什么，附上 `logs\` 里那个游戏的日志和截图。请不要在这里索要或分享游戏镜像。

源码就在本仓库，GPL-2.0-or-later。

作者：bilibili [哈雅布撒](https://space.bilibili.com/20292587)

---

# Dead or Alive · native PC port 1.0.2

**Download:** [doa-pc-1.0.2-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.0.2-win32.zip)

The launcher's Install page installs, exports and uninstalls the title update; a small fix to opening the port by itself (UPnP).

## What this update changes for you

| Change | What you see |
|---|---|
| This PC's own port forwarding left alone | 1.0.1 took any forwarding to this PC for its own, so it deleted a UDP 3074 forwarding another program of this PC had made (such as Windows' Xbox networking, Teredo) and put its own there. Now only the port's own forwarding counts as its own; others are left as they are and the next free port is used |
| A clearer log | when the router's 3074–3079 are all taken, the log says nothing was forwarded |
| The title update on the Install page | with 1 or 2 Ultimate chosen, the Install page has a Title update (optional) card: install it from a folder another player exported (its build checked first), export it, or uninstall it to go back to the disc's programs. Signing in to Insignia in the game still installs it as before. The update line of the Online page moved here |

**From 1.0.0 / 1.0.1:** unpack over the old folder; settings, saves, console and accounts stay.

## Please know first

**Only the original US retail disc images are supported for now**; Japanese, European and modified images do not run.

| | State |
|---|---|
| Online play | whole DOA2U fights with a friend elsewhere were played (with TUN off). Two PCs behind one router, hearing each other's voice and DOA1U fights are not tested yet: reports welcome |
| The port opened by itself | 1.0.1 was tested on a Huawei router: adding, moving to the next port and taking it away at exit. This release's changed check is not yet retested on a router |
| Firewall | allow the game when Windows Firewall first asks |
| Picture and sound | 2 Ultimate's glow differs from the console's (being looked at); the reverb is approximate |
| Tested on | one Windows 11 laptop (RTX 3060 and Intel Iris Xe both tried) |

Please open an issue for problems: which game, where, what you saw, with that game's log from `logs\` and a screenshot. Please do not ask for or share
game images here.

The source is in this repository, GPL-2.0-or-later.

Author: bilibili [哈雅布撒](https://space.bilibili.com/20292587)
