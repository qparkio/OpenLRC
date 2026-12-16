#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "GameProcessInput.h"
#include "GameWindowInputDevice.h"
#include "GameInputCancellation.h"
#include "GameLiftedGlobalNames.h"
#include "LrcLog.h"
#include "drv/input/RecoveredDirectInputWorkers.h"
#include "memory/MemoryManagers.h"
#include <algorithm>
#include <atomic>
#include <stdexcept>
#include <vector>
#include <windows.h>

namespace lrc::game {
namespace {
using detail::WindowThreadInputDevice;
input::DirectInputDeviceApi& setupDevice(input::DirectInputDeviceApi& device) {
    return static_cast<WindowThreadInputDevice&>(device).Underlying();
}
std::int32_t inputSetupResult(const char* device, const char* operation,
    std::int32_t result, std::uintptr_t window = 0) {
    if (result < 0) LrcLog("[INPUT_SETUP] %s %s failed: HRESULT=%08x HWND=%p\n",
        device, operation, static_cast<unsigned>(result), reinterpret_cast<void*>(window));
    return result;
}
//The COM pointer is published by the DirectInput module after this host is
//constructed. Setup wrappers retain each non-owning COM adapter until all
//native device records have finished their explicit Release sequence.
class KeyboardSetup final:public input::DirectInputKeyboardSetup {
public:
    explicit KeyboardSetup(input::DirectInputRuntimeState& input):input_(input) {}
    void SetWindowed(bool windowed) noexcept { windowed_ = windowed; }
    std::int32_t CreateSystemKeyboard(input::DirectInputDeviceApi*& output) override {
        output = nullptr;
        windowMessages_ = false;
        setups_.push_back(std::make_unique<input::Win32DirectInputKeyboardSetup>(input_.directInput));
        input::DirectInputDeviceApi* native=nullptr;
        const auto result=setups_.back()->CreateSystemKeyboard(native);
        if(native) { devices_.push_back(std::make_unique<WindowThreadInputDevice>(*native)); output=devices_.back().get(); }
        return inputSetupResult("keyboard", "CreateDevice", result);
    }
    std::int32_t SetKeyboardDataFormat(input::DirectInputDeviceApi& d) override {
        const auto result = inputSetupResult("keyboard", "SetDataFormat", Current().SetKeyboardDataFormat(setupDevice(d)));
        if (result >= 0 && windowed_) {
            static_cast<WindowThreadInputDevice&>(d).UseWindowKeyboard();
            windowMessages_ = true;
        }
        return result;
    }
    std::int32_t SetCooperativeLevel(input::DirectInputDeviceApi& d,std::uintptr_t w,std::uint32_t f) override {
        static_cast<WindowThreadInputDevice&>(d).SetWindow(w);
        const auto flags = windowed_ ? 6u : f; // NONEXCLUSIVE | FOREGROUND, without NOWINKEY
        LrcLog("[INPUT_MODE] keyboard windowed=%u cooperative=%x WindowsMessages=%u\n",
            windowed_ ? 1u : 0u, flags, windowMessages_ ? 1u : 0u);
        return inputSetupResult("keyboard", "SetCooperativeLevel", Current().SetCooperativeLevel(setupDevice(d),w,flags), w);
    }
    std::int32_t SetBufferSize(input::DirectInputDeviceApi& d,std::uint32_t n) override {return inputSetupResult("keyboard", "SetBufferSize", Current().SetBufferSize(setupDevice(d),n));}
    std::int32_t SetEventNotification(input::DirectInputDeviceApi& d,std::uintptr_t e) override {return inputSetupResult("keyboard", "SetEventNotification", Current().SetEventNotification(setupDevice(d),e));}
    void Pump(bool active) { for(auto& device:devices_) device->Pump(active); }
    void Suspend() { for(auto& device:devices_) device->SetActive(false); }
    bool WindowMessages() const noexcept { return windowMessages_; }
private:
    input::Win32DirectInputKeyboardSetup& Current() {return *setups_.back();}
    input::DirectInputRuntimeState& input_;
    std::vector<std::unique_ptr<input::Win32DirectInputKeyboardSetup>> setups_;
    std::vector<std::unique_ptr<WindowThreadInputDevice>> devices_;
    bool windowed_ = false;
    bool windowMessages_ = false;
};
// Windows input is already delivered to the native mouse record by
// GameProcessInput::HandleWindowMessage. A machine can expose a Windows mouse
// while its DirectInput SysMouse class is unavailable (REGDB_E_CLASSNOTREG).
// This host device owns that message source; it is never a COM device and does
// not manufacture relative events or a successful DirectInput acquisition.
class WindowMessageMouse final : public input::DirectInputDeviceApi {
public:
    std::int32_t SetWindow(std::uintptr_t window) {
        const auto handle = reinterpret_cast<HWND>(window);
        if (!handle || !::IsWindow(handle)) return InvalidArgument;
        window_ = window;
        return 0;
    }
    std::int32_t SetNotification(std::uintptr_t event) {
        DWORD flags = 0;
        if (!event || !::GetHandleInformation(reinterpret_cast<HANDLE>(event), &flags))
            return InvalidArgument;
        notification_ = event; // borrowed; the native mouse record closes it
        return 0;
    }
    std::uint32_t Release() override {
        live_.store(false); acquired_.store(false); notification_ = 0;
        return 0;
    }
    std::int32_t Acquire() override {
        const auto handle = reinterpret_cast<HWND>(window_);
        const bool foreground = handle && ::GetForegroundWindow() == handle && !::IsIconic(handle);
        if (!live_.load() || !foreground) return NotAcquired;
        acquired_.store(true);
        return 0;
    }
    std::int32_t Unacquire() override { acquired_.store(false); return 0; }
    std::int32_t GetBufferedData(std::uint32_t bytes, input::DirectInputEvent*,
        std::uint32_t& count, std::uint32_t) override {
        count = 0; // the actual WM_* events enter the native record on the HWND thread
        if (bytes != sizeof(input::DirectInputEvent)) return InvalidArgument;
        return live_.load() && acquired_.load() ? 0 : NotAcquired;
    }
private:
    static constexpr std::int32_t InvalidArgument = static_cast<std::int32_t>(0x80070057u);
    static constexpr std::int32_t NotAcquired = static_cast<std::int32_t>(0x8007000cu);
    std::uintptr_t window_ = 0, notification_ = 0;
    std::atomic<bool> live_{true}, acquired_{false};
};
class MouseSetup final:public input::DirectInputMouseSetup {
public:
    explicit MouseSetup(input::DirectInputRuntimeState& input):input_(input) {}
    void SetWindowed(bool windowed) noexcept { windowed_ = windowed; }
    std::int32_t CreateSystemMouse(input::DirectInputDeviceApi*& output) override {
        windowMessages_ = false;
        output = nullptr;
        setups_.push_back(std::make_unique<input::Win32DirectInputMouseSetup>(input_.directInput));
        input::DirectInputDeviceApi* native=nullptr;
        const auto result=setups_.back()->CreateSystemMouse(native);
        POINT cursor{};
        if (!native && result == static_cast<std::int32_t>(0x80040154u) &&
            ::GetCursorPos(&cursor)) {
            messageDevices_.push_back(std::make_unique<WindowMessageMouse>());
            devices_.push_back(std::make_unique<WindowThreadInputDevice>(*messageDevices_.back()));
            devices_.back()->UseWindowMouse();
            output = devices_.back().get();
            windowMessages_ = true;
            LrcLog("[INPUT_COMPAT] DirectInput SysMouse class unavailable (%08x); live Windows mouse messages selected\n",
                static_cast<unsigned>(result));
            return 0;
        }
        if(native) { devices_.push_back(std::make_unique<WindowThreadInputDevice>(*native)); output=devices_.back().get(); }
        return inputSetupResult("mouse", "CreateDevice", result);
    }
    std::int32_t SetMouseDataFormat(input::DirectInputDeviceApi& d) override {
        if (MessageDevice(d)) return 0; // window coordinates/buttons have no DI format
        auto result = Current().SetMouseDataFormat(setupDevice(d));
        std::uint32_t buttons = 0;
        if (result < 0 && input::GetDirectInputMouseButtonCount(setupDevice(d), buttons) >= 0 && buttons == 0) {
            result = input::SetAxisOnlyDirectInputMouseFormat(setupDevice(d));
            if (result >= 0) {
                windowMessages_ = true;
                LrcLog("[INPUT_COMPAT] SysMouse has no buttons; Windows mouse messages feed native input\n");
            }
        }
        if (result >= 0 && (windowed_ || windowMessages_)) {
            static_cast<WindowThreadInputDevice&>(d).UseWindowMouse();
            windowMessages_ = true;
        }
        return inputSetupResult("mouse", "SetDataFormat", result);
    }
    std::int32_t SetCooperativeLevel(input::DirectInputDeviceApi& d,std::uintptr_t w,std::uint32_t f) override {
        static_cast<WindowThreadInputDevice&>(d).SetWindow(w);
        const auto flags = windowMessages_ ? 6u : f;
        LrcLog("[INPUT_MODE] mouse windowed=%u cooperative=%x WindowsMessages=%u\n",
            windowed_ ? 1u : 0u, flags, windowMessages_ ? 1u : 0u);
        if (auto* message = MessageDevice(d)) return inputSetupResult("mouse", "BindWindow", message->SetWindow(w), w);
        return inputSetupResult("mouse", "SetCooperativeLevel", Current().SetCooperativeLevel(setupDevice(d),w,flags), w);
    }
    std::int32_t SetBufferSize(input::DirectInputDeviceApi& d,std::uint32_t n) override {
        if (MessageDevice(d)) return n ? 0 : static_cast<std::int32_t>(0x80070057u);
        return inputSetupResult("mouse", "SetBufferSize", Current().SetBufferSize(setupDevice(d),n));
    }
    std::int32_t SetEventNotification(input::DirectInputDeviceApi& d,std::uintptr_t e) override {
        if (auto* message = MessageDevice(d)) return inputSetupResult("mouse", "BindEvent", message->SetNotification(e));
        return inputSetupResult("mouse", "SetEventNotification", Current().SetEventNotification(setupDevice(d),e));
    }
    void Pump(bool active) { for(auto& device:devices_) device->Pump(active); }
    void Suspend() { for(auto& device:devices_) device->SetActive(false); }
    bool WindowMessages() const noexcept { return windowMessages_; }
private:
    static WindowMessageMouse* MessageDevice(input::DirectInputDeviceApi& d) {
        return dynamic_cast<WindowMessageMouse*>(&setupDevice(d));
    }
    input::Win32DirectInputMouseSetup& Current() {return *setups_.back();}
    input::DirectInputRuntimeState& input_;
    std::vector<std::unique_ptr<input::Win32DirectInputMouseSetup>> setups_;
    std::vector<std::unique_ptr<WindowMessageMouse>> messageDevices_;
    std::vector<std::unique_ptr<WindowThreadInputDevice>> devices_;
    bool windowMessages_ = false;
    bool windowed_ = false;
};
std::uintptr_t currentWindow(void* p) {
    return reinterpret_cast<std::uintptr_t>(input::CurrentGuiInputWindow(*static_cast<input::GuiInputSources*>(p)));
}
foundation::FileDescriptorHeap heap(foundation::ContainerAllocator& allocator) {
    return {&allocator,[](void* p,std::uint32_t bytes) {auto& a=*static_cast<foundation::ContainerAllocator*>(p);return a.allocate(a.context,bytes);},
        [](void* p,void* memory) {auto& a=*static_cast<foundation::ContainerAllocator*>(p);a.release(a.context,memory);}};
}
foundation::GlobalNameCallbacks nameCallbacks(GameProcessFoundation& foundation) {
    return {&foundation,[](void*,void* p,std::uint32_t n) {return memory::AllocationHasCapacity(p,n);},
        [](void* p,const char* file,std::int32_t line) {static_cast<GameProcessFoundation*>(p)->Diagnostics().SetContext(file,line);},
        [](void* p,std::int32_t count,const char* name,std::int32_t id,const char* map) {
            static_cast<GameProcessFoundation*>(p)->Diagnostics().FatalWithShutdown(
                "attempt to decrement refcount %d of name='%s', id=%d in global name map %s",count,name,id,map); //00a009a0
        }};
}

template<class Record, class Platform>
void PauseGuiEventProducer(Record& record, Platform& platform) {
    if (!record.workerThread) return;
    record.workerCommand = 2; // native pause command, acknowledged as 4
    if (!platform.SetEvent(record.controlEvent))
        throw foundation::StreamError("Cannot pause DirectInput before GUI shutdown");
    const auto deadline = ::GetTickCount64() + 5000;
    while (record.workerCommand != 4) {
        std::uint32_t exitCode = STILL_ACTIVE;
        if (!platform.ThreadExitCode(record.workerThread, exitCode))
            throw foundation::StreamError("Cannot read DirectInput worker status during GUI shutdown");
        if (exitCode != STILL_ACTIVE) return;
        if (::GetTickCount64() >= deadline)
            throw foundation::StreamError("DirectInput worker did not acknowledge GUI shutdown pause");
        platform.Sleep(10);
    }
}

class KeyboardClassGui final:public input::GuiInputClassDriver {
public:
    KeyboardClassGui(input::InputClassGlobals& classes,input::GuiInputEventRuntime& events):classes_(classes),events_(events) {}
    input::GuiDeviceBackend* Device(std::int32_t index) override {
        auto* record=input::KeyboardClassDevice(*classes_.keyboard,index);
        if(!record) return nullptr;
        for(auto& binding:bindings_) if(binding->record==record) return &binding->backend;
        auto binding=std::make_unique<Binding>(*record,events_);
        auto* result=&binding->backend;
        bindings_.push_back(std::move(binding));
        return result;
    }
    void AttachClient(input::GuiInputClientRecord* client) override {
        input::KeyboardDeviceClient* nativeClient=nullptr;
        if(client) {
            auto* record=input::KeyboardClassDevice(*classes_.keyboard,0);
            Device(0);
            for(auto& binding:bindings_) if(binding->record==record) {nativeClient=&binding->client;break;}
            if(!nativeClient) throw foundation::StreamError("native GUI keyboard client requires the current device");
        }
        input::SetKeyboardClassClient(*classes_.keyboard,nativeClient);
    }
private:
    struct Binding {
        input::DirectInputKeyboardRecord* record;
        input::KeyboardBackendAdapter backend;
        input::GuiKeyboardClientAdapter client;
        Binding(input::DirectInputKeyboardRecord& r,input::GuiInputEventRuntime& e):record(&r),backend(r.keyboard),client(e,backend) {}
    };
    input::InputClassGlobals& classes_;
    input::GuiInputEventRuntime& events_;
    std::vector<std::unique_ptr<Binding>> bindings_;
};
class MouseClassGui final:public input::GuiInputClassDriver {
public:
    MouseClassGui(input::InputClassGlobals& classes,input::SharedMouseState& shared,input::GuiInputEventRuntime& events)
        :classes_(classes),shared_(shared),events_(events) {}
    input::GuiDeviceBackend* Device(std::int32_t index) override {
        auto* record=input::MouseClassDevice(*classes_.mouse,index);
        if(!record) return nullptr;
        for(auto& binding:bindings_) if(binding->record==record) return &binding->backend;
        auto binding=std::make_unique<Binding>(*record,shared_,capture_,events_);
        auto* result=&binding->backend;
        bindings_.push_back(std::move(binding));
        return result;
    }
    void AttachClient(input::GuiInputClientRecord* client) override {
        input::MouseDeviceClient* nativeClient=nullptr;
        if(client) {
            auto* record=input::MouseClassDevice(*classes_.mouse,0);
            Device(0);
            for(auto& binding:bindings_) if(binding->record==record) {nativeClient=&binding->client;break;}
            if(!nativeClient) throw foundation::StreamError("native GUI mouse client requires the current device");
        }
        input::SetMouseClassClient(*classes_.mouse,nativeClient);
    }
private:
    struct Binding {
        input::DirectInputMouseRecord* record;
        input::MouseBackendAdapter backend;
        input::GuiMouseClientAdapter client;
        Binding(input::DirectInputMouseRecord& r,input::SharedMouseState& s,input::MouseCaptureApi& c,input::GuiInputEventRuntime& e)
            :record(&r),backend(r,s,c),client(e,backend) {}
    };
    input::InputClassGlobals& classes_;
    input::SharedMouseState& shared_;
    input::GuiInputEventRuntime& events_;
    input::Win32MouseCapture capture_;
    std::vector<std::unique_ptr<Binding>> bindings_;
};
class ClassGuiLifetime final:public input::InputClassLifecycle {
public:
    ClassGuiLifetime(input::RecoveredInputClassLifecycle& native,input::GuiInputClassDriver*& keyboard,
        input::GuiInputClassDriver*& mouse,KeyboardClassGui& keyboardDriver,MouseClassGui& mouseDriver)
        :native_(native),keyboard_(keyboard),mouse_(mouse),keyboardDriver_(keyboardDriver),mouseDriver_(mouseDriver) {}
    input::DirectInputKeyboardClassRecord* CreateKeyboard() override {
        auto* result=native_.CreateKeyboard();keyboard_=result?&keyboardDriver_:nullptr;return result;
    }
    input::DirectInputMouseClassRecord* CreateMouse() override {
        auto* result=native_.CreateMouse();mouse_=result?&mouseDriver_:nullptr;return result;
    }
    void ShutdownKeyboard(input::DirectInputKeyboardClassRecord& r) override {native_.ShutdownKeyboard(r);keyboard_=nullptr;}
    void ShutdownMouse(input::DirectInputMouseClassRecord& r) override {native_.ShutdownMouse(r);mouse_=nullptr;}
private:
    input::RecoveredInputClassLifecycle& native_;
    input::GuiInputClassDriver*& keyboard_;
    input::GuiInputClassDriver*& mouse_;
    KeyboardClassGui& keyboardDriver_;
    MouseClassGui& mouseDriver_;
};
}

struct GameProcessInput::State {
    GameProcessFoundation& foundation;
    bool guiClientsDetached = false;
    bool focusPermitted = true;
    std::uint32_t windowInteraction = 0;
    detail::CancelledInputBoundary cancelledEvents;
    input::DirectInputRuntimeState directInput;
    input::Win32DirectInputRuntimePlatform directInputPlatform;
    foundation::ContainerAllocator* moduleAllocator;
    foundation::ContainerAllocator* snapshotAllocator;
    input::DirectInputModule directInputModule;
    input::SharedKeyboardState keyboard{};
    input::SharedMouseState mouse;
    input::KeyboardClassStatus keyboardStatus{};
    input::MouseClassStatus mouseStatus{};
    input::Win32InputWorkerWaitPlatform waits;
    input::KeyboardWorkerRuntime keyboardRuntime;
    input::MouseWorkerRuntime mouseRuntime;
    input::Win32KeyboardWorkerPlatform keyboardPlatform;
    input::Win32MouseWorkerPlatform mousePlatform;
    input::Win32InputDeviceCreationPlatform devicePlatform;
    KeyboardSetup keyboardSetup;
    MouseSetup mouseSetup;
    input::GuiInputSources windows;
    void* deviceWindow=nullptr;
    input::DirectInputKeyboardFactory keyboardFactory;
    input::DirectInputMouseFactory mouseFactory;
    input::KeyboardClassControl keyboardControl;
    input::MouseClassControl mouseControl;
    input::RecoveredInputClassLifecycle nativeLifetime;
    input::InputClassGlobals classes;
    input::InputDeviceRegistry drivers;
    input::InputDeviceProviders providers;
    foundation::Win32CriticalSectionPlatform locks;
    input::MessageBufferRuntime messages;
    input::InputEventTypes types;
    input::InputNameAllocators nameAllocators;
    input::InputEventNameMap names;
    foundation::GlobalNameMap* currentNames=nullptr;
    input::InputRegistrationState registrationState;
    events::EventHierarchyState hierarchy;
    std::unique_ptr<foundation::GlobalNameMap> guiNames;
    input::InputEventRuntime events;
    input::GuiInputEventRuntime guiEvents;
    events::EventHubRuntime eventHub;
    KeyboardClassGui keyboardGui;
    MouseClassGui mouseGui;
    input::GuiInputClassDriver* keyboardGuiCell;
    input::GuiInputClassDriver* mouseGuiCell;
    ClassGuiLifetime lifetime;
    input::GuiInputModuleGlobals keyboardGlobals{},mouseGlobals{};
    input::GuiInputModule keyboardModule,mouseModule;
    std::array<char,128> cpuDescription{};
    std::uint8_t sseEnabled=0,highPriority=0;
    core::CpuStartupState cpu;
    core::X86CpuInstructions cpuInstructions;
    input::Win32InputBootstrapPlatform bootstrap;
    input::VideoModuleRecord* videoModule=nullptr;
    foundation::ModuleRecord* rendererModule=nullptr;
    input::WindowModuleRegistry windowModules;
    input::InputClassModules classModules;
    input::InputModuleRegistration registration;

