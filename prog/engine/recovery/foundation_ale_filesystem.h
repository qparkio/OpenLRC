#pragma once
#include "foundation_ale_search.h"
#include "foundation_string_format.h"

namespace lrc::foundation {
struct AleFileSystemContext {
    DiskFileTable& files;
    ContainerAllocator& archiveHeap;
    AleHandleAllocator handles;
    ContainerAllocator& strings;
    FileDescriptorHeap objects;
    FileDescriptorHeap searches;
    FileNameCaseTables& caseTables;
    AleWorkspace& archiveWorkspace;
    AleSearchWorkspace& searchWorkspace;
    FormatWorkspace& formatWorkspace;
};

// Semantic filesystem object joining the recovered archive and search bodies.
// Host references are sidecar state: the 0x10C native allocation is represented
// explicitly by nativeStorage_, not by pretending sizeof(this) is its ABI.
class AleFileSystem final : public RegisteredFileSystem {
public:
    AleFileSystem(const char* filename,AleFileSystemContext&,void* nativeStorage);
    void Destroy() override;
    void Delete(std::uint32_t flags); // 0079BDA4, ordinary cleanup then low-bit delete
    bool IsReady() override;
    std::uint32_t Open(const char*,std::uint32_t) override;
    std::int32_t Close(std::uint32_t) override;
    std::int32_t Read(std::uint32_t,void*,std::int32_t) override;
    std::int32_t Write(std::uint32_t,const void*,std::int32_t) override;
    std::int32_t Seek(std::uint32_t,std::int32_t,std::int32_t) override;
    std::int32_t Tell(std::uint32_t) override;
    std::int32_t GetSize(std::uint32_t) override;
    std::int32_t FindFirst(const char*,std::uint32_t,FileSearch&) override;
    std::int32_t FindNext(FileSearch&) override;
    std::int32_t FindClose(FileSearch&) override;
    void GetPhysicalPath(const char*,StringBuffer&) override;
    bool FormatPhysicalName(const char*,StringBuffer&); // 0079FA54, bool return
    bool Exists(const char*) override;
    bool ExistsPath(const char*) override;
    bool IsArchive() override; // shared 00525288, six-byte constant one
    bool RenameFile(const char*,const char*,std::uint32_t) const noexcept; // 00492ED0
    bool RemoveFile(const char*,std::uint32_t) noexcept override; // shared 0049627C
    bool CreateDirectories(const char*,std::uint32_t) const noexcept; // shared 0079FA40
    bool DeleteDirectory(const char*,std::uint32_t) const noexcept; // shared 0079FA40
    AleArchive& Archive() noexcept {return archive_;}
    const AleArchive& Archive() const noexcept {return archive_;}
    void* NativeStorage() const noexcept {return nativeStorage_;}
private:
    AleSearch Search() noexcept;
    AleFileSystemContext& context_;
    void* nativeStorage_;
    AleArchive archive_;
};

// 0079C2E4: allocate 0x10C, construct, delete if not ready, then Register.
// Registration failure intentionally does not delete the constructed object.
AleFileSystem* MountAleFileSystem(FileSystemRegistry&,const char* filename,
                                std::int32_t priority,AleFileSystemContext&);
}
