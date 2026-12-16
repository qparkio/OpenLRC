#include "GameProcessHardwareInput.h"
#include "GameState.h"
#include "game/GameTrackStorage.h"
#include "game/GameVehicleNativeException.h"
#include "core/GuiInputEvents.h"
#include "core/RecoveredThreadExceptions.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <cstdarg>
#include <cstring>
#include <exception>
#include <limits>
#include <stdexcept>

extern "C" int __cdecl _purecall();
namespace lrc::game {
namespace {
GameHardwareInputServices* activeHardware;
NativeJoystickDeviceRegistry** hardwareRegistryCell;
void** hardwareDirectInputCell;
std::uint8_t *hardwareEnabledCell,*hardwarePresentCell;
std::int32_t *hardwareJoystickEventCell,*hardwareButtonUpCell,*hardwareButtonDownCell;
using lrc_score_host::defaultAllocator;
using lrc_score_host::manager2Allocator;
using lrc_score_host::scoreAllocator;
using lrc_score_host::stringAllocator;

GameHardwareInputServices& services() {return GameHardwareInputServices::Required();}
void __fastcall hardwareFreeAny(void* value) {services().foundation.Bridge().ReleaseAnyMemory(value);}
NativeScoreAllocator* __fastcall hardwareRequiredStrings() {return services().foundation.Bridge().RequiredStringAllocator();}
void __fastcall hardwareDestroyString(const NativeScoreString* value) {track_storage::Release(*value);}
void __fastcall hardwareDestroyTab(const ScoreNativeTable<std::uint8_t>* value) {
    if(value->entries)value->allocator->methods->release(value->allocator,value->entries);
}
void __fastcall hardwareDestroyStringTab(const ScoreNativeTable<NativeScoreString>* value) {
    for(std::int32_t i=0;i<value->count;++i)track_storage::Release(value->entries[i]);
    if(value->entries)value->allocator->methods->release(value->allocator,value->entries);
}
std::int32_t __fastcall hardwareAppendString(NativeScoreString* value,void*,const char* text) {
    return lrc_score_host::appendString(value,text);
}
void* __cdecl hardwareMove(void* to,const void* from,std::uint32_t bytes) {return std::memcpy(to,from,bytes);}
std::int32_t __cdecl hardwareCompare(const void* a,const void* b,std::uint32_t bytes) {return std::memcmp(a,b,bytes);}
std::int32_t __cdecl hardwareFormatString(NativeScoreString* text,std::int32_t size,const char* format,...) {
    va_list args;va_start(args,format);
    try {
        lrc_score_host::formatString(text,size,format,reinterpret_cast<const std::int32_t*>(args));
        va_end(args);return text->count>0?text->count-1:0;
    } catch(...) {va_end(args);throw;}
}
std::int32_t __fastcall hardwareInsertArray(void** values,std::int32_t* capacity,std::int32_t* count,
    NativeScoreAllocator* allocator,std::int32_t index,std::int32_t amount,std::int32_t stride,
    const void* source,std::int32_t quantum) {
    return lrc_score_host::insertArray(values,capacity,count,allocator,index,amount,stride,source,quantum);
}
void __fastcall hardwareDiscardError(std::uint32_t code) { //00592524,FormatMessage/LocalFree,not successful HRESULT
    char* message=nullptr;
    ::FormatMessageA(0x1300u,nullptr,code,0x400u,reinterpret_cast<char*>(&message),0,nullptr);
    ::LocalFree(message);
}
void* __cdecl hardwareCurrentWindow() {return input::CurrentGuiInputWindow(services().input.Windows());}
input::GuiInputSourceRecord* __fastcall FindGameGuiWindow(std::uint32_t window) { //same005EAFA8 array
    return input::FindGuiInputSource(services().input.Windows(),reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)));
}
struct NativeHardwareWriter;
struct NativeHardwareWriterMethods {
    void (__thiscall* abstractDestroy)(NativeHardwareWriter*);
    void (__thiscall* write)(NativeHardwareWriter*,const void*,std::int32_t);
};
struct NativeHardwareWriter {const NativeHardwareWriterMethods* methods;input::MessageBufferData* buffer;};
void __fastcall writerDestroy(NativeHardwareWriter*) {::_purecall();}
void __fastcall writerWrite(NativeHardwareWriter* self,void*,const void* data,std::int32_t bytes) {
    input::WriteMessageBytes(*self->buffer,data,bytes);
}
const NativeHardwareWriterMethods writerMethods={
    reinterpret_cast<decltype(writerMethods.abstractDestroy)>(&writerDestroy),
    reinterpret_cast<decltype(writerMethods.write)>(&writerWrite)};
