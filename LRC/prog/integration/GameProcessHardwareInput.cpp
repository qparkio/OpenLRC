#include "GameProcessHardwareInput.h"
#include "GameState.h"
#include "GameJoystickDirectInput.h"
#include "game/GameTrackStorage.h"
#include "core/GuiInputEvents.h"
#include <exception>
#include <stdexcept>

namespace lrc::game {
namespace {
GameHardwareInputServices* activeHardware;
GameHardwareInputServices& services() { return GameHardwareInputServices::Required(); }

struct HatDirection { int x, y; };
HatDirection hatDirection(int angle) {
    if (angle < 0) return {};
    // POV angles are in hundredths of degrees. Adjacent sectors overlap.
    int x = 0, y = 0;
    if (angle > 3000 && angle < 15000) x = 1;
    if (angle > 21000 && angle < 33000) x = -1;
    if (angle < 6000 || angle > 30000) y = 1;
    if (angle > 12000 && angle < 24000) y = -1;
    return {x, y};
}
template<class Emit>
void emitChanges(const NativeJoystickState& state, Emit emit) {
    const auto changed = state.buttons ^ state.previousButtons;
    if (changed) {
        for (int i = 0; i < 32; ++i) {
            const auto mask = 1u << i;
            if (changed & mask) emit(i, (state.buttons & mask) != 0);
        }
    }
    const auto transition = [&](int base, int before, int after) {
        if (before == after) return;
        if (before) emit(base + (before < 0 ? 2 : 0), false);
        if (after) emit(base + (after < 0 ? 2 : 0), true);
    };
    for (int i = 0; i < 4; ++i) {
        if (state.hats[i] == state.previousHats[i]) continue;
        const auto before = hatDirection(state.previousHats[i]);
        const auto after = hatDirection(state.hats[i]);
        transition(33 + 4*i, before.x, after.x);
        transition(32 + 4*i, before.y, after.y);
    }
}
}
void NativeJoystickListener::changed(NativeJoystickDevice* device, int index) {
    const auto& state = *device->state();
    emitChanges(state, [&](int code, bool down) {
        using Event = input::InputEventName;
        auto& owner = services().input;
        auto& messages = owner.Messages();
        auto& types = owner.EventTypes();
        auto& windows = owner.Windows();
        auto& data = input::BeginInputEvent(messages, types[Event::Joystick])->data;
        struct Header {
            int driver, action, code;
            input::GuiInputSourceRecord* window;
        };
        static_assert(sizeof(Header) == 16);
        const Header header{index + 3, types[down ? Event::JoystickButtonDown : Event::JoystickButtonUp],
                            code, input::FindGuiInputSource(windows, input::CurrentGuiInputWindow(windows))};
        input::WriteMessageBytes(data, &header, sizeof(header));
        input::WriteMessageBytes(data, &state, sizeof(state));
        input::EndInputEvent(messages);
    });
}

void* NativeJoystickSnapshot::operator new(std::size_t bytes) {
    return joystick::allocate(lrc_score_host::defaultAllocator, bytes);
}
NativeJoystickSnapshot::NativeJoystickSnapshot(NativeJoystickDriver& driver, foundation::ByteInput& stream)
    : source(&driver) { stream.Read(&saved, sizeof(saved)); }
void* NativeJoystickDriver::operator new(std::size_t bytes) {
    return joystick::allocate(lrc_score_host::manager2Allocator, bytes);
}
NativeJoystickDriver::NativeJoystickDriver() { track_storage::Initialize(name, true); }
NativeJoystickDriver::~NativeJoystickDriver() { track_storage::Release(name); }
NativeJoystickSnapshot* NativeJoystickDriver::readState(foundation::ByteInput& stream) {
    return new NativeJoystickSnapshot(*this, stream);
}
NativeJoystickDevice* NativeJoystickDriver::selected() const {
    auto* registry = services().state.devices;
    if (!registry) throw std::logic_error("Joystick query requires the active device registry");
    return registry->device(deviceIndex);
}
std::uint32_t NativeJoystickDriver::buttons() const {
    auto* device = selected();
    std::lock_guard<std::mutex> lock(joystick::sampleMutex);
    return device ? device->state()->buttons : 0;
}
std::uint32_t NativeJoystickDriver::button(int code) const {
    auto* device = selected();
    if (!device) return 0;
    if (code < 32) return device->button(code);
    const auto direction = hatDirection(device->hatPosition((code - 32) / 4));
    switch (code % 4) {
    case 1: return direction.x > 0;
    case 3: return direction.x < 0;
    // The held-state query (0054493C) tests positive Y for both vertical
    // codes. Press and release events above still distinguish up and down.
    default: return direction.y > 0;
    }
}
const char* NativeJoystickDriver::buttonName(int code) {
    auto* device = selected();
    if (!device) return "J-UNDEF";
    const auto* label = code < 32 ? device->buttonName(code) : device->hatName((code - 32) / 4);
    const std::int32_t args[] = {deviceIndex + 1, reinterpret_cast<std::int32_t>(label ? label : "undef")};
    lrc_score_host::formatString(&name, 256, "J%d %s", args);
    if (code >= 32) {
        static constexpr const char* suffixes[] = {" UP", " RIGHT", " DOWN", " LEFT"};
        lrc_score_host::appendString(&name, suffixes[code % 4]);
    }
    return track_storage::Text(name);
}

namespace {
struct SnapshotAdapter final:input::ButtonState {
    NativeJoystickSnapshot* snapshot;
    std::size_t& live;
    SnapshotAdapter(NativeJoystickSnapshot* raw,std::size_t& count):snapshot(raw),live(count) {++live;}
    ~SnapshotAdapter() override {
        delete snapshot;
        --live;
    }
    std::uint32_t Button(std::int32_t code) override {
        return snapshot->button(code);
    }
    void Destroy() override {delete this;}
};
struct DriverAdapter;
struct LiveStateAdapter final:input::ButtonState {
    GameHardwareInputServices& owner;
    explicit LiveStateAdapter(GameHardwareInputServices& value):owner(value) {}
    std::uint32_t Button(std::int32_t code) override {
        if(!owner.state.driver)throw std::logic_error("Native joystick driver was not constructed");
        return owner.state.driver->button(code);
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
    std::uint8_t Enable(int mode) override { return Native().enable(mode); }
    input::ButtonState* State() override { (void)Native(); return &current; }
    void WriteState(foundation::ByteOutput& stream) override { Native().writeState(stream); }
    input::ButtonState* ReadState(foundation::ByteInput* stream) override {
        if (!stream) throw foundation::StreamError("Missing serialized joystick state");
        std::unique_ptr<NativeJoystickSnapshot> snapshot(Native().readState(*stream));
        return new SnapshotAdapter(snapshot.release(), snapshots);
    }
    const char* ButtonName(int code) override { return Native().buttonName(code); }
    void SelectDevice(int index) override { Native().selectDevice(index); }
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

}

struct GameHardwareInputServices::State {DriverAdapter driver;explicit State(GameHardwareInputServices& owner):driver(owner) {}};
GameHardwareInputServices::GameHardwareInputServices(GameHardwareInputState refs,
    GameProcessFoundation& f,GameProcessInput& i):state(refs),foundation(f),input(i),adapters_(std::make_unique<State>(*this)) {}
GameHardwareInputServices::~GameHardwareInputServices() {Deactivate();}
void GameHardwareInputServices::Activate() {
    if(activeHardware&&activeHardware!=this)throw std::logic_error("The process already has a HardwareInput owner");
    if(&GameFoundationBridge::Required()!=&foundation.Bridge())throw std::logic_error("HardwareInput requires the canonical Foundation owner");
    activeHardware=this;
}
void GameHardwareInputServices::Deactivate()noexcept {
    if (activeHardware == this) activeHardware = nullptr;
}
GameHardwareInputServices& GameHardwareInputServices::Required() {
    if(!activeHardware)throw std::logic_error("Canonical HardwareInput services are not bound");
    return *activeHardware;
}
input::InputDeviceDriver* GameHardwareInputServices::Driver() {
    return state.driver?&adapters_->driver:nullptr;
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
            auto* storage = joystick::allocate(a, sizeof(NativeJoystickListener));
            owner.state.listener = new (storage) NativeJoystickListener;
        }
        registry->attachClient(owner.state.listener);
    } catch(...) {ShutdownGameJoystickModule();throw;}
}
void ShutdownGameJoystickModule() { //005450A8
    auto& state = services().state;
    if (state.devices) state.devices->shutdown();
    state.devices = nullptr;
    state.joystickEnabled = state.joystickPresent = 0;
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
    if (!owner.state.driver) owner.state.driver = new NativeJoystickDriver;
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
    delete s.driver;
    s.driver = nullptr;
    if (s.listener) {
        s.listener->~NativeJoystickListener();
        s.foundation.Bridge().ReleaseAnyMemory(s.listener);
        s.listener = nullptr;
    }
    if(s.input.Providers().joystick==&semanticJoystickProvider)s.input.Providers().joystick=s.previousProvider;
    s.provider=nullptr;s.present=s.enabled=0;
    s.services.Deactivate();s.active=false;s.retired=true;
}
void GameProcessHardwareInput::PumpAcquisitions(bool active) {
    auto& s=*storage_;
    if(!s.active)throw std::logic_error("HardwareInput acquisition requires its active process owner");
    auto* registry=s.devices;if(!registry)return;
    const bool permitted=active&&s.input.WindowInputAllowed();
    registry->enable(permitted);
    if (permitted) registry->acquire(); else registry->unacquire();
}
GameHardwareInputServices& GameProcessHardwareInput::Services() noexcept {return storage_->services;}
GameHardwareInputState GameProcessHardwareInput::State() noexcept {return storage_->services.state;}
NativeJoystickDeviceRegistry*& GameProcessHardwareInput::RegistryCell()noexcept {return storage_->devices;}
NativeGameModule* GameProcessHardwareInput::Module()noexcept {return storage_->module;}
std::int32_t GameProcessHardwareInput::DeviceCount()const {
    const auto* registry=storage_->devices;
    return registry ? registry->deviceCount() : 0;
}
}
