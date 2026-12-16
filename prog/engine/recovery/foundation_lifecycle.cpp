#include "foundation_lifecycle.h"
#include "resource_loading.h"
#include "LrcLog.h"
#include <cstring>
#include <windows.h>
#include <mmsystem.h>

namespace lrc::foundation {
void ConstructModuleBase(ModuleRecord& record,std::int32_t priority){record.virtualTable=0xa0fc80;record.priority=priority;}
void ConstructMaskedModule(ModuleRecord& record,std::uint32_t mask,std::int32_t priority){
    ConstructModuleBase(record,priority);record.virtualTable=0xa0fc94;record.mask=mask;record.state=0;
}
void DestroyModuleBase(ModuleRecord& record){record.virtualTable=0xa0fc80;}
void DeleteModuleBase(ModuleRecord* record,std::uint32_t flags,ModuleDelete heap){
    DestroyModuleBase(*record);if(flags&1)heap.release(heap.context,record);
}
void ForceShutdownModule(InitializationModule& module){
    if(module.record.state){module.record.state=0;module.shutdown(module);}
}
void InitializeMaskedModule(InitializationModule& module,std::uint32_t flags){
    const char* modName = module.name ? module.name(module) : "(null)";
    if(module.record.state==0&&(module.record.mask&flags)){
        LrcLog("[MODULE_INIT] Starting initialization of module: %s (mask: 0x%08X)\n", modName, module.record.mask);
        module.record.state=-1;
        module.initialize(module);
        module.record.state=1;
        LrcLog("[MODULE_INIT] Finished initialization of module: %s\n", modName);
    }
    if (module.name) module.name(module);
}
void ShutdownMaskedModule(InitializationModule& module,std::uint32_t flags){
    if(module.record.state>0&&(module.record.mask&flags)){
        module.record.state=-1;module.shutdown(module);module.record.state=0;
    }
    module.name(module);
}
std::uint32_t Win32EngineClock::Milliseconds(){return timeGetTime();}
void Win32EngineClock::SleepAlertable(std::uint32_t duration){SleepEx(duration,TRUE);}
std::uint32_t ReadEngineMilliseconds(EngineClock& clock){return clock.Milliseconds();}
void ResetEngineTime(EngineTimeState& state,EngineClock& clock){state.baseline=clock.Milliseconds();state.reset=1;}
void SetEngineElapsedTime(EngineTimeState& state,EngineClock& clock,std::uint32_t elapsed){state.baseline=clock.Milliseconds()-elapsed;}
void SleepEngineThread(EngineClock& clock,std::uint32_t duration){
    lrc::resources::ResourceLoadingRuntime runtime;
    runtime.platformContext=&clock;
    runtime.sleepEx=[](void* context,std::uint32_t milliseconds,bool){
        static_cast<EngineClock*>(context)->SleepAlertable(milliseconds);return std::uint32_t{0};
    };
    lrc::resources::SleepForResourceLoading(runtime,duration);
}

ModuleRegistry::ModuleRegistry(ContainerAllocator& allocator) noexcept:allocator_(&allocator){
    static_assert(sizeof(InitializationModule*)==4,"original module registry uses x86 pointers");
}
ModuleRegistry::~ModuleRegistry(){if(storage_.data)allocator_->release(allocator_->context,storage_.data);}
InitializationModule* ModuleRegistry::At(std::int32_t index) const noexcept{return reinterpret_cast<InitializationModule**>(storage_.data)[index];}
bool ModuleRegistry::Remove(InitializationModule* module){
    if(!module)return false;
    for(std::int32_t index=0;index<storage_.count;++index)if(At(index)==module){
        if(storage_.count-index-1>0)std::memmove(storage_.data+index*4,storage_.data+(index+1)*4,static_cast<std::uint32_t>(storage_.count-index-1)*4);
        --storage_.count;return true;
    }
    return false;
}
void ModuleRegistry::Append(InitializationModule* module){
    if(storage_.count+1>storage_.capacity){
        auto requested=static_cast<std::uint32_t>((storage_.count+8)/8*8)*4;
        auto* replacement=static_cast<unsigned char*>(allocator_->reallocate(allocator_->context,storage_.data,requested));
        auto actual=allocator_->getSize(allocator_->context,replacement);
        if(!replacement){InsertRecords(storage_,*allocator_,storage_.count,1,4,&module,8);return;}
        storage_.data=replacement;storage_.capacity=static_cast<std::int32_t>(actual>>2);
    }
    reinterpret_cast<InitializationModule**>(storage_.data)[storage_.count++]=module;
}
void ModuleRegistry::Register(InitializationModule* module){
    if(!module)return;
    Remove(module);
    const auto priority=module->record.priority;
    if(storage_.count>0){
        if(priority>At(0)->record.priority){InsertRecords(storage_,*allocator_,0,1,4,&module,8);return;}
        for(std::int32_t index=1;index<storage_.count;++index)
            if(priority<=At(index-1)->record.priority&&priority>At(index)->record.priority){
                InsertRecords(storage_,*allocator_,index,1,4,&module,8);return;
            }
    }
    Append(module);
}
void ModuleRegistry::Request(std::uint32_t mask) noexcept{pending_|=mask;}
std::uint32_t ModuleRegistry::Requested(std::uint32_t mask) const noexcept{return pending_&mask;}
void ModuleRegistry::Initialize(std::uint32_t flags,EngineClock& clock,EngineTimeState& time,LifecycleCallbacks& callbacks){
    pending_&=0x7fffffffu;
    clock.Milliseconds(); // native 00453994 after this is a verified single RET
    for(std::int32_t index=0;index<storage_.count;++index){
        const auto started=clock.Milliseconds();
        if(callbacks.yield)callbacks.yield(callbacks.context);
        At(index)->name(*At(index));
        At(index)->initializeMasked(*At(index),flags);
        At(index)->name(*At(index));
        if(started!=clock.Milliseconds())At(index)->name(*At(index));
    }
    clock.Milliseconds();pending_&=~(flags|0x80000000u);ResetEngineTime(time,clock);
    if(callbacks.yield)callbacks.yield(callbacks.context);
}
void ModuleRegistry::Shutdown(std::uint32_t flags,EngineClock& clock,LifecycleCallbacks& callbacks){
    clock.Milliseconds();
    for(std::int32_t index=storage_.count-1;index>=0;--index){
        const auto started=clock.Milliseconds();
        At(index)->name(*At(index));
        At(index)->shutdownMasked(*At(index),flags);
        At(index)->name(*At(index));
        if(started!=clock.Milliseconds())At(index)->name(*At(index));
    }
    // Original shutdown creates a fresh empty String, substitutes a default
    // allocator only when the current one is null, formats then releases it.
    auto& allocator=callbacks.strings?*callbacks.strings:callbacks.defaultStrings(callbacks.context);
    StringBuffer statistics(allocator);callbacks.formatMemoryStatistics(callbacks.context,statistics);clock.Milliseconds();
}
void ModuleRegistry::InitializeGlobals(ContainerAllocator& allocator,LifecycleExitRegistration callbacks){
    storage_={};allocator_=&allocator; // pending bits are intentionally untouched
    callbacks.add(callbacks.context,[](void* value){static_cast<ModuleRegistry*>(value)->ReleaseArrayOnly();},this);
}
void ModuleRegistry::ReleaseArrayOnly(){if(storage_.data)allocator_->release(allocator_->context,storage_.data);}
}