thread_local NativeHardwareWriter nativeWriter{&writerMethods,nullptr};
NativeHardwareWriter* __fastcall hardwareBeginEvent(const std::int32_t* id) {
    nativeWriter.buffer=&input::BeginInputEvent(services().input.Messages(),*id)->data;
    return &nativeWriter; //actual2-slotIGenSave bridge,not a ByteOutput reinterpret
}
void __cdecl hardwareEndEvent() {input::EndInputEvent(services().input.Messages());nativeWriter.buffer=nullptr;}

void hardwareEnableDriver();void hardwareDriverState();void hardwareDeleteStateDriver();void hardwareQueryStateDriver();
void hardwareNative00544624();
DWORD WINAPI hardwareWorkerEntry(void*);
extern "C" {
void __cdecl lrcHardwareInputHandler00544624();void __cdecl lrcHardwareInputHandler00592614();
void __cdecl lrcHardwareInputHandler00592818();void __cdecl lrcHardwareInputHandler00592d5c();
void __cdecl lrcHardwareInputHandler00592f64();void __cdecl lrcHardwareInputHandler00593018();
void __cdecl lrcHardwareInputHandler005933c4();void __cdecl lrcHardwareInputHandler005937d0();
void __cdecl lrcHardwareInputHandler00593a48();void __cdecl lrcHardwareInputHandler00544758();
}
#include "GameProcessHardwareInputNative.inc"

struct ThreadContextLease {
    GameProcessFoundation& foundation;std::int32_t id;
    explicit ThreadContextLease(GameProcessFoundation& f):foundation(f),id(f.ThreadContexts().Register("joysticks_thread")) {}
    ~ThreadContextLease() {foundation.ThreadContexts().Unregister(id);}
};
DWORD WINAPI hardwareWorkerEntry(void* parameter) { //00592B24,original wait/command/device loop
    auto* self=static_cast<NativeJoystickHardwareRegistry*>(parameter);
    auto& foundation=services().foundation;
    ThreadContextLease context(foundation);
    try {
        bool running=false;
        for(;;) {
            DWORD result;
            if(running&&self->enabled) {
                const auto count=self->waitHandles.count;
                if(count<=0||count>MAXIMUM_WAIT_OBJECTS||!self->waitHandles.entries)
                    throw std::logic_error("Native joystick worker wait-handle Tab exceeds Win32 limits");
                result=::WaitForMultipleObjects(static_cast<DWORD>(count),
                    reinterpret_cast<const HANDLE*>(self->waitHandles.entries),FALSE,500);
            } else result=::WaitForSingleObject(self->controlEvent,500);
            if(result==WAIT_OBJECT_0) {
                const auto command=*reinterpret_cast<volatile std::uint32_t*>(&self->workerCommand);
                if(command==3) {
                    ::ResetEvent(self->controlEvent);
                    ::InterlockedExchange(reinterpret_cast<volatile LONG*>(&self->workerCommand),4);
                    return 0;
                }
                if(command==2||command==1) {
                    ::ResetEvent(self->controlEvent);
                    ::InterlockedExchange(reinterpret_cast<volatile LONG*>(&self->workerCommand),4);
                    running=command==1;
                }
            }
            if(!running||!self->enabled) continue;
            if(result>=1u&&result<=static_cast<DWORD>(self->waitHandles.count)) {
                for(std::int32_t i=0;i<self->devices.count;++i)
                    reinterpret_cast<void(__thiscall*)(NativeJoystickHardwareDevice*)>(&hardwareNative00593db8)(self->devices.entries[i]);
            } else {
                for(std::int32_t i=0;i<self->devices.count;++i)
                    reinterpret_cast<void(__thiscall*)(NativeJoystickHardwareDevice*)>(&hardwareNative00593ce4)(self->devices.entries[i]);
            }
        }
    } catch(const diagnostics::ThreadException& exception) {
        diagnostics::ReportThreadException(foundation.ThreadExceptions(),exception.Storage(),1);
        return 0; //nativecatch continuation unregisters its real ThreadContext
    }
}

