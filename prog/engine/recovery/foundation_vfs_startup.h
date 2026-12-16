#pragma once
#include "foundation_vfs_bootstrap.h"
#include "foundation_ale_filesystem.h"
#include <vector>

namespace lrc::foundation {
// Borrowed view of native String's count/data words. Count includes NUL, and
// a null pointer or nonpositive count yields the original shared empty string.
struct FileSystemStartupPath {std::int32_t byteCount;const char* data;};
struct FileSystemStartupConfig {
    const char* root; // native configuration +90, nullable
    std::vector<FileSystemStartupPath> additional; // native Tab<String> +94
};
class FileSystemManifestApi {
public:
    virtual ~FileSystemManifestApi()=default;
    virtual void* Open(const char* filename,const char* mode)=0;
    virtual char* ReadLine(char* destination,std::int32_t capacity,void* file)=0;
    virtual std::int32_t Close(void* file)=0;
};
class CrtFileSystemManifestApi final:public FileSystemManifestApi {
public:
    void* Open(const char*,const char*) override;
    char* ReadLine(char*,std::int32_t,void*) override;
    std::int32_t Close(void*) override;
};
enum class FileSystemStartupFailure {RootPath,AdditionalPath,Archive};
struct FileSystemStartupDiagnostics {
    void* context;
    void (*setContext)(void*,const char* source,std::int32_t line);
    // Native diagnostic formatter arguments. index is meaningful only for
    // AdditionalPath; the borrowed path can be null for RootPath.
    void (*report)(void*,FileSystemStartupFailure,std::int32_t index,const char* path);
};
struct FileSystemStartupContext {
    FileSystemRegistry& registry;
    ContainerAllocator& allocator;
    FileNameCaseTables& caseTables;
    AnsiCharacterApi characters;
    PhysicalMountContext& physical;
    AleFileSystemContext& archives;
    FileSystemManifestApi& manifest;
    FileSystemStartupDiagnostics diagnostics;
};
void InitializeAleFileSystems(FileSystemStartupConfig&,FileSystemStartupContext&); // 00793B6C
void ShutdownAleFileSystems(FileSystemRegistry&); // 00793D1C
}
