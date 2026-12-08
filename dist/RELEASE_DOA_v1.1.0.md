# 死或生 · PC 原生移植 1.1.0

**下载：** [doa-pc-1.1.0-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.1.0-win32.zip)

《死或生 3》的欧版、日版、亚洲版光盘都能玩了；启动器修了一个点不开的按钮，内部也重新整理过。

## 这次更新对你有什么影响

| 改动 | 你会看到 |
|---|---|
| 《死或生 3》欧版、日版、亚洲版 | 以前只认美版。这三张是另外编译的程序（欧版、日版、亚洲版用的开发工具也比美版新），现在都能从镜像安装、开始游戏。欧版的存档单独存放（它的标题 ID 不同）；日版、亚洲版和美版共用存档，和原机一样。启动器「安装」页核对后会写明是哪一版 |
| 系统语言多了四种 | 「显示」页的「系统语言」从英语、日语扩到英、日、德、法、西、意六种。欧、日、亚洲版《死或生 3》会按它显示对应语言；游戏没有的语言用英语 |
| 「注册步骤」按钮能点开了 | 「联网」页登录卡片上的「注册步骤」以前点了没反应（1.0.0–1.0.2 都是）。启动器内部改成每个按钮自带点击动作，同类问题不会再出现 |
| 联网页说明更正 | 1 代的 DOA ONLINE 在标题菜单，不在 MODE SELECT；注册说明补上防火墙提示、游戏更新也可以在「安装」页装；英文版两处文字重叠或被截断 |

**从 1.0.x 升级：** 解压到原来的文件夹覆盖即可，设置、存档、主机和账号都保留。

## 请先知道

**支持的光盘：** 美版零售原版的四作，以及《死或生 3》欧版、日版、亚洲版（README「支持的版本」有各自的 SHA-256）。其他日版、欧版和改过的镜像不能用。

| | 现状 |
|---|---|
| 《死或生 3》欧、日、亚洲版 | 每一版都从标题打完一局故事模式（有声音，无异常）；欧版、日版的德文、日文显示看过。没有和 xemu 对照，其他模式和结局影片没看 |
| 联网 | 和异地朋友完整打过 DOA2U 对战（关掉代理的 TUN 后）。同一路由器后两台电脑对战、语音互相听到、DOA1U 对战还没测过，欢迎回报 |
| 发版前的检查 | 这一版起，打包前自动检查启动器的每个按钮、两项手柄测试、启动器各页，以及七个游戏程序各开机 45 秒，全部通过才打包 |
| 画面、声音 | DOA2U 的光晕和原机有差别（在查）；混响是近似的 |
| 测试环境 | 一台 Windows 11 笔记本（RTX 3060 和 Intel Iris Xe 都试过） |

遇到问题请开 Issue：哪一作、哪个版本的光盘、在哪里、看到什么，附上 `logs\` 里那个游戏的日志和截图。请不要在这里索要或分享游戏镜像。

源码就在本仓库，GPL-2.0-or-later。

作者：bilibili [哈雅布撒](https://space.bilibili.com/20292587)

---

# Dead or Alive · native PC port 1.1.0

**Download:** [doa-pc-1.1.0-win32.zip](https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port/raw/main/release/doa-pc-1.1.0-win32.zip)

Dead or Alive 3's European, Japanese and Asian discs play now; the launcher has a button that would not open fixed, and was tidied inside.

## What this update changes for you

| Change | What you see |
|---|---|
| Dead or Alive 3: European, Japanese, Asian discs | Only the US disc ran before. These three are programs built again (the European, Japanese and Asian ones with a newer development kit than the US disc's); each now installs from its image and starts. The European disc keeps its saves apart (another title id); the Japanese and Asian ones share the US disc's, as on the console. The Install page says which disc it checked |
| Four more console languages | Console language on the Display page has English, Japanese, German, French, Spanish and Italian instead of two. The European, Japanese and Asian Dead or Alive 3 show their text in it; a language a game lacks falls back to English |
| How to register opens | How to register on the Online page's sign-in card did nothing when clicked (1.0.0-1.0.2). Inside the launcher every button now carries what its click does, so this cannot happen again |
| Online page texts corrected | 1 Ultimate's DOA ONLINE is on the title menu, not in MODE SELECT; the registration steps now mention Windows Firewall and that the title update can be installed on the Install page; two English texts that overlapped or were cut |

**From 1.0.x:** unpack over the old folder; settings, saves, console and accounts stay.

## Please know first

**Discs supported:** the four games' original US retail discs, and Dead or Alive 3's European, Japanese and Asian discs (each one's SHA-256 is in the README's "Supported versions"). Other Japanese and European images and modified ones do not run.

| | State |
|---|---|
| Dead or Alive 3: Europe, Japan, Asia | each played from the title through a story fight (with sound, no faults); German and Japanese text seen on the European and Japanese discs. Not compared with xemu; other modes and the ending movies not seen |
| Online play | whole DOA2U fights with a friend elsewhere were played (with a proxy's TUN off). Two PCs behind one router, hearing each other's voice and DOA1U fights are not tested yet: reports welcome |
| Checks before a release | from this version on, packing waits for checks of every launcher button, the two controller tests, the launcher's pages and each of the seven game programs started for 45 s |
| Picture and sound | 2 Ultimate's glow differs from the console's (being looked at); the reverb is approximate |
| Tested on | one Windows 11 laptop (RTX 3060 and Intel Iris Xe both tried) |

Please open an issue for problems: which game, which disc, where, what you saw, with that game's log from `logs\` and a screenshot. Please do not ask for or share game images here.

The source is in this repository, GPL-2.0-or-later.

Author: bilibili [哈雅布撒](https://space.bilibili.com/20292587)
