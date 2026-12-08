// The launcher's text: X(name, Simplified Chinese, English), one per text, in this order.
// strings.h makes the Str enum of the names and strings.cpp the table of the texts from this one list, so a name and its
// texts cannot come apart. Code counts on the order of some runs (Str::NavStart + page, Str::InA + input): keep them so.

X(WindowTitle, L" · PC 原生移植 启动器", L" · native PC port launcher")
// the navigation, in page order
X(NavStart, L"开始游戏", L"Play")
X(NavInstall, L"安装", L"Install")
X(NavDisplay, L"显示", L"Display")
X(NavGraphics, L"图形", L"Graphics")
X(NavControls, L"控制", L"Controls")
X(NavSaves, L"存档", L"Saves")
X(NavOnline, L"联网", L"Online")
X(NavAbout, L"关于", L"About")
X(NavSupport, L"支持作者", L"Support")
X(Play, L"开始游戏", L"PLAY")
X(NotReady,
  L"还没有找到游戏，或缺少游戏程序：请在「安装」页安装；缺少游戏程序时请重新解压下载的压缩包。",
  L"The game is not installed yet, or the game program is missing: install on the Install page; if the program is missing, extract the download again.")
X(Game, L"游戏", L"Game")
X(GameMissing, L"未安装", L"Not installed")
X(Gpu, L"显卡", L"Graphics card")
X(Display, L"画面", L"Display")
X(Footer, L"非官方粉丝移植 · 需要自备游戏镜像 · 版本 %ls", L"Unofficial fan port · your own game image required · version %ls")
X(FromImage, L"从镜像安装", L"Install from a disc image")
X(Image, L"镜像", L"Image")
X(Choose, L"选择镜像…", L"Choose image…")
X(Change, L"更改…", L"Change…")
X(NotChosen, L"未选择", L"None chosen")
X(Space,
  L"将安装到下方的游戏安装路径 · 需要 %.1f GB · 可用 %.1f GB",
  L"Installs to the game folder below · %.1f GB needed · %.1f GB free")
X(NoSpace, L"空间不足", L"Not enough space")
X(StartInstall, L"开始安装", L"Install")
X(Cancel, L"取消", L"Cancel")
X(Installing, L"正在安装 %d / %d", L"Installing %d / %d")
X(InstallDone, L"安装完成，已核对游戏程序。", L"Installed; the game programs check out.")
X(InstallFailed, L"安装失败：", L"Install failed: ")
X(InstallCancelled, L"已取消安装。", L"Install cancelled.")
X(DeleteImage, L"删除镜像（移到回收站）", L"Delete the image (to the Recycle Bin)")
X(DeleteConfirm,
  L"游戏已安装并核对无误。要把镜像移到回收站吗？",
  L"The game is installed and checked. Move the image to the Recycle Bin?")
X(ImageDeleted, L"镜像已移到回收站。", L"The image is in the Recycle Bin.")
X(InstalledGame, L"游戏安装路径", L"Game folder")
X(GameWrong, L"不是支持的版本：", L"Not the supported build: ")
X(NotAnImage, L"不是 Xbox 光盘镜像", L"Not an Xbox disc image")
X(ImageFilter, L"Xbox 光盘镜像 (*.iso)", L"Xbox disc image (*.iso)")
X(HelpFromImage,
  L"选择你自己的《死或生》光盘镜像（.iso）。支持美版零售原版：终极版（两张光盘任选一张，1 和 2 都在里面）、3、沙滩排球；《死或生 3》的欧版、日版、亚洲版也可以。extract-xiso 做的精简镜像和完整的 redump 镜像都可以。启动器会认出是哪一作，"
  L"自动切换过去。\n"
  L"\n"
  L"安装会把镜像里的全部文件（每张盘约 4 GB）写到下方「游戏安装路径」的文件夹，写完后核对游戏程序的 SHA-256，确认是支持的版本。\n"
  L"\n"
  L"安装中可以随时取消；已经写出的文件会留在文件夹里，再次安装时会被覆盖。核对通过后，可以把镜像移到回收站来节省空间。",
  L"Choose your own Dead or Alive disc image (.iso). The original US retail discs: Ultimate (either disc; both hold 1 and "
  L"2), 3, or Xtreme Beach Volleyball; and Dead or Alive 3's European, Japanese and Asian discs. Both a trimmed extract-xiso image and a full redump image work. The "
  L"launcher recognises the game and changes to it.\n"
  L"\n"
  L"Installing writes all of the image’s files (about 4 GB a disc) into "
  L"the game folder below, then checks the programs’ SHA-256 to make sure it is a supported build.\n"
  L"\n"
  L"You can cancel at any time; files already written stay and are replaced by the next install. Once checked,"
  L" the image can go to the Recycle Bin to save space.")
X(HelpInstalled,
  L"这里是本作所在的文件夹：从镜像安装时装到这里，开始游戏时也从这里启动。1 终极版和 2 终极版用同一个文件夹。\n"
  L"\n"
  L"点「更改…」选一个文件夹：如果里面已经有解包好的游戏，就直接使用，不需要重新安装；如果是空文件夹，就可以从上方的镜像安装到这里。「默认路径」会改回启动器旁边的文件夹。\n"
  L"\n"
  L"核对会计算游戏程序的 SHA-256：金色的「已核对」表示是支持的版本；红色表示缺少文件或是别的版本，游戏可能无法启动。\n"
  L"\n"
  L"存档不在游戏文件夹里，更换路径不会影响存档。",
  L"This is the game's folder: an install from an image goes here, and the game starts from here. 1 and 2 "
  L"Ultimate use the same one.\n"
  L"\n"
  L"Choose a folder with \"Change\": if the game is already extracted there it is used as it is; if the folder "
  L"is empty, install into it from an image above. \"Default\" goes back to the folder next to the launcher."
  L"\n"
  L"\n"
  L"The check computes the programs’ SHA-256: a gold \"Checked\" line means a supported build; red means "
  L"a file is missing or another build, and the game may not start.\n"
  L"\n"
  L"Saved games are not kept in the game folder, so changing it does not touch them.")
X(GotIt, L"知道了", L"Got it")
X(AskOverwriteTitle, L"覆盖已安装的游戏？", L"Replace the installed game?")
X(AskOverwrite,
  L"这个文件夹里已经装有核对无误的游戏。重新安装会用镜像里的文件覆盖它们（存档不受影响）。\n\n要继续吗？",
  L"This folder already holds a game that checks out. Installing again replaces its files with the image's (saved "
  L"games are not touched).\n\nContinue?")
X(AskNonEmptyTitle, L"文件夹不是空的", L"The folder is not empty")
X(AskNonEmpty,
  L"这个文件夹里已经有其他文件。安装会覆盖同名的文件，其余的文件保留不动。\n\n如果里面是别的版本，两个版本的文件会混在一起，建议换一个空文件夹。\n\n要继续吗？",
  L"This folder already has files in it. Installing replaces those with the same names and leaves the rest.\n\nIf "
  L"another build is in there, the two would be mixed: an empty folder is better.\n\nContinue?")
X(AskDeleteTitle, L"删除镜像？", L"Delete the image?")
X(Continue, L"继续", L"Continue")
X(MoveToBin, L"移到回收站", L"Move to Recycle Bin")
X(NotInstalledHere, L"尚未安装：可以从上方的镜像安装到这里。", L"Not installed yet: install it here from an image above.")
X(DefaultPath, L"默认路径", L"Default")
X(DisplayMode, L"显示模式", L"Display mode")
X(ModeWindow, L"窗口", L"Window")
X(ModeBorderless, L"无边框", L"Borderless")
X(Aspect, L"画面比例", L"Aspect ratio")
X(Resolution, L"渲染分辨率", L"Render resolution")
X(ResWindow, L"跟随窗口", L"Window size")
X(AntiAlias, L"抗锯齿", L"Anti-aliasing")
X(On, L"开", L"On")
X(Off, L"关", L"Off")
X(Brightness, L"亮度", L"Brightness")
X(Gamma, L"伽马", L"Gamma")
X(GpuCard, L"显卡", L"Graphics card")
X(GpuHigh, L"高性能", L"High performance")
X(GpuLow, L"省电", L"Power saving")
X(GpuWindows, L"由 Windows 决定", L"Let Windows decide")
X(AppliesNext, L"设定会在下次启动游戏时生效。", L"Settings take effect the next time the game starts.")
X(Picture, L"显示设定", L"Display settings")
X(ModeFullscreen, L"全屏", L"Fullscreen")
X(WindowSize, L"窗口大小", L"Window size")
X(SizeAuto, L"自动", L"Auto")
X(Rendering, L"渲染", L"Rendering")
X(ResWindowNote, L"按窗口或屏幕的实际像素", L"The window's or screen's own pixels")
X(ResOriginal, L"（原版）", L" (original)")
X(ResDefault, L"（默认）", L" (default)")
X(ResFooter,
  L"倍数越高越清晰，也越吃显卡。数字是游戏内部画面的像素（主机画面横向拉伸显示，16:9 内部再加宽 4/3），不是屏幕比例。宽度最多 8192。",
  L"Higher is sharper and heavier on the GPU. Sizes are the internal picture, shown stretched sideways (16:9: 4/3 wider), not the screen's shape. Max width 8192.")
X(ModeWindowNote, L"带边框的窗口，可拖动、改大小", L"A framed window you can move and resize")
X(ModeFullscreenNote, L"独占屏幕，按桌面分辨率显示", L"Takes over the screen at the desktop resolution")
X(ModeBorderlessNote, L"铺满屏幕的无边框窗口", L"Borderless, fills the screen")
X(Aspect169Note, L"宽屏", L"Widescreen")
X(Aspect43Note, L"原版画面比例", L"The original shape")
X(SizeAutoNote, L"按屏幕大小自动选择", L"Picked to fit the screen")
X(TooLarge, L"超出屏幕", L"Larger than the screen")
X(WindowOnly,
  L"窗口大小只用于窗口模式；全屏与无边框按屏幕大小显示。",
  L"The window size is for window mode; fullscreen and borderless use the screen's size.")
X(GainNote,
  L"在游戏自己的亮度设定之上再调整；1.00 为不调整。",
  L"Applied on top of the game's own brightness setting; 1.00 changes nothing.")
X(ShadowXbox, L"Xbox 原版", L"As on the Xbox")
X(VSync, L"垂直同步", L"Vertical sync")
X(VSyncNote, L"仅独占全屏有效，防止画面撕裂", L"Exclusive fullscreen only; prevents tearing")
X(PerfHud, L"性能参数", L"Performance overlay")
X(PerfHudNote,
  L"游戏画面右上角显示帧率、显卡、CPU、内存与磁盘",
  L"Frame rate, GPU, CPU, memory and disk in the game's top-right corner")
X(ResetPage, L"恢复默认", L"Restore defaults")
X(ResetTitle, L"恢复默认设定", L"Restore the defaults")
X(ResetDisplay,
  L"把「显示」页恢复为默认：窗口模式、16:9、自动窗口大小、全屏分辨率跟随屏幕、亮度与伽马 1.00。\n\n按「保存」后才会生效；其他页的设定不受影响。",
  L"Back to the Display page's defaults: window mode, 16:9, automatic window size, fullscreen at the screen\u2019s size, brightness and gamma 1.00.\n\nIt takes effect once saved; the other pages keep their settings.")
X(ResetGraphics,
  L"把「图形」页恢复为默认：渲染 3×、抗锯齿 FXAA、纹理过滤关、垂直同步关、全屏时用 60 Hz 开、低延迟呈现关、性能参数关、显卡高性能。\n"
  L"\n"
  L"按「保存」后才会生效；其他页的设定不受影响。",
  L"Back to the Graphics page's defaults: 3× rendering, FXAA anti-aliasing, texture filtering off, vertical "
  L"sync off, 60 Hz in fullscreen on, low-latency present off, performance overlay off, the high-performance "
  L"graphics card.\n"
  L"\n"
  L"It takes effect once saved; the other pages keep their settings.")
X(ResetYes, L"恢复", L"Restore")
X(Save, L"保存", L"Save")
X(Discard, L"放弃更改", L"Discard")
X(Unsaved, L"有未保存的更改：按「保存」后才会生效。", L"Unsaved changes: they take effect once saved.")
X(UnsavedTitle, L"设定还没保存", L"Settings not saved")
X(UnsavedStart,
  L"你改过的设定还没保存，游戏只会使用已保存的设定。\n\n要先保存再开始游戏吗？",
  L"Your changes are not saved yet, and the game uses only saved settings.\n\nSave them before starting the game?")
