#include "UserInputDrivers.h"
#include <cstring>
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace lrc::input {

InputDeviceDriver* GetMouseDriver(const InputDeviceRegistry& registry) {return registry.mouse;}
InputDeviceDriver* GetKeyboardDriver(const InputDeviceRegistry& registry) {return registry.keyboard;}
void SetMouseDriver(InputDeviceRegistry& registry, InputDeviceDriver* driver) {
    if (driver) driver->Enable(2);
    registry.mouse = driver;
}
void SetKeyboardDriver(InputDeviceRegistry& registry, InputDeviceDriver* driver) {
    if (driver) driver->Enable(1);
    registry.keyboard = driver;
}
InputDeviceDriver* GetInputDevice(InputDeviceProviders& providers, std::int32_t device) {
    if (device == 1) return providers.mouse(providers.context);
    if (device == 2) return providers.keyboard(providers.context);
    if (device >= 3 && device <= 35 && providers.joystick) return providers.joystick(providers.context);
    return nullptr;
}
std::uint32_t ReadInputButton(InputDeviceProviders& providers, std::int32_t device, std::int32_t code) {
    auto* driver = GetInputDevice(providers, device);
    if (!driver || !driver->Enable(1)) return 0;
    if (device >= 3 && device <= 35) driver->SelectDevice(device - 3);
    auto* state = driver->State();
    return state ? state->Button(code) : 0;
}
const char* GetInputButtonName(InputDeviceProviders& providers, std::int32_t device, std::int32_t code) {
    InputDeviceDriver* driver = nullptr;
    if (device == 1) driver = providers.mouse(providers.context);
    else if (device == 2) driver = providers.keyboard(providers.context);
    else if (device >= 3 && device <= 35 && providers.joystick) {
        driver = providers.joystick(providers.context);
        if (!driver) throw foundation::StreamError("native joystick-name query requires a driver");
        driver->SelectDevice(device - 3);
    } else return "?dev";
    // The original name path assumes that a registered provider returns a
    // driver. Unlike the state query, it has no null-driver fallback.
    if (!driver) throw foundation::StreamError("native button-name query requires a driver");
    const char* name = driver->ButtonName(code);
    return name ? name : "?";
}

std::int32_t Win32KeyboardTranslationApi::Capture(std::uint8_t* keys) {return ::GetKeyboardState(keys);}
void DeleteWin32Keyboard(KeyboardTranslationState* state, std::uint32_t flags,
    foundation::ContainerAllocator& globalDeleteAllocator) {
    state->virtualTable = 0xa12708;
    if (flags & 1) globalDeleteAllocator.release(globalDeleteAllocator.context, state);
}
std::uint32_t Win32KeyboardTranslationApi::MapKey(std::uint32_t scan, std::uint32_t mapping) {return ::MapVirtualKeyA(scan, mapping);}
std::int32_t Win32KeyboardTranslationApi::ToCharacter(std::uint32_t key, std::uint32_t scan,
    const std::uint8_t* keys, std::uint8_t* output, std::uint32_t flags) {
    return ::ToAscii(key, scan, keys, reinterpret_cast<LPWORD>(output), flags);
}
void GetWin32TextDriverName(foundation::StringBuffer& output) {
    const auto& storage = output.Storage();
    if (storage.data || storage.count || storage.capacity)
        throw foundation::StreamError("native driver-name result requires fresh String storage");
    output.Assign("Win32Drv");
}
std::int32_t CaptureWin32Keyboard(KeyboardTranslationState& state, KeyboardTranslationApi& api) {
    return api.Capture(state.keys.data());
}
std::uint8_t TranslateWin32ScanCode(KeyboardTranslationState& state, KeyboardTranslationApi& api,
    std::uint32_t scan, std::uint8_t printableOnly) {
    const auto key = api.MapKey(scan, 1);
    // ToAscii writes WORD output. Native allocates a small stack buffer and
    // initializes its first three bytes; only byte zero affects the result.
    alignas(std::uint16_t) std::uint8_t output[4]{0, 0, 0, 0};
    api.ToCharacter(key, scan, state.keys.data(), output, 0);
    return printableOnly && output[0] < 32 ? 0 : output[0];
}

BuiltinTextDriverRegistry::BuiltinTextDriverRegistry(BuiltinTextDriverState& state, TextInputDriver& builtin,
    foundation::ContainerAllocator& allocator, foundation::ContainerAllocator& strings, DriverExitRegistration exits)
    : state_(state), builtin_(builtin), registryAllocator_(allocator), strings_(strings), exits_(exits) {}
TextInputDriver* BuiltinTextDriverRegistry::Builtin() {
    if (!(state_.singletonInitialized & 1)) {
        state_.singletonInitialized |= 1;
        state_.keyboard.virtualTable = 0xa12718;
        if (exits_.add) exits_.add(exits_.context, [](void* self) {static_cast<BuiltinTextDriverRegistry*>(self)->DestroyBuiltin();}, this);
    }
    return &builtin_;
}
foundation::RawStorage& BuiltinTextDriverRegistry::Registry() {
    if (!(state_.registryInitialized & 1)) {
        state_.registryInitialized |= 1;
        state_.drivers = {};
        state_.allocator = &registryAllocator_;
        auto* driver = Builtin();
        auto& storage = state_.drivers;
        auto& allocator = *state_.allocator;
        if (storage.count + 1 <= storage.capacity) {
            std::memcpy(storage.data + storage.count * sizeof(driver), &driver, sizeof(driver));
            ++storage.count;
        } else {
            const auto requested = static_cast<std::uint32_t>((storage.count + 8) / 8) * 8 * sizeof(driver);
            auto* data = static_cast<unsigned char*>(allocator.reallocate(allocator.context, storage.data, requested));
            const auto bytes = allocator.getSize(allocator.context, data);
            if (data) {
                storage.capacity = bytes / sizeof(driver);
                storage.data = data;
                std::memcpy(storage.data + storage.count * sizeof(driver), &driver, sizeof(driver));
                ++storage.count;
            } else {
                foundation::InsertRecords(storage, allocator, storage.count, 1, sizeof(driver), &driver, 8);
            }
        }
        if (exits_.add) exits_.add(exits_.context, [](void* self) {static_cast<BuiltinTextDriverRegistry*>(self)->ReleaseArrayOnly();}, this);
    }
    return state_.drivers;
}
TextInputDriver* BuiltinTextDriverRegistry::Find(const char* name) {
    auto& storage = Registry();
    for (std::int32_t index = 0; index < storage.count; ++index) {
        auto* driver = reinterpret_cast<TextInputDriver**>(storage.data)[index];
        bool matches;
        {
            foundation::StringBuffer driverName(strings_);
            driver->Name(driverName);
            matches = _stricmp(driverName.CStr(), name) == 0;
        }
        // The temporary String is destroyed before rereading the selected
        // entry, preserving allocator callback mutations observed natively.
        if (matches) return reinterpret_cast<TextInputDriver**>(storage.data)[index];
    }
    return nullptr;
}
void BuiltinTextDriverRegistry::ReleaseArrayOnly() {
    if (state_.drivers.data) state_.allocator->release(state_.allocator->context, state_.drivers.data);
}
void BuiltinTextDriverRegistry::DestroyBuiltin() {state_.keyboard.virtualTable = 0xa12708;}

void InstallTextDriverLookup(TextDriverSelection& selection) {
    selection.lookupInstalled = true;
    selection.active = nullptr;
}
void ResetTextDriverSelection(TextDriverSelection& selection) {
    selection.module = 0;
    selection.active = nullptr;
}
void SelectTextDriver(TextDriverSelection& selection, const char* name) {
    if (!selection.lookupInstalled) throw foundation::StreamError("native text-driver lookup is not installed");
    selection.active = selection.registry.Find(name);
    if (!selection.active && selection.missingDriver)
        selection.missingDriver(selection.diagnosticsContext, "../..\\prog/engine/core\\UserInput.cpp", 0x323, name);
}
TextInputDriver* SelectedTextDriver(const TextDriverSelection& selection) {return selection.active;}

} // namespace lrc::input
