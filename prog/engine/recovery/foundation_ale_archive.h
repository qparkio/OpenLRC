#pragma once
#include "foundation_physical_filesystem.h"
#include "foundation_filenames.h"

namespace lrc::foundation {
struct AleEntry {
    char name[155];
    std::uint8_t removed;
    std::int32_t offset, size;
};
static_assert(sizeof(AleEntry) == 0xa4);
struct AleOpenFile { std::int32_t entry, position; };
struct AleTreeFile { char name[56]; std::int32_t entry; };
static_assert(sizeof(AleTreeFile) == 60);
struct AleDirectory {
    char name[156];
    RawStorage directories;
    ContainerAllocator* directoryAllocator;
    RawStorage files;
    ContainerAllocator* fileAllocator;
};
static_assert(sizeof(AleDirectory) == 0xbc, "ALE directory layout needs x86");

// Native +18 resize is in-place, not +20 realloc. Close keeps the same pointer
// regardless of its return value, then asks +08 for the remaining capacity.
struct AleHandleAllocator {
    ContainerAllocator& storage;
    void (*resizeInPlace)(void* context, void* block, std::uint32_t bytes);
};
struct AleWorkspace {
    std::array<std::uint8_t, 12> header{}; // original global009B5698
};

// Explicit native lifetime: Release is the original ordinary destructor.
// The C++ destructor does not invoke it again. Callers must release successful
// objects once; invalid native failure states are detailed in the audit.
// Search/mount adaptation belongs to a separate unit, not fabricated virtuals.
class AleArchive {
public:
    AleArchive(const char* filename, DiskFileTable&, ContainerAllocator& archiveHeap,
               AleHandleAllocator, ContainerAllocator& temporaryStrings,
               FileDescriptorHeap objectDelete, FileNameCaseTables&, AleWorkspace&); // 0079C3B0
    AleArchive(const AleArchive&) = delete;
    AleArchive& operator=(const AleArchive&) = delete;
    void Release(); // 0079BDC4
    bool IsReady() const noexcept; // 0079EFC0
    bool BuildDirectoryTree(); // 0079F2FC
    std::int32_t FindEntry(const char*); // 0079EFD0
    bool Exists(const char*); // 0079FA88
    bool ExistsDirectory(const char*); // 0079FC50: descendant prefix + separator
    std::uint32_t Open(const char*, std::uint32_t flags); // 0079FE68
    std::int32_t Close(std::uint32_t); // 0079F94C: zero success, -1 failure
    std::int32_t Read(std::uint32_t, void*, std::int32_t); // 0079FF48
    std::int32_t Write(std::uint32_t, const void*, std::int32_t) const noexcept; // 007A0000, read-only
    std::int32_t Seek(std::uint32_t, std::int32_t, std::int32_t); // 007A0008
    std::int32_t Tell(std::uint32_t) const noexcept; // 007A00A0
    std::int32_t GetSize(std::uint32_t) const noexcept; // 007A00C8
    bool AcceptDirectoryOperation(const char*, std::uint32_t flags) const noexcept; // 0079FA40

    // Read-only analysis views. Not additional claimed native functions.
    const AleEntry* Entries() const noexcept { return entries_; }
    std::int32_t EntryCount() const noexcept { return entryCount_; }
    std::int32_t DirectoryOffset() const noexcept { return directoryOffset_; }
    std::int32_t DiskSlot() const noexcept { return diskSlot_; }
    const char* ArchivePath() const noexcept { return path_.data(); }
    const RawStorage& OpenFiles() const noexcept { return openFiles_; }
    const AleDirectory* DirectoryTree() const noexcept { return tree_; }

private:
    static int CompareEntries(void*, const void*, const void*); // 0079D4C0
    static int CompareDirectoryPointers(void*, const void*, const void*); // 0079D504
    static int CompareEntryKey(void*, const void*, const void*); // 0079D510
    static int CompareTreeFileKey(void*, const void*, const void*); // 0079D538
    static int CompareDirectoryKey(void*, const void*, const void*); // 0079D540
    AleDirectory* CreateDirectory(const char*); // 0079F8B0, 0079F908 root variant
    void DeleteDirectory(AleDirectory*); // 0079BF1C
    bool InsertTreeFile(AleDirectory&, char*, std::int32_t); // 0079F504
    void SortDirectory(AleDirectory&); // 0079F4A0
    AleOpenFile* ValidFile(std::uint32_t) const noexcept;
    void CloseDisk();
    DiskFileTable& table_;
    ContainerAllocator& archiveHeap_;
    AleHandleAllocator handleAllocator_;
    ContainerAllocator& temporaryAllocator_;
    FileDescriptorHeap delete_;
    FileNameCaseTables& tables_;
    AleWorkspace& workspace_;
    std::int32_t diskSlot_ = -1;
    AleEntry* entries_ = nullptr;
    std::int32_t entryCount_ = 0, directoryOffset_ = 0;
    RawStorage openFiles_;
    std::array<char, 228> path_{};
    AleDirectory* tree_ = nullptr;
};
}
