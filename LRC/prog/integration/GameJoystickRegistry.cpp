#include "GameJoystickDirectInput.h"
#include "game/GameTrackStorage.h"
#include "core/GuiInputEvents.h"
#include "core/RecoveredThreadExceptions.h"
#include <exception>
#include <stdexcept>

namespace lrc::game {
namespace {
using Registry = NativeJoystickHardwareRegistry;
using Device = NativeJoystickHardwareDevice;
using Command = Registry::Command;

int axisIndex(const DIDEVICEOBJECTINSTANCEA& object) {
    if (object.guidType == GUID_Slider) return object.dwOfs == DIJOFS_SLIDER(1) ? 7 : 6;
    const GUID* const axes[] = {&GUID_XAxis, &GUID_YAxis, &GUID_ZAxis, &GUID_RxAxis, &GUID_RyAxis, &GUID_RzAxis};
    for (int i = 0; i < 6; ++i) if (object.guidType == *axes[i]) return i;
    if (object.dwOfs <= DIJOFS_SLIDER(1) && object.dwOfs % sizeof(LONG) == 0)
        return object.dwOfs / sizeof(LONG);
    return -1;
}

struct Objects {
    Device& device;
    std::exception_ptr error;
    BOOL add(const DIDEVICEOBJECTINSTANCEA& object) {
        if (object.dwType & DIDFT_AXIS) {
            const int index = axisIndex(object);
            if (index < 0) return DIENUM_CONTINUE;
            device.addAxis(index, object.tszName);
            DIPROPRANGE range{{sizeof(DIPROPRANGE), sizeof(DIPROPHEADER), object.dwType, DIPH_BYID}, -32000, 32000};
            if (FAILED(device.directInputDevice->SetProperty(DIPROP_RANGE, &range.diph))) return DIENUM_STOP;
        } else if (object.dwType & DIDFT_BUTTON) device.addButton(object.tszName);
        else if (object.dwType & DIDFT_POV) device.addHat(object.tszName);
        return DIENUM_CONTINUE;
    }
    static BOOL CALLBACK collect(const DIDEVICEOBJECTINSTANCEA* object, void* context) {
        auto& self = *static_cast<Objects*>(context);
        try { return self.add(*object); }
        catch (...) { self.error = std::current_exception(); return DIENUM_STOP; }
    }
};
struct DeviceRelease {
    void operator()(IDirectInputDevice8A* value) const { value->Release(); }
};
struct Controllers {
    Registry& registry;
    IDirectInput8A& api;
    HWND window;
    std::exception_ptr error;
    void add(const DIDEVICEINSTANCEA& instance) {
        IDirectInputDevice8A* raw = nullptr;
        if (FAILED(api.CreateDevice(instance.guidInstance, &raw, nullptr)) || !raw) return;
        std::unique_ptr<IDirectInputDevice8A, DeviceRelease> input(raw);
        if (FAILED(input->SetDataFormat(&c_dfDIJoystick2))) return;
        if (FAILED(input->SetCooperativeLevel(window, DISCL_EXCLUSIVE | DISCL_FOREGROUND))) return;
        DIDEVCAPS caps{};
        caps.dwSize = sizeof(caps);
        if (FAILED(input->GetCapabilities(&caps))) return;
        auto device = std::make_unique<Device>(input.get(), (caps.dwFlags & DIDC_POLLEDDEVICE) != 0);
        input.release(); // Device now owns the acquired COM reference.
        Objects objects{*device};
        const auto result = raw->EnumObjects(&Objects::collect, &objects, DIDFT_ALL);
        if (objects.error) std::rethrow_exception(objects.error);
        if (FAILED(result)) return;
        device->notificationEvent = ::CreateEventA(nullptr, FALSE, FALSE, nullptr);
        if (!device->notificationEvent || FAILED(raw->SetEventNotification(device->notificationEvent))) return;
        lrc_score_host::assignString(&device->product, instance.tszProductName);
        device->deviceIndex = registry.devices.append(device.get());
        if (device->deviceIndex < 0) throw std::bad_alloc();
        device.release();
    }
    static BOOL CALLBACK collect(const DIDEVICEINSTANCEA* instance, void* context) {
        auto& self = *static_cast<Controllers*>(context);
        try {
            self.add(*instance);
            // The first wait slot belongs to the control event.
            return self.registry.deviceCount() < MAXIMUM_WAIT_OBJECTS - 1 ? DIENUM_CONTINUE : DIENUM_STOP;
        } catch (...) { self.error = std::current_exception(); return DIENUM_STOP; }
    }
};

struct ThreadContextLease {
    GameProcessFoundation& foundation;
    int id;
    explicit ThreadContextLease(GameProcessFoundation& f)
        : foundation(f), id(f.ThreadContexts().Register("joysticks_thread")) {}
    ~ThreadContextLease() { foundation.ThreadContexts().Unregister(id); }
};
DWORD runWorker(Registry& registry) {
    bool running = false;
    for (;;) {
        const auto result = running && registry.enabled
            ? ::WaitForMultipleObjects(registry.waitHandles.count, registry.waitHandles.entries, FALSE, 500)
            : ::WaitForSingleObject(registry.controlEvent, 500);
        if (result == WAIT_FAILED) return ::GetLastError();
        if (result == WAIT_OBJECT_0) {
            ::ResetEvent(registry.controlEvent);
            const auto request = registry.workerCommand.exchange(Command::Acknowledged);
            if (request == Command::Stop) return 0;
            if (request == Command::Pause) running = false;
            if (request == Command::Resume) running = true;
        }
        if (!running || !registry.enabled) continue;
        if (result > WAIT_OBJECT_0 && result < static_cast<DWORD>(registry.waitHandles.count))
            registry.sample();
        else registry.acquire();
    }
}
DWORD WINAPI hardwareWorkerEntry(void* context) {
    auto& owner = GameHardwareInputServices::Required();
    try {
        ThreadContextLease lease(owner.foundation);
        try { return runWorker(*static_cast<Registry*>(context)); }
        catch (const diagnostics::ThreadException& exception) {
            diagnostics::ReportThreadException(owner.foundation.ThreadExceptions(), exception.Storage(), 1);
            return 1;
        }
    } catch (...) { return 1; } // Never unwind through the Win32 thread entry.
}
}

void* NativeJoystickHardwareRegistry::operator new(std::size_t bytes) {
    return joystick::allocate(lrc_score_host::manager2Allocator, bytes);
}
NativeJoystickHardwareRegistry::NativeJoystickHardwareRegistry()
    : controlEvent(::CreateEventA(nullptr, TRUE, FALSE, nullptr)) {
    if (!controlEvent) throw std::runtime_error("Joystick control-event creation failed");
    devices.initialize(lrc_score_host::manager2Allocator);
    waitHandles.initialize(lrc_score_host::manager2Allocator);
}
NativeJoystickHardwareRegistry::~NativeJoystickHardwareRegistry() {
    if (workerThread) command(Command::Stop);
    clearDevices();
    ::CloseHandle(controlEvent);
}
void NativeJoystickHardwareRegistry::command(Command request) {
    if (!workerThread) return;
    workerCommand = request;
    if (!::SetEvent(controlEvent)) throw std::runtime_error("Joystick worker signal failed");
    if (request == Command::Stop) {
        if (::WaitForSingleObject(workerThread, 5000) != WAIT_OBJECT_0)
            throw std::runtime_error("Joystick worker did not stop within five seconds");
        ::CloseHandle(workerThread);
        workerThread = nullptr;
    } else if (request == Command::Pause) {
        const auto start = ::GetTickCount();
        while (workerCommand != Command::Acknowledged) {
            if (::WaitForSingleObject(workerThread, 1) != WAIT_TIMEOUT || ::GetTickCount() - start >= 5000)
                throw std::runtime_error("Joystick worker did not pause before device enumeration");
        }
    }
}
void NativeJoystickHardwareRegistry::clearDevices() {
    unacquire();
    waitHandles.release();
    for (int i = 0; i < devices.count; ++i) delete devices.entries[i];
    devices.release();
}
void NativeJoystickHardwareRegistry::enable(std::uint8_t value) {
    enabled = value;
    GameHardwareInputServices::Required().state.joystickEnabled = value;
}
void NativeJoystickHardwareRegistry::shutdown() {
    command(Command::Stop);
    delete this;
}
void NativeJoystickHardwareRegistry::refresh() {
    command(Command::Pause);
    clearDevices();
    auto& owner = GameHardwareInputServices::Required();
    const auto previous = enabled.load();
    enable(0);
    owner.state.joystickPresent = 0;
    auto* api = static_cast<IDirectInput8A*>(owner.input.DirectInput().directInput);
    if (!api) return;
    Controllers controllers{*this, *api, static_cast<HWND>(input::CurrentGuiInputWindow(owner.input.Windows()))};
    const auto result = api->EnumDevices(DI8DEVCLASS_GAMECTRL, &Controllers::collect, &controllers, DIEDFL_ATTACHEDONLY);
    if (controllers.error) std::rethrow_exception(controllers.error);
    if (FAILED(result)) {
        clearDevices();
        throw std::runtime_error("Joystick enumeration failed");
    }
    if (devices.count) {
        owner.state.joystickPresent = 1;
        enable(previous);
    }
    attachClient(listener);
    acquire();
    if (waitHandles.append(controlEvent) < 0) throw std::bad_alloc();
    for (int i = 0; i < devices.count; ++i) {
        if (waitHandles.append(devices.entries[i]->notificationEvent) < 0) throw std::bad_alloc();
    }
    // Complete the initial read while still paused to keep a single writer.
    sample();
    if (!workerThread) {
        ::ResetEvent(controlEvent);
        workerThread = ::CreateThread(nullptr, 0x4000, &hardwareWorkerEntry, this, 0, nullptr);
        if (!workerThread) throw std::runtime_error("Joystick worker creation failed");
    }
    command(Command::Resume);
}
void NativeJoystickHardwareRegistry::acquire() {
    for (int i = 0; i < devices.count; ++i) devices.entries[i]->acquire();
}
void NativeJoystickHardwareRegistry::unacquire() {
    for (int i = 0; i < devices.count; ++i) devices.entries[i]->unacquire();
}
void NativeJoystickHardwareRegistry::sample() {
    for (int i = 0; i < devices.count; ++i) devices.entries[i]->readState();
}
void NativeJoystickHardwareRegistry::poll() {
    for (int i = 0; i < devices.count; ++i) devices.entries[i]->poll();
}
NativeJoystickDevice* NativeJoystickHardwareRegistry::device(int index) const {
    return index >= 0 && index < devices.count ? devices.entries[index] : nullptr;
}
void NativeJoystickHardwareRegistry::attachClient(NativeJoystickListener* client) {
    listener = client;
    for (int i = 0; i < devices.count; ++i) devices.entries[i]->attachClient(client);
}

NativeJoystickDeviceRegistry* CreateGameJoystickRegistry() {
    auto& owner = GameHardwareInputServices::Required();
    if (!owner.input.DirectInput().directInput) return nullptr;
    auto value = std::make_unique<Registry>();
    owner.state.joystickEnabled = 0;
    value->refresh();
    if (value->deviceCount() > 0) value->enable(1);
    return value.release();
}
}
