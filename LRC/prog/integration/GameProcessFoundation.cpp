#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "GameProcessFoundation.h"
#include "GameState.h"
#include "recovery/foundation_synchronization.h"
#include <windows.h>
#include <cstdlib>
#include <cstdio>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
namespace f=foundation;
struct ExitEntry { void (*callback)(void*); void* object; };
std::vector<ExitEntry> exitEntries;
bool exitsInstalled=false;
void runProcessExits() {
    while (!exitEntries.empty()) {
        const auto entry=exitEntries.back();
        exitEntries.pop_back();
        entry.callback(entry.object);
    }
}
void addProcessExit(void*,void (*callback)(void*),void* object) {
    if (!exitsInstalled) {
        if (std::atexit(&runProcessExits)!=0) throw std::bad_alloc();
        exitsInstalled=true;
    }
    exitEntries.push_back({callback,object});
}
f::LifecycleExitRegistration processExits() { return {nullptr,&addProcessExit}; }

// The CRT's heap-init caller007bf705 passes1, so007c8351 calls
// HeapCreate(0,0x1000,0). It is separate from the recovered dlmalloc heap.
void* createCrtHeap() {
    auto* heap=::HeapCreate(0,0x1000,0);
    if (!heap) throw std::bad_alloc();
    return heap;
}

class ProcessMoreCorePlatform final:public memory::MoreCorePlatform {
public:
    explicit ProcessMoreCorePlatform(f::EngineDiagnostics*& diagnostics):diagnostics_(diagnostics) {}
    std::uint32_t Allocate(std::uint32_t address,std::uint32_t bytes,std::uint32_t type,
        std::uint32_t protection) override {
        return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
            ::VirtualAlloc(reinterpret_cast<void*>(address),bytes,type,protection)));
    }
    bool Free(std::uint32_t address,std::uint32_t bytes,std::uint32_t type) override {
        return ::VirtualFree(reinterpret_cast<void*>(address),bytes,type)!=FALSE;
    }
    void Report(memory::MoreCoreFailure failure,std::uint32_t bytes,std::uint32_t committed,
        std::int32_t regions) override {
        diagnostics_->SetContext("../..\\prog/engine/memory\\win32_more_core.cpp",
            failure==memory::MoreCoreFailure::InitialReservation?39:
            failure==memory::MoreCoreFailure::AdditionalReservation?100:83);
        if (failure==memory::MoreCoreFailure::InitialReservation)
            diagnostics_->FatalImmediate("assert");
        else if (failure==memory::MoreCoreFailure::AdditionalReservation)
            diagnostics_->FatalImmediate("cannot allocate %d bytes\ntotal commited by now: %d\nusedPools=%d first_pool_sz=%d next_pool_sz=%d",
                bytes,committed,regions,0x20000000,0x08000000);
        else diagnostics_->FatalImmediate("cannot map another %d bytes\ntotal commited by now: %d\nusedPools=%d first_pool_sz=%d next_pool_sz=%d",
                bytes,committed,regions,0x20000000,0x08000000);
    }
    [[noreturn]] void Terminate(std::uint32_t value) override { ::ExitProcess(value); }
private:
    f::EngineDiagnostics*& diagnostics_;
};