struct NativeHardwareReader;
struct NativeHardwareReaderMethods {
    void (__thiscall* abstractDestroy)(NativeHardwareReader*);
    void (__thiscall* read)(NativeHardwareReader*,void*,std::int32_t);
};
struct NativeHardwareReader {const NativeHardwareReaderMethods* methods;foundation::ByteInput* input;};
void __fastcall readerDestroy(NativeHardwareReader*) {::_purecall();}
void __fastcall readerRead(NativeHardwareReader* self,void*,void* data,std::int32_t bytes) {self->input->Read(data,bytes);}
const NativeHardwareReaderMethods readerMethods={
    reinterpret_cast<decltype(readerMethods.abstractDestroy)>(&readerDestroy),
    reinterpret_cast<decltype(readerMethods.read)>(&readerRead)};

void requireLiveRegistry(const NativeJoystickDriver& driver) {
    auto* registry=services().state.devices;
    if(!registry||!registry->methods||!registry->methods->deviceCount||!registry->methods->device)
        throw std::logic_error("Native joystick button query requires the initialized canonical registry");
    //The native methods support an out-of-range selected index and return0.
    //A null registry itself is invalid original input;never reinterpret it.
    (void)driver;
}
struct SnapshotAdapter final:input::ButtonState {
    NativeJoystickSnapshot* snapshot;
    std::size_t& live;
    SnapshotAdapter(NativeJoystickSnapshot* raw,std::size_t& count):snapshot(raw),live(count) {++live;}
    ~SnapshotAdapter() override {
        if(snapshot) snapshot->methods->destroy(snapshot,1);
        --live;
    }
    std::uint32_t Button(std::int32_t code) override {
        //0054473C calls sourceDriver virtual+0C (the mode1/3 acceptance
        //leaf), not the saved button bitset or live-state virtual+0C.
        //Preserve this exact native contract rather than inventing a query.
        return snapshot->methods->button(snapshot,code);
    }
    void Destroy() override {delete this;}
};
struct DriverAdapter;
struct LiveStateAdapter final:input::ButtonState {
    GameHardwareInputServices& owner;
    explicit LiveStateAdapter(GameHardwareInputServices& value):owner(value) {}
    std::uint32_t Button(std::int32_t code) override {
        if(!owner.state.driver)throw std::logic_error("Native joystick driver was not constructed");
        requireLiveRegistry(*owner.state.driver);
        return owner.state.driver->buttonState.methods->button(&owner.state.driver->buttonState,code);
    }
    void Destroy() override {throw std::logic_error("A borrowed live joystick state cannot be deleted as an owning snapshot");}
};
struct DriverAdapter final:input::InputDeviceDriver {
    GameHardwareInputServices& owner;LiveStateAdapter current;std::size_t snapshots=0;
    explicit DriverAdapter(GameHardwareInputServices& value):owner(value),current(value) {}
    NativeJoystickDriver& Native()const {
        if(&services()!=&owner||!owner.state.driver)
            throw std::logic_error("Native joystick driver requires its active canonical owner");
        return *owner.state.driver;
    }
    std::uint8_t Enable(std::int32_t enabled) override {auto& d=Native();return d.methods->enable(&d,enabled);}
    input::ButtonState* State() override {(void)Native();return &current;}
    void WriteState(foundation::ByteOutput&) override {
        //004010C4 is exactly RET4. It intentionally serializes no bytes.
        auto& d=Native();d.methods->writeState(&d,nullptr);
    }
    input::ButtonState* ReadState(foundation::ByteInput* stream) override {
        auto& d=Native();
        if(!stream)throw foundation::StreamError("Native joystick snapshot reader requires an actual serialized0x48 state");
        NativeHardwareReader reader{&readerMethods,stream};
        auto* raw=d.methods->readState(&d,&reader);
        if(!raw)throw std::bad_alloc();
        try {return new SnapshotAdapter(raw,snapshots);}
        catch(...) {raw->methods->destroy(raw,1);throw;}
    }
    const char* ButtonName(std::int32_t code) override {
        auto& d=Native();requireLiveRegistry(d);return d.methods->buttonName(&d,code);
    }
    void SelectDevice(std::int32_t index) override {auto& d=Native();d.methods->selectDevice(&d,index);}
};