X(UnsavedClose,
  L"你改过的设定还没保存。\n\n关闭启动器前要保存吗？",
  L"Your changes are not saved yet.\n\nSave them before closing the launcher?")
X(DontSave, L"不保存", L"Don\u2019t save")
X(SavesCard, L"存档", L"Saves")
X(RestoreBtn, L"还原", L"Restore")
X(SavesWhere, L"位置", L"Location")
X(SavesContents, L"内容", L"Contents")
X(SavesNone, L"还没有存档。", L"No saves yet.")
X(SavesSummary, L"共 %d 个存档，最近一次：%ls（%ls）", L"%d saves; the latest: %ls (%ls)")
X(OpenFolder, L"打开文件夹", L"Open folder")
X(BackupCard, L"备份", L"Backups")
X(BackupNow, L"立即备份", L"Back up now")
X(OpenBackups, L"打开备份文件夹", L"Open backups")
X(NoBackups, L"还没有备份。", L"No backups yet.")
X(BackupSlots, L"%d 个存档", L"%d saves")
X(NoteByHand, L"手动备份", L"Backed up by hand")
X(NoteBeforeRestore, L"还原前自动备份的存档", L"Saves before a restore")
X(NoteBeforeImport, L"导入前自动备份的存档", L"Saves before an import")
X(ChooseFolder, L"选择…", L"Choose\u2026")
X(GameRunning,
  L"游戏正在运行：请先关闭游戏，再备份、还原或导入存档。",
  L"The game is running: close it before backing up, restoring or importing saves.")
X(BackupDone, L"已备份到 %ls", L"Backed up to %ls")
X(RestoreDone, L"已还原。原来的存档移到了 %ls", L"Restored. The saves that were there are now in %ls")
X(ImportDone, L"已导入。原来的存档移到了 %ls", L"Imported. The saves that were there are now in %ls")
X(SavesFailed, L"失败：%ls", L"Failed: %ls")
X(AskRestoreTitle, L"还原备份", L"Restore a backup")
X(AskRestore,
  L"用这份备份替换现在的存档吗？\n\n现在的存档不会被删除，会先整个移到一份新的备份里（标注「还原前自动备份的存档」），之后还能再还原回来。",
  L"Replace the saves now in use with this backup?\n\nThe saves now in use are not deleted: they are first moved into a new backup (\u201Csaves before a restore\u201D) and can be restored again.")
X(AskImport,
  L"用这个文件夹里的存档替换本作现在的存档吗？\n"
  L"\n"
  L"现在的存档不会被删除，会先移到一份新的备份里（标注「导入前自动备份的存档」）。",
  L"Replace this game's saves with the ones in that folder?\n"
  L"\n"
  L"The saves now in use are not deleted: they are first moved into a new backup (“saves before an import”).")
X(HelpSavesCard,
  L"游戏把存档写在模拟的 Xbox 硬盘里：位置下的 Partition1\\UDATA 与 TDATA。1 终极版和 2 终极版共用 54430006（玩家档案两作通用），3 是 54430001，沙滩排球是 "
  L"54430007。\n"
  L"\n"
  L"四作共用这一个位置，2 终极版会在里面查找 3 和沙滩排球的存档。cache_ 开头的文件夹是游戏的缓存，各作分开，删掉后下次启动会重新生成。\n"
  L"\n"
  L"存档是标准 Xbox 格式；复制整个 savedata 文件夹就是完整备份。位置在 launcher.ini 的 hdd 里设定，默认是启动器旁的 savedata 文件夹。",
  L"The games write their saves to the emulated Xbox hard disk: Partition1\\UDATA and TDATA under the location."
  L" 1 and 2 Ultimate share 54430006 (one player profile for both), 3 has 54430001, Xtreme 54430007.\n"
  L"\n"
  L"The four games share this one location; 2 Ultimate looks there for saves of 3 and Xtreme. The folders "
  L"starting with cache_ are the games’ caches, one for each; deleted, they are made again at the next start."
  L"\n"
  L"\n"
  L"The saves are in the standard Xbox format; a copy of the whole savedata folder is a full backup. The "
  L"location is launcher.ini’s hdd, by default the savedata folder beside the launcher.")
X(AboutTitle, L"死或生 · PC 原生移植", L"Dead or Alive · native PC port")
X(AboutDesc,
  L"《死或生 1 终极版》《死或生 2 终极版》《死或生 3》《死或生 沙滩排球》（均为初代 Xbox）的非官方 Windows 原生移植，在左上角切换。支持美版零售原版光盘镜像，以及《死或生 3》欧版、日版、亚洲版；终极版的两张光盘任选一张，两作都能玩。"
  L"1、2 终极版能通过 Insignia 联网对战。需要你自己合法取得的游戏镜像。",
  L"An unofficial native Windows port of Dead or Alive 1 Ultimate, 2 Ultimate, 3 and Xtreme Beach Volleyball "
  L"for the original Xbox; switch at the top left. The original US retail disc images, and Dead or Alive 3's European, Japanese and Asian ones; either disc of Ultimate "
  L"has both games. 1 and 2 Ultimate play online over Insignia. Your own legally obtained game image is required.")
X(AboutVersionLabel, L"版本", L"Version")
X(AboutVersion, L"%ls（测试版）", L"%ls (test version)")
X(AboutAuthorLabel, L"作者", L"Author")
X(AboutBilibiliLabel, L"B 站", L"bilibili")
X(AboutEmailLabel, L"邮箱", L"Email")
X(AboutLicenseLabel, L"授权", L"Licence")
X(AboutLicense,
  L"GNU 通用公共许可证第 2 版或更新版本（见 LICENSE）",
  L"GNU General Public License, version 2 or later (see LICENSE)")
X(LegalTitle, L"法律声明", L"Legal")
X(LegalText,
  L"本项目与 Koei Tecmo、Team NINJA 及 Microsoft 无关，也未获其认可。Dead or Alive 是 Koei Tecmo 的商标，Xbox 是 Microsoft 的商标。"
  L"本程序不含游戏代码或数据，也不含 Microsoft Xbox 开发包的代码。背景图是游戏截图，版权属于 Koei Tecmo。请使用自己合法取得的游戏。",
  L"This project is not affiliated with or endorsed by Koei Tecmo, Team NINJA or Microsoft. Dead or Alive "
  L"is a trademark of Koei Tecmo; Xbox is a trademark of Microsoft. This program contains no game code or "
  L"data and no code from the Microsoft Xbox Development Kit. The backgrounds are screenshots of the games, copyright Koei Tecmo. Please use your own legally obtained copy of "
  L"the game.")
X(ClearCache, L"缓存", L"Cache")
X(AaFxaaRow, L"按窗口大小柔化边缘，几乎不耗性能", L"edges smoothed at the window\u2019s size, almost free")
X(AaMsaaRow, L"多重采样，倍数越高越平滑、越耗显卡", L"multisampling: higher is smoother and costs more")
X(AaNote,
  L"MSAA 最高 8×：Direct3D 9 下显卡提供的就是 2×、4×、8×。",
  L"MSAA up to 8\u00D7: the counts graphics cards offer under Direct3D 9 are 2\u00D7, 4\u00D7 and 8\u00D7.")
X(AaHeavy,
  L"渲染 3× 以上再开 MSAA 4×/8×，集显可能掉帧；建议降低渲染倍数或用 MSAA 2×",
  L"MSAA 4×/8× at a 3× render scale or more may drop frames on an integrated GPU; lower the render scale "
  L"or use 2×")
X(ClearCacheButton, L"清理着色器缓存", L"Clear shader cache")
X(ClearCacheNote,
  L"删除着色器缓存。下次启动游戏会重新编译，可能需要多等一会儿。",
  L"Delete the shader cache. The next start will compile the shaders again and may take a little longer.")
X(ClearCacheConfirm,
  L"删除启动器目录下的着色器缓存？下次启动游戏会重新编译着色器，可能需要多等一会儿。",
  L"Delete the shader cache in the launcher folder? The next start will compile the shaders again and may take a little longer.")
X(ClearCacheDone, L"已清理着色器缓存", L"Shader cache cleared")
X(ClearCacheFailed,
  L"清理失败：有文件正被游戏占用，请先关闭游戏。",
  L"Could not clear the cache: a file is in use; close the game first.")
X(TexFilter, L"纹理过滤", L"Texture filtering")
X(AnisoOff, L"关", L"Off")
X(AnisoRow, L"各向异性", L"Anisotropic")
X(AnisoNote,
  L"渲染倍数 1×–2× 时让远处与斜面的贴图更清楚；3× 以上几乎没有差别。",
  L"Sharper distant and slanted textures at 1\u00D7\u20132\u00D7 render scale; little difference from 3\u00D7 up.")
X(HelpTexFilter,
  L"贴图被缩小时（远处、斜着看的地面和墙）怎样取样。关 = 游戏原本的线性过滤；各向异性让这些贴图更清楚、更少糊。"
  L"渲染倍数 1×–2× 时差别看得出来；3× 以上画面本身已经超采样，几乎没有差别（实测 3× 时同一画面像素完全一样）。\n\n"
  L"性能：几乎没有影响。集成显卡实测 16×：3× 渲染时 8.14 对 7.88 毫秒，1× 渲染时 6.79 对 6.97 毫秒，都在测量误差内。",
  L"How textures are sampled when they shrink (distant or slanted floors and walls). Off = the game\u2019s own linear "
  L"filtering; anisotropic keeps them sharper. It shows at 1\u00D7\u20132\u00D7 render scale; from 3\u00D7 the picture is "
  L"already supersampled and it makes next to no difference (at 3\u00D7 the same frame came out pixel for pixel the same).\n\n"
  L"Performance: next to none. Measured at 16\u00D7 on integrated graphics: 8.14 against 7.88 ms a frame at 3\u00D7, 6.79 "
  L"against 6.97 ms at 1\u00D7, within measurement noise.")
X(KeyboardCard, L"键盘", L"Keyboard")
X(PadCard, L"手柄", L"Controller")
X(PressKey, L"按下按键…", L"Press a key\u2026")
X(GameRunningNote,
  L"游戏正在运行：保存的设定会在下次启动游戏时生效。",
  L"The game is running: saved settings take effect the next time it starts.")
X(KeyHint,
  L"点按键框，再按下新的键；Delete 清除，Esc 取消。一个键只对应一个输入。按住 Alt 时按键不会送进游戏。",
  L"Click a key box, then press the new key; Delete clears, Esc cancels. A key belongs to one input only. Keys do not reach the game while Alt is held.")
X(PadHint,
  L"玩家 %d 的手柄（下面列表里的 %dP）。左边是游戏收到的按钮，右边选由手柄的哪个按钮触发；十字键与摇杆不能改。",
  L"Player %d\u2019s controller (%dP in the list below). Left: the button the game gets; right: the controller button that presses it. Not the D-pad and sticks.")
X(ResetControls,
  L"把「控制」页恢复为默认：两位玩家的键盘用默认键位，手柄按钮不重映射，每个手柄一位玩家。\n"
  L"\n"
  L"按「保存」后才会生效；其他页的设定不受影响。",
  L"Back to the Controls page's defaults: both players' default keys, no remapped controller buttons, a player "
  L"for each controller.\n"
  L"\n"
  L"It takes effect once saved; the other pages keep their settings.")