class ProcessMemoryPlatform final:public memory::MemoryManagerPlatform {
public:
    ProcessMemoryPlatform(memory::MemoryManagerState& memory,void*& crtHeap,
        f::FileSynchronizationState& files,f::DiskFileTable& disk,
        f::CriticalSectionPlatform& critical,f::EngineDiagnostics*& diagnostic)
        :memory_(memory),crtHeap_(crtHeap),files_(files),disk_(disk),critical_(critical),diagnostic_(diagnostic) {}
    f::FileDescriptorHeap Heap() {
        return {this,[](void* p,std::uint32_t n) {
            auto& self=*static_cast<ProcessMemoryPlatform*>(p);
            return memory::AllocateGlobal(self.memory_,self,n);
        },[](void* p,void* address) {
            auto& self=*static_cast<ProcessMemoryPlatform*>(p);
            memory::ReleaseAnyMemory(self.memory_,self,address);
        }};
    }
    void* CreateLock() override { return f::CreateEngineCriticalSection(Heap(),critical_); }
    void EnterLock(void* value) override { f::EnterEngineCriticalSection(value,critical_,Diagnostic()); }
    void LeaveLock(void* value) override { f::LeaveEngineCriticalSection(value,critical_,Diagnostic()); }
    void SetFileSynchronization(std::uint32_t enabled) override {
        f::SetFileSynchronization(files_,enabled,Heap(),Heap(),critical_);
        disk_.synchronized=files_.enabled!=0;
    }
    void* AllocateBootstrapRecord(std::uint32_t bytes) override { return ::HeapAlloc(crtHeap_,0,bytes); }
    void Report(memory::MemoryDiagnostic reason,std::uint32_t line,std::uint32_t bytes,
        std::uint32_t reserved) override {
        const bool global=reason==memory::MemoryDiagnostic::GlobalAlignedAllocation ||
            reason==memory::MemoryDiagnostic::GlobalAllocation;
        diagnostic_->SetContext(global?"../..\\prog/engine/memory\\dagmem.cpp":
            reason==memory::MemoryDiagnostic::CommitBeyondReservation?
            "../..\\prog/engine/memory\\lazy_alloc.cpp":"../..\\prog/engine/memory\\regmem_alloc.cpp",line);
        switch (reason) {
        case memory::MemoryDiagnostic::GlobalAlignedAllocation:
            diagnostic_->FatalWithShutdown("Not enough memory to valloc %d bytes",bytes); break;
        case memory::MemoryDiagnostic::GlobalAllocation:
        case memory::MemoryDiagnostic::RegionalAllocation:
            diagnostic_->FatalWithShutdown("Not enough memory to alloc %d bytes",bytes); break;
        case memory::MemoryDiagnostic::RegionalReallocation:
            diagnostic_->FatalWithShutdown("Not enough memory to realloc %d bytes",bytes); break;
        case memory::MemoryDiagnostic::NonRegionalBlock:
            diagnostic_->FatalWithShutdown("try to free non-cfd chunk"); break;
        case memory::MemoryDiagnostic::CommitBeyondReservation:
            diagnostic_->FatalWithShutdown("size=%d > reserved=%d",bytes,reserved); break;
        }
    }
    f::CriticalSectionDiagnostics Diagnostic() {
        return {diagnostic_,[](void* p,const char* source,std::int32_t line) {
            static_cast<f::EngineDiagnostics*>(p)->SetContext(source,line);
        },[](void* p,const char* text) { static_cast<f::EngineDiagnostics*>(p)->FatalWithShutdown("%s",text); }};
    }
private:
    memory::MemoryManagerState& memory_;
    void*& crtHeap_;
    f::FileSynchronizationState& files_;
    f::DiskFileTable& disk_;
    f::CriticalSectionPlatform& critical_;
    f::EngineDiagnostics*& diagnostic_;
};