void __fastcall moduleDestroy(NativeGameModule* value,void*,std::uint32_t flags) {
    DestroyGameNativeModuleBase(value);
    if(flags&1u)services().foundation.Bridge().ReleaseAnyMemory(value);
}
const char* __fastcall moduleName(NativeGameModule*) {return "AdrenalinJoy";} //00545050/009D8890
void __fastcall moduleInitialize(NativeGameModule*) {InitializeGameJoystickModule();}
void __fastcall moduleShutdown(NativeGameModule*) {ShutdownGameJoystickModule();}
const NativeGameModuleMethods moduleMethods={
    reinterpret_cast<decltype(moduleMethods.destroy)>(&moduleDestroy),
    reinterpret_cast<decltype(moduleMethods.forceShutdown)>(&ForceShutdownGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.initializeMasked)>(&InitializeGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.shutdownMasked)>(&ShutdownGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.name)>(&moduleName),
    reinterpret_cast<decltype(moduleMethods.initialize)>(&moduleInitialize),
    reinterpret_cast<decltype(moduleMethods.shutdown)>(&moduleShutdown)};
input::InputDeviceDriver* semanticJoystickProvider(void*) {return services().Driver();}

void joinBeforeNativeDestruction(NativeJoystickHardwareRegistry& registry) {
    if(!registry.workerThread)return;
    ::InterlockedExchange(reinterpret_cast<volatile LONG*>(&registry.workerCommand),3);
    if(!::SetEvent(registry.controlEvent))throw std::runtime_error("Native joystick shutdown could not signal its control event");
    const auto result=::WaitForSingleObject(registry.workerThread,5000);
    if(result!=WAIT_OBJECT_0)
        throw std::runtime_error("Native joystick worker did not terminate within the shutdown deadline");
    //00592614 still owns CloseHandle/device destruction. It observes an
    //already-exited worker, avoiding the original unbounded50ms polling loop.
}
}

struct GameHardwareInputServices::State {DriverAdapter driver;explicit State(GameHardwareInputServices& owner):driver(owner) {}};
GameHardwareInputServices::GameHardwareInputServices(GameHardwareInputState refs,
    GameProcessFoundation& f,GameProcessInput& i):state(refs),foundation(f),input(i),adapters_(std::make_unique<State>(*this)) {}