X(HelpKeyboard,
  L"两位玩家可以同时用一个键盘，各有自己的键位，始终都有效。每个按键会直接按下手柄上对应的输入，每个输入可以设两个键；同一个键只能给一位玩家的一个输入。\n"
  L"\n"
  L"默认：玩家 1 用 WASD 移动，J K L I 是 X Y A B，U O 是扳机，回车是 Start；玩家 2 用方向键移动，小键盘 1 2 3 5 是 X Y A B，4 6 是扳机，+ 是 Start。"
  L"没有小键盘时，玩家 2 还可以用 , . / ; 和 [ ]，' 是 Start。用小键盘要打开 NumLock。\n"
  L"\n"
  L"键盘与手柄可以同时使用；只有游戏窗口在最前面时按键才有效。普通键盘同时按下很多键时可能漏键，这是键盘本身的限制。",
  L"Two players can share one keyboard, each with keys of their own, both always active. A key presses the "
  L"controller's input directly, two keys an input at most; one key belongs to one input of one player.\n"
  L"\n"
  L"Defaults: player 1 moves with WASD, J K L I are X Y A B, U O the triggers, Enter is Start; player 2 moves "
  L"with the arrows, number pad 1 2 3 5 are X Y A B, 4 6 the triggers, + is Start. Without a number pad player "
  L"2 also has , . / ; and [ ], with ' as Start. The number pad needs NumLock on.\n"
  L"\n"
  L"Keyboard and controllers work together; keys count only while the game window is in front. Ordinary keyboards "
  L"miss keys when many are held at once.")
X(HelpPad,
  L"四位玩家的手柄各有一份设置：谁是几 P，看下面「手柄分配」的列表。\n\n指定游戏里的每个按钮由手柄上的哪个按钮来按，例如把防御移到 LB/RB 习惯的位置。要交换两个按钮（如 A 与 B），两行都要改：A 行选 B，B 行选 A；只改一行时，那个手柄按钮会同时按下两个游戏按钮。改动只对这个游戏有效，不影响 Windows 和其他游戏。\n\n"
  L"Xbox 手柄的黑键 / 白键对应 PC 手柄的 RB / LB（肩键）。\n\n"
  L"支持的手柄：Xbox 与其他 XInput 手柄；PS3 / PS4 / PS5 手柄（PS3 需装驱动）、Switch Pro 手柄、Joy-Con（一对或单只）、"
  L"DirectInput 手柄与老手柄的 USB 转接器。按键按位置对应 Xbox 布局：最下面的键是 A、右边的键是 B，PS 手柄的触摸板按下等于 Back。",
  L"Each of the four players\u2019 controllers has settings of its own: the list under “Controller ports” shows which is whose.\n\n"
  L"Chooses which controller button presses each of the game\u2019s buttons, for example moving guard to where your hands expect it. To "
  L"swap two buttons (A and B, say) change both rows: B for A and A for B; with one row changed, that controller button presses "
  L"both game buttons. It applies to this game only, not to "
  L"Windows or other games.\n\nThe Xbox controller\u2019s Black / White buttons are the PC controller\u2019s RB / LB (shoulder buttons).\n\n"
  L"Supported controllers: Xbox and other XInput pads; PS3 / PS4 / PS5 controllers (PS3 needs its driver), the Switch Pro "
  L"Controller, Joy-Cons (a pair or one), DirectInput pads and USB adapters for older pads. Buttons follow the Xbox layout by "
  L"position: the bottom one is A, the right one B; a PlayStation pad\u2019s touchpad click is Back.")
// the pad inputs, in keys.cpp's order
X(InA, L"A 键", L"A")
X(InB, L"B 键", L"B")
X(InX, L"X 键", L"X")
X(InY, L"Y 键", L"Y")
X(InBlack, L"黑键", L"Black")
X(InWhite, L"白键", L"White")
X(InLT, L"左扳机 LT", L"Left trigger")
X(InRT, L"右扳机 RT", L"Right trigger")
X(InStart, L"Start", L"Start")
X(InBack, L"Back", L"Back")
X(InLThumb, L"左摇杆按下", L"Left stick click")
X(InRThumb, L"右摇杆按下", L"Right stick click")
X(InDUp, L"十字键 上", L"D-pad up")
X(InDDown, L"十字键 下", L"D-pad down")
X(InDLeft, L"十字键 左", L"D-pad left")
X(InDRight, L"十字键 右", L"D-pad right")
X(InLUp, L"移动 上（左摇杆）", L"Move up (left stick)")
X(InLDown, L"移动 下", L"Move down")
X(InLLeft, L"移动 左", L"Move left")
X(InLRight, L"移动 右", L"Move right")
X(InRUp, L"视角 上（右摇杆）", L"Camera up (right stick)")
X(InRDown, L"视角 下", L"Camera down")
X(InRLeft, L"视角 左", L"Camera left")
X(InRRight, L"视角 右", L"Camera right")
X(HelpBackupCard,
  L"「立即备份」把本作的存档复制到启动器旁的 savedata_backups 文件夹，每份以日期时间命名（1 终极版和 2 终极版的存档在一起）。列表里是最近 3 份备份，「还原」用选中的那份替换现在的存档；"
  L"更早的备份在「打开备份文件夹」里。\n"
  L"\n"
  L"还原和导入都不会删除任何存档：被替换的存档会先移到一份新的备份里。游戏运行中不能备份、还原或导入。",
  L"“Back up now” copies this game's saves to the savedata_backups folder beside the launcher, named by date "
  L"and time (1 and 2 Ultimate's saves are together). The list shows the last 3; “Restore” replaces the saves "
  L"now in use with the chosen one; older ones are in the backup folder.\n"
  L"\n"
  L"Restoring and importing never delete a save: what is replaced is first moved into a new backup. Not while "
  L"a game runs.")
X(HelpDisplayMode,
  L"窗口：带边框的窗口，可拖动、改大小。\n全屏：独占屏幕，按桌面的分辨率与刷新率显示。\n无边框：铺满屏幕的无边框窗口。\n延迟（读手柄到画面上屏）：集显 60 Hz 屏上无边框约 30 ms 最低（显卡直接驱动这台显示器时，画面直接翻页，不经桌面合成），窗口约 46 ms，全屏约 30–61 ms（每次运行可能不同）；RTX 3060 + G-SYNC 上全屏约 17 ms 最低（屏幕随帧刷新），无边框约 28 ms。笔记本混合模式下用独显（画面由集显输出）时，窗口模式每秒可能有一两次轻微卡顿（跨显卡复制画面，实测 75 秒重复 226 次，无边框 30、全屏 13）：建议用无边框或全屏，或打开独显直连。\n游戏中按 Alt+Enter 依次切换：窗口 → 无边框 → 窗口 → 全屏 → 窗口 …，无边框和全屏之间总隔着窗口；每次切换，画面右下角会提示当前模式和下一次 Alt+Enter 会切到哪里。退出游戏时记住最后的模式，以及循环进行到哪一步。\n\n性能：模式本身几乎没有影响。但渲染分辨率选「跟随窗口」时，画面越大（全屏、无边框）要画的像素越多，越吃显卡。",
  L"Window: a framed window you can move and resize.\nFullscreen: takes over the screen at the desktop\u2019s resolution and refresh rate.\nBorderless: a borderless window over the whole screen.\nLatency (the pad read to the picture on the screen): on integrated graphics at 60 Hz borderless about 30 ms, the least (when the graphics card drives that screen its frames flip straight to it, not through the desktop compositor), a window about 46 ms, fullscreen about 30-61 ms (it may differ from run to run); on an RTX 3060 with G-SYNC fullscreen about 17 ms, the least (the screen refreshes as frames come), borderless about 28 ms. On a laptop in hybrid mode rendering on the dedicated GPU (the integrated one drives the panel), a window may hitch once or twice a second (the picture copied across GPUs: 226 pictures shown twice in 75 s measured, borderless 30, fullscreen 13): use borderless or fullscreen, or the laptop’s dedicated-GPU-only mode.\nIn the game, Alt+Enter goes round: window \u2192 borderless \u2192 window \u2192 fullscreen \u2192 window \u2026, always a window between borderless and fullscreen; each switch shows the mode and where the next Alt+Enter goes at the picture\u2019s bottom right. The game keeps the last mode, and where it is in the round, when it quits.\n\nPerformance: the mode itself costs next to nothing. With the render resolution at \u201CWindow size\u201D, a bigger picture (fullscreen, borderless) means more pixels to draw and more GPU time.")
X(HelpAspect,
  L"画面的形状：16:9 宽屏或 4:3。2 终极版、3 和沙滩排球自己支持宽屏，选 16:9 时左右看到的更多；1 终极版是 4:3 的游戏，选什么都按 4:3 显示，左右留黑边。下方「窗口大小」的选项会跟着改变。"
  L"\n"
  L"\n"
  L"性能：同样的渲染倍数下，16:9 的像素比 4:3 多三分之一。",
  L"The picture's shape: 16:9 widescreen or 4:3. 2 Ultimate, 3 and Xtreme support widescreen themselves and "
  L"show more at the sides at 16:9; 1 Ultimate is a 4:3 game and is shown so, with black at the sides, whatever "
  L"is chosen. The window sizes below follow it.\n"
  L"\n"
  L"Performance: at the same render scale 16:9 has a third more pixels than 4:3.")
X(HelpWindowSize,
  L"窗口模式下游戏画面的大小。「自动」选能放进桌面可用区域（不含任务栏）九成以内的最大尺寸；比可用区域大的尺寸不能选。全屏与无边框按屏幕大小显示，不使用这一项（下面「全屏分辨率」选「窗口大小」时除外）。\n\n性能：只有渲染分辨率选「跟随窗口」时，窗口越大越吃显卡；其他情况下窗口大小只影响最后的缩放，几乎没有代价。",
  L"The picture\u2019s size in window mode. \u201CAuto\u201D picks the largest within 90% of the desktop\u2019s usable area (without the taskbar); sizes larger than that area cannot be chosen. Fullscreen and borderless use the screen\u2019s size instead (unless \u201CFullscreen size\u201D below is \u201CWindow size\u201D).\n\nPerformance: only with the render resolution at \u201CWindow size\u201D does a bigger window cost more GPU time; otherwise the window size only changes the final scaling, which costs next to nothing.")
X(HelpBrightness,
  L"把整个画面按比例调亮或调暗。它在游戏自己的亮度设定之上再调整，1.00 为不调整；调得太高时，亮的地方会过曝变白。\n\n性能：没有影响，这一步每帧本来就会做。",
  L"Makes the whole picture brighter or darker in proportion. It applies on top of the game\u2019s own brightness setting; 1.00 changes nothing. Set too high, bright areas wash out to white.\n\nPerformance: none; this step runs every frame anyway.")
X(HelpGamma,
  L"主要调整中间调与暗部，纯黑与纯白基本不变，适合「暗处看不清」的情况。它在游戏自己的亮度设定之上再调整，1.00 为不调整。\n\n性能：没有影响，这一步每帧本来就会做。",
  L"Mostly lifts or lowers the mid-tones and shadows; pure black and white stay as they are. Good when dark areas are hard to see. It applies on top of the game\u2019s own brightness setting; 1.00 changes nothing.\n\nPerformance: none; this step runs every frame anyway.")
X(HelpResolution,
  L"游戏 3D 画面实际画出来的像素数，画好后再缩放到窗口或屏幕。倍数是相对 Xbox 原版的 720×480；「跟随窗口」按窗口的实际像素来画。倍数越高，边缘越锐利、细节越清楚。\n\n性能：这是最影响性能的一项，像素数随倍数的平方增加（2× 是原版的 4 倍像素，4× 是 16 倍）。集成显卡（Iris Xe）实测：3× 流畅；6× 在简单画面还行；10× 几乎每帧都卡。低配电脑建议 2×–3×，独立显卡可以选更高。",
  L"How many pixels the game\u2019s 3D picture is drawn with before it is scaled to the window or screen. The scale is relative to the Xbox\u2019s 720\u00D7480; \u201CWindow size\u201D draws at the window\u2019s own pixels. Higher is sharper.\n\nPerformance: the setting that matters most. Pixels grow with the square of the scale (2\u00D7 is 4 times the pixels, 4\u00D7 16 times). Measured on integrated graphics (Iris Xe): 3\u00D7 runs smoothly, 6\u00D7 is fine in simple scenes, 10\u00D7 stutters almost every frame. Low-end machines: 2\u00D7\u20133\u00D7; a dedicated card can go higher.")