class ProcessDiskApi final:public f::DiskFileApi {
public:
    ProcessDiskApi(f::FileSynchronizationState& state,f::CriticalSectionPlatform& critical,
        f::EngineDiagnostics*& diagnostics):state_(state),critical_(critical),diagnostics_(diagnostics) {}
    char* FullPath(char* out,const char* name,std::uint32_t count) override { return crt_.FullPath(out,name,count); }
    void* Open(const char* name,const char* mode) override { return crt_.Open(name,mode); }
    std::int32_t Close(void* file) override { return crt_.Close(file); }
    std::uint32_t Read(void* out,std::uint32_t bytes,void* file) override { return crt_.Read(out,bytes,file); }
    std::uint32_t Write(const void* in,std::uint32_t bytes,void* file) override { return crt_.Write(in,bytes,file); }
    std::int32_t Seek(void* file,std::int32_t offset,std::int32_t origin) override { return crt_.Seek(file,offset,origin); }
    std::int32_t Tell(void* file) override { return crt_.Tell(file); }
    std::int32_t Descriptor(void* file) override { return crt_.Descriptor(file); }
    std::int32_t FileLength(std::int32_t file) override { return crt_.FileLength(file); }
    std::int32_t Access(const char* name,std::int32_t mode) override { return crt_.Access(name,mode); }
    std::int32_t Rename(const char* from,const char* to) override { return crt_.Rename(from,to); }
    std::int32_t Remove(const char* name) override { return crt_.Remove(name); }
    std::int32_t MakeDirectory(const char* name) override { return crt_.MakeDirectory(name); }
    std::int32_t DeleteDirectory(const char* name) override { return crt_.DeleteDirectory(name); }
    std::int32_t ErrorNumber() override { return crt_.ErrorNumber(); }
    std::int32_t FindFirst(const char* name,f::DiskFindData32& value) override { return crt_.FindFirst(name,value); }
    std::int32_t FindNext(std::int32_t handle,f::DiskFindData32& value) override { return crt_.FindNext(handle,value); }
    std::int32_t FindClose(std::int32_t handle) override { return crt_.FindClose(handle); }
    void Lock() override { f::EnterEngineCriticalSection(*state_.lockCell,critical_,Diagnostic()); }
    void Unlock() override { f::LeaveEngineCriticalSection(*state_.lockCell,critical_,Diagnostic()); }
private:
    f::CriticalSectionDiagnostics Diagnostic() {
        return {diagnostics_,[](void* p,const char* source,std::int32_t line) {
            static_cast<f::EngineDiagnostics*>(p)->SetContext(source,line);
        },[](void* p,const char* text) { static_cast<f::EngineDiagnostics*>(p)->FatalWithShutdown("%s",text); }};
    }
    f::CrtDiskFileApi crt_;
    f::FileSynchronizationState& state_;
    f::CriticalSectionPlatform& critical_;
    f::EngineDiagnostics*& diagnostics_;
};
}