GameHardwareInputServices::~GameHardwareInputServices() {Deactivate();}
void GameHardwareInputServices::Activate() {
    if(activeHardware&&activeHardware!=this)throw std::logic_error("The process already has a HardwareInput owner");
    if(&GameFoundationBridge::Required()!=&foundation.Bridge())throw std::logic_error("HardwareInput requires the canonical Foundation owner");
    activeHardware=this;
    hardwareRegistryCell=&state.devices;hardwareDirectInputCell=&input.DirectInput().directInput;
    hardwareEnabledCell=&state.joystickEnabled;hardwarePresentCell=&state.joystickPresent;
    auto& types=input.EventTypes();
    hardwareJoystickEventCell=&types.ids[static_cast<unsigned>(input::InputEventName::Joystick)];
    hardwareButtonUpCell=&types.ids[static_cast<unsigned>(input::InputEventName::JoystickButtonUp)];
    hardwareButtonDownCell=&types.ids[static_cast<unsigned>(input::InputEventName::JoystickButtonDown)];
}
void GameHardwareInputServices::Deactivate()noexcept {
    if(activeHardware!=this)return;
    activeHardware=nullptr;hardwareRegistryCell=nullptr;hardwareDirectInputCell=nullptr;
    hardwareEnabledCell=hardwarePresentCell=nullptr;
    hardwareJoystickEventCell=hardwareButtonUpCell=hardwareButtonDownCell=nullptr;
}
GameHardwareInputServices& GameHardwareInputServices::Required() {
    if(!activeHardware)throw std::logic_error("Canonical HardwareInput services are not bound");
    return *activeHardware;
}
input::InputDeviceDriver* GameHardwareInputServices::Driver() {
    return state.driver?&adapters_->driver:nullptr;
}

NativeJoystickDeviceRegistry* CreateGameJoystickRegistry() { //005925A4
    auto& owner=services();
    if(!owner.input.DirectInput().directInput)return nullptr;
    auto* allocator=owner.foundation.Bridge().RequiredManager2Allocator();
    auto* value=static_cast<NativeJoystickHardwareRegistry*>(allocator->methods->allocate(allocator,0x38));
    if(!value)throw std::bad_alloc();
    bool constructed=false;
    try {
        reinterpret_cast<NativeJoystickHardwareRegistry*(__thiscall*)(NativeJoystickHardwareRegistry*)>(&hardwareNative00592818)(value);
        constructed=true;
        if(!value->controlEvent)throw std::runtime_error("Native joystick control-event creation failed");
        const auto initialized=reinterpret_cast<std::uint8_t(__thiscall*)(NativeJoystickHardwareRegistry*)>(&hardwareNative00592d10)(value);
        if(!initialized) {
            joinBeforeNativeDestruction(*value);
            reinterpret_cast<void(__thiscall*)(NativeJoystickHardwareRegistry*,std::uint32_t)>(&hardwareNative00592584)(value,1);
            return nullptr;
        }
        if(!value->workerThread)throw std::runtime_error("Native joystick worker creation failed");
        return value;
    } catch(...) {
        if(constructed) {
            joinBeforeNativeDestruction(*value);
            reinterpret_cast<void(__thiscall*)(NativeJoystickHardwareRegistry*,std::uint32_t)>(&hardwareNative00592584)(value,1);
        } else owner.foundation.Bridge().ReleaseAnyMemory(value);
        throw;
    }
}
void InitializeGameJoystickModule() { //00545058
    auto& owner=services();
    if(owner.state.devices)throw std::logic_error("Native joystick module is already initialized");
    //The original worker can emit events immediately after listener binding.
    auto& messages=owner.input.Messages();
    if(!messages.buffer||!messages.lockCell||!messages.locks)
        throw std::logic_error("Native joystick initialization requires the existing input queue and lock");
    auto* registry=CreateGameJoystickRegistry();
    owner.state.devices=registry;
    if(!registry)return; //original missing DirectInput branch
    try {
        if(!owner.state.listener) {
            auto* a=owner.foundation.Bridge().RequiredManager2Allocator();
            auto* listener=static_cast<NativeJoystickListener*>(a->methods->allocate(a,sizeof(NativeJoystickListener)));
            if(!listener)throw std::bad_alloc();
            listener->methods=reinterpret_cast<const NativeJoystickListenerMethods*>(hardwareTable009d8834);
            owner.state.listener=listener;
        }
        registry->methods->attachClient(registry,owner.state.listener);
    } catch(...) {ShutdownGameJoystickModule();throw;}
}
void ShutdownGameJoystickModule() { //005450A8
    auto& owner=services();auto* value=owner.state.devices;
    if(value) {
        joinBeforeNativeDestruction(*static_cast<NativeJoystickHardwareRegistry*>(value));
        //The original +0C shutdown005929DC first posts command2 and waits for
        //its ACK, then calls scalar destroy00592584. The bounded host join
        //has already completed command3: posting command2 now would wait on
        //an exited worker. Use the same real destructor directly; it owns all
        //device/Tab/event/thread cleanup and the outer allocation.
        reinterpret_cast<void(__thiscall*)(NativeJoystickHardwareRegistry*,std::uint32_t)>(
            &hardwareNative00592584)(static_cast<NativeJoystickHardwareRegistry*>(value),1);
    }
    owner.state.devices=nullptr;
}
NativeJoystickDriver* GameJoystickNativeDriver() {return services().state.driver;}
void InitializeProcessGameGlobals() { //005450CC,module5/prio100+driver1C+provider
    auto& owner=services();
    if(!owner.state.module) {
        auto* a=owner.foundation.Bridge().RequiredManager2Allocator();
        auto* m=static_cast<NativeGameModule*>(a->methods->allocate(a,0x10));
        if(!m)throw std::bad_alloc();
        ConstructGameNativeMaskedModule(m,nullptr,5,100);
        m->virtualTable=GameNativeModuleTableWord(&moduleMethods);owner.state.module=m;
    }
    RegisterGameNativeModule(owner.state.module);
    if(!owner.state.driver) {
        auto* a=owner.foundation.Bridge().RequiredManager2Allocator();
        auto* d=static_cast<NativeJoystickDriver*>(a->methods->allocate(a,0x1c));
        if(!d)throw std::bad_alloc();
        d->methods=reinterpret_cast<const NativeJoystickDriverMethods*>(hardwareTable009d87ec);
        d->buttonState.methods=reinterpret_cast<const NativeJoystickButtonStateMethods*>(hardwareTable009d8810);
        d->deviceIndex=0;track_storage::Initialize(d->name,true);owner.state.driver=d;
    }
    owner.state.provider=&GameJoystickNativeDriver;
}