X(HelpAntiAlias,
  L"让物体边缘的锯齿变平滑。\n"
  L"\n"
  L"FXAA（默认）：画面缩放到窗口之后按窗口大小做的一道柔化，几乎不耗性能。渲染画面达到窗口的 2 倍以上时，缩小本身就是超采样，FXAA 不再额外处理。\n"
  L"\n"
  L"MSAA 2×/4×/8×：多重采样，3D 画面的边缘在绘制时就每像素取多个采样，比 FXAA 清晰，不糊贴图。和低渲染倍数（1×–2×）搭配效果最好；3× 以上的渲染本身已经超采样，再开 MSAA 差别很小、"
  L"代价却随倍数变大，集成显卡上可能掉帧。",
  L"Smooths jagged edges.\n"
  L"\n"
  L"FXAA (the default): a filter at the window’s size after the picture is scaled to it, almost free. When "
  L"the 3D picture is at least twice the window’s size, the scaling down is supersampling by itself and FXAA "
  L"is not applied.\n"
  L"\n"
  L"MSAA 2×/4×/8×: multisampling: edges are drawn with several samples a pixel, sharper than FXAA and without "
  L"blurring textures. It suits a low render scale (1×–2×) best; from 3× the rendering is already supersampled,"
  L" so MSAA adds little, costs more the higher it goes, and may drop frames on an integrated GPU.")
X(HelpVSync,
  L"只在「独占全屏」下起作用：等显示器刷新时才换画面，防止画面横向撕裂。窗口和无边框全屏的画面由 Windows 桌面合成显示，本来就不会撕裂，这时这一项不起作用。\n"
  L"\n"
  L"关闭时延迟最低，仍会撕裂；在 60 Hz 一类的屏幕上，撕裂线被放在刷新的间隙或画面最上、最下的边缘，画面中间基本看不到。「全屏时用 60 Hz」在独占全屏下、「低延迟呈现」都要打开这一项才起作用。\n"
  L"\n"
  L"性能：几乎没有代价。",
  L"Works only in exclusive fullscreen: the picture changes only when the display refreshes, so it never "
  L"tears horizontally. In a window or borderless fullscreen Windows' desktop compositor shows the picture "
  L"and it never tears anyway; this setting does nothing there.\n"
  L"\n"
  L"Off gives the least lag and still tears; on a 60 Hz-class screen the tear is put between refreshes or "
  L"at the very top or bottom of the picture, hardly ever in the middle. \"60 Hz in fullscreen\" in exclusive "
  L"fullscreen, and \"Low-latency present\", work only with this on.\n"
  L"\n"
  L"Performance: almost no cost.")
X(HelpPerfHud,
  L"在游戏画面右上角显示：帧率、显卡与 CPU 的名称和使用率（CPU 另外列出游戏本身的占用）、内存、磁盘。\n\n性能：几乎没有影响。实测每帧只多 0.02 毫秒；读取这些数据在一个最低优先级的后台线程里，每秒一次，每次约 2–3 毫秒。",
  L"Shows in the game\u2019s top-right corner: frame rate, the graphics card and processor with their use (the processor also the game\u2019s own share), memory and disk.\n\nPerformance: next to none. Measured: 0.02 ms a frame; the figures are read on a lowest-priority thread once a second, about 2\u20133 ms each time.")
X(HelpGpuCard,
  L"选择游戏用哪张显卡（Windows「图形设置」里按程序指定的偏好）。列表只列出能选到的卡；默认是高性能那张。\n\n性能：独立显卡通常快很多，但在笔记本上更耗电、更热；集成显卡省电，但高渲染倍数时容易卡。",
  L"Which graphics card the game uses (Windows\u2019 per-program graphics preference). Only the cards that can be chosen are listed; the default is the high-performance one.\n\nPerformance: a dedicated card is usually much faster but uses more power and runs hotter on a laptop; integrated graphics saves power but stutters sooner at high render scales.")
X(SponsorTitle, L"请作者喝杯奶茶", L"Buy the author a milk tea")
X(SponsorText,
  L"《死或生》这四作，用的是三个不同年代的 Xbox 开发包，没法做好一作就套到另外三作上：每一作都要从拆解原版程序做起，"
  L"画面、声音、存档、双人操作，一处一处接到 PC 上；接通之后再一个模式、一个场地地走，水面画错了、灯光不见了、打到一半卡住了，"
  L"就回头一条指令一条指令地查原因。\n\n"
  L"它是免费的，以后也一直免费，赞不赞助都不影响你玩到的任何内容。如果它让你又能和朋友挤在一起打上一局，觉得值一杯奶茶，"
  L"扫下面任意一个码就好（微信、支付宝）。转账时请备注姓名或昵称，好让我知道这份心意来自谁。\n\n"
  L"不方便也完全没关系：玩得开心，遇到问题告诉我，一样是在帮它变得更好。",
  L"These four games were built with three different generations of the Xbox development kit, so getting one to run never gave the other "
  L"three for free. Each was taken apart from its original program, its graphics, sound, saves and two-player controls joined to the PC piece "
  L"by piece, then walked through mode by mode and stage by stage: water drawn wrong, a light missing, a match that froze, each "
  L"traced back instruction by instruction.\n\n"
  L"It is free and will stay free; nothing in it depends on a donation. If it got you and a friend side by side for another round and feels "
  L"worth a milk tea, either code below works (WeChat Pay, Alipay). Please put your name or nickname in the note, so I know who it came from.\n\n"
  L"If not, that is perfectly fine: enjoy the games, and tell me about anything that goes wrong. That helps just as much.")
X(SizeScreen, L"跟随屏幕", L"The screen")
X(TooLargeBorderless, L"超出屏幕：选无边框可铺满", L"Larger than the screen: borderless fills it")
X(SavesDoneNoneMoved, L"完成。原来没有存档，所以没有移走任何东西。", L"Done. There were no saves there, so nothing was moved.")
X(FsRes, L"全屏分辨率", L"Fullscreen size")
X(FsAtWindow, L"窗口大小", L"Window size")
X(FsResNote, L"配置较低时选它：画面按窗口大小输出再放大，更省显卡", L"For slow machines: shown at the window size, scaled up")
X(HelpFsRes,
  L"全屏与无边框时画面按多大的分辨率输出。\n「跟随屏幕」（默认）：按屏幕的分辨率输出，最清晰。\n「窗口大小」：按上面「窗口大小」选的尺寸输出（保持屏幕的比例，不会变形），再放大到整个屏幕，画面会软一些，但显卡要处理的像素少。无边框时由系统放大，全屏（独占）时由显卡在交给显示器前放大，都不切换显示器的分辨率。窗口大小不小于屏幕时没有区别。\n\n性能：给配置较低的电脑用。省下的是每帧最后几道全屏处理（伽马、抗锯齿、接缝填补）；「图形」页的渲染分辨率选「跟随窗口」时，3D 画面本身也按这个尺寸画，省得更多。屏幕越大（2K、4K）省得越多。想减轻显卡负担，先调低「图形」页的渲染分辨率，效果最明显。",
  L"The resolution the picture is shown at in fullscreen and borderless.\n\u201CThe screen\u201D (default): the screen\u2019s own, the sharpest.\n\u201CWindow size\u201D: the window size chosen above (kept at the screen\u2019s shape, so nothing is stretched), scaled up to the whole screen: a little softer, but fewer pixels for the graphics card. Borderless, Windows scales it; in (exclusive) fullscreen the graphics card scales it before the display shows it. The display\u2019s resolution is not changed. With a window size no smaller than the screen nothing changes.\n\nPerformance: for slow machines. It saves the last full-screen passes of each frame (gamma, anti-aliasing, seam fill); with the render resolution at \u201CWindow size\u201D on the Graphics page the 3D picture itself is drawn at this size too, saving more. The larger the screen (1440p, 4K), the more it saves. To lighten the load, lower the render resolution on the Graphics page first: that matters most.")
X(WindowFsRes,
  L"全屏与无边框也按这个大小输出，再放大到整个屏幕。",
  L"Fullscreen and borderless show the picture at this size too, scaled up to the screen.")
X(ConsoleCard, L"主机设置", L"Console")
X(SysLang, L"系统语言", L"System language")
X(SysLangNote,
  L"游戏按主机的系统语言选择文字；美版有英语和日语，欧、日、亚洲版死或生 3 还有德法西意，没有的语言用英语",
  L"Games take their text from the console's language: the US discs have English and Japanese, Dead or Alive 3's European, Japanese and Asian ones also German, French, Spanish and Italian; others fall back to English")
X(HelpConsole,
  L"系统语言：初代 Xbox 主机设置里的 Language。游戏启动时读它来选择文字。四作的美版有英语和日语；欧版、日版、亚洲版《死或生 3》还有德语、法语、西班牙语和意大利语（亚洲版没有日语）。游戏没有的语言用英语。\n"
  L"\n"
  L"声音：主机的模拟音频输出。单声道把所有声音混成一路；立体声为默认；杜比环绕（Dolby Surround）把后方声道编码进两路立体声，接支持 Pro Logic 的功放可以解出后置。\n"
  L"\n"
  L"数字输出：打开 Dolby Digital / DTS 后，游戏按 5.1 声道混音，移植版以 5.1 输出；音箱不足 6 声道时由 Windows 自动往下混。电脑只有一路输出，所以数字输出开启时「声音」一项不起作用。"
  L"\n"
  L"\n"
  L"下次开始游戏时生效。",
  L"Console language: the Language in the original Xbox's settings. Games read it at start to choose their "
  L"text. The US discs of the four have English and Japanese; Dead or Alive 3's European, Japanese and Asian discs also German, French, "
  L"Spanish and Italian (the Asian one no Japanese). A language a game lacks falls back to English.\n"
  L"\n"
  L"Sound: the console's analog output. Mono mixes everything into one channel; stereo is the default; Dolby "
  L"Surround matrixes the rear channels into the two (a Pro Logic receiver takes them back out).\n"
  L"\n"
  L"Digital output: with Dolby Digital or DTS on, games mix for 5.1 and the port sends 5.1 out; Windows folds "
  L"it for fewer speakers. The PC has one output, so with the digital output on, Sound has no effect.\n"
  L"\n"
  L"It takes effect the next time a game starts.")
X(AudioRow, L"声音", L"Sound")
X(AudioMono, L"单声道", L"Mono")
X(AudioStereo, L"立体声", L"Stereo")
X(AudioSurround, L"杜比环绕", L"Dolby Surround")
X(DigitalRow, L"数字输出", L"Digital output")
X(DigitalBoth, L"两者", L"Both")
X(AudioDigitalNote, L"数字输出开启时以 5.1 输出，此项不起作用", L"Digital output on: 5.1 out, this has no effect")
X(PresentEarly, L"低延迟呈现（实验性）", L"Low-latency present")
X(PresentEarlyNote,
  L"画面早一次刷新显示，延迟更低；程序按屏幕实测自动开关",
  L"A refresh sooner, less lag; on and off by what reaches the screen")
