#include "install.h"

#include <windows.h>
#include <bcrypt.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <cwctype>
#include <iterator>
#include <vector>

namespace install {

namespace {

// XDVDFS: the volume descriptor is at sector 32 of the game partition: "MICROSOFT*XBOX*MEDIA", the root directory's
// sector and size. A directory is a binary tree of entries {u16 left, u16 right (in dwords from the directory's
// start, 0 = none), u32 sector, u32 size, u8 attributes (0x10 = directory), u8 name length, name}, each dword
// aligned; the rest of a sector is padding (0xFF). An extract-xiso image starts with the partition; a full disc
// image has it further in (XGD1 0x18300000, XGD2 0xFD90000, XGD3 0x2080000).
constexpr uint32_t kSector = 2048;
const uint64_t kPartitions[] = {0, 0x18300000ull, 0xFD90000ull, 0x2080000ull};
const char kMagic[] = "MICROSOFT*XBOX*MEDIA";

struct Entry {
    std::wstring path; // relative, with backslashes
    uint64_t offset;   // in the image
    uint32_t size;
    bool dir;
};

bool read_at(HANDLE h, uint64_t off, void *buf, DWORD n)
{
    LARGE_INTEGER li;
    li.QuadPart = (LONGLONG)off;
    DWORD got = 0;
    return SetFilePointerEx(h, li, nullptr, FILE_BEGIN) && ReadFile(h, buf, n, &got, nullptr) && got == n;
}

bool find_partition(HANDLE h, uint64_t *part, uint32_t *root_sector, uint32_t *root_size)
{
    for (uint64_t p : kPartitions) {
        uint8_t vd[kSector];
        if (!read_at(h, p + 32ull * kSector, vd, kSector)) continue;
        if (memcmp(vd, kMagic, 20) || memcmp(vd + 0x7EC, kMagic, 20)) continue;
        memcpy(root_sector, vd + 20, 4);
        memcpy(root_size, vd + 24, 4);
        *part = p;
        return true;
    }
    return false;
}

std::wstring widen(const char *s, size_t n)
{
    std::wstring w;
    for (size_t i = 0; i < n; i++) w += (wchar_t)(uint8_t)s[i]; // XDVDFS names are 8-bit (ASCII in practice)
    return w;
}

bool walk(HANDLE h, uint64_t part, uint32_t sector, uint32_t size, const std::wstring &prefix, std::vector<Entry> &out, int depth);

bool walk_tree(HANDLE h, uint64_t part, const std::vector<uint8_t> &dir, uint32_t off, const std::wstring &prefix,
               std::vector<Entry> &out, int depth, int guard)
{
    if (guard > 100000 || (size_t)off * 4 + 14 > dir.size()) return false;
    const uint8_t *e = &dir[(size_t)off * 4];
    uint16_t left, right;
    uint32_t sector, size;
    memcpy(&left, e, 2);
    memcpy(&right, e + 2, 2);
    memcpy(&sector, e + 4, 4);
    memcpy(&size, e + 8, 4);
    uint8_t attr = e[12], len = e[13];
    if ((size_t)off * 4 + 14 + len > dir.size()) return false;
    if (left && left != 0xFFFF && !walk_tree(h, part, dir, left, prefix, out, depth, guard + 1)) return false;
    const std::wstring leaf = widen((const char *)e + 14, len);
    if (leaf.empty() || leaf == L"." || leaf == L".." || leaf.find_first_of(L"\\/:*?\"<>|") != std::wstring::npos) return false; // not outside the folder
    std::wstring name = prefix + leaf;
    bool is_dir = (attr & 0x10) != 0;
    out.push_back({name, part + (uint64_t)sector * kSector, size, is_dir});
    if (is_dir && size && !walk(h, part, sector, size, name + L"\\", out, depth + 1)) return false;
    if (right && right != 0xFFFF && !walk_tree(h, part, dir, right, prefix, out, depth, guard + 1)) return false;
    return true;
}

bool walk(HANDLE h, uint64_t part, uint32_t sector, uint32_t size, const std::wstring &prefix, std::vector<Entry> &out, int depth)
{
    if (depth > 32 || size > 64u * 1024 * 1024) return false;
    std::vector<uint8_t> dir((size + kSector - 1) / kSector * kSector);
    if (!read_at(h, part + (uint64_t)sector * kSector, dir.data(), (DWORD)dir.size())) return false;
    return walk_tree(h, part, dir, 0, prefix, out, depth, 0);
}

bool list(const std::wstring &iso, std::vector<Entry> &out, std::wstring *error)
{
    HANDLE h = CreateFileW(iso.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        *error = L"open";
        return false;
    }
    uint64_t part;
    uint32_t root, root_size;
    bool ok = find_partition(h, &part, &root, &root_size);
    if (!ok) *error = L"not an Xbox disc image";
    else if (!(ok = walk(h, part, root, root_size, L"", out, 0))) *error = L"damaged directory";
    CloseHandle(h);
    return ok;
}

bool make_dirs(const std::wstring &path)
{
    if (CreateDirectoryW(path.c_str(), nullptr) || GetLastError() == ERROR_ALREADY_EXISTS) return true;
    size_t slash = path.find_last_of(L"\\/");
    if (slash == std::wstring::npos || slash < 3) return false;
    return make_dirs(path.substr(0, slash)) && (CreateDirectoryW(path.c_str(), nullptr) || GetLastError() == ERROR_ALREADY_EXISTS);
}

std::string sha256(const std::vector<uint8_t> &data)
{
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    std::string out;
    uint8_t d[32];
    if (!BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) && !BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0) &&
        !BCryptHashData(hash, (PUCHAR)data.data(), (ULONG)data.size(), 0) && !BCryptFinishHash(hash, d, 32, 0)) {
        char hex[65];
        for (int i = 0; i < 32; i++) sprintf_s(hex + i * 2, 3, "%02x", d[i]);
        out = hex;
    }
    if (hash) BCryptDestroyHash(hash);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    return out;
}