struct GameProcessHardwareInput::Storage {
    GameProcessFoundation& foundation;GameProcessInput& input;GameNativeModuleBindings& modules;
    NativeJoystickDriver*& driver;
    NativeGameModule*& module;
    NativeJoystickListener*& listener;
    NativeJoystickDeviceRegistry*& devices;
    NativeJoystickDriverGetter& provider;
    std::uint8_t &present,&enabled;
    GameHardwareInputServices services;
    bool active=false,retired=false,registered=false;
    input::InputDeviceDriver*(*previousProvider)(void*)=nullptr;
    Storage(GameProcessFoundation& f,GameProcessInput& i,GameNativeModuleBindings& m)
        :foundation(f),input(i),modules(m),
         driver(raceNetwork.get<NativeJoystickDriver*, 0x124>()),
         module(raceNetwork.get<NativeGameModule*, 0x128>()),
         listener(raceNetwork.get<NativeJoystickListener*, 0x120>()),
         devices(raceDevices.get<NativeJoystickDeviceRegistry*, 0x4>()),
         provider(raceControllers.get<NativeJoystickDriverGetter, 0x8>()),
         present(raceDevices.get<std::uint8_t, 0x328>()),
         enabled(raceDevices.get<std::uint8_t, 0x329>()),
         services({driver,module,listener,devices,provider,present,enabled},f,i) {}
};
GameProcessHardwareInput::GameProcessHardwareInput(GameProcessFoundation& f,GameProcessInput& input,
    GameNativeModuleBindings& modules):storage_(std::make_unique<Storage>(f,input,modules)) {}