X(HelpPresentEarly,
  L"实验性，默认关闭。\n\n"
  L"游戏按主机的节奏每秒 60 帧：每帧开头读手柄，算好、画好，再等下一个节拍。画好的帧通常也要等到节拍那一刻才送去显示。"
  L"开启后，画好的帧赶得上节拍前的那次刷新就先送出，早一次刷新出现；游戏本身的节奏和速度完全不变。\n\n"
  L"程序从显卡的呈现统计知道每帧实际在哪次刷新上屏：自动学习要提前多少才赶得上（显卡越慢要越早）；赶不上的帧照常等节拍，"
  L"回落得越频繁，要连续赶得上越久才再提前；提前的帧如果并没有更早上屏，就自动停用一段时间再试。\n\n"
  L"各显示模式的边界（读手柄到画面上屏；集显 = Iris Xe 60 Hz 屏，RTX = RTX 3060 + G-SYNC）：\n"
  L"• 窗口：提前的帧约 46 → 31 ms，代价很小（每分钟约 2 帧）；提前的比例随场景变（集显 150 秒实测：第一分钟 91%，第二分钟 37%）。建议开。\n"
  L"• 窗口，屏幕保持 144 / 165 Hz：集显约 23 → 10–14 ms；RTX + G-SYNC 约 22 → 9 ms，但帧间隔没那么匀（±1 ms 内 78% → 68%）。\n"
  L"• 独占全屏 + 垂直同步（固定刷新）：Windows 每次呈现独占全屏的方式可能不同，不开低延迟时约 30、44 或 61 ms（同一台电脑不同次运行都见过）。"
  L"在慢的那几档，提前的帧约 44 → 30 ms；Windows 让独占全屏本来就快（约 30 ms）时、以及开着录屏 / 直播软件时，提前没有更早上屏，程序自动停用"
  L"（集显、RTX 3060 上都常见，150 秒里常常只有第一分钟在提前）。可以开，但别指望总有收益。\n"
  L"• 无边框全屏：集显上本来就是延迟最低的模式（约 30 ms，画面直接翻页，不经桌面合成），开启后赶上的帧约 14 ms，"
  L"但每次从等节拍回到提前要丢一帧，每分钟约 5 次，敏感的人能看出偶尔一下小顿。在意流畅就关，在意最后一点延迟再开。\n"
  L"• 开着 G-SYNC / FreeSync：独占全屏约 17 → 4–8 ms，无边框约 28 → 4–8 ms，帧间隔照样均匀（RTX 实测 ±1 ms 内 99.5% 以上）；"
  L"关掉「全屏时用 60 Hz」保留高刷时约 17 → 4 ms。程序启动后约 40 秒才能认出屏幕跟着画面刷新，之前不提前。建议开。\n"
  L"• 屏幕是 120 / 240 Hz：节拍后的第一次刷新只隔约 7 / 4 ms，作用很小或没有。\n\n"
  L"不起作用：独占全屏关掉垂直同步（节拍把撕裂线放在画面边缘，提前送出会让它回到画面中间）；"
  L"笔记本 Optimus 下用独显渲染、画面由集显输出时的窗口和无边框（拿不到呈现统计，漏帧无从得知）；Wine。",
  L"Experimental, off by default.\n\n"
  L"The game runs on the console's beat, 60 frames a second: each frame reads the pad at its start, is worked out and drawn, then waits for the next beat. "
  L"A finished frame usually waits for that beat too before it goes out. On, a finished frame that makes the refresh before its beat goes out at once and "
  L"shows a refresh sooner; the game's own timing and speed are exactly as before.\n\n"
  L"From the graphics card's present statistics the program knows at which refresh each frame reached the screen: it learns how early a frame must be "
  L"ready (the slower the card, the earlier); a frame that would miss waits for the beat as usual, and the more often frames fall back the longer they "
  L"must make it before going early again; when early frames reach the screen no sooner, it stops for a while and tries again later.\n\n"
  L"Each display mode's boundary (the pad read to the picture on the screen; iGPU = Iris Xe on a 60 Hz screen, RTX = RTX 3060 with G-SYNC):\n"
  L"\u2022 Window: frames sent early about 46 -> 31 ms at little cost (about 2 pictures a minute); how many go early depends on the scene (iGPU, "
  L"150 s: 91% in the first minute, 37% in the second). Worth turning on.\n"
  L"\u2022 Window with the screen kept at 144 / 165 Hz: iGPU about 23 -> 10-14 ms; RTX with G-SYNC about 22 -> 9 ms, but the frames come less "
  L"evenly (within +-1 ms 78% -> 68%).\n"
  L"\u2022 Exclusive fullscreen with V-Sync (a fixed refresh): Windows may present exclusive fullscreen differently from one run to the next, about "
  L"30, 44 or 61 ms with it off (all seen on one PC). In the slow ones, frames sent early about 44 -> 30 ms; when Windows makes exclusive fullscreen "
  L"fast anyway (about 30 ms), and with recording / streaming software running, early frames reach the screen no sooner and the program stops it "
  L"(common on the iGPU and the RTX 3060: in 150 s often only the first minute went early). Fine to turn on, but do not count on a gain.\n"
  L"\u2022 Borderless fullscreen: on the iGPU already the mode with the least lag (about 30 ms: its frames flip straight to the screen, not through "
  L"the desktop compositor); on, frames that make it take about 14 ms, but each return from waiting to early drops a picture, about 5 a minute: "
  L"sensitive eyes may see a brief hitch now and then. Keep it off for smoothness; on only for the last bit of lag.\n"
  L"\u2022 G-SYNC / FreeSync on: exclusive about 17 -> 4-8 ms, borderless about 28 -> 4-8 ms, the frames as even (RTX: over 99.5% within +-1 ms); "
  L"with \"60 Hz in fullscreen\" off (the high refresh kept) about 17 -> 4 ms. The program needs about 40 s after the start to tell that the "
  L"screen refreshes as frames come, and sends nothing early before. Worth turning on.\n"
  L"\u2022 A 120 / 240 Hz screen: the first refresh after the beat is only about 7 / 4 ms after it: little or no effect.\n\n"
  L"No effect: exclusive fullscreen without V-Sync (the beat keeps the tear at the picture's edges; an early frame would put it back in the middle); "
  L"a window or borderless on a laptop rendering on the dedicated GPU while the integrated one drives the panel (Optimus: no statistics, a missed "
  L"frame would go unseen); Wine.")
X(Exclusive60, L"全屏时用 60 Hz", L"60 Hz in fullscreen")
X(Exclusive60Note,
  L"144/165 Hz 屏全屏时切到 60 Hz，每帧一次刷新",
  L"Fullscreen on a 144 / 165 Hz screen switches it to 60 Hz, one refresh a frame")
X(HelpExclusive60,
  L"默认开启。在“无边框全屏”，以及打开了“垂直同步”的“独占全屏”时起作用；窗口模式不受影响（窗口不能单独改屏幕刷新率）。\n\n"
  L"游戏每秒 60 帧。屏幕是 144、165 Hz 这类不能被 60 整除的刷新率时，垂直同步只能对齐屏幕的刷新：在 165 Hz 上每帧停 3、3、3、2 次刷新交替，"
  L"也就是 18 ms 和 12 ms 来回变，画面一顿一顿的。开启后进入全屏时把屏幕换成同分辨率的 60 Hz（屏幕要支持），每帧显示一次。"
  L"无边框最小化或回到窗口时换回原来的刷新率，再显示时又换成 60 Hz；游戏退出时也会换回。\n\n"
  L"60、120、240 Hz 的屏幕不用切换：从 2.3 起游戏时钟对齐这类屏幕的刷新（每 1、2、4 次刷新一帧），每帧显示的刷新次数相同，"
  L"不再有以前那种大约每 17 秒多显示一帧的情况。\n\n"
  L"代价：进出全屏（包括独占全屏的 Alt+Tab、无边框的最小化）要切换显示模式，会多黑约 1.5 秒；无边框时 Alt+Tab 到别的程序，桌面也是 60 Hz；"
  L"画面要等 60 Hz 的刷新才显示，比 165 Hz 时稍晚几毫秒。\n\n"
  L"关闭则沿用桌面的刷新率。开着 G-SYNC / FreeSync 时屏幕跟着画面刷新，程序把每帧送出的时刻对齐到节拍后的同一位置（多约 5 ms 延迟），"
  L"比固定高刷均匀，但最均匀的仍是切到 60 Hz。",
  L"On by default. It applies to borderless fullscreen, and to exclusive fullscreen with V-Sync on; a window is not affected (a window "
  L"cannot change the screen's refresh rate for itself).\n\n"
  L"The game makes 60 frames a second. On a screen 60 does not divide, such as 144 or 165 Hz, V-Sync can only line them up with the "
  L"screen's refreshes: at 165 Hz each frame stays for 3, 3, 3, 2 refreshes in turn, 18 ms and 12 ms back and forth, and the picture "
  L"judders. On, entering fullscreen switches the screen to 60 Hz at the same size (if the screen has it): each frame is shown once. "
  L"Borderless switches back when minimised or back in a window, and to 60 Hz again when shown; the game's exit switches back too.\n\n"
  L"60, 120 and 240 Hz screens are not switched: since 2.3 the game's clock lines up with their refreshes (a frame every 1, 2 or 4), "
  L"every frame stays for the same number of refreshes, and the old extra refresh about every 17 s is gone.\n\n"
  L"Costs: entering or leaving fullscreen (Alt+Tab in exclusive, minimising in borderless) changes the display mode, about 1.5 s more "
  L"of black screen; Alt+Tab away from borderless leaves the desktop at 60 Hz; "
  L"a picture waits for a 60 Hz refresh, a few ms later than at 165 Hz.\n\n"
  L"Off keeps the desktop's refresh rate. With G-SYNC / FreeSync the screen then refreshes with the picture, and the program sends "
  L"every frame out at the same time after its beat (about 5 ms more lag): more even than a fixed high refresh, though 60 Hz is the most even.")
X(SpaceUnknown,
  L"将安装到下方的游戏安装路径 · 需要 %.1f GB · 可用空间未知",
  L"Installs to the game folder below · %.1f GB needed · free space unknown")
X(TabDoa1, L"DOA1U", L"DOA1U")
X(TabDoa2, L"DOA2U", L"DOA2U")
X(TabDoa3, L"DOA3", L"DOA3")
X(TabDoax, L"DOAX", L"DOAX")
X(NameDoa1, L"死或生 1 终极版", L"DEAD OR ALIVE 1 ULTIMATE")
X(NameDoa2, L"死或生 2 终极版", L"DEAD OR ALIVE 2 ULTIMATE")
X(NameDoa3, L"死或生 3", L"DEAD OR ALIVE 3")
X(NameDoax, L"死或生 沙滩排球", L"DOA XTREME BEACH VOLLEYBALL")
X(SubDoa1, L"PC 原生移植 · 初代的终极版，4:3 画面", L"Native PC port · the first game, remastered; a 4:3 picture")
X(SubDoa2, L"PC 原生移植 · 本地对战，每个手柄一位玩家", L"Native PC port · local versus, a controller for each player")
X(SubDoa3, L"PC 原生移植 · 单人与双打，13 个场地", L"Native PC port · single and tag battles over 13 stages")
X(SubDoax, L"PC 原生移植 · 沙滩排球与岛上假期", L"Native PC port · beach volleyball and a holiday on the island")
X(ImageOther,
  L"这是另一作的镜像：已切换到那一作，装到它自己的文件夹。",
  L"This image is another game's: the launcher changed to that game, to install it into its own folder.")
X(ImageUnknown,
  L"是 Xbox 镜像，但不是支持的版本：支持美版零售原版光盘和《死或生 3》欧、日、亚洲版（其他版本、改过的镜像都不行）",
  L"An Xbox image, but not a supported one: the original US retail discs and Dead or Alive 3's European, Japanese and Asian ones are (not other versions or modified images)")
X(GameCheckedUltimate, L"已核对：死或生 终极版（1 与 2 都能玩）", L"Checked: Dead or Alive Ultimate (both 1 and 2)")
X(GameCheckedDoa3, L"已核对：死或生 3（美版）", L"Checked: Dead or Alive 3 (US)")
X(GameCheckedDoa3Eu, L"已核对：死或生 3（欧版，存档单独存放）", L"Checked: Dead or Alive 3 (Europe; its saves are its own)")
X(GameCheckedDoa3Jp,
  L"已核对：死或生 3（日版，和美版共用存档）",
  L"Checked: Dead or Alive 3 (Japan; saves shared with the US disc)")
X(GameCheckedDoa3As, L"已核对：死或生 3（亚洲版，和美版共用存档）", L"Checked: Dead or Alive 3 (Asia; saves shared with the US disc)")
X(GameCheckedXtreme, L"已核对：死或生 沙滩排球（美版）", L"Checked: Dead or Alive Xtreme Beach Volleyball (US)")
X(AllGames, L"四作一览", L"The four games")
X(StateInstalled, L"已安装", L"Installed")
X(AspectNote,
  L"1 终极版是 4:3 的游戏，这里选什么都按 4:3 显示",
  L"1 Ultimate is a 4:3 game and shown so whatever is chosen here")
X(LangDefault, L"默认", L"default")
X(TabPlayer1, L"1P 键盘", L"1P keys")
X(TabPlayer2, L"2P 键盘", L"2P keys")
X(PortsCard, L"手柄分配", L"Controller ports")
X(PortsEach, L"每个手柄一位玩家", L"A player each")
X(PortsOne, L"都控制玩家 1", L"All are player 1")
X(ImportCard, L"从别处导入存档", L"Import saves")
X(ImportNote,
  L"选一个放着本作存档的文件夹：以前的 savedata，或 Xbox 硬盘里解出的文件夹。",
  L"Choose a folder with this game's saves: an earlier savedata folder, or one taken from an Xbox hard disk.")
