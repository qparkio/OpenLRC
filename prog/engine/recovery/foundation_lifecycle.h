#pragma once
#include "foundation_containers.h"
#include <cstdint>

namespace lrc::foundation {
struct ModuleRecord {
    std::uint32_t virtualTable;
    std::int32_t priority;
    std::uint32_t mask;
    std::int32_t state;
};
static_assert(sizeof(ModuleRecord)==16);
// Native constructors touch only their documented words. Derived callbacks
// are explicit host sidecar state; this is not a host vtable ABI declaration.
void ConstructModuleBase(ModuleRecord&,std::int32_t priority); // 007A324C
void ConstructMaskedModule(ModuleRecord&,std::uint32_t mask,std::int32_t priority); // 007A3224
void DestroyModuleBase(ModuleRecord&); // 007A2CA4, base vtable only
struct ModuleDelete {void* context;void (*release)(void*,void*);};
void DeleteModuleBase(ModuleRecord*,std::uint32_t flags,ModuleDelete); // 007A2C84

struct InitializationModule;
void InitializeMaskedModule(InitializationModule&,std::uint32_t); // 007A3274
void ShutdownMaskedModule(InitializationModule&,std::uint32_t); // 007A32C0
void ForceShutdownModule(InitializationModule&); // 007A3260
struct InitializationModule {
    ModuleRecord& record;
    void* context;
    const char* (*name)(InitializationModule&); // native slot +10, even discarded calls are observable
    void (*initialize)(InitializationModule&); // +14
    void (*shutdown)(InitializationModule&);   // +18
    void (*initializeMasked)(InitializationModule&,std::uint32_t)=InitializeMaskedModule; // +08
    void (*shutdownMasked)(InitializationModule&,std::uint32_t)=ShutdownMaskedModule; // +0C
};

struct EngineTimeState {std::uint32_t baseline=0;std::uint8_t reset=0;};
class EngineClock {
public:
    virtual ~EngineClock()=default;
    virtual std::uint32_t Milliseconds()=0;
    virtual void SleepAlertable(std::uint32_t)=0;
};
class Win32EngineClock final:public EngineClock {
public:
    std::uint32_t Milliseconds() override;
    void SleepAlertable(std::uint32_t) override;
};
std::uint32_t ReadEngineMilliseconds(EngineClock&); // 00793D3C
void ResetEngineTime(EngineTimeState&,EngineClock&); // 00793D44
void SetEngineElapsedTime(EngineTimeState&,EngineClock&,std::uint32_t elapsed); // 00793D58
// Composition adapter to resources::SleepForResourceLoading; that module owns
// the single recovery claim for 00793D6C (SleepEx(ms,TRUE)).
void SleepEngineThread(EngineClock&,std::uint32_t);

struct LifecycleCallbacks {
    void* context;
    void (*yield)(void*)=nullptr; // native optional global009B55EC
    ContainerAllocator* strings=nullptr; // native global009B6A34
    ContainerAllocator& (*defaultStrings)(void*)=nullptr; // 007A7E50, used only when strings==null
    void (*formatMemoryStatistics)(void*,StringBuffer&)=nullptr; // 007A7EBC
};
struct LifecycleExitRegistration {void* context;void (*add)(void*,void (*)(void*),void*);};
class ModuleRegistry {
public:
    explicit ModuleRegistry(ContainerAllocator&) noexcept;
    ~ModuleRegistry();
    ModuleRegistry(const ModuleRegistry&)=delete;
    ModuleRegistry& operator=(const ModuleRegistry&)=delete;
    void Register(InitializationModule*); // 007A2CAC; existing pointer is removed then reinserted
    bool Remove(InitializationModule*); // 007A2F64, no object deletion
    void Request(std::uint32_t mask) noexcept; // 007A2FD4
    std::uint32_t Requested(std::uint32_t mask) const noexcept; // 007A2FDC
    void Initialize(std::uint32_t,EngineClock&,EngineTimeState&,LifecycleCallbacks&); // 007A2FE8
    void Shutdown(std::uint32_t,EngineClock&,LifecycleCallbacks&); // 007A30B4
    void InitializeGlobals(ContainerAllocator&,LifecycleExitRegistration); // 007A3318
    void ReleaseArrayOnly(); // 007A3344, stored words and pending mask untouched
    RawStorage& Storage() noexcept{return storage_;}
    InitializationModule* At(std::int32_t) const noexcept;
    std::uint32_t Pending() const noexcept{return pending_;}
private:
    RawStorage storage_;
    ContainerAllocator* allocator_;
    std::uint32_t pending_=0;
    void Append(InitializationModule*);
};
}
