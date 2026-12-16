#pragma once

#include "foundation_vfs.h"
#include <mutex>

namespace lrc::foundation {

// The linked 2003 CRT uses 32-bit time fields and a 260-byte find name.
struct DiskFindData32 {
    std::uint32_t attributes;
    std::int32_t created, accessed, modified;
    std::uint32_t size;
    char name[260];
};
static_assert(sizeof(DiskFindData32) == 0x118);

// CRT/OS boundary; the recovered physical filesystem controls path building,
// flag conversion, slot ownership, lock order and search filtering itself.
class DiskFileApi {
public:
    virtual ~DiskFileApi() = default;
    virtual char* FullPath(char* destination, const char*, std::uint32_t capacity) = 0;
    virtual void* Open(const char* name, const char* mode) = 0;
    virtual std::int32_t Close(void*) = 0;
    virtual std::uint32_t Read(void* destination, std::uint32_t bytes, void* file) = 0;
    virtual std::uint32_t Write(const void* source, std::uint32_t bytes, void* file) = 0;
    virtual std::int32_t Seek(void* file, std::int32_t offset, std::int32_t origin) = 0;
    virtual std::int32_t Tell(void*) = 0;
    virtual std::int32_t Descriptor(void*) = 0;
    virtual std::int32_t FileLength(std::int32_t descriptor) = 0;
    virtual std::int32_t Access(const char* path, std::int32_t mode) = 0;
    virtual std::int32_t Rename(const char* from, const char* to) = 0;
    virtual std::int32_t Remove(const char* path) = 0;
    virtual std::int32_t MakeDirectory(const char* path) = 0;
    virtual std::int32_t DeleteDirectory(const char* path) = 0;
    virtual std::int32_t ErrorNumber() = 0;
    virtual std::int32_t FindFirst(const char* pattern, DiskFindData32&) = 0;
    virtual std::int32_t FindNext(std::int32_t search, DiskFindData32&) = 0;
    virtual std::int32_t FindClose(std::int32_t search) = 0;
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
};

// Working Windows CRT provider, not an always-success placeholder. A shared
// instance owns the lock used by all filesystems sharing the same file table.
class CrtDiskFileApi final : public DiskFileApi {
public:
    char* FullPath(char*, const char*, std::uint32_t) override;
    void* Open(const char*, const char*) override;
    std::int32_t Close(void*) override;
    std::uint32_t Read(void*, std::uint32_t, void*) override;
    std::uint32_t Write(const void*, std::uint32_t, void*) override;
    std::int32_t Seek(void*, std::int32_t, std::int32_t) override;
    std::int32_t Tell(void*) override;
    std::int32_t Descriptor(void*) override;
    std::int32_t FileLength(std::int32_t) override;
    std::int32_t Access(const char*, std::int32_t) override;
    std::int32_t Rename(const char*, const char*) override;
    std::int32_t Remove(const char*) override;
    std::int32_t MakeDirectory(const char*) override;
    std::int32_t DeleteDirectory(const char*) override;
    std::int32_t ErrorNumber() override;
    std::int32_t FindFirst(const char*, DiskFindData32&) override;
    std::int32_t FindNext(std::int32_t, DiskFindData32&) override;
    std::int32_t FindClose(std::int32_t) override;
    void Lock() override;
    void Unlock() override;
private:
    std::recursive_mutex mutex_;
};

struct DiskFileTable {
    DiskFileApi& api;
    std::array<void*, 512> files{}; // native9B5820, shared with archive mounts
    bool synchronized = false;   // native9B6034; reservation and close only
};
struct DiskSearchWorkspace {
    std::array<char, 256> path{}; // native9B6040; next archive scratch starts9B6140
};

class PhysicalFileSystem : public RegisteredFileSystem {
public:
    PhysicalFileSystem(const char* root, DiskFileTable&, ContainerAllocator& temporaryStrings,
                       FileDescriptorHeap searchHeap, DiskSearchWorkspace&); // 0079C138
    void Destroy() override; // native base deleting destructor, no handle close
    bool IsReady() override;
    std::uint32_t Open(const char*, std::uint32_t flags) override; // 0079D548
    std::int32_t Close(std::uint32_t id) override;                // 0079D910
    std::int32_t Read(std::uint32_t id, void*, std::int32_t) override; // 0079D99C
    std::int32_t Write(std::uint32_t id, const void*, std::int32_t) override; // 0079D9BC
    std::int32_t Seek(std::uint32_t id, std::int32_t, std::int32_t) override; // 0079D9DC
    std::int32_t Tell(std::uint32_t id) override;                  // 0079D9FC
    std::int32_t GetSize(std::uint32_t id) override;               // 0079DA10
    std::int32_t FindFirst(const char*, std::uint32_t, FileSearch&) override;
    std::int32_t FindNext(FileSearch&) override;                  // 007A0B54
    std::int32_t FindClose(FileSearch&) override;
    std::int32_t BeginSearch(const char*, std::uint32_t, FileSearch*); // 007A09E8, nullable record
    std::int32_t EndSearch(FileSearch*);                          // 007A0C1C, nullable record
    bool Exists(const char*) override;                           // 0079EAD0, access mode4
    bool ExistsPath(const char*) override;                       // 0079ED6C, access mode0
    bool IsArchive() override;                                  // 007EF7E8, native false slot
    bool RenameFile(const char* from, const char* to, std::uint32_t flags); // 0079DA2C
    bool RemoveFile(const char*, std::uint32_t flags) override;   // 0079DF78
    bool CreateDirectories(const char*, std::uint32_t flags);     // 0079E1DC
    bool DeleteDirectory(const char*, std::uint32_t flags);       // 0079E570
    void GetPhysicalPath(const char*, StringBuffer& output) override; // 0079E7D4
    const char* Root() const noexcept { return root_.data(); }
private:
    struct SearchState;
    void DeleteSearch(SearchState*); // 007A01D8: findclose even for a failed handle
    void PublishSearch(FileSearch&, const SearchState&);
    DiskFileTable& table_;
    ContainerAllocator& temporaryAllocator_;
    FileDescriptorHeap searchHeap_;
    DiskSearchWorkspace& workspace_;
    std::array<char, 128> root_{};
};

} // namespace lrc::foundation