X(ImportNone, L"这个文件夹里没有本作的存档。", L"There are no saves of this game in that folder.")
X(AboutNgLabel, L"忍者龙剑传", L"Ninja Gaiden")
X(HelpImportCard,
  L"把另一个文件夹里本作的存档拿来用。可以选：以前用过的 savedata 文件夹，或里面有 UDATA 的文件夹。只导入左上角选中的这一作（1 终极版和 2 终极版一起）。\n"
  L"\n"
  L"从实机或 xemu 取出的存档可以复制进来，但游戏会用主机的密钥检查存档，别的主机做的存档可能会显示损坏。",
  L"Takes this game's saves from another folder: an earlier savedata folder, or a folder with UDATA in it."
  L" Only the game chosen at the top left (1 and 2 Ultimate together).\n"
  L"\n"
  L"Saves taken from a console or from xemu can be copied in, but the games check them with the console's "
  L"key: saves made on another console may show as damaged.")
X(HelpPorts,
  L"下面列出现在接着的手柄和它们是几 P，按一下手柄上的键，对应的那一行会亮。\n\n"
  L"怎么分：Xbox 类手柄在前，PS、Switch 和其他手柄在后，依次是 1P、2P、3P、4P。游戏中途接上的手柄拿空着的最小号码；拔掉的位置空出来，其他人不变，再插回来会补上。\n\n"
  L"「交换 1P / 2P」：第一个手柄当 2P，第二个当 1P。只有一个手柄时，它就是 2P，1P 用键盘。\n\n"
  L"「都控制玩家 1」：所有手柄都按玩家 1 的按钮。\n\n"
  L"键盘的两位玩家（1P 和 2P）始终有效，不受这里影响，所以一个手柄加键盘也能两个人玩。",
  L"Below are the controllers connected now and whose they are; press a button and its line lights up.\n\n"
  L"The rule: Xbox-type controllers first, then PlayStation, Switch and others, as players 1, 2, 3 and 4. One plugged in during a game takes the lowest free number; "
  L"unplugged, its place is free and the others stay, and plugged in again it fills it.\n\n"
  L"“Swap 1P / 2P”: the first controller is player 2, the second player 1. A single controller is then player 2, with player 1 on the keyboard.\n\n"
  L"“All are player 1”: every controller presses player 1’s buttons.\n\n"
  L"The keyboard’s two players are always there, whatever is chosen, so one controller and the keyboard are enough for two.")
X(TabPad, L"%dP 手柄", L"%dP pad")
X(PadHintOff,
  L"下面选了「都控制玩家 1」，玩家 %d 的手柄设置现在不起作用。",
  L"“All are player 1” is chosen below: player %d\u2019s controller settings have no effect now.")
X(PadSwap, L"交换 1P / 2P", L"Swap 1P / 2P")
X(PadSwapped, L"已交换（点一下换回）", L"Swapped (click: back)")
X(PadsNone,
  L"没有接手柄。接上后会显示在这里，按键时会亮。",
  L"No controller connected. One plugged in shows here and lights up when pressed.")
X(PadXbox, L"Xbox 手柄", L"Xbox controller")
X(PadExtra, L"超过四个，不用", L"more than four: not used")
X(PadTry, L"按一下试试", L"press a button")
X(PadStick, L"摇杆", L"stick")
X(AboutSourceLabel, L"源码与下载", L"Source, releases")
X(FixedClock, L"固定游戏时钟", L"Fixed game clock")
X(FixedClockNote,
  L"固定为主机的 59.94 Hz，不对准屏幕。建议关；开着时 60 Hz 屏约每 17 秒多显示一帧。下次启动生效。",
  L"The console\u2019s fixed 59.94 Hz, not lined up with the screen. Best off; on, a 60 Hz screen repeats a frame every ~17 s. Next start.")
X(CpuMode, L"CPU 核心分配", L"CPU cores")
X(CpuSingle, L"单核（默认）", L"One core (default)")
X(CpuAuto, L"自动分配（实验性）", L"Automatic (experimental)")
X(CpuNote,
  L"单核最接近 Xbox，也最稳定。自动分配让游戏线程分到多个性能核上，但游戏的主要计算集中在一个线程，不会更快，也可能出现原版没有的问题；遇到异常请改回单核。下次启动游戏时生效。",
  L"One core is closest to the Xbox and the most stable. Automatic spreads the game\u2019s threads over the performance cores, but most of its work is on one thread: no faster, and it may bring problems the console never had; if so, switch back. Applies from the next start.")
X(ShadowQuality, L"阴影质量", L"Shadow quality")
X(ShadowLow, L"低", L"Low")
X(ShadowMid, L"中", L"Medium")
X(ShadowHigh, L"高", L"High")
X(ShadowUltra, L"极高", L"Ultra")
X(ShadowDefault, L"默认", L"default")
X(ShadowNote,
  L"阴影贴图的大小，以 Xbox 原版为 1×。四作里只有沙滩排球用到。",
  L"The shadow map\u2019s size, the Xbox\u2019s being 1\u00D7. Of the four games only Xtreme Beach Volleyball uses one.")
X(ShadowSoft, L"影子柔化", L"Soft shadows")
X(SeamFill, L"填补模型接缝", L"Fill model seams")
X(EffectsNative, L"特效保持原始分辨率", L"Effects at Xbox size")
X(CompileBudget, L"编译预算（实验性）", L"Compile budget (experimental)")
X(CompileBudgetNote,
  L"未收录的着色器改到后台编译，期间可能短暂缺画面",
  L"shaders not made ahead compile in the background; things may be missing briefly")
X(HelpShadowQuality,
  L"阴影贴图的大小。四作里只有《死或生 沙滩排球》用阴影贴图画角色在沙滩上的影子，其他三作不用，这一项对它们没有作用。\n\n低 = Xbox 原版大小，影子边缘较粗；中（默认）为 4 倍，高、极高再细一些。\n\n性能：影响很小（在忍者龙剑传上实测，差别在测量误差之内）。",
  L"The shadow map\u2019s size. Of the four games only Dead or Alive Xtreme Beach Volleyball draws one (the characters\u2019 shadows on the sand); for the other three this setting does nothing.\n\nLow is the Xbox\u2019s size, with coarser edges; Medium (the default) is 4 times it, High and Ultra finer still.\n\nPerformance: very little (measured on Ninja Gaiden: within the measurement\u2019s noise).")
X(HelpShadowSoft,
  L"影子的边缘按原机显卡的方式柔化：在阴影贴图上取周围 2×2 个点分别比较再混合（PCF），边缘是柔和的渐变而不是硬边。四作里只对沙滩排球有作用。关闭后只比较一次，边缘硬朗。\n\n性能：影响很小。下次开始游戏时生效。",
  L"Shadow edges softened as the console\u2019s graphics chip does it: 2\u00D72 points of the shadow map compared and blended (PCF), a soft gradient rather than a hard edge. Of the four games it only acts in Xtreme Beach Volleyball. Off: one comparison, hard edges.\n\nPerformance: very little. Applies from the next start.")
X(HelpSeamFill,
  L"把模型拼接处在高渲染倍数下露出的细小裂缝补起来（由周围的颜色填上）。默认关闭；只有看到明显的接缝时才开（MSAA 开启时无效）。渲染画面达到窗口的 3 倍以上时，裂缝缩小后会被平均掉，这一项自动不做。\n\n性能：影响很小。",
  L"Fills the hairline cracks that open between model pieces at high render scales (with the colours around them). Off by default; switch it on only if you see seams (no effect with MSAA). From 3 frame pixels a screen pixel up the cracks average away and it does nothing.\n\nPerformance: very little.")
X(HelpEffectsNative,
  L"光晕、模糊这类特效原本画在比画面小得多的缓冲区里（《死或生 2 终极版》的光晕就是）。默认（关）把它们和画面一起放大并平滑；打开则保持 Xbox 原来的大小，光晕更柔、颗粒更粗，更接近原版主机。\n\n性能：影响很小，打开反而稍省。",
  L"Glow and blur effects are drawn into buffers far smaller than the picture (2 Ultimate\u2019s glow is). Off (the default) scales them with the picture and smooths them; on keeps the Xbox\u2019s size: softer, grainier glow, closer to the console.\n\nPerformance: very little; on is a little cheaper.")
X(HelpCompileBudget,
  L"实验性功能，默认关闭。\n\n游戏第一次用到某个着色器时要先编译，每个 2–40 ms。发布包附带的预备资料已经包含四作录过的场景（docs/08），这些地方不会现编；没录到的地方第一次进去可能卡一下。\n\n打开后，每帧当场编译最多用 4 ms，超出的放到后台线程编译，编好之前用到它的东西先不画：卡顿变短，代价是可能有几帧缺东西。",
  L"Experimental, off by default.\n\nA shader is compiled the first time the game uses it, 2\u201340 ms each. The package\u2019s files made ahead hold the scenes recorded in the four games, which are not compiled then; a place not recorded may stutter on a first visit.\n\nOn: at most 4 ms a frame compiled at once, the rest on background threads, and what needs them is not drawn until they are ready: shorter stutters, at the price of a few frames with things missing.")
// the Online page
X(ResetOnline,
  L"联网恢复为关闭，DNS 恢复为 Insignia 公网 DNS。本机主机、账号和选好的 xemu 文件不受影响。",
  L"Online goes back to off and DNS to Insignia’s public DNS. The console, its accounts and the chosen xemu files stay.")
X(DashNoDns, L"仪表盘没打开：", L"Dashboard not opened: ")
X(VoiceSwitch, L"语音聊天", L"Voice chat")
X(VoiceNote,
  L"电脑的麦克风和扬声器当 Xbox 耳机用，联网对战时和对手说话。没有麦克风时游戏当作没插耳机。",
  L"The PC’s microphone and speakers as the Xbox headset, to talk with opponents online. Without a microphone the game sees no headset.")
X(VoiceMicRow, L"麦克风", L"Microphone")
X(VoiceOutRow, L"语音输出", L"Voice output")
X(VoiceDefaultDev, L"Windows 默认（通信设备）", L"Windows default (communications)")
X(UpnpRow, L"自动开端口（UPnP）", L"Open the port (UPnP)")
X(UpnpNote,
  L"联网时请路由器把 Xbox Live 端口转到这台电脑，异地对手更容易连进来。路由器不支持时没有影响。",
  L"Asks the router to forward Xbox Live’s port here while online, so opponents elsewhere reach you; harmless without UPnP.")
X(AskRebuildTitle, L"重建主机", L"Rebuild the console")
X(ChooseFile, L"选择文件…", L"Choose file…")
X(DashFilter,
  L"Xbox 硬盘镜像（含仪表盘，如 xbox_hdd.qcow2），或从 Xbox 拷出的 C 盘里的 xboxdash.xbe",
  L"Xbox hard disk image with the dashboard (e.g. xbox_hdd.qcow2), or xboxdash.xbe in a copy of an Xbox\u2019s C:")
X(DashMissing,
  L"选的镜像或文件夹里\u6ca1\u6709\u79fb\u690d\u7248\u80fd\u7528\u7684\u4eea\u8868\u76d8（要 C:\\xodash 里的 5971 版 xonlinedash.xbe；拷出的 C 盘要有 xodash、fonts 和 xboxdash.xbe）",
  L"No dashboard the port can run there (it needs C:\\xodash with xonlinedash.xbe 5971; a copy of C: needs xodash, fonts and xboxdash.xbe)")
X(DashNoMachine,
  L"仪表盘的联网测试没有通过，本机主机还不能联网：在仪表盘 NETWORK SETUP 里再测一次；开着代理的 TUN 时，DNS 改用「本地 InsigniaDNS.exe」或关掉 TUN（DNS 旁的「?」）",
  L"The dashboard’s network test did not get through, so the console cannot go online yet: test again in NETWORK SETUP; with a proxy’s TUN on, use “Local InsigniaDNS.exe” or turn TUN off (the “?” by DNS)")
X(DashRunning,
  L"\u4eea\u8868\u76d8\u6b63\u5728\u8fd0\u884c\uff1a\u505a\u5b8c\u540e BACK \u9000\u51fa\uff0c\u6216\u5173\u6389\u5b83\u7684\u7a97\u53e3",
  L"The dashboard is running: when done, BACK out of it or close its window")