GameProcessHardwareInput::~GameProcessHardwareInput() {
    try {Shutdown();} catch(...) {std::terminate();}
}
void GameProcessHardwareInput::Activate() {
    auto& s=*storage_;
    if(s.retired)throw std::logic_error("The HardwareInput owner has been retired");
    if(s.active)return;
    if(&GameNativeModuleBindings::Required()!=&s.modules||&s.modules.process!=&s.foundation)
        throw std::logic_error("HardwareInput requires the sole native-module adapter over Foundation.Modules");
    if(s.input.Providers().joystick)
        throw std::logic_error("The process already has a semantic joystick provider");
    s.services.Activate();s.previousProvider=s.input.Providers().joystick;
    s.input.Providers().joystick=&semanticJoystickProvider;s.active=true;
}
void GameProcessHardwareInput::RegisterModule() {
    auto& s=*storage_;if(!s.active)throw std::logic_error("HardwareInput must be activated before original module registration");
    if(s.registered)return;
    //006CBA94 normally constructs the shared queue on its first event. This
    //producer can start before the first window/keyboard event, so initialize
    //that same queue and lock on the game thread before registering it.
    input::InitializeMessageBuffer(s.input.Messages());
    //Both native modules have priority100. Register the real DINPUT8 owner
    //first so its COM pointer exists when 005925A4 constructs the registry.
    //Window registration later reuses this same idempotent module install.
    s.input.DirectInputModule().Install();
    InitializeProcessGameGlobals();s.registered=true;
}
void GameProcessHardwareInput::Initialize() {
    auto& s=*storage_;RegisterModule();
    const auto& messages=s.input.Messages();
    if(!messages.buffer||!messages.lockCell||!messages.locks)
        throw std::logic_error("Native joystick initialization requires the existing input queue and lock before masked-module dispatch");
    InitializeGameNativeModule(s.module,nullptr,5);
}
void GameProcessHardwareInput::Shutdown() {
    auto& s=*storage_;if(s.retired)return;
    if(!s.active) {s.retired=true;return;}
    auto* driver=dynamic_cast<DriverAdapter*>(s.services.Driver());
    if(driver&&driver->snapshots)
        throw std::logic_error("HardwareInput shutdown requires release of outstanding decoded joystick snapshots");
    if(s.module) {
        ForceShutdownGameNativeModule(s.module);
        if(s.devices)ShutdownGameJoystickModule();
        RemoveGameNativeModule(s.module);
        moduleMethods.destroy(s.module,1);s.module=nullptr;
    } else if(s.devices)ShutdownGameJoystickModule();
    if(s.driver) {s.driver->methods->destroy(s.driver,1);s.driver=nullptr;}
    if(s.listener) {s.foundation.Bridge().ReleaseAnyMemory(s.listener);s.listener=nullptr;}
    if(s.input.Providers().joystick==&semanticJoystickProvider)s.input.Providers().joystick=s.previousProvider;
    s.provider=nullptr;s.present=s.enabled=0;
    s.services.Deactivate();s.active=false;s.retired=true;
}
void GameProcessHardwareInput::PumpAcquisitions(bool active) {
    auto& s=*storage_;
    if(!s.active)throw std::logic_error("HardwareInput acquisition requires its active process owner");
    auto* registry=s.devices;if(!registry)return;
    const bool permitted=active&&s.input.WindowInputAllowed();
    registry->methods->enable(registry,permitted?1:0);
    if(permitted)registry->methods->acquire(registry);else registry->methods->unacquire(registry);
}
GameHardwareInputServices& GameProcessHardwareInput::Services() noexcept {return storage_->services;}
GameHardwareInputState GameProcessHardwareInput::State() noexcept {return storage_->services.state;}
NativeJoystickDeviceRegistry*& GameProcessHardwareInput::RegistryCell()noexcept {return storage_->devices;}
NativeGameModule* GameProcessHardwareInput::Module()noexcept {return storage_->module;}
std::int32_t GameProcessHardwareInput::DeviceCount()const {
    const auto* registry=storage_->devices;
    return registry?registry->methods->deviceCount(const_cast<NativeJoystickDeviceRegistry*>(registry)):0;
}
}
#include "GameProcessHardwareInput.lifted_thunks.inc"
