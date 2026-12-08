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
// Dead or Alive 3's European, Japanese and Asian discs (2002, XDK 4134): the same game as the US disc's. The European one has
// its own title id (4D53002D), the Japanese and Asian ones the US disc's (54430001).
const char kDoa3Europe[] = "2d1b63b072fdefcd97174afeb28a111ce9443633f3f2a12122a8dea3fca037ab";
const char kDoa3Japan[] = "469cb086048020d04fbc45b05fd5c470b479f06013d77d736c0ea11df5de85df";
const char kDoa3Asia[] = "c7a0371905698076e1a70854a46b042cd302c833b742f41b4d368f02671e390e";
const Program kPrograms[] = {
    {Edition::Ultimate, L"default.xbe", "07e468c8e535696e69764404427729a11b41fe21233695bb227bcb1ff97fa288",
     "7d449965fd0a46f64befaad699efea62ccb3b7c9f700497ff6eea726390aad2e"},
    {Edition::Ultimate, L"DOA2.xbe", "30d5bd3ff363afb72ea4d5058537013e284df0930f1921d345aeaf44af288a0c",
     "33d1088d4413615be9056d6c0c4865df1fb4c51fa47162d4262792e327f4ffbe"},
    {Edition::Ultimate, L"Doa1.xbe", "938b6017aecbecacec39ddee93c8faa91d2fbacd972a317606ee7562c7653108",
     "8d4c14a7443f6d3aca4577fde7759abbb9863aeb97833f7f8af0054b59d40787"},
    {Edition::Doa3, L"default.xbe", "e523dd15d0765899a43a1824c023e0219d129e9a8b41e8213e4e645755d2bfa3", kDoa3Europe},
    {Edition::Doa3, L"default.xbe", kDoa3Japan, nullptr},
    {Edition::Doa3, L"default.xbe", kDoa3Asia, nullptr},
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

bool check_game(const std::wstring &dir, std::wstring *detail, Edition *edition, Region *region)
{
    if (edition) *edition = Edition::None;
    if (region) *region = Region::Us;
    const std::wstring xbe = dir + L"\\default.xbe";
    if (GetFileAttributesW(xbe.c_str()) == INVALID_FILE_ATTRIBUTES) {
        *detail = L"default.xbe: missing";
        return false;
    }
    const std::string hash = sha256_file(xbe);
    const Edition found = edition_of(hash);
    if (found == Edition::None) {
        *detail = L"default.xbe: another build";
        return false;
    }
    if (edition) *edition = found;
    if (region)
        *region = hash == kDoa3Europe ? Region::Europe : hash == kDoa3Japan ? Region::Japan : hash == kDoa3Asia ? Region::Asia : Region::Us;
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

namespace {

bool is_file(const std::wstring &p)
{
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

bool is_dir(const std::wstring &p)
{
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

// The title update's two programs (loader/src/build_profile.h kProfileDoa2Tu, kProfileDoa1Tu)
const struct {
    const wchar_t *file;
    const char *sha256;
} kUpdate[] = {
    {L"doa2.xbe", "4a9e2a25e129faced5ec2ceb1a6ff8a4b81eb271d5ea23474c67a37874d97b4e"},
    {L"doa1.xbe", "f4777aa2f252e8d3c9afcee4f875c98b96f5946bb2ab67c0cf8eeca1729b12c7"},
};
const wchar_t kExportFolder[] = L"Dead or Alive Ultimate Update";

std::wstring doa_tdata(const std::wstring &hdd) { return hdd + L"\\Partition1\\TDATA\\54430006"; }

// u holds both programs of the known build
bool known_update(const std::wstring &u)
{
    for (const auto &f : kUpdate)
        if (!is_file(u + L"\\" + f.file) || sha256_file(u + L"\\" + f.file) != f.sha256) return false;
    return true;
}

uint64_t tree_bytes(const std::wstring &dir)
{
    uint64_t n = 0;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    do {
        if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) n += tree_bytes(dir + L"\\" + fd.cFileName);
        else n += (uint64_t)fd.nFileSizeHigh << 32 | fd.nFileSizeLow;
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return n;
}

// A content package's name: ContentMeta.xbx holds UTF-16 text after its signed header, "[default]" then Name="..."
std::wstring content_name(const std::wstring &dir)
{
    HANDLE h = CreateFileW((dir + L"\\ContentMeta.xbx").c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return L"";
    std::vector<uint8_t> b(64 * 1024);
    DWORD got = 0;
    ReadFile(h, b.data(), (DWORD)b.size(), &got, nullptr);
    CloseHandle(h);
    b.resize(got & ~1u);
    std::wstring text((const wchar_t *)b.data(), b.size() / 2);
    size_t at = text.find(L"[default]");
    size_t name = text.find(L"Name=\"", at == std::wstring::npos ? 0 : at);
    if (name == std::wstring::npos) return L"";
    name += 6;
    size_t end = text.find(L'"', name);
    if (end == std::wstring::npos || end - name > 64) return L"";
    return text.substr(name, end - name);
}

bool remove_tree(const std::wstring &dir)
{
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
            std::wstring p = dir + L"\\" + fd.cFileName;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) remove_tree(p);
            else {
                SetFileAttributesW(p.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(p.c_str());
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    return RemoveDirectoryW(dir.c_str()) != 0;
}

// Copies every file under from into to (folders made), replacing files of the same name.
bool copy_tree(const std::wstring &from, const std::wstring &to, std::wstring *error)
{
    if (!make_dirs(to)) {
        *error = L"cannot make " + to;
        return false;
    }
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((from + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return true;
    bool ok = true;
    do {
        if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
        std::wstring a = from + L"\\" + fd.cFileName, b = to + L"\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ok = copy_tree(a, b, error);
        else if (!CopyFileW(a.c_str(), b.c_str(), FALSE)) {
            *error = L"cannot copy " + a;
            ok = false;
        } else {
            SetFileAttributesW(b.c_str(), FILE_ATTRIBUTE_NORMAL);
        }
    } while (ok && FindNextFileW(h, &fd));
    FindClose(h);
    return ok;
}

} // namespace

UpdateState update_state(const std::wstring &hdd)
{
    const std::wstring u = doa_tdata(hdd) + L"\\$u";
    if (!is_dir(u)) return UpdateState::None;
    return known_update(u) ? UpdateState::Known : UpdateState::Other;
}

bool install_update(const std::wstring &src, const std::wstring &hdd, std::wstring *error)
{
    // the folder holding $u: the export's layout, a TDATA\54430006 folder (another hard disk), or $u's parent; or $u itself
    std::wstring base, u;
    for (const std::wstring &c : {src + L"\\" + kExportFolder + L"\\content", src + L"\\content", src + L"\\TDATA\\54430006",
                                  src + L"\\54430006", src})
        if (is_dir(c + L"\\$u")) {
            base = c, u = c + L"\\$u";
            break;
        }
    if (u.empty() && is_file(src + L"\\" + kUpdate[0].file)) u = src;
    if (u.empty()) {
        *error = L"no $u folder, and no doa2.xbe";
        return false;
    }
    if (!known_update(u)) {
        *error = L"doa2.xbe / doa1.xbe: missing or another build";
        return false;
    }
    const std::wstring t = doa_tdata(hdd);
    if (_wcsicmp(u.c_str(), (t + L"\\$u").c_str()) == 0) return true; // the hard disk's own
    if (!copy_tree(u, t + L"\\$u", error)) return false;
    if (!base.empty() && is_dir(base + L"\\$c") && !copy_tree(base + L"\\$c", t + L"\\$c", error)) return false;
    return true;
}

std::vector<ContentItem> installed_content(const std::wstring &hdd)
{
    std::vector<ContentItem> out;
    const std::wstring t = doa_tdata(hdd);
    if (is_dir(t + L"\\$u")) out.push_back({L"$u", L"", tree_bytes(t + L"\\$u")});
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((t + L"\\$c\\*").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || fd.cFileName[0] == L'.') continue;
            std::wstring d = t + L"\\$c\\" + fd.cFileName;
            std::wstring name = content_name(d);
            out.push_back({fd.cFileName, name.empty() ? std::wstring(fd.cFileName) : name, tree_bytes(d)});
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    return out;
}

bool remove_content(const std::wstring &hdd, const std::wstring &id, std::wstring *error)
{
    // only the update folder or a content id (16 hex digits) under this title's folder
    bool hex = id.size() == 16 && std::all_of(id.begin(), id.end(), [](wchar_t c) { return iswxdigit(c) != 0; });
    if (id != L"$u" && !hex) {
        *error = L"not a content id: " + id;
        return false;
    }
    std::wstring dir = doa_tdata(hdd) + (id == L"$u" ? std::wstring(L"\\$u") : L"\\$c\\" + id);
    if (!is_dir(dir)) return true;
    if (!remove_tree(dir)) {
        *error = L"cannot delete " + dir + L" (is the game running?)";
        return false;
    }
    return true;
}

bool export_update(const std::wstring &hdd, const std::wstring &dest, std::wstring *made, std::wstring *error)
{
    const std::wstring t = doa_tdata(hdd);
    bool have_u = is_dir(t + L"\\$u"), have_c = is_dir(t + L"\\$c");
    if (!have_u && !have_c) {
        *error = L"nothing installed";
        return false;
    }
    std::wstring out = dest + L"\\" + kExportFolder + L"\\content";
    if (!make_dirs(out)) {
        *error = L"cannot make " + out;
        return false;
    }
    if (have_u && !copy_tree(t + L"\\$u", out + L"\\$u", error)) return false;
    if (have_c && !copy_tree(t + L"\\$c", out + L"\\$c", error)) return false;
    *made = dest + L"\\" + kExportFolder;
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