X(DnsAddr, L"InsigniaDNS.exe 地址", L"InsigniaDNS.exe address")
X(DnsAddrBad, L"地址格式不对，例如 192.168.1.10", L"Not an address, e.g. 192.168.1.10")
X(DnsAddrHint, L"点这里填地址", L"Click to enter")
X(DnsAuto, L"自动  ", L"Automatic  ")
X(DnsByConsole, L"本地 InsigniaDNS.exe", L"Local InsigniaDNS.exe")
X(DnsCard, L"DNS", L"DNS")
X(DnsConsole, L"当前 DNS", L"DNS in use")
X(DnsConsoleNote,
  L"开着代理 TUN 时用：查询转给下面这台运行 InsigniaDNS.exe 的电脑。",
  L"With a proxy’s TUN on: lookups go to the PC below, running the InsigniaDNS.exe program.")
X(DnsFallback,
  L"（还没填 InsigniaDNS.exe 地址，先用 Insignia 公网 DNS）",
  L" (no InsigniaDNS.exe address yet: Insignia’s public DNS for now)")
X(DnsFind, L"找本机", L"This PC")
X(DnsFindNone, L"找不到本机的网络地址", L"No network address found for this PC")
X(DnsFound, L"✓ 找到本机正在运行的 InsigniaDNS.exe", L"✓ InsigniaDNS.exe is running on this PC")
X(DnsFoundNoListener,
  L"本机没有在运行的 InsigniaDNS.exe，先填了本机地址：记得打开它",
  L"No InsigniaDNS.exe running here; this PC’s address is filled in: start it")
X(DnsInsignia, L"Insignia 公网 DNS", L"Insignia public DNS")
X(DnsInsigniaNote,
  L"推荐：Insignia 架在网上的服务器，不用装任何程序。",
  L"Recommended: Insignia’s server on the internet; nothing to run.")
X(DnsInsigniaOwn, L"（Insignia 公网 DNS）", L" (Insignia’s public DNS)")
X(DnsLegacy, L"（xemu 主机设定里的）", L" (from the console’s setting in xemu)")
X(DnsManual, L"手动  ", L"Manual  ")
X(DnsMode, L"查询方式", L"Lookups")
X(DnsPc, L"（本地 InsigniaDNS.exe）", L" (local InsigniaDNS.exe)")
X(InsigniaFilter,
  L"Insignia 注册程序（Insignia-Setup.iso 或其中的 default.xbe）",
  L"Insignia Setup Assistant (Insignia-Setup.iso or its default.xbe)")
X(InsigniaSite, L"Insignia 官网", L"Insignia website")
X(LoginCard, L"登录", L"Signing in")
X(NetCheck, L"检查网络", L"Check network")
X(NetChecking, L"正在检查…", L"Checking…")
X(NetFake,
  L"DNS 被代理的 TUN 截走（回答 %s）：办法见 DNS 旁的「?」",
  L"A proxy’s TUN captures DNS (answer %s): see the “?” by DNS")
X(NetNoAddr, L"DNS 有回答，但没有 AS.XBOXLIVE.COM 的地址", L"DNS answered without an address for AS.XBOXLIVE.COM")
X(NetOk, L"✓ DNS 正常：AS.XBOXLIVE.COM → ", L"✓ DNS works: AS.XBOXLIVE.COM → ")
X(NetSilent, L"%s 没有回应：检查网络", L"%s does not answer: check the network")
X(NetSilentPc,
  L"%s 没有回应：那台电脑上 InsigniaDNS.exe 开着吗？",
  L"%s does not answer: is InsigniaDNS.exe running on that PC?")
X(NewConsole, L"新建主机", L"New console")
X(NewConsoleFailed, L"新建失败：", L"Could not make it: ")
X(NotSetupAssistant,
  L"这不是 Insignia 注册程序：请从 Insignia 官网下载 Insignia-Setup.iso",
  L"That is not the Insignia Setup Assistant: get Insignia-Setup.iso from Insignia\u2019s website")
X(OnlineAccountsRow, L"本机账号", L"Accounts")
X(OnlineAllHere, L"✓ 账号都已在本机", L"✓ All its accounts are here")
X(OnlineCheckFailed, L"检查不了（找不到游戏程序？）", L"Cannot check (is the game program missing?)")
X(OnlineDamaged, L"校验不过、没有导入：", L"Did not check out, not imported: ")
X(OnlineEeprom, L"xemu EEPROM", L"xemu EEPROM")
X(OnlineEepromBad, L"EEPROM 无效（不是 Xbox 的 EEPROM 文件？）", L"The EEPROM is not valid (not an Xbox EEPROM file?)")
X(OnlineEepromUnreadable, L"读不到 EEPROM 文件", L"Cannot read the EEPROM file")
X(OnlineExists, L"已有：", L"Already here: ")
X(OnlineFilesNone,
  L"导入用：选 xemu 里注册过 Insignia 的 EEPROM 和硬盘镜像",
  L"To import: the EEPROM and hard disk registered in xemu")
X(OnlineFilter, L"Xbox 文件", L"Xbox files")
X(OnlineFull, L"没有空位（最多 8 个账号）：", L"No free slot (8 accounts at most): ")
X(OnlineHdd, L"xemu 硬盘镜像", L"xemu hard disk")
X(OnlineHddBad, L"读不了硬盘镜像：", L"Cannot read the hard disk image: ")
X(OnlineImport, L"从 xemu 导入", L"Import")
X(OnlineImportFailed, L"导入失败：", L"Import failed: ")
X(OnlineImportable, L"：", L": ")
X(OnlineImported, L"导入了：", L"Imported: ")
X(OnlineLocal, L"本机主机", L"This console")
X(OnlineLocalNotReg, L"还不能联网：按「注册步骤」先注册", L"Not ready to play online yet: register first (How to register)")
X(OnlineLocalOk, L"✓ 可以联网", L"✓ Ready to play online")
X(OnlineLocalRegistered, L"主机已注册。下一步：在仪表盘里做联网测试", L"Registered. Next: the connection test in the dashboard")
X(OnlineLocalWillImport,
  L"开始游戏时会自动从下面选好的 xemu 文件导入以前的主机；也可以现在按「从 xemu 导入」",
  L"Your earlier console is imported from the xemu files below when the game starts; or press Import now")
X(OnlineNoGamertag,
  L"还没有玩家代号：在「Xbox Live 仪表盘」里选 NEW ACCOUNT 新建",
  L"No gamertag yet: make one with NEW ACCOUNT in the Xbox Live dashboard")
X(OnlineNotRegistered,
  L"这台 xemu 主机没联网注册过，没有可导入的账号",
  L"This xemu console was never registered to play online: nothing to import")
X(OnlineNothing, L"没有要导入的账号", L"Nothing to import")
X(OnlineOtherConsole, L"（会转到本机主机）", L" (moved onto this console)")
X(OnlineStatus, L"可导入的账号", L"To import")
X(OnlineSwitch, L"联网", L"Online")
X(OnlineXemu,
  L"xemu 正在运行：开始游戏前请关掉它（同一台主机不能同时登录两次）",
  L"xemu is running: close it before playing (one console cannot sign in twice)")
X(OnlineXemuCard,
  L"从 xemu 导入（以前在 xemu 里联网玩过才需要）",
  L"Import from xemu (only if you played online in xemu before)")
X(OnlineXemuOk, L"✓ 可以导入", L"✓ Can be imported")
X(OnlineXemuOptional, L"导入账号时才用到；不选也能用本机账号联网。", L"Only for importing accounts; not needed to play online.")
X(OpenDashboard, L"Xbox Live \u4eea\u8868\u76d8", L"Xbox Live")
X(RebuildConsole, L"重建主机", L"Rebuild")
X(RegisterConsole, L"注册主机", L"Register")
X(RegisterRunning,
  L"注册程序正在运行：在它的窗口里选「Register Xbox」，完成后选「Quit」关掉它",
  L"The Setup Assistant is running: choose Register Xbox in its window, then Quit")
X(RegisterSteps, L"注册步骤", L"How to register")
X(RegisterTitle, L"注册 Insignia（只需一次）", L"Registering with Insignia (once)")
X(HelpDns,
  L"游戏登录前要先用 DNS 查到 Insignia 服务器的地址。下面两个名字很像，但不是一回事：\n· Insignia 公网 DNS：Insignia 架在网上的 DNS 服务器（46.101.64.175），什么都不用装。\n· 本地 InsigniaDNS.exe：从 Insignia 下载、在你电脑上运行的小程序，在这台电脑的局域网地址（如 192.168.x.x）上回答查询，127.0.0.1 不行。\n\n查询方式选「Insignia 公网 DNS」（推荐）：所有查询都转给它，不用开 InsigniaDNS.exe，也不管 xemu 里怎么设定。\n\n选「本地 InsigniaDNS.exe」：所有查询转给一台运行它的电脑，地址在这里填（「找本机」自动找）；换了电脑或网络只要改这里。\n\n开着代理（Clash 等）的 TUN 时，公网 DNS 会被截走（「检查网络」答出 198.18.x.x / 198.19.x.x）。办法：先关 TUN，启动 InsigniaDNS.exe，再开 TUN，然后选「本地 InsigniaDNS.exe」。或者直接关掉 TUN。\n\n联网对战时 TUN 还会让加入房间失败（游戏的连接被分到不同线路，对手和 Insignia 看到的不是同一个地址）：对战时请关掉 TUN，或在代理规则里让游戏程序直连。",
  L"Before signing in the game looks up Insignia’s servers through DNS. Two things have nearly the same name:\n· Insignia’s public DNS: Insignia’s DNS server on the internet (46.101.64.175); nothing to install.\n· Local InsigniaDNS.exe: a small program from Insignia running on your PC; it answers on that PC’s LAN address (such as 192.168.x.x), not on 127.0.0.1.\n\n“Insignia public DNS” (recommended): every lookup goes to it, with no InsigniaDNS.exe and whatever xemu was set to.\n\n“Local InsigniaDNS.exe”: every lookup goes to a PC running it, at the address entered here (“This PC” finds it); on another PC or network, change it here.\n\nWith a proxy’s (Clash etc.) TUN on, public DNS is captured (Check network answers 198.18.x.x / 198.19.x.x). Turn TUN off, start InsigniaDNS.exe, turn TUN back on, then choose “Local InsigniaDNS.exe”. Or just turn TUN off.\n\nIn online fights TUN also makes joining a match fail (the game’s connections go out different ways, so the opponent and Insignia see different addresses): turn TUN off for fights, or let the game programs go direct in the proxy’s rules.")
X(OnlineCard, L"联网（Insignia）", L"Online (Insignia)")
X(AskNewConsoleTitle, L"新建一台主机？", L"Make a new console?")
X(AskNewConsole,
  L"移植版会生成一台新的 Xbox 主机（新的序列号和密钥），保存在存档目录里。接着用 Insignia 注册程序注册它（「注册主机」），再建玩家代号。\n\n在《忍者龙剑传 黑之章》移植版或 xemu 里联网玩过的话，直接「从黑之章导入」或「从 xemu 导入」更省事，不用新建。",
  L"The port makes a new Xbox console (a new serial number and keys) in the save folder. Then register it with the Insignia Setup Assistant (Register) and make a gamertag.\n\nPlayed online in the Ninja Gaiden Black port or in xemu before? Importing from it is simpler, with no new console.")
X(AskRebuild,
  L"本机主机的文件坏了或不配套，没法再用。\n\n重建会把旧文件改名为 .old 留在存档文件夹里，再新建一台主机。新主机要重新注册（「注册主机」和仪表盘的联网测试），以前的玩家代号要在仪表盘里按 Insignia 官网的说明找回。\n\n以前在 xemu 里联网玩过的，用下面的「从 xemu 导入」更简单，不用重建。",
  L"This console\u2019s files are damaged or do not match and cannot be used.\n\nRebuild renames the old files to .old in the save folder and makes a new console. It has to be registered again (Register, then the dashboard\u2019s connection test); earlier gamertags are recovered in the dashboard as Insignia\u2019s website explains.\n\nPlayed online in xemu before? Import from xemu below is simpler, with no rebuild.")
X(OnlineLocalNone, L"还没有：点「新建主机」，或从黑之章、xemu 导入", L"None yet: New console, or import (Black, xemu)")
X(OnlineLocalBad,
  L"存档目录里的主机文件损坏或不配套：重新导入，或按「重建主机」",
  L"The console files in the save folder are damaged or do not match: import again, or Rebuild")
