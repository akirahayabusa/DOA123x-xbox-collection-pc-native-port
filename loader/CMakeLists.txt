cmake_minimum_required(VERSION 3.24)
if(POLICY CMP0184)
  cmake_policy(SET CMP0184 NEW) # MSVC_RUNTIME_CHECKS property
endif()
project(black_loader VERSION 2.3.1.2 LANGUAGES C CXX) # the release number (About box, first log line); a 4th part for a fix release
if(PROJECT_VERSION_TWEAK STREQUAL "")
  set(NGB_VERSION_TWEAK 0)
else()
  set(NGB_VERSION_TWEAK ${PROJECT_VERSION_TWEAK})
endif()
set(NGB_VERSION_STRING "${PROJECT_VERSION}") # test packages carry -tN (1.1.5-t..1.1.8-t, 2.2.0-t1, -t2); releases none

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
  message(FATAL_ERROR "The loader must be 32-bit: configure with -A Win32 (or use the 'win32' preset).")
endif()
if(NOT MSVC)
  message(FATAL_ERROR "MSVC (cl or clang-cl) is required: the loader uses MSVC x86 inline asm and linker options.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# The version block in each program's Properties > Details (version.rc.in): product, version, description.
set(DOA_VERSION_STRING "1.1.0") # the Dead or Alive programs and their launcher; -tN: a test version
function(ngb_version_info target type desc file)
  set(NGB_RC_TYPE ${type})
  set(NGB_RC_DESC "${desc}")
  set(NGB_RC_FILE "${file}")
  set(NGB_RC_INTERNAL ${target})
  set(NGB_RC_PRODUCT "Ninja Gaiden Black PC Native Port")
  set(NGB_RC_COMMENTS "Fan-made native PC port; https://github.com/akirahayabusa/ngb-pc-native-port-release")
  set(NGB_RC_VERSION "${NGB_VERSION_STRING}")
  set(NGB_RC_NUMBERS "${PROJECT_VERSION_MAJOR},${PROJECT_VERSION_MINOR},${PROJECT_VERSION_PATCH},${NGB_VERSION_TWEAK}")
  if(target MATCHES "doa" OR target STREQUAL "blackrt") # Dead or Alive's programs and the runtime: their own name and number
    set(NGB_RC_PRODUCT "Dead or Alive PC Native Port")
    set(NGB_RC_COMMENTS "Fan-made native PC port; https://github.com/akirahayabusa/DOA123x-xbox-collection-pc-native-port")
    set(NGB_RC_VERSION "${DOA_VERSION_STRING}")
    string(REGEX REPLACE "-.*" "" NGB_RC_NUMBERS "${DOA_VERSION_STRING}")
    string(REPLACE "." "," NGB_RC_NUMBERS "${NGB_RC_NUMBERS},0")
  endif()
  configure_file("${CMAKE_CURRENT_SOURCE_DIR}/version.rc.in" "${CMAKE_CURRENT_BINARY_DIR}/version_${target}.rc" @ONLY)
  target_sources(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/version_${target}.rc")
endfunction()

# The runtime, hayabusa.dll (target blackrt, the name it had in black-pc and Ninja Gaiden): XBE loader, HLE kernel, hooks.
# Everything that is real code lives here.
add_library(blackrt SHARED
  src/main.cpp
  src/log.cpp
  src/xbe.cpp
  src/image.cpp
  src/xthread.cpp
  src/hooks.cpp
  src/timing.cpp
  src/game_load.cpp
  src/fov.cpp
  src/ngb_aspect.cpp
  src/ngb_exitmenu.cpp
  src/ng04_exitmenu.cpp
  src/ngb_livedash.cpp
  src/ngb_cpu_textures.cpp
  src/ngb_sound_boot.cpp
  src/fe/calls.cpp
  src/fe/vars.cpp
  src/fe/pc_settings.cpp
  src/fe/apt.cpp
  src/fe/pages.cpp
  src/fe/bind_list.cpp
  src/fe/pause_ui.cpp
  src/input/mouselook.cpp
  src/input/autoaim.cpp
  src/input/bindings.cpp
  src/input/keynames.cpp
  src/input/padkeys.cpp
  src/input/ports.cpp
  src/input/mouse.cpp
  src/input/movies.cpp
  src/audio/ep_surround.cpp
  src/audio/gp_effects.cpp
  src/audio/hrtf.cpp
  src/audio/reverb.cpp
  src/settings.cpp
  src/game_features.cpp
  src/perf.cpp
  src/sha1.cpp
  src/kernel/ktable.cpp
  src/kernel/k_memory.cpp
  src/kernel/k_thread.cpp
  src/kernel/k_sync.cpp
  src/kernel/k_dpc.cpp
  src/kernel/cri_lock.cpp
  src/kernel/k_file.cpp
  src/kernel/k_rtl.cpp
  src/kernel/k_misc.cpp
  src/kernel/k_ngb.cpp
  src/kernel/k_crypto.cpp
  src/kernel/k_nxdk.cpp
  src/mmio_decode.cpp
  src/nv2a_display.cpp
  src/usb_ohci.cpp
  src/dashboard.cpp
  src/net/online.cpp
  src/net/nvnet.cpp
  src/net/vnet.cpp
  src/net/upnp.cpp
  src/net/dashfonts.cpp
  src/fiber.cpp
  src/kernel/k_content.cpp
  src/ngb/d3d_ngb.cpp
  src/d3d/dispatch.cpp
  src/d3d/device.cpp
  src/d3d/frame_clock.cpp
  src/d3d/display_refresh.cpp
  src/d3d/present_stats.cpp
  src/d3d/host.cpp
  src/d3d/apicount.cpp
  src/d3d/pushbuf.cpp
  src/d3d/draw.cpp
  src/d3d/formats.cpp
  src/d3d/resources.cpp
  src/d3d/d3d_oldxdk.cpp
  src/d3d/d3d_4928.cpp
  src/d3d/texture.cpp
  src/d3d/vshader.cpp
  src/d3d/nv2a_vsh.cpp
  src/d3d/nv2a_psh.cpp
  src/d3d/pshader.cpp
  src/d3d/ffp_ps.cpp
  src/d3d/ffp_vs.cpp
  src/d3d/drawwarm.cpp
  src/d3d/shader_cache.cpp
  src/d3d/perfhud.cpp
  src/audio/dsound.cpp
  src/audio/output.cpp
  src/input/xinput.cpp
  src/input/voice.cpp
)
target_include_directories(blackrt PRIVATE src)
target_compile_definitions(blackrt PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS UNICODE _UNICODE
  BLACK_VERSION="${NGB_VERSION_STRING}" DOA_VERSION="${DOA_VERSION_STRING}")
target_compile_options(blackrt PRIVATE /W3 /utf-8 /EHsc)
target_link_libraries(blackrt PRIVATE ntdll bcrypt d3d9 d3dcompiler windowscodecs ole32 user32 gdi32 winmm dbghelp advapi32 shell32 pdh dxgi psapi ws2_32 iphlpapi)

# SDL3 (zlib licence), linked statically, only its gamepad side: the controllers XInput does not see (DualShock 3/4,
# DualSense, Switch Pro and Joy-Con, DirectInput pads and adapters; input/sdlpad.cpp). NGB_SDL3_DIR: an unpacked
# SDL3-3.4.18 to build from instead of downloading the release.
set(NGB_SDL3_DIR "" CACHE PATH "SDL3 source tree (empty: download SDL3 3.4.18)")
if(NGB_SDL3_DIR)
  set(FETCHCONTENT_SOURCE_DIR_SDL3 "${NGB_SDL3_DIR}")
endif()
foreach(_off SDL_SHARED SDL_TEST_LIBRARY SDL_TESTS SDL_EXAMPLES SDL_INSTALL SDL_AUDIO SDL_VIDEO SDL_GPU SDL_RENDER
             SDL_CAMERA SDL_DIALOG SDL_TRAY SDL_POWER)
  set(${_off} OFF CACHE BOOL "" FORCE)
endforeach()
set(SDL_STATIC ON CACHE BOOL "" FORCE)
include(FetchContent)
FetchContent_Declare(SDL3
  URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.18/SDL3-3.4.18.tar.gz
  URL_HASH SHA256=9c75cf16330322c217dedd2e0609f1124f1b54b8633e763467b4684d0f4334a3
  EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SDL3)
target_sources(blackrt PRIVATE src/input/sdlpad.cpp)
target_link_libraries(blackrt PRIVATE SDL3::SDL3-static)
# Xbox SEH handlers run through the same fs:[0] chain; no SafeSEH tables anywhere in the process.
set_target_properties(blackrt PROPERTIES OUTPUT_NAME "hayabusa")
ngb_version_info(blackrt VFT_DLL "Dead or Alive PC port runtime" "hayabusa.dll")
target_link_options(blackrt PRIVATE /SAFESEH:NO /MAP) # hayabusa.map: port addresses in crash logs -> functions

# black.exe: tiny stub with no CRT. Linked at 0x10000 with a large BSS so its own image owns the
# XBE's address range (0x10000-0x587a40) before Windows can place heaps or stacks there.
# blackrt.dll then maps the XBE over this image (headers included) and never returns.
# A Windows-subsystem program: no console window; started from a command prompt it attaches to that one (main.cpp).
# Two game programs from the one stub, each named after its game (the user, 2026-11-18; before: one
# "Ninja Gaiden Black Any.exe" for both): Ninja Gaiden Black.exe (NGB_GAME=1) and Ninja Gaiden.exe (2004, NGB_GAME=2).
# Either runs either game given on the command line; started without one, each looks for its own (main.cpp).
# PORT_ICON: the programs' icon (icon group 1, also the windows'): the Dragon Sword from the game's weapons page,
# launcher/art/icon.ico, in the repository and the release at the user's decision (2026-10-22; CLAUDE.md, README
# Legal). Another .ico can be given; empty builds without an icon.
set(PORT_ICON "${CMAKE_CURRENT_SOURCE_DIR}/../launcher/art/icon.ico" CACHE FILEPATH "the programs' .ico; empty: no icon")
if(PORT_ICON AND EXISTS "${PORT_ICON}")
  file(TO_CMAKE_PATH "${PORT_ICON}" _port_icon)
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/port_icon.rc" "1 ICON \"${_port_icon}\"\n")
endif()
# DOA_ICON: the same for the Dead or Alive programs and their launcher (drawn by tools/make_doa_icon.ps1, no game art)
set(DOA_ICON "${CMAKE_CURRENT_SOURCE_DIR}/../launcher_doa/art/icon.ico" CACHE FILEPATH "the Dead or Alive programs' .ico; empty: no icon")
if(DOA_ICON AND EXISTS "${DOA_ICON}")
  file(TO_CMAKE_PATH "${DOA_ICON}" _doa_icon)
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/doa_icon.rc" "1 ICON \"${_doa_icon}\"\n")
endif()
function(ngb_game_program target game name desc)
  add_executable(${target} stub/stub.c)
  set_target_properties(${target} PROPERTIES OUTPUT_NAME "${name}")
  target_compile_definitions(${target} PRIVATE NGB_GAME=${game})
  if(game GREATER_EQUAL 3)
    if(DOA_ICON AND EXISTS "${DOA_ICON}")
      target_sources(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/doa_icon.rc")
    endif()
  elseif(PORT_ICON AND EXISTS "${PORT_ICON}")
    target_sources(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/port_icon.rc")
  endif()
  ngb_version_info(${target} VFT_APP "${desc}" "${name}.exe")
  target_link_libraries(${target} PRIVATE blackrt kernel32)
  set_property(TARGET ${target} PROPERTY MSVC_RUNTIME_CHECKS "")
  target_compile_options(${target} PRIVATE /GS- /Gs999999)
  # /NXCOMPAT (DEP): the Xbox code only runs from memory blackrt.dll makes executable itself (the image range in
  # image.cpp, contiguous RAM in k_memory.cpp, thunk pages). The embedded manifest is the linker's default (asInvoker
  # only). Both make the exe look less like a packed program to anti-virus models (release repo issue #6).
  target_link_options(${target} PRIVATE
    /BASE:0x10000 /FIXED /DYNAMICBASE:NO /NXCOMPAT /SAFESEH:NO /LARGEADDRESSAWARE
    /NODEFAULTLIB /ENTRY:StubEntry /SUBSYSTEM:WINDOWS /MANIFEST:EMBED /MANIFESTUAC:"level='asInvoker' uiAccess='false'"
    /INCREMENTAL:NO)
endfunction()
ngb_game_program(black 1 "Ninja Gaiden Black" "Ninja Gaiden Black")
ngb_game_program(ng04 2 "Ninja Gaiden" "Ninja Gaiden (2004)")
# Dead or Alive: a program for each game (4-7), as the launcher's switch; one hayabusa.dll. Target doa builds the four.
ngb_game_program(doa1 4 "Dead or Alive 1 Ultimate" "Dead or Alive 1 Ultimate")
ngb_game_program(doa2 5 "Dead or Alive 2 Ultimate" "Dead or Alive 2 Ultimate")
ngb_game_program(doa3 6 "Dead or Alive 3" "Dead or Alive 3")
ngb_game_program(doax 7 "Dead or Alive Xtreme Beach Volleyball" "Dead or Alive Xtreme Beach Volleyball")
add_custom_target(doa DEPENDS doa1 doa2 doa3 doax)

# The launcher (project/docs/08): installs and starts the game, display / graphics card / controls / saves.
add_executable(launcher WIN32 ../launcher/src/main.cpp ../launcher/src/strings.cpp ../launcher/src/install.cpp
  ../launcher/src/saves.cpp ../launcher/src/keys.cpp
  ../launcher/src/launcher.rc)
set_target_properties(launcher PROPERTIES OUTPUT_NAME "Ninja Gaiden Black&2004 PC Launcher") # the user's name, 2026-11-18
ngb_version_info(launcher VFT_APP "Ninja Gaiden Black & 2004 PC Launcher" "Ninja Gaiden Black&2004 PC Launcher.exe")
target_compile_definitions(launcher PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS _WIN32_WINNT=0x0A00 WINVER=0x0A00
  GAME_VERSION="${NGB_VERSION_STRING}") # the game program's release number, for the About page
target_compile_options(launcher PRIVATE /W3 /utf-8 /EHsc)
target_link_libraries(launcher PRIVATE d2d1 dwrite windowscodecs ole32 shell32 user32 advapi32 bcrypt dxgi ws2_32 iphlpapi)
if(PORT_ICON AND EXISTS "${PORT_ICON}")
  target_sources(launcher PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/port_icon.rc") # the same icon as the game
endif()

# Dead or Alive's launcher (launcher_doa): the same look, its own pages, games and texts
add_executable(launcher_doa WIN32 ../launcher_doa/src/main.cpp src/input/keynames.cpp ../launcher_doa/src/strings.cpp ../launcher_doa/src/install.cpp
  ../launcher_doa/src/saves.cpp ../launcher_doa/src/keys.cpp ../launcher_doa/src/pads.cpp
  src/input/sdlpad.cpp src/input/ports.cpp # the game program's pad reader and port rules, to show who is who
  ../launcher_doa/src/launcher.rc)
target_include_directories(launcher_doa PRIVATE ../launcher_doa/src/pad_shim src) # pad_shim's common.h before the loader's
set_target_properties(launcher_doa PROPERTIES OUTPUT_NAME "Dead or Alive PC Launcher")
ngb_version_info(launcher_doa VFT_APP "Dead or Alive PC Launcher" "Dead or Alive PC Launcher.exe")
target_compile_definitions(launcher_doa PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS _WIN32_WINNT=0x0A00
  WINVER=0x0A00 GAME_VERSION="${DOA_VERSION_STRING}")
target_compile_options(launcher_doa PRIVATE /W3 /utf-8 /EHsc)
target_link_libraries(launcher_doa PRIVATE d2d1 dwrite windowscodecs ole32 shell32 user32 advapi32 bcrypt dxgi ws2_32 iphlpapi SDL3::SDL3-static)
if(DOA_ICON AND EXISTS "${DOA_ICON}")
  target_sources(launcher_doa PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/doa_icon.rc")
endif()

# Tests without a game (tools/*_test.cpp): the controller port rules and the two players' keys. Built with the programs,
# run by ctest and by tools/make_doa_release.ps1 before it packs anything.
enable_testing()
add_executable(ports_test ../tools/ports_test.cpp src/input/ports.cpp)
target_include_directories(ports_test PRIVATE src)
target_compile_options(ports_test PRIVATE /utf-8 /EHsc)
add_test(NAME ports COMMAND ports_test)
add_executable(padkeys_test ../tools/padkeys_test.cpp src/input/padkeys.cpp src/input/keynames.cpp)
target_include_directories(padkeys_test PRIVATE src)
target_compile_definitions(padkeys_test PRIVATE _USER32_ GetAsyncKeyState=test_key) # the test presses the keys itself
target_compile_options(padkeys_test PRIVATE /utf-8 /EHsc)
add_test(NAME padkeys COMMAND padkeys_test)
add_executable(keynames_test ../tools/keynames_test.cpp src/input/keynames.cpp) # what the launcher and the game share
target_include_directories(keynames_test PRIVATE src)
target_compile_options(keynames_test PRIVATE /utf-8 /EHsc)
add_test(NAME keynames COMMAND keynames_test)