struct GameProcessFoundation::State {
    void* crtHeap=createCrtHeap();
    memory::MemoryManagerState memory;
    std::uint8_t memoryInitialized=0; //0092da18 BSS
    memory::MoreCoreState moreCore;
    f::EngineDiagnostics* diagnosticPointer=nullptr;
    f::Win32CriticalSectionPlatform critical;
    f::FileSynchronizationState synchronization;
    ProcessDiskApi diskApi{synchronization,critical,diagnosticPointer};
    f::DiskFileTable disk{diskApi};
    ProcessMemoryPlatform memoryPlatform{memory,crtHeap,synchronization,disk,critical,diagnosticPointer};
    ProcessMoreCorePlatform moreCorePlatform{diagnosticPointer};
    LegacyHeapPlatform heapPlatform{this,
        [](void*,void* base,std::size_t bytes,std::uint32_t type,std::uint32_t protect)->void* {
            return ::VirtualAlloc(base,bytes,type,protect);
        },[](void*,void* base,std::size_t bytes,std::uint32_t type) {
            return static_cast<int>(::VirtualFree(base,bytes,type));
        },[](void*,const void* base,LegacyMemoryRegion* out)->std::size_t {
            MEMORY_BASIC_INFORMATION information;
            const auto count=::VirtualQuery(base,&information,sizeof information);
            if (count) *out={information.BaseAddress,information.AllocationBase,
                information.AllocationProtect,information.RegionSize,information.State,
                information.Protect,information.Type};
            return count;
        },[](void*,std::uint32_t* page,std::uint32_t* granularity) {
            SYSTEM_INFO information; ::GetSystemInfo(&information);
            *page=information.dwPageSize; *granularity=information.dwAllocationGranularity;
        },[](void* p,std::int32_t increment)->void* {
            auto& self=*static_cast<State*>(p);
            return reinterpret_cast<void*>(memory::MoreCore(self.moreCore,self.moreCorePlatform,increment));
        }};
    memory::GlobalAllocatorContext defaultContext,secondContext,scoreContext,stringContext;
    f::ContainerAllocator defaults=memory::GlobalContainerAllocator(memory,memoryPlatform,defaultContext);
    f::ContainerAllocator second=memory::GlobalContainerAllocator(memory,memoryPlatform,secondContext);
    f::ContainerAllocator score=memory::GlobalContainerAllocator(memory,memoryPlatform,scoreContext);
    f::ContainerAllocator strings=memory::GlobalContainerAllocator(memory,memoryPlatform,stringContext);
    f::ContainerAllocator* currentScore=&score;
    f::ContainerAllocator* currentStrings=nullptr;
    f::CoreStartupState core{};
    f::SortScratchState sortScratch{};
    f::DiagnosticState diagnosticState{core.diagnosticContexts,core.contextAllocator,currentStrings};
    f::CrtDiagnosticPlatform diagnosticPlatform;
    f::DiagnosticCallbacks diagnosticCallbacks{this,[](void* p) { static_cast<State*>(p)->ShutdownCore(); }};
    f::EngineDiagnostics diagnostic{diagnosticState,diagnosticPlatform,diagnosticCallbacks};
    f::FileSearchWorkspace fileSearch;
    f::FileSystemRegistry files{defaults,memoryPlatform.Heap(),fileSearch};
    f::ModuleRegistry modules{defaults};
    f::Win32EngineClock clock;
    f::EngineTimeState time;
    GameFoundationBridge bridge{defaults,second,score,strings,defaults,files,diagnostic,
        memory,memoryInitialized,memoryPlatform};
    f::FormatWorkspace& format=bridge.FormatWorkspace(); //same009b6980,all format consumers
    f::LifecycleCallbacks lifecycle{this,nullptr,nullptr,
        [](void* p)->f::ContainerAllocator& { return static_cast<State*>(p)->StringAllocator(); },
        [](void* p,f::StringBuffer& out) {
            auto& self=*static_cast<State*>(p);
            memory::FormatMemoryStatistics(self.memory,self.moreCore,out,self.format);
        }};
    f::CoreEngineCallbacks coreCallbacks{this,
        [](void* p) { static_cast<State*>(p)->InitializeMemory(); },
        [](void* p) { static_cast<State*>(p)->diagnostic.FlushLog(); }};
    f::DiskSearchWorkspace diskSearch;
    f::FileNameCaseTables caseTables;
    f::AleWorkspace archiveWorkspace;
    f::AleSearchWorkspace archiveSearch;
    f::CrtFileSystemManifestApi manifest;
    f::PhysicalMountContext physical{disk,strings,memoryPlatform.Heap(),memoryPlatform.Heap(),diskSearch};
    f::AleFileSystemContext archives{disk,second,
        {defaults,[](void* p,void* block,std::uint32_t bytes) {
            auto& self=*static_cast<memory::GlobalAllocatorContext*>(p);
            memory::ShrinkGlobal(*self.state,*self.platform,block,bytes);
        }},strings,memoryPlatform.Heap(),memoryPlatform.Heap(),caseTables,archiveWorkspace,
        archiveSearch,format};
    f::FileSystemStartupContext fileStartup{files,defaults,caseTables,f::WindowsAnsiCharacterApi(),
        physical,archives,manifest,{this,
            [](void* p,const char* source,std::int32_t line) {
                static_cast<State*>(p)->diagnostic.SetContext(source,line);
            },[](void* p,f::FileSystemStartupFailure failure,std::int32_t index,const char* name) {
                auto& diagnostic=static_cast<State*>(p)->diagnostic;
                if (failure==f::FileSystemStartupFailure::RootPath)
                    diagnostic.FatalWithShutdown("Can't initialize Ale system: path=%s",name);
                else if (failure==f::FileSystemStartupFailure::AdditionalPath)
                    diagnostic.FatalWithShutdown("Can't initialize Ale system: path[%d]=%s",index,name);
                else diagnostic.FatalWithShutdown("Can't link Ale file \"%s\"",name);
            }}};
    f::InitializationModule sorting{core.sorting,this,
        [](f::InitializationModule&) { return f::SortModuleName(); },
        [](f::InitializationModule& m) { f::InitializeSortModule(static_cast<State*>(m.context)->sortScratch); },
        [](f::InitializationModule& m) {
            auto& self=*static_cast<State*>(m.context); f::ShutdownSortModule(self.sortScratch,self.defaults);
        }};
    f::InitializationModule fileModule{core.files.module,this,
        [](f::InitializationModule&) { return f::FileSystemModuleName(); },
        [](f::InitializationModule& m) {
            auto& self=*static_cast<State*>(m.context);
            f::FileSystemStartupConfig configuration{self.core.files.root,{}};
            for (std::int32_t index=0;index<self.core.files.paths.count;++index) {
                const auto& path=self.core.files.Path(index);
                configuration.additional.push_back({path.storage.count,
                    reinterpret_cast<const char*>(path.storage.data)});
            }
            f::InitializeAleFileSystems(configuration,self.fileStartup);
        },[](f::InitializationModule& m) {
            f::ShutdownAleFileSystems(static_cast<State*>(m.context)->files);
        }};
    GameIniFiles ini{files};
    void* auxiliaryExceptionLog=nullptr; //00907ae0
    diagnostics::Win32ExceptionDialogPlatform dialogs;
    diagnostics::ThreadExceptionRuntime exceptionRuntime{diagnosticState,diagnosticCallbacks,
        diagnosticPlatform,dialogs,currentStrings,auxiliaryExceptionLog};
    diagnostics::ThreadContextTable threadNames{};
    diagnostics::Win32ThreadTranslators translators{threadNames,
        {&exceptionRuntime,&diagnostics::TranslateThreadExceptionCallback}};
    diagnostics::ThreadContextRegistry threads{threadNames,currentStrings,translators};
    std::int32_t argc=__argc;
    const char* const* argv=__argv;
    std::int32_t savedArgc=0;
    const char** savedArgv=nullptr;
    std::uint32_t& animationRandom=raceAnimationRandom; //PE0x0012d687 (kept in the image); reseeded by00702fdc
    std::uint32_t mathCpu=0; //009b7508 BSS
    std::unique_ptr<f::MathTables> mathTables;