X(OnlineLocalOther,
  L"存档目录里的账号属于另一台主机：重新导入，或按「重建主机」",
  L"The accounts in the save folder are another console\u2019s: import again, or Rebuild")
X(NgImport, L"从黑之章导入", L"From Black")
X(AskNgImportTitle, L"从黑之章导入主机？", L"Import the console from Ninja Gaiden Black?")
X(AskNgImport,
  L"选《忍者龙剑传 黑之章》移植版的文件夹（或它的 savedata 存档文件夹）。那里注册过 Insignia 的主机和账号会复制到这里的存档目录，Xbox Live 仪表盘也一起复制（这里还没有时）。黑之章那边的文件不会改动。\n\n复制后两边是同一台主机：不要同时在黑之章和死或生里联网，否则会被 Insignia 互相挤下线。",
  L"Choose the Ninja Gaiden Black port\u2019s folder (or its savedata folder). The console and accounts registered there with Insignia are copied into this save folder, and the Xbox Live dashboard too when there is none here. Nothing there is changed.\n\nBoth are then the same console: do not play online in Ninja Gaiden Black and Dead or Alive at the same time, or Insignia signs one out.")
X(NgImportNone,
  L"那个文件夹里没有黑之章的主机（找不到 online_eeprom.bin 和 online_accounts.bin）",
  L"No Ninja Gaiden Black console there (no online_eeprom.bin and online_accounts.bin)")
X(NgImportFailed, L"复制失败：存档目录写不进去", L"Could not copy: the save folder cannot be written")
X(LoginHow,
  L"进游戏后选「DOA ONLINE」（2 代在 MODE SELECT 里，1 代在标题菜单），再选自己的玩家代号。只有 1、2 Ultimate 能联网，《死或生 3》《沙滩排球》原版就没有。",
  L"In the game: DOA ONLINE (2 Ultimate: in MODE SELECT; 1 Ultimate: on the title menu) \u2192 your gamertag. Only 1 and 2 Ultimate play online; Dead or Alive 3 and Xtreme never did.")
X(TuRow, L"游戏更新", L"Title update")
X(TuCard, L"游戏更新（可选）", L"Title update (optional)")
X(TuSource, L"更新包", L"Update")
X(TuInstall, L"安装更新", L"Install")
X(TuExport, L"导出", L"Export")
X(TuNone, L"未安装：运行光盘原版", L"Not installed: the disc’s programs run")
X(TuHave, L"已安装：1、2 Ultimate 更新版", L"Installed: 1 and 2 Ultimate’s update")
X(TuOther, L"硬盘上的更新不是已知版本，不会运行", L"The update on the disk is another build: it does not run")
X(TuDone, L"更新已安装。开始游戏时会自动运行更新版。", L"Installed. The game now starts with the update.")
X(TuFailed, L"安装失败：", L"Could not install: ")
X(TuExported,
  L"已导出到 %s，别的玩家在「更新包」选这个文件夹即可安装",
  L"Exported to %s: another player chooses that folder as the update and installs")
X(TuExportFailed, L"导出失败：%s", L"Could not export: %s")
X(HelpTu,
  L"《死或生 Ultimate》的游戏更新：1、2 Ultimate 各一个更新版程序，是 Insignia 联网要求的版本。\n\n"
  L"装了：开始游戏时自动运行更新版，单机也一样。没装：运行光盘原版，可以正常单机游玩；登录 Insignia 时游戏会要求先更新。\n\n"
  L"安装有两种方式：\n"
  L"· 在游戏里登录 Insignia，游戏提示更新时按 A，自动下载安装（和真机一样）。\n"
  L"· 在这里安装：点「选择…」，选别的玩家用「导出」做出的「Dead or Alive Ultimate Update」文件夹"
  L"（也可以选另一个 Xbox 硬盘里的 TDATA\\54430006 或其中的 $u），再点「安装更新」。安装前会核对两个程序的 SHA-256，不是这个版本不会装。\n\n"
  L"更新装在存档所在的 Xbox 硬盘（TDATA\\54430006\\$u），两张光盘共用。\n\n"
  L"「导出」：把装好的更新复制到一个文件夹，给别的玩家安装。\n"
  L"「卸载内容」：删掉更新，之后运行光盘原版；随时可以再装回来。",
  L"Dead or Alive Ultimate’s title update: an updated program for each of 1 and 2 Ultimate, the build Insignia asks for.\n\n"
  L"Installed: the game starts with the update, offline too. Not installed: the disc’s programs run, fine for playing on your own; "
  L"signing in to Insignia then asks for the update first.\n\n"
  L"Two ways to install it:\n"
  L"· In the game: sign in to Insignia and press A when it asks for the update; it downloads and installs, as on the console.\n"
  L"· Here: press “Choose…” and choose the “Dead or Alive Ultimate Update” folder another player made with Export "
  L"(or TDATA\\54430006 of another Xbox hard disk, or the $u in it), then press Install. Both programs’ SHA-256 are checked first; "
  L"another build is not installed.\n\n"
  L"The update goes onto the Xbox hard disk with the saves (TDATA\\54430006\\$u), for both discs.\n\n"
  L"Export: the installed update copied into a folder, for another player to install.\n"
  L"Uninstall: the update deleted; the disc’s programs run again. It can be installed again at any time.")
X(UninstallBox, L"卸载内容", L"Uninstall")
X(UninstallCount, L"%d 项", L"%d")
X(UninstallNone, L"没有已安装的内容", L"Nothing installed")
X(AskUninstallTitle, L"卸载这项内容？", L"Uninstall this content?")
X(AskUninstall,
  L"从游戏硬盘上删除「%s」（%s）。\n\n之后开始游戏会运行光盘原版。更新随时可以用上面的「安装更新」装回来，或在游戏里登录 Insignia 时按提示重新下载（联网对战需要更新版）。",
  L"Deletes “%s” (%s) from the game’s hard disk.\n\nThe game then starts with the disc’s programs. The update comes back with Install above at any time, or downloads again when the game signs in to Insignia (online play needs it).")
X(UninstallDone, L"已卸载：%s", L"Uninstalled: %s")
X(UninstallFailed, L"卸载失败：%s", L"Could not uninstall: %s")
X(HelpRegister,
  L"三种方式，选一种。下面说到的按钮在「本机主机」一行，只在用得到时出现（例如已经有主机时不显示「新建主机」「从黑之章导入」）。\n\n\u25A0 方式一：在《忍者龙剑传 黑之章》移植版里联网玩过\n点「从黑之章导入」，选黑之章的文件夹。主机、账号和仪表盘都会复制过来，不用再注册。之后不要同时在两边联网。\n\n\u25A0 方式二：已经在 xemu 里注册过 Insignia\n1. 关掉 xemu。\n2. 在「xemu EEPROM」「xemu 硬盘镜像」两行选 xemu 用的文件（如 eeprom.bin、xbox_hdd.qcow2，位置在 xemu 设置的「系统」页）。建议先备份这两个文件。\n3. 点「从 xemu 导入」。「本机账号」一行显示你的玩家代号就完成了。\n\n\u25A0 方式三：直接在移植版里注册\n要准备两样东西：Insignia 的注册程序 Insignia-Setup.iso（Insignia 官网免费下载）；以及微软的 Xbox 仪表盘（升级到 Insignia 要求的 5960 版），移植版从中取出 Xbox Live 仪表盘，它是微软的文件，移植版不能附带。仪表盘可以来自：装过官方仪表盘的 xemu 硬盘镜像（xbox_hdd.qcow2，不必注册过）；自己 Xbox 的硬盘镜像；或用 FTP 从改机 Xbox 拷出的整个 C 盘（选其中的 xboxdash.xbe）。xemu 官网的现成硬盘镜像没有微软仪表盘，不能用。\n1. 点「新建主机」：生成一台新的 Xbox 主机，保存在存档目录里。\n2. 点「注册主机」，第一次会让你选 Insignia-Setup.iso。注册程序打开后约 18 秒才能操作；选「Register Xbox」，看到 \u201cYour Xbox was successfully registered\u201d 后选「Quit Setup Assistant」退出。\n3. 点「Xbox Live 仪表盘」，第一次会让你选上面说的硬盘镜像（或拷出的 C 盘里的 xboxdash.xbe）。进入后选「NETWORK SETUP」做一次连接测试，主机账户在这一步建立。开着代理（Clash 等）的 TUN 时这一步会失败：DNS 改用「本地 InsigniaDNS.exe」或关掉 TUN。\n4. 在 insignia.live 首页填邮箱申请订阅码，订阅码会发到邮箱。\n5. 在仪表盘选「NEW ACCOUNT」：选国家、取玩家代号、填订阅码。服务免费；到信用卡一步按官网说明填测试卡号和假资料，不要填真卡；账单邮箱要和申请订阅码时一样。最后设一个通行码。已有的玩家代号用「ACCOUNT MANAGEMENT」找回到这台主机。\n6. 退出仪表盘（BACK 退到底，或直接关窗口）。「本机账号」一行显示你的玩家代号就完成了。\n\n第一次在游戏里登录时，Insignia 会要求先装游戏更新：按 A，游戏自己下载安装，装好后回到游戏。也可以先在「安装」页从别的玩家导出的文件夹装好。\n\n第一次联网时 Windows 防火墙会询问是否允许游戏联网，请允许。\n\n三种方式都不用改仪表盘里的 DNS：移植版会把查询转给本页「DNS」卡片选的服务器。具体操作以 Insignia 官网和它的 Discord 为准。",
  L"Three ways; pick one. The buttons named below are on the This console row, shown only when they apply (with a console here there is no New console or From Black).\n\n\u25A0 1. Played online in the Ninja Gaiden Black port\nPress From Black and choose that port\u2019s folder. The console, its accounts and the dashboard come over; nothing to register. Afterwards do not play online in both at the same time.\n\n\u25A0 2. Registered with Insignia in xemu already\n1. Close xemu.\n2. Choose xemu\u2019s files in the xemu EEPROM and xemu hard disk rows (e.g. eeprom.bin and xbox_hdd.qcow2; xemu\u2019s System settings show where they are). Back them up first.\n3. Press Import. The Accounts row then shows your gamertag.\n\n\u25A0 3. In the port\nYou need Insignia\u2019s Setup Assistant, Insignia-Setup.iso (free on Insignia\u2019s website), and Microsoft\u2019s Xbox dashboard (updated to 5960, as Insignia asks): the port takes the Xbox Live dashboard from it, as it is Microsoft\u2019s and cannot come with the port. It can come from an xemu hard disk image with the official dashboard (xbox_hdd.qcow2, registered or not), an image of your own Xbox\u2019s disk, or a copy of a modded Xbox\u2019s whole C: taken by FTP (choose its xboxdash.xbe). The ready-made image on xemu\u2019s website has no Microsoft dashboard and does not work.\n1. Press New console: the port makes a new Xbox console in the save folder.\n2. Press Register; the first time it asks for Insignia-Setup.iso. The Setup Assistant takes about 18 seconds before it answers the pad; choose Register Xbox, and after \u201cYour Xbox was successfully registered\u201d choose Quit Setup Assistant.\n3. Press Xbox Live; the first time it asks for the hard disk image above (or the xboxdash.xbe in a copy of C:). In the dashboard choose NETWORK SETUP and run the connection test: it makes the console\u2019s machine account. With a proxy\u2019s (Clash etc.) TUN on this step fails: use \u201cLocal InsigniaDNS.exe\u201d or turn TUN off.\n4. Enter your email on insignia.live to get a subscription code; it is emailed to you.\n5. In the dashboard choose NEW ACCOUNT: country, gamertag, the code. The service is free: at the card step use the test card and made-up details as the site says, never a real card; the billing email must be the one you got the code with. Last, set a pass code. A gamertag you already have is recovered onto this console with ACCOUNT MANAGEMENT.\n6. Leave the dashboard (BACK all the way, or close its window). The Accounts row then shows your gamertag.\n\nThe first time you sign in in the game, Insignia asks for the title update: press A, the game downloads and installs it and comes back. It can also be installed beforehand on the Install page, from a folder another player exported.\n\nThe first time the game goes online Windows Firewall asks whether to let it: allow it.\n\nNo way needs the dashboard\u2019s DNS setting changed: the port sends every lookup to the server chosen in this page\u2019s DNS card. For the details, Insignia\u2019s site and Discord have the last word.")