    State(GameProcessFoundation& f,input::WindowModuleCallbacks callbacks)
        :foundation(f),moduleAllocator(&f.Manager2Backend()),snapshotAllocator(&f.DefaultBackend()),
        directInputModule(directInput,directInputPlatform,moduleAllocator,f.Modules()),
        keyboardRuntime{keyboard,f.ThreadContexts(),f.ThreadExceptions(),waits},
        mouseRuntime{mouse,f.ThreadContexts(),f.ThreadExceptions(),waits},
        keyboardPlatform(&keyboardRuntime,&input::KeyboardWorkerEntry),mousePlatform(&mouseRuntime,&input::MouseWorkerEntry),
        keyboardSetup(directInput),mouseSetup(directInput),
        keyboardFactory{keyboardSetup,devicePlatform,f.Manager2Backend(),f.DefaultBackend(),&windows,&currentWindow},
        mouseFactory{mouseSetup,devicePlatform,f.Manager2Backend(),f.DefaultBackend(),&windows,&currentWindow},
        keyboardControl{keyboardStatus,keyboard,keyboardPlatform,keyboardFactory,f.Manager2Backend(),f.DefaultBackend()},
        mouseControl{mouseStatus,mouse,mousePlatform,mouseFactory,f.Manager2Backend(),f.DefaultBackend()},
        nativeLifetime(directInput,keyboardControl,mouseControl),
        providers{&drivers,[](void* p) {return input::GetMouseDriver(*static_cast<input::InputDeviceRegistry*>(p));},
            [](void* p) {return input::GetKeyboardDriver(*static_cast<input::InputDeviceRegistry*>(p));},nullptr},
        nameAllocators{&f,[](void* p)->foundation::ContainerAllocator& {auto& contextFoundation=*static_cast<GameProcessFoundation*>(p);contextFoundation.InitializeMemory();return contextFoundation.Manager2Backend();},
            [](void* p)->foundation::ContainerAllocator& {auto& contextFoundation=*static_cast<GameProcessFoundation*>(p);contextFoundation.Bridge().RequiredStringAllocator();return contextFoundation.StringBackend();}},
        names(nameAllocators,nameCallbacks(f)),registrationState{{},types,messages,names,{f.Exits().context,f.Exits().add},{}},
        hierarchy{{},{},nullptr,nullptr,names,nameAllocators,{f.Exits().context,f.Exits().add},{}},
        events{messages,providers,names.Require(),types,f.DefaultBackend(),f.DefaultBackend(),&f,
            [](void* p,const char* source,std::int32_t line,std::int32_t type,const char* name) {
                auto& contextFoundation=*static_cast<GameProcessFoundation*>(p);contextFoundation.Diagnostics().SetContext(source,line);
                contextFoundation.Diagnostics().FatalWithShutdown("unknown user input event in buffer: id=%d '%s'",type,name); //009fe15c
            }},guiEvents{messages,drivers,types,windows},
        eventHub{names.Require(),&f.DefaultBackend(),f.DefaultBackend(),{&f,
            [](void*,void* block,std::uint32_t n) {return memory::AllocationHasCapacity(block,n);},nullptr},&currentNames},
        keyboardGui(classes,guiEvents),mouseGui(classes,mouse,guiEvents),
        keyboardGuiCell(nullptr),mouseGuiCell(nullptr),lifetime(nativeLifetime,keyboardGuiCell,mouseGuiCell,keyboardGui,mouseGui),
        keyboardModule(input::GuiInputKind::Keyboard,keyboardGlobals,keyboardGuiCell,moduleAllocator,snapshotAllocator,f.DefaultBackend(),f.Modules(),drivers,keyboard.state.keys),
        mouseModule(input::GuiInputKind::Mouse,mouseGlobals,mouseGuiCell,moduleAllocator,snapshotAllocator,f.DefaultBackend(),f.Modules(),drivers,keyboard.state.keys),
        cpu{cpuDescription,sseEnabled,highPriority,f.ArgumentCount(),f.Arguments()},bootstrap(cpu,f.IniFiles(),cpuInstructions),
        windowModules(videoModule,rendererModule,moduleAllocator,f.Modules(),callbacks),
        registration(classModules,classes,lifetime,mouse,f.IniFiles(),directInput,directInputModule,windowModules,moduleAllocator,f.Modules(),bootstrap) {
        messages.objectAllocator=&f.Manager2Backend();messages.blockAllocator=&f.DefaultBackend();
        messages.lockHeap=heap(f.DefaultBackend());messages.globalDelete=heap(f.DefaultBackend());messages.locks=&locks;
        messages.diagnostics={&f,[](void* p,const char* file,std::int32_t line) {static_cast<GameProcessFoundation*>(p)->Diagnostics().SetContext(file,line);},
            [](void* p,const char* text) {static_cast<GameProcessFoundation*>(p)->Diagnostics().FatalWithShutdown("%s",text);}};
        input::ResetGuiKeyboardModuleGlobals(keyboardGlobals);
        input::ResetGuiMouseModuleGlobals(mouseGlobals);
        input::InitializeInputEventTypes(registrationState); //006caa50,one actual CRT owner
        events::InitializeEventHierarchy(hierarchy); //006e62f0,same event-name map
        currentNames=names.Get();
        BindLiftedInputNames(*currentNames);
        using H=events::HierarchyEventName;
        types.otherPc={hierarchy.ids[static_cast<unsigned>(H::GuiMouse)],hierarchy.ids[static_cast<unsigned>(H::GuiProcessMouse)],
            hierarchy.ids[static_cast<unsigned>(H::GuiKeyboard)],hierarchy.ids[static_cast<unsigned>(H::GuiProcessKeyboard)]};
        types.otherJoystick=hierarchy.ids[static_cast<unsigned>(H::GuiJoystick)];
        guiNames=std::make_unique<foundation::GlobalNameMap>(*hierarchy.guiNames,f.StringBackend(),nameCallbacks(f));
    }
    ~State() {
        if(currentNames)UnbindLiftedInputNames(*currentNames);
        //Process exit callbacks have already consumed their ClassId references.
        //The host owns the auxiliary map's storage; both semantic map wrappers
        //are destroyed before their captured native records are released.
        guiNames.reset();
        if(hierarchy.guiNames) hierarchy.guiRecordOwner->release(hierarchy.guiRecordOwner->context,hierarchy.guiNames);
    }
};
GameProcessInput::GameProcessInput(GameProcessFoundation& f,input::WindowModuleCallbacks callbacks):state_(std::make_unique<State>(f,callbacks)) {}
GameProcessInput::~GameProcessInput()=default;
void GameProcessInput::PumpAcquisitions(bool active) {
    const auto permitted = active && WindowInputAllowed();
    state_->keyboardSetup.Pump(permitted);
    state_->mouseSetup.Pump(permitted);
}
bool GameProcessInput::WindowInputAllowed() const noexcept {
    const auto& s = *state_;
    const auto window = static_cast<HWND>(input::CurrentGuiInputWindow(s.windows));
    return !s.guiClientsDetached && s.focusPermitted && !s.windowInteraction &&
        window && ::GetForegroundWindow() == window && !::IsIconic(window);
}
input::InputEvent* GameProcessInput::ReadNextBufferedEvent(bool& dispatchAllowed) {
    return state_->cancelledEvents.Read(state_->events, dispatchAllowed);
}
void GameProcessInput::SetMouseViewport(std::int32_t width, std::int32_t height) {
    auto& s = *state_;
    if (width <= 0 || height <= 0 || s.guiClientsDetached ||
        !s.classes.mouse || !s.classes.mouse->device) return;
    input::SetMouseLimits(s.classes.mouse->device->mouse, 0, 0, width, height,
        input::DirectInputMousePositionDispatch(s.mouse));
}
bool GameProcessInput::HandleWindowInputMessage(void* window, std::uint32_t message,
    std::uint32_t wparam, std::int32_t lparam, bool windowed) {
    auto& s = *state_;
    // WM_CREATE is delivered before the input devices are constructed. Publish
    // the actual video mode before either factory chooses cooperative flags.
    s.keyboardSetup.SetWindowed(windowed);
    s.mouseSetup.SetWindowed(windowed);
    if (reinterpret_cast<std::uintptr_t>(window) != currentWindow(&s.windows)) return false;
    if (message==WM_KEYDOWN || message==WM_KEYUP || message==WM_SYSKEYDOWN || message==WM_SYSKEYUP) {
        static unsigned keyDiagnostics=0;
        if (keyDiagnostics++<32) LrcLog("[INPUT_KEY_WINDOW] msg=%04x vk=%u foreground=%u focus=%u keyboard=%p enabled=%u workerCommand=%u device=%p\n",
            message,wparam,::GetForegroundWindow()==static_cast<HWND>(window)?1u:0u,
            s.focusPermitted?1u:0u,s.classes.keyboard,
            s.classes.keyboard?s.classes.keyboard->enabled:0u,
            s.classes.keyboard?s.classes.keyboard->workerCommand:0u,
            s.classes.keyboard?s.classes.keyboard->device:nullptr);
        if (s.keyboardSetup.WindowMessages() && !s.guiClientsDetached &&
            s.classes.keyboard && s.classes.keyboard->enabled && s.classes.keyboard->device &&
            WindowInputAllowed()) {
            //Windows supplies the same scan/extended bit used by DIK. Keep
            //the native state, snapshots, focus routing and text translation;
            //the GUI's own repeat timer owns repeat, not WM_KEYDOWN bit30.
            const auto bits = static_cast<std::uint32_t>(lparam);
            auto scan = static_cast<std::int32_t>((bits >> 16) & 0xff);
            if (!scan) {
                //Accessibility/remote keyboards can supply only the VK.
                //Use the current Windows mapping when no hardware scan came
                //with the message; physical scan codes retain their exact bits.
                const auto mapped = ::MapVirtualKeyA(wparam, MAPVK_VK_TO_VSC_EX);
                scan = static_cast<std::int32_t>(mapped & 0xff);
                if (mapped & 0xff00u) scan |= 0x80;
            }
            // An extended VK-only message still needs the missing base scan.
            // Adding the extension first turns zero into 0x80 and incorrectly
            // bypasses the fallback (e.g. Right becomes 0x80 instead of 0xcd).
            if (bits & 0x01000000u) scan |= 0x80;
            if (wparam == VK_PAUSE) scan = 0xc5;
            if (wparam == VK_NUMLOCK) scan = 0x45;
            if (wparam == VK_SNAPSHOT) scan = 0xb7; // DIK_SYSRQ, the original binding
            auto& record = s.classes.keyboard->device->keyboard;
            if (message == WM_KEYUP || message == WM_SYSKEYUP) {
                // Windows can deliver Print Screen only on release. Supply the
                // missing press unless this device already recorded one.
                if (wparam == VK_SNAPSHOT &&
                    !(record.state.keys[scan >> 5] & (std::uint32_t{1} << (scan & 31))))
                    input::KeyboardKeyDown(record, s.keyboard, scan);
                input::KeyboardKeyUp(record, s.keyboard, scan);
            } else if (!(bits & 0x40000000u)) {
                input::KeyboardKeyDown(record, s.keyboard, scan);
            }
        }
    }
    const auto cancel = [&] {
        static unsigned cancellationDiagnostics = 0;
        if (cancellationDiagnostics++ < 64) LrcLog(
            "[INPUT_CANCEL] msg=%04x lparam=%08x HWND=%p capture=%p foreground=%p buttons=%x focus=%u interaction=%u\n",
            message, static_cast<unsigned>(lparam), window, ::GetCapture(),
            ::GetForegroundWindow(), s.mouse.state.buttons,
            s.focusPermitted ? 1u : 0u, s.windowInteraction);
        s.keyboardSetup.Suspend();
        s.mouseSetup.Suspend();
        // Clearing live buttons is insufficient: the serialized queue may
        // still contain a down snapshot that would re-press the widget later.
        // Mark only the existing bytes, keeping subsequent real input intact.
        s.cancelledEvents.Mark(s.messages, !s.focusPermitted || s.windowInteraction ||
            message == WM_CLOSE || message == WM_DESTROY || message == WM_CANCELMODE);
        // Key-up can occur in another application after DirectInput loses
        // foreground access. Cancel the held keys with the focus, without
        // producing hotkeys or a synthetic release in the game.
        if (!s.focusPermitted || s.windowInteraction || message == WM_CLOSE || message == WM_DESTROY) {
            if (s.classes.keyboard && s.classes.keyboard->device)
                s.classes.keyboard->device->keyboard.state = {};
            s.keyboard.state = {};
        }
        // Cancelling is not MouseButtonUp: that event would activate a menu
        // button under the last cursor position during Alt+Tab/minimization.
        if (s.classes.mouse && s.classes.mouse->device) {
            auto& mouse = s.classes.mouse->device->mouse;
            mouse.state.buttons = 0;
            mouse.state.additional = {};
        }
        s.mouse.state.buttons = 0;
        s.mouse.state.additional = {};
        if (::GetCapture() == static_cast<HWND>(window)) ::ReleaseCapture();
        return true;
    };
    switch (message) {
    case WM_ACTIVATE:
        s.focusPermitted = (wparam & 0xffff) != WA_INACTIVE && !(wparam >> 16);
        if (!s.focusPermitted) return cancel();
        break;
    case WM_ACTIVATEAPP:
        s.focusPermitted = wparam != 0;
        if (!s.focusPermitted) return cancel();
        break;
    case WM_SETFOCUS: s.focusPermitted = true; break;
    case WM_KILLFOCUS: s.focusPermitted = false; return cancel();
    case WM_SIZE:
        if (wparam == SIZE_MINIMIZED) { s.focusPermitted = false; return cancel(); }
        SetMouseViewport(lparam & 0xffff,
            (static_cast<std::uint32_t>(lparam) >> 16) & 0xffff);
        break;
    case WM_ENTERMENULOOP: s.windowInteraction |= 1; return cancel();
    case WM_EXITMENULOOP: s.windowInteraction &= ~1u; break;
    case WM_ENTERSIZEMOVE: s.windowInteraction |= 2; return cancel();
    case WM_EXITSIZEMOVE: s.windowInteraction &= ~2u; break;
    case WM_CLOSE: return cancel();
    case WM_DESTROY: s.focusPermitted = false; return cancel();
    case WM_CANCELMODE:
        return cancel();
    case WM_CAPTURECHANGED:
        // Native list controls may capture the same HWND again while handling
        // a press. That notification retains our capture; cancelling it would
        // erase the queued down and make the real up appear unpaired.
        if (static_cast<std::uint32_t>(lparam) == reinterpret_cast<std::uintptr_t>(window) &&
            ::GetCapture() == static_cast<HWND>(window)) break;
        // A normal button-up has already queued its native GUI event before
        // releasing OS capture. Do not erase the widget's pending press when
        // ReleaseCapture synchronously sends this message ahead of that event.
        // A lost capture with a button still held really does cancel the drag.
        if (s.mouse.state.buttons & 7u) return cancel();
        break;
    case WM_MOUSELEAVE:
        // Leave notifications are queued. A previous hover-leave may arrive
        // after a button-down has captured this window; capture now owns the
        // corresponding up, including movement across the client boundary.
        if (::GetCapture() == static_cast<HWND>(window)) break;
        return cancel();
    default: break;
    }
    const bool buttonMessage = message == WM_LBUTTONDOWN || message == WM_LBUTTONUP;
    static unsigned buttonDiagnostics = 0;
    const bool diagnose = buttonMessage && buttonDiagnostics++ < 64;
    if (diagnose) LrcLog("[INPUT_WINDOW] msg=%04x HWND=%p current=%p detached=%u enabled=%u compat=%u raw=(%d,%d)\n",
        message, window, reinterpret_cast<void*>(currentWindow(&s.windows)),
        s.guiClientsDetached ? 1u : 0u, s.classes.mouse ? s.classes.mouse->enabled : 0u,
        s.mouseSetup.WindowMessages() ? 1u : 0u,
        static_cast<std::int16_t>(lparam & 0xffff),
        static_cast<std::int16_t>((static_cast<std::uint32_t>(lparam) >> 16) & 0xffff));
    if (s.guiClientsDetached || !s.classes.mouse ||
        !s.classes.mouse->enabled || !s.classes.mouse->device ||
        !s.mouseSetup.WindowMessages() || !WindowInputAllowed()) return false;
    auto& mouse = s.classes.mouse->device->mouse;
    const auto x = static_cast<std::int16_t>(lparam & 0xffff);
    const auto y = static_cast<std::int16_t>((static_cast<std::uint32_t>(lparam) >> 16) & 0xffff);
    const auto inside = [&] {
        RECT rectangle{};
        return ::GetClientRect(static_cast<HWND>(window), &rectangle) &&
            x >= rectangle.left && x < rectangle.right &&
            y >= rectangle.top && y < rectangle.bottom;
    };
    const auto position = [&] {
        input::SetDirectInputMousePosition(mouse, s.mouse,
            static_cast<std::int16_t>(lparam & 0xffff),
            static_cast<std::int16_t>((static_cast<std::uint32_t>(lparam) >> 16) & 0xffff));
    };
    const auto button = [&](std::int32_t index, bool pressed) {
        if (!inside()) {
            if (diagnose) LrcLog("[INPUT_WINDOW] Button cancelled outside client\n");
            return cancel();
        }
        // An up following focus cancellation must not become an unpaired click.
        if (!pressed && !(mouse.state.buttons & (1u << index))) {
            if (diagnose) LrcLog("[INPUT_WINDOW] Unpaired button-up dropped\n");
            return false;
        }
        position();
        RECT clientRectangle{};
        if (diagnose) ::GetClientRect(static_cast<HWND>(window), &clientRectangle);
        if (diagnose) LrcLog("[INPUT_WINDOW] canonical=(%.1f,%.1f) limits=(%d,%d,%d,%d) client=%p clientRect=(%ld,%ld) buttons=%x\n",
            mouse.state.x, mouse.state.y, mouse.minimumX, mouse.minimumY,
            mouse.maximumX, mouse.maximumY, mouse.client,
            clientRectangle.right, clientRectangle.bottom, mouse.state.buttons);
        if (pressed) {
            input::MouseButtonDown(mouse, s.mouse, index);
            if (diagnose) LrcLog("[INPUT_WINDOW] Button-down enqueued buttons=%x\n", mouse.state.buttons);
            if (::GetCapture() != static_cast<HWND>(window))
                ::SetCapture(static_cast<HWND>(window));
        } else {
            input::MouseButtonUp(mouse, s.mouse, index);
            if (diagnose) LrcLog("[INPUT_WINDOW] Button-up enqueued buttons=%x\n", mouse.state.buttons);
            if (!(mouse.state.buttons & 7u) && ::GetCapture() == static_cast<HWND>(window))
                ::ReleaseCapture();
        }
        return false;
    };
    switch (message) {
    case WM_MOUSEMOVE:
        if (!inside()) return cancel();
        {
            TRACKMOUSEEVENT tracking{sizeof(TRACKMOUSEEVENT), TME_LEAVE, static_cast<HWND>(window), 0};
            ::TrackMouseEvent(&tracking);
        }
        position(); break;
    case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK: return button(0, true);
    case WM_LBUTTONUP: return button(0, false);
    case WM_RBUTTONDOWN: case WM_RBUTTONDBLCLK: return button(1, true);
    case WM_RBUTTONUP: return button(1, false);
    case WM_MBUTTONDOWN: case WM_MBUTTONDBLCLK: return button(2, true);
    case WM_MBUTTONUP: return button(2, false);
    case WM_MOUSEWHEEL:
        {
            POINT cursor{static_cast<std::int16_t>(lparam & 0xffff),
                static_cast<std::int16_t>((static_cast<std::uint32_t>(lparam) >> 16) & 0xffff)};
            if (::ScreenToClient(static_cast<HWND>(window), &cursor))
                input::SetDirectInputMousePosition(mouse, s.mouse, cursor.x, cursor.y);
            input::MouseWheel(mouse, s.mouse, static_cast<std::int16_t>(wparam >> 16));
        }
        break;
    default: break;
    }
    return false;
}
void GameProcessInput::DetachGuiClients() {
    auto& s = *state_;
    if (s.guiClientsDetached) return;
    s.keyboardSetup.Suspend();
    s.mouseSetup.Suspend();
    if (auto window = static_cast<HWND>(input::CurrentGuiInputWindow(s.windows));
        window && ::GetCapture() == window) ::ReleaseCapture();
    if (s.classes.keyboard) PauseGuiEventProducer(*s.classes.keyboard, s.keyboardPlatform);
    if (s.classes.mouse) PauseGuiEventProducer(*s.classes.mouse, s.mousePlatform);
    // The native setters are unlocked: both workers must acknowledge pause
    // before detaching the clients that borrow GuiInputSources::records.
    if (s.classes.keyboard) input::SetKeyboardClassClient(*s.classes.keyboard, nullptr);
    if (s.classes.mouse) input::SetMouseClassClient(*s.classes.mouse, nullptr);
    s.guiClientsDetached = true;
}
input::DirectInputRuntimeState& GameProcessInput::DirectInput() noexcept {return state_->directInput;}
input::DirectInputModule& GameProcessInput::DirectInputModule() noexcept {return state_->directInputModule;}
input::InputClassGlobals& GameProcessInput::Classes() noexcept {return state_->classes;}
input::InputClassLifecycle& GameProcessInput::ClassLifetime() noexcept {return state_->lifetime;}
input::SharedKeyboardState& GameProcessInput::Keyboard() noexcept {return state_->keyboard;}
input::SharedMouseState& GameProcessInput::Mouse() noexcept {return state_->mouse;}
input::GuiInputSources& GameProcessInput::Windows() noexcept {return state_->windows;}
input::WindowModuleRegistry& GameProcessInput::WindowModules() noexcept {return state_->windowModules;}
input::InputModuleRegistration& GameProcessInput::Registration() noexcept {return state_->registration;}
input::GuiInputModule& GameProcessInput::GuiKeyboardModule() noexcept {return state_->keyboardModule;}
input::GuiInputModule& GameProcessInput::GuiMouseModule() noexcept {return state_->mouseModule;}
input::GuiInputModuleGlobals& GameProcessInput::GuiKeyboardGlobals() noexcept {return state_->keyboardGlobals;}
input::GuiInputModuleGlobals& GameProcessInput::GuiMouseGlobals() noexcept {return state_->mouseGlobals;}
input::InputDeviceRegistry& GameProcessInput::Drivers() noexcept {return state_->drivers;}
input::InputDeviceProviders& GameProcessInput::Providers() noexcept {return state_->providers;}
input::MessageBufferRuntime& GameProcessInput::Messages() noexcept {return state_->messages;}
input::InputEventRuntime& GameProcessInput::Events() noexcept {return state_->events;}
input::InputEventTypes& GameProcessInput::EventTypes() noexcept {return state_->types;}
input::InputEventNameMap& GameProcessInput::NameOwner() noexcept {return state_->names;}
foundation::GlobalNameMap& GameProcessInput::Names() {return state_->names.Require();}
foundation::GlobalNameMap*& GameProcessInput::NameCell() noexcept {return state_->currentNames;}
foundation::GlobalNameMap& GameProcessInput::GuiNames() {return *state_->guiNames;}
events::EventHierarchyState& GameProcessInput::EventHierarchy() noexcept {return state_->hierarchy;}
events::EventHubRuntime& GameProcessInput::EventHub() noexcept {return state_->eventHub;}
core::CpuStartupState& GameProcessInput::Cpu() noexcept {return state_->cpu;}
void*& GameProcessInput::DeviceWindow() noexcept {return state_->deviceWindow;}
input::VideoModuleRecord*& GameProcessInput::VideoModuleCell() noexcept {return state_->videoModule;}
foundation::ModuleRecord*& GameProcessInput::RendererModuleCell() noexcept {return state_->rendererModule;}
}