    State() {
        diagnosticPointer=&diagnostic;
        ResetLegacyHeap(&heapPlatform);
        // These are the existing process-global initializers, performed once
        // before the entry can publish any game object holding their storage.
        currentStrings=&StringAllocator();
        lifecycle.strings=currentStrings;
        modules.InitializeGlobals(defaults,processExits());
        f::InitializeFileSystemGlobals(files,synchronization,defaults,{nullptr,&addProcessExit});
        f::InitializeCoreStartupState(core,defaults,this,
            [](void* p)->f::ContainerAllocator& { return static_cast<State*>(p)->StringAllocator(); },processExits());
    }
    void InitializeMemory() { memory::InitializeMemoryManagers(memory,memoryInitialized,memoryPlatform); }
    f::ContainerAllocator& StringAllocator() {
        memory::GetMemoryManager(memory,memoryInitialized,memoryPlatform,4);
        currentStrings=&strings;
        return strings;
    }
    void InitializeCore() {
        f::InitializeCoreModules(modules,sorting,fileModule,clock,time,lifecycle,coreCallbacks);
    }
    void ShutdownCore() { f::ShutdownCoreModules(modules,clock,lifecycle,coreCallbacks); }
};

GameProcessFoundation::GameProcessFoundation():state_(std::make_unique<State>()) {}
GameProcessFoundation::~GameProcessFoundation() { RunProcessExits(); Deactivate(); }
void GameProcessFoundation::RunProcessExits() {
    runProcessExits();
    //007A3344 releases the native module array without clearing its PE words.
    //The semantic host registry has an additional C++ destructor. Retire its
    //already-released header so that destructor cannot release it twice.
    state_->modules.Storage()={};
}
void GameProcessFoundation::Activate() { state_->bridge.Activate(); }
void GameProcessFoundation::Deactivate() noexcept { state_->bridge.Deactivate(); }
void GameProcessFoundation::InitializeCore() { state_->InitializeCore(); }
void GameProcessFoundation::InitializeRuntimeTables() {
    state_->InitializeCore();
    state_->animationRandom=state_->clock.Milliseconds();
    //This is0067ae9c's existing owner, including canonical identities and
    //the fixed-seed noise/sqrt tables, in the original00702fdc call order.
    state_->mathTables=std::make_unique<f::MathTables>();
}
void GameProcessFoundation::ShutdownCore() { state_->ShutdownCore(); }
void GameProcessFoundation::InitializeMemory() { state_->InitializeMemory(); }
void GameProcessFoundation::AddSearchPath(const char* path) {
    f::AddModuleSearchPath(state_->core.files,path,state_->StringAllocator(),
        {nullptr,&f::CompareNamesInCLocale},{nullptr,[](void*,void* block,std::uint32_t bytes) {
            return memory::AllocationHasCapacity(block,bytes);
        }});
}
GameFoundationBridge& GameProcessFoundation::Bridge() noexcept { return state_->bridge; }
GameIniFiles& GameProcessFoundation::IniFiles() noexcept { return state_->ini; }
f::FileSystemRegistry& GameProcessFoundation::Files() noexcept { return state_->files; }
f::ModuleRegistry& GameProcessFoundation::Modules() noexcept { return state_->modules; }
f::CoreStartupState& GameProcessFoundation::CoreState() noexcept { return state_->core; }
f::EngineDiagnostics& GameProcessFoundation::Diagnostics() noexcept { return state_->diagnostic; }
f::DiagnosticState& GameProcessFoundation::DiagnosticState() noexcept { return state_->diagnosticState; }
f::DiagnosticCallbacks& GameProcessFoundation::DiagnosticCallbacks() noexcept { return state_->diagnosticCallbacks; }
f::DiagnosticPlatform& GameProcessFoundation::DiagnosticPlatform() noexcept { return state_->diagnosticPlatform; }
f::EngineClock& GameProcessFoundation::Clock() noexcept { return state_->clock; }
f::EngineTimeState& GameProcessFoundation::Time() noexcept { return state_->time; }
f::LifecycleCallbacks& GameProcessFoundation::Lifecycle() noexcept { return state_->lifecycle; }
f::LifecycleExitRegistration GameProcessFoundation::Exits() noexcept { return processExits(); }
f::ContainerAllocator& GameProcessFoundation::DefaultBackend() noexcept { return state_->defaults; }
f::ContainerAllocator& GameProcessFoundation::Manager2Backend() noexcept { return state_->second; }
f::ContainerAllocator& GameProcessFoundation::ScoreBackend() noexcept { return state_->score; }
f::ContainerAllocator*& GameProcessFoundation::ScoreBackendCell() noexcept { return state_->currentScore; }
f::ContainerAllocator& GameProcessFoundation::StringBackend() noexcept { return state_->strings; }
f::ContainerAllocator& GameProcessFoundation::TemporaryBackend() noexcept { return state_->defaults; }
f::ContainerAllocator*& GameProcessFoundation::StringBackendCell() noexcept { return state_->currentStrings; }
memory::MemoryManagerState& GameProcessFoundation::MemoryState() noexcept { return state_->memory; }
memory::MoreCoreState& GameProcessFoundation::MoreCoreState() noexcept { return state_->moreCore; }
memory::MemoryManagerPlatform& GameProcessFoundation::MemoryPlatform() noexcept { return state_->memoryPlatform; }
const LegacyHeapPlatform& GameProcessFoundation::HeapPlatform() const noexcept { return state_->heapPlatform; }
std::uint8_t& GameProcessFoundation::MemoryInitialized() noexcept { return state_->memoryInitialized; }
void*& GameProcessFoundation::CrtHeap() noexcept { return state_->crtHeap; }
diagnostics::ThreadContextRegistry& GameProcessFoundation::ThreadContexts() noexcept { return state_->threads; }
diagnostics::ThreadExceptionRuntime& GameProcessFoundation::ThreadExceptions() noexcept { return state_->exceptionRuntime; }
std::int32_t& GameProcessFoundation::ArgumentCount() noexcept { return state_->argc; }
const char* const*& GameProcessFoundation::Arguments() noexcept { return state_->argv; }
std::int32_t& GameProcessFoundation::SavedArgumentCount() noexcept { return state_->savedArgc; }
const char**& GameProcessFoundation::SavedArguments() noexcept { return state_->savedArgv; }
std::uint32_t& GameProcessFoundation::AnimationRandom() noexcept { return state_->animationRandom; }
std::uint32_t& GameProcessFoundation::MathCpuClassification() noexcept { return state_->mathCpu; }
f::MathTables& GameProcessFoundation::MathTables() {
    if (!state_->mathTables) throw std::logic_error("Process MathTables have not been initialized by00702fdc");
    return *state_->mathTables;
}
}
