// Installing a game from an Xbox disc image (XDVDFS), and checking an installed copy.
#pragma once

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace install {

// A worker's state, read by the window while the worker writes it.
struct Progress {
    std::atomic<uint64_t> done{0}, total{0}; // bytes
    std::atomic<int> files{0}, file_count{0};
    std::atomic<int> state{0}; // 0 idle, 1 running, 2 finished, 3 failed, 4 cancelled
    std::atomic<bool> cancel{false};
    std::mutex lock;
    std::wstring message; // the current file, or why it failed
};

// The discs: Ultimate (either of its two; each holds 1 and 2), 3, Xtreme Beach Volleyball
enum class Edition { None, Ultimate, Doa3, Xtreme };

// Extracts every file of the image into dest (made if missing), then checks the program files (check_game).
// Runs on the calling thread; progress goes to p.
void extract(const std::wstring &iso, const std::wstring &dest, Progress &p);

// The space the image's files need, or 0 with *error set when it is not an Xbox disc image.
uint64_t image_size(const std::wstring &iso, std::wstring *error);

// Which game an image holds, by its default.xbe (read from the image); None: another program or build
Edition image_edition(const std::wstring &iso);

// Whether dir holds a supported build: its programs with their known SHA-256. *detail: what was found (or what is missing /
// different); *edition: which; *region: which disc of a game sold in several (Dead or Alive 3: US, Europe, Japan, Asia).
enum class Region { Us, Europe, Japan, Asia };
bool check_game(const std::wstring &dir, std::wstring *detail, Edition *edition = nullptr, Region *region = nullptr);

// Dead or Alive Ultimate's title update on the Xbox hard disk (<hdd>\Partition1\TDATA\54430006\$u: doa2.xbe and
// doa1.xbe, the programs the loader runs instead of the disc's: build_profile.h kTitleUpdates). The game's own updater
// installs it when Insignia asks at the first sign-in; the launcher installs it from a folder, exports and uninstalls it,
// as Ninja Gaiden's launcher does the Hurricane Packs.
enum class UpdateState { None, Known, Other }; // none; both programs the known build; something else there
UpdateState update_state(const std::wstring &hdd);

// Copies an update folder into the hard disk: one holding $u (the export's "content" or its parent "Dead or Alive Ultimate
// Update", or a TDATA\54430006 folder), or $u itself; both programs must be the known build. *error: why not.
bool install_update(const std::wstring &src, const std::wstring &hdd, std::wstring *error);

// What is installed there, to uninstall: the update (id "$u", no name: the launcher names it) first, then each content
// folder of $c (its id, the name its ContentMeta.xbx gives), with its size on disk.
struct ContentItem {
    std::wstring id, name;
    uint64_t bytes = 0;
};
std::vector<ContentItem> installed_content(const std::wstring &hdd);
// Deletes one of them (its whole folder). *error: why not.
bool remove_content(const std::wstring &hdd, const std::wstring &id, std::wstring *error);

// The update (and any $c content) copied into <dest>\Dead or Alive Ultimate Update\content, which install_update takes, so
// another player installs it. *made: the folder written. *error: why not.
bool export_update(const std::wstring &hdd, const std::wstring &dest, std::wstring *made, std::wstring *error);

} // namespace install