std::string sha256_file(const std::wstring &path)
{
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (h == INVALID_HANDLE_VALUE) return "";
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    std::string out;
    if (!BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) &&
        !BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0)) {
        std::vector<uint8_t> buf(1 << 20);
        DWORD got;
        while (ReadFile(h, buf.data(), (DWORD)buf.size(), &got, nullptr) && got) BCryptHashData(hash, buf.data(), got, 0);
        uint8_t d[32];
        if (!BCryptFinishHash(hash, d, 32, 0)) {
            char hex[65];
            for (int i = 0; i < 32; i++) sprintf_s(hex + i * 2, 3, "%02x", d[i]);
            out = hex;
        }
    }
    if (hash) BCryptDestroyHash(hash);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    CloseHandle(h);
    return out;
}

// The builds the port knows (loader/src/build_profile.h). Ultimate's two discs have the same programs signed again: each has
// two hashes. A disc is known by its default.xbe; what has to be there with it is checked after that.
struct Program {
    Edition edition;
    const wchar_t *file;
    const char *sha256, *other; // the second disc's, or nullptr
};
const Program kPrograms[] = {
    {Edition::Ultimate, L"default.xbe", "07e468c8e535696e69764404427729a11b41fe21233695bb227bcb1ff97fa288",
     "7d449965fd0a46f64befaad699efea62ccb3b7c9f700497ff6eea726390aad2e"},
    {Edition::Ultimate, L"DOA2.xbe", "30d5bd3ff363afb72ea4d5058537013e284df0930f1921d345aeaf44af288a0c",
     "33d1088d4413615be9056d6c0c4865df1fb4c51fa47162d4262792e327f4ffbe"},
    {Edition::Ultimate, L"Doa1.xbe", "938b6017aecbecacec39ddee93c8faa91d2fbacd972a317606ee7562c7653108",
     "8d4c14a7443f6d3aca4577fde7759abbb9863aeb97833f7f8af0054b59d40787"},
    {Edition::Doa3, L"default.xbe", "e523dd15d0765899a43a1824c023e0219d129e9a8b41e8213e4e645755d2bfa3", nullptr},
    {Edition::Xtreme, L"default.xbe", "053d44e885fa33c1d15d909a533f39dfbd976e97eeaf67e4fdef8438ea7e5c54", nullptr},
};
Edition edition_of(const std::string &default_xbe)
{
    for (const Program &p : kPrograms)
        if (!wcscmp(p.file, L"default.xbe") && (default_xbe == p.sha256 || (p.other && default_xbe == p.other))) return p.edition;
    return Edition::None;
}

} // namespace

