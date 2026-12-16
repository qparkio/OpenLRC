#pragma once
#include "foundation_filenames.h"
#include "foundation_lifecycle.h"
#include <array>
#include <cstddef>
#include <stdexcept>

namespace lrc::foundation {
struct ModuleSearchPath {
    RawStorage storage;
    ContainerAllocator* allocator;
    const char* CStr() const noexcept;
};
struct FileSystemModuleState {
    ModuleRecord module;
    std::array<char,128> rootBuffer;
    const char* root;
    RawStorage paths;
    ContainerAllocator* pathAllocator;
    ModuleSearchPath& Path(std::int32_t) const noexcept;
};
static_assert(sizeof(ModuleSearchPath)==16,"native x86 String records");
static_assert(offsetof(FileSystemModuleState,root)==0x90);
static_assert(offsetof(FileSystemModuleState,paths)==0x94);
static_assert(sizeof(FileSystemModuleState)==0xa4);

struct SortScratchState {
    std::int32_t capacity; // 009B5628, bytes per record, not total allocation
    unsigned char* allocation; // 009B562C
    unsigned char* temporary; // 009B5630, allocation+stride during a sort
};
void InitializeSortScratch(SortScratchState&); // 0079708C, does not free old allocation
void ReleaseSortScratch(SortScratchState&,ContainerAllocator&); // 00795774
void InitializeSortModule(SortScratchState&); // 00793D2C
void ShutdownSortModule(SortScratchState&,ContainerAllocator&); // 00793D34
const char* FileSystemModuleName() noexcept; // 00793B64, "ale"
const char* SortModuleName() noexcept; // 00793D24, "qusort"

struct CoreStartupState {
    FileSystemModuleState files;
    ModuleRecord sorting;
    RawStorage diagnosticContexts; // 009B55C4..CC; contained entries are not owned here
    ContainerAllocator* contextAllocator;
};
// Native +1C returns bool AllocationHasCapacity. It is not realloc.
struct SearchPathCapacityQuery {void* context;bool (*test)(void*,void*,std::uint32_t);};
class InvalidSearchPathCapacity final:public std::logic_error {
public:InvalidSearchPathCapacity():std::logic_error("native search-path growth stores bool 1 as data pointer"){}
};
void AddModuleSearchPath(FileSystemModuleState&,const char*,ContainerAllocator& strings,
                        CrtCaseComparison,SearchPathCapacityQuery); // 00793D78
void InitializeCoreStartupState(CoreStartupState&,ContainerAllocator& paths,
    void* context,ContainerAllocator& (*defaultContexts)(void*),LifecycleExitRegistration); // 00794038
void ReleaseDiagnosticContextArray(CoreStartupState&); // 007940D8
void DestroyFileSystemModule(FileSystemModuleState&); // 007940F0 global instance body
void DestroySortModule(ModuleRecord&); // 007941D4 global instance body
void DeleteFileSystemModule(FileSystemModuleState*,std::uint32_t,ModuleDelete); // 007939FC
void DeleteSortModule(ModuleRecord*,std::uint32_t,ModuleDelete); // 00793AF8

void RegisterCoreModules(ModuleRegistry&,InitializationModule& sorting,InitializationModule& files); // 00794270
struct CoreEngineCallbacks {
    void* context;
    void (*initializeMemory)(void*); // 007A8054
    void (*flushLog)(void*); // 007A3400
    void (*afterShutdown)(void*)=nullptr; // optional global009B55F4
};
void InitializeCoreModules(ModuleRegistry&,InitializationModule& sorting,InitializationModule& files,
    EngineClock&,EngineTimeState&,LifecycleCallbacks&,CoreEngineCallbacks&); // 00794258
void ShutdownCoreModules(ModuleRegistry&,EngineClock&,LifecycleCallbacks&,CoreEngineCallbacks&); // 00794238
}
