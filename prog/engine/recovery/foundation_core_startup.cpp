#include "foundation_core_startup.h"
#include <algorithm>
#include <cstring>

namespace lrc::foundation {
const char* ModuleSearchPath::CStr() const noexcept {
    return storage.data&&storage.count>0?reinterpret_cast<const char*>(storage.data):"";
}
ModuleSearchPath& FileSystemModuleState::Path(std::int32_t index) const noexcept {
    return reinterpret_cast<ModuleSearchPath*>(paths.data)[index];
}
void InitializeSortScratch(SortScratchState& scratch){scratch.allocation=nullptr;scratch.temporary=nullptr;scratch.capacity=0;}
void ReleaseSortScratch(SortScratchState& scratch,ContainerAllocator& allocator){
    if(scratch.allocation)allocator.release(allocator.context,scratch.allocation);
    InitializeSortScratch(scratch);
}
void InitializeSortModule(SortScratchState& scratch){InitializeSortScratch(scratch);}
void ShutdownSortModule(SortScratchState& scratch,ContainerAllocator& allocator){ReleaseSortScratch(scratch,allocator);}
const char* FileSystemModuleName() noexcept{return "ale";}
const char* SortModuleName() noexcept{return "qusort";}

void AddModuleSearchPath(FileSystemModuleState& module,const char* path,ContainerAllocator& strings,
                        CrtCaseComparison comparison,SearchPathCapacityQuery capacityQuery){
    if(!path)return;
    for(std::int32_t index=0;index<module.paths.count;++index)
        if(EqualNormalizedFileNames(path,module.Path(index).CStr(),strings,comparison))return;
    StringBuffer temporary(strings);temporary.Assign(path);
    ModuleSearchPath source{temporary.Storage(),&strings};
    auto& storage=module.paths;auto& allocator=*module.pathAllocator;
    auto index=storage.count;
    if(storage.count+1>storage.capacity){
        const auto requested=static_cast<std::uint32_t>(std::max(storage.count+1,storage.capacity+8))*16;
        const bool fits=capacityQuery.test(capacityQuery.context,storage.data,requested);
        const auto actual=allocator.getSize(allocator.context,storage.data);
        if(fits){
            // Original 00793EF3 stores movzx(bool) as data, then writes through
            // address 1+index*16. A consistent Tab capacity makes this branch
            // unreachable: requested >= (capacity+8)*16 > allocation size.
            // Retain the corrupt prefix for inspection and stop before UB.
            storage.capacity=static_cast<std::int32_t>(actual>>4);
            storage.data=reinterpret_cast<unsigned char*>(std::uintptr_t{1});
            ++storage.count;
            // Native would fault before destroying this temporary. Its bytes
            // are intentionally outside the valid-input ownership contract.
            throw InvalidSearchPathCapacity();
        }
        index=InsertRecords(storage,allocator,storage.count,1,16,&source,8);
        if(index<0)return;
    }else ++storage.count;
    auto& destination=module.Path(index);
    destination.allocator=source.allocator;destination.storage.capacity=0;destination.storage.count=0;
    if(!source.storage.count)destination.storage.data=nullptr;
    else{
        destination.storage.data=static_cast<unsigned char*>(strings.allocate(strings.context,static_cast<std::uint32_t>(source.storage.count)));
        const auto actual=strings.getSize(strings.context,destination.storage.data);
        if(!destination.storage.data)return;
        destination.storage.capacity=static_cast<std::int32_t>(actual);
    }
    destination.storage.count=source.storage.count;
    if(source.storage.count)std::memcpy(destination.storage.data,source.storage.data,static_cast<std::uint32_t>(source.storage.count));
}
void ReleaseDiagnosticContextArray(CoreStartupState& state){
    if(state.diagnosticContexts.data)state.contextAllocator->release(state.contextAllocator->context,state.diagnosticContexts.data);
}
void DestroyFileSystemModule(FileSystemModuleState& module){
    for(std::int32_t index=0;index<module.paths.count;++index){
        auto& path=module.Path(index);
        if(path.storage.data)path.allocator->release(path.allocator->context,path.storage.data);
    }
    if(module.paths.data)module.pathAllocator->release(module.pathAllocator->context,module.paths.data);
    DestroyModuleBase(module.module);
}
void DestroySortModule(ModuleRecord& module){DestroyModuleBase(module);}
void DeleteFileSystemModule(FileSystemModuleState* module,std::uint32_t flags,ModuleDelete heap){
    DestroyFileSystemModule(*module);if(flags&1)heap.release(heap.context,module);
}
void DeleteSortModule(ModuleRecord* module,std::uint32_t flags,ModuleDelete heap){
    DestroySortModule(*module);if(flags&1)heap.release(heap.context,module);
}
void InitializeCoreStartupState(CoreStartupState& state,ContainerAllocator& paths,void* context,
                               ContainerAllocator& (*defaultContexts)(void*),LifecycleExitRegistration exits){
    auto& contexts=defaultContexts(context);
    state.diagnosticContexts={};state.contextAllocator=&contexts;
    exits.add(exits.context,[](void* value){ReleaseDiagnosticContextArray(*static_cast<CoreStartupState*>(value));},&state);
    ConstructMaskedModule(state.files.module,8,100);state.files.module.virtualTable=0xa0ea10;
    state.files.paths={};state.files.pathAllocator=&paths;
    state.files.rootBuffer[0]=0;state.files.root=state.files.rootBuffer.data();
    exits.add(exits.context,[](void* value){DestroyFileSystemModule(*static_cast<FileSystemModuleState*>(value));},&state.files);
    ConstructMaskedModule(state.sorting,32,100);state.sorting.virtualTable=0xa0ea2c;
    exits.add(exits.context,[](void* value){DestroySortModule(*static_cast<ModuleRecord*>(value));},&state.sorting);
}
void RegisterCoreModules(ModuleRegistry& registry,InitializationModule& sorting,InitializationModule& files){
    registry.Register(&sorting);registry.Register(&files);
}
void InitializeCoreModules(ModuleRegistry& registry,InitializationModule& sorting,InitializationModule& files,
                          EngineClock& clock,EngineTimeState& time,LifecycleCallbacks& lifecycle,CoreEngineCallbacks& callbacks){
    callbacks.initializeMemory(callbacks.context);RegisterCoreModules(registry,sorting,files);
    registry.Initialize(0x28,clock,time,lifecycle);
}
void ShutdownCoreModules(ModuleRegistry& registry,EngineClock& clock,LifecycleCallbacks& lifecycle,CoreEngineCallbacks& callbacks){
    callbacks.flushLog(callbacks.context);registry.Shutdown(0x7fffffff,clock,lifecycle);
    if(callbacks.afterShutdown)callbacks.afterShutdown(callbacks.context);
    callbacks.flushLog(callbacks.context);
}
}
