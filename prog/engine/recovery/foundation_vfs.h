#pragma once

#include "foundation_file_streams.h"
#include "foundation_containers.h"

namespace lrc::foundation {
struct FileNameCaseTables;
struct AnsiCharacterApi;

// FindFirst/Next copy this complete 0x150-byte record. Fields not interpreted
// by the registry remain opaque backend data, rather than invented filenames.
struct FileSearch {
    std::int32_t filesystemIndex; // +00, -1 before FindFirst
    std::uint32_t backendHandle;  // +04, backend-defined
    char pattern[228];           // +08, 227 copied bytes and NUL
    std::uint32_t flags;         // +EC, only low byte of FindFirst flags saved
    std::array<std::uint8_t, 96> backendData; // +F0..+14F
};
static_assert(sizeof(FileSearch) == 0x150);
static_assert(offsetof(FileSearch, flags) == 0xec);

// Semantic interface for the native filesystem registry. Implementations of
// OS/archive operations are distinct recovery units, not supplied as stubs.
class RegisteredFileSystem : public FileSystemIo {
public:
    virtual void Destroy() = 0;                    // native deleting slot +00, flag 1
    virtual bool IsReady() = 0;                    // +04
    virtual std::uint32_t Open(const char*, std::uint32_t flags) = 0; // +08, -1 failure
    virtual std::int32_t Close(std::uint32_t id) = 0; // +0C, any nonzero is success
    virtual std::int32_t GetSize(std::uint32_t id) = 0; // +20
    virtual bool RemoveFile(const char*,std::uint32_t flags) = 0; // +28
    virtual std::int32_t FindFirst(const char*, std::uint32_t flags, FileSearch&) = 0; // +2C
    virtual std::int32_t FindNext(FileSearch&) = 0;  // +30
    virtual std::int32_t FindClose(FileSearch&) = 0; // +34
    virtual void GetPhysicalPath(const char*, StringBuffer& output) = 0; // +40
    virtual bool Exists(const char* path) = 0;     // +44, backend readable-path test
    virtual bool ExistsPath(const char* path) = 0; // +48, backend presence test
    virtual bool IsArchive() = 0;                 // +4C, selects flags8/10 exclusion
};

struct FileDescriptorHeap {
    void* context;
    void* (*allocate)(void*, std::uint32_t bytes); // native global9B6A38 +10
    void (*release)(void*, void* descriptor);     // global operator delete7A792C
};
struct FileOpenObserver {
    void* context = nullptr;
    void (*opened)(void*, const char* normalizedName, std::uint32_t flags) = nullptr;
};
// The original FindNext scratch record is a process-global at 009B56C0. Keep
// sharing explicit, including modifications by nested backend callbacks.
struct FileSearchWorkspace { FileSearch temporary{}; };

class FileSystemRegistry {
public:
    FileSystemRegistry(ContainerAllocator& entriesAllocator, FileDescriptorHeap,
                       FileSearchWorkspace&) noexcept;
    ~FileSystemRegistry();
    FileSystemRegistry(const FileSystemRegistry&) = delete;
    FileSystemRegistry& operator=(const FileSystemRegistry&) = delete;
    RegisteredFileSystem* Register(RegisteredFileSystem*, std::int32_t priority); // 0079C1A8
    void Clear();                                                   // 0079C038
    FileHandle* Open(const char* name, std::uint32_t flags);           // 0079CB54
    bool Close(FileHandle*);                                        // 0079CF40
    std::int32_t GetSize(FileHandle&);                               // 0079D02C
    bool FindFirst(const char* pattern, std::uint32_t flags, FileSearch*); // 0079C9EC
    bool FindNext(FileSearch&);                                     // 0079CA74
    std::int32_t FindClose(FileSearch&);                             // 0079CB30
    bool Exists(const char* name, std::uint32_t flags);              // 0079D03C, canonicalizes name
    bool ExistsPath(const char* name, std::uint32_t flags);          // 0079D190, no canonicalization
    bool ResolvePhysicalPath(StringBuffer& name, ContainerAllocator& temporaryStrings); // 0079D210
    bool RemoveFile(const char* name,std::uint32_t flags); // 0079CC1C
    void MigrateAllocator(ContainerAllocator&,FileNameCaseTables&,AnsiCharacterApi); // 007A0148
    void ReleaseArrayOnly(); // 007A0130, process-exit body leaves stored words unchanged
    void ResetStartupStorage(ContainerAllocator&) noexcept; // 007A00FC storage part; host helper
    ContainerAllocator& EntriesAllocator() const noexcept {return *allocator_;}
    void SetOpenObserver(FileOpenObserver observer) noexcept { observer_ = observer; }
    std::int32_t Count() const noexcept { return entries_.count; }
    RegisteredFileSystem* At(std::int32_t index) const noexcept;
    // Mutable raw storage represents the actual process-global Tab. This is a
    // host integration accessor, with no claimed original function address.
    RawStorage& Entries() noexcept { return entries_; }
private:
    RawStorage entries_;
    ContainerAllocator* allocator_;
    FileDescriptorHeap descriptorHeap_;
    FileSearchWorkspace& workspace_;
    FileOpenObserver observer_;
};

} // namespace lrc::foundation
