#pragma once
// The games' saves on the emulated Xbox hard disk: UDATA\<title> (one folder a save, SaveMeta.xbx names it) and
// TDATA\<title> (3 keeps its one save there, DOA3SAVE.DAT), under <hdd>\Partition1; the standard Xbox layout. Nothing here deletes a save: what a restore or an import
// replaces is first moved into a dated backup.
#include <string>
#include <vector>

namespace saves {

struct Slot {
    std::wstring name;   // SaveMeta.xbx "Name="; a file of TDATA: its name
    long long time;      // last written, seconds since 1970
    std::wstring folder; // its folder in UDATA\<title>; "" a file of TDATA
};

struct Backup {
    std::wstring dir;  // the backup's folder (UDATA, TDATA inside)
    std::wstring note; // what made it: "" by hand, "before-restore", "before-import"
    long long time;    // when it was made
    int slots;
};

// The game whose saves these are: its title id folder name ("54430006" Dead or Alive Ultimate, 1 and 2)
void set_title(const std::wstring &title);
std::wstring our_root(const std::wstring &hdd);               // <hdd>\Partition1
bool has_saves(const std::wstring &root);                     // a save there (not just the title's icons)
std::wstring find_root(const std::wstring &folder);           // where the title's saves are in a chosen folder: it, its Partition1 ...; "" none
std::vector<Slot> slots(const std::wstring &root);            // newest first
std::vector<Backup> backups(const std::wstring &backup_root); // newest first

// A copy of root's saves in backup_root\<date>[_note]; *made = its folder
bool backup(const std::wstring &root, const std::wstring &backup_root, const std::wstring &note, std::wstring *made,
            std::wstring *error);
// to's saves moved into a backup (note), then from's copied to `to` (restore a backup, import)
bool replace(const std::wstring &from, const std::wstring &to, const std::wstring &backup_root, const std::wstring &note,
             std::wstring *made, std::wstring *error);

} // namespace saves