uint64_t image_size(const std::wstring &iso, std::wstring *error)
{
    std::vector<Entry> files;
    if (!list(iso, files, error)) return 0;
    uint64_t total = 0;
    for (const Entry &e : files)
        if (!e.dir) total += e.size;
    return total;
}

Edition image_edition(const std::wstring &iso)
{
    std::vector<Entry> files;
    std::wstring error;
    if (!list(iso, files, &error)) return Edition::None;
    for (const Entry &e : files) {
        if (e.dir || _wcsicmp(e.path.c_str(), L"default.xbe") || e.size > (32u << 20)) continue;
        std::vector<uint8_t> data(e.size);
        HANDLE h = CreateFileW(iso.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) return Edition::None;
        const bool ok = e.size && read_at(h, e.offset, data.data(), e.size);
        CloseHandle(h);
        return ok ? edition_of(sha256(data)) : Edition::None;
    }
    return Edition::None;
}

bool check_game(const std::wstring &dir, std::wstring *detail, Edition *edition)
{
    if (edition) *edition = Edition::None;
    const std::wstring xbe = dir + L"\\default.xbe";
    if (GetFileAttributesW(xbe.c_str()) == INVALID_FILE_ATTRIBUTES) {
        *detail = L"default.xbe: missing";
        return false;
    }
    const Edition found = edition_of(sha256_file(xbe));
    if (found == Edition::None) {
        *detail = L"default.xbe: another build";
        return false;
    }
    if (edition) *edition = found;
    for (const Program &p : kPrograms) {
        if (p.edition != found || !wcscmp(p.file, L"default.xbe")) continue;
        const std::wstring path = dir + L"\\" + p.file;
        if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
            *detail = std::wstring(p.file) + L": missing";
            return false;
        }
        const std::string h = sha256_file(path);
        if (h != p.sha256 && !(p.other && h == p.other)) {
            *detail = std::wstring(p.file) + L": another build";
            return false;
        }
    }
    *detail = found == Edition::Ultimate ? L"Ultimate: default.xbe + 2" : L"default.xbe";
    return true;
}

void extract(const std::wstring &iso, const std::wstring &dest, Progress &p)
{
    auto fail = [&](const std::wstring &why) {
        std::lock_guard<std::mutex> g(p.lock);
        p.message = why;
        p.state = 3;
    };
    p.state = 1;
    std::vector<Entry> files;
    std::wstring error;
    if (!list(iso, files, &error)) return fail(error);
    uint64_t total = 0;
    int count = 0;
    for (const Entry &e : files)
        if (!e.dir) total += e.size, count++;
    p.total = total;
    p.file_count = count;
    if (!make_dirs(dest)) return fail(L"cannot make " + dest);
    HANDLE h = CreateFileW(iso.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (h == INVALID_HANDLE_VALUE) return fail(L"cannot open the image");
    std::vector<uint8_t> buf(4 << 20);
    for (const Entry &e : files) {
        if (p.cancel) {
            CloseHandle(h);
            p.state = 4;
            return;
        }
        std::wstring out = dest + L"\\" + e.path;
        if (e.dir) {
            if (!make_dirs(out)) return CloseHandle(h), fail(L"cannot make " + out);
            continue;
        }
        {
            std::lock_guard<std::mutex> g(p.lock);
            p.message = e.path;
        }
        HANDLE o = CreateFileW(out.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (o == INVALID_HANDLE_VALUE) return CloseHandle(h), fail(L"cannot write " + out);
        uint64_t left = e.size, at = e.offset;
        bool ok = true;
        while (left && ok && !p.cancel) {
            DWORD n = (DWORD)std::min<uint64_t>(left, buf.size()), wrote = 0;
            ok = read_at(h, at, buf.data(), n) && WriteFile(o, buf.data(), n, &wrote, nullptr) && wrote == n;
            left -= n;
            at += n;
            p.done += n;
        }
        CloseHandle(o);
        if (!ok) return CloseHandle(h), fail(L"read / write error at " + e.path);
        p.files++;
    }
    CloseHandle(h);
    if (p.cancel) {
        p.state = 4;
        return;
    }
    std::wstring detail;
    if (!check_game(dest, &detail)) return fail(L"installed, but " + detail);
    p.state = 2;
}

} // namespace install
