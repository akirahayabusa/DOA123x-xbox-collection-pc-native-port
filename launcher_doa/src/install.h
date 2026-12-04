// Installing a game from an Xbox disc image (XDVDFS), and checking an installed copy.
#pragma once

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>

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
// different); *edition: which.
bool check_game(const std::wstring &dir, std::wstring *detail, Edition *edition = nullptr);

} // namespace install
