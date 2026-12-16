#pragma once
#include "foundation_physical_filesystem.h"
#include "foundation_filenames.h"
#include "foundation_synchronization.h"

namespace lrc::foundation {
struct ProcessExitRegistration {
    void* context;
    void (*add)(void*,void (*callback)(void*),void* callbackContext);
};
// 007A00FC. Intended for process-global initialization, not an owning reset:
// existing registry/lock storage is overwritten without being released.
void InitializeFileSystemGlobals(FileSystemRegistry&,FileSynchronizationState&,
    ContainerAllocator& defaultAllocator,ProcessExitRegistration);
std::int32_t GetFileDescriptor(FileHandle*,DiskFileTable&); // 0079CBF4, CRT descriptor

struct PhysicalMountContext {
    DiskFileTable& files;
    ContainerAllocator& strings;
    FileDescriptorHeap objects;
    FileDescriptorHeap searches;
    DiskSearchWorkspace& searchWorkspace;
};
class MountedPhysicalFileSystem final:public PhysicalFileSystem {
public:
    MountedPhysicalFileSystem(const char*,PhysicalMountContext&,void* nativeStorage);
    void Destroy() override;
    void Delete(std::uint32_t flags); // 0079BD84, native base deleting wrapper
    void* NativeStorage() const noexcept {return nativeStorage_;}
private:
    FileDescriptorHeap objectHeap_;
    void* nativeStorage_;
};
// 0079C09C: allocate 0x84, construct if nonnull, then Register even on null.
// Invalid priority/failed Register does not destroy the allocated object.
MountedPhysicalFileSystem* MountPhysicalFileSystem(FileSystemRegistry&,const char*,
    std::int32_t priority,PhysicalMountContext&);
}
