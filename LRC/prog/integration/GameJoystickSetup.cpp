#include "GameJoystickSetup.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameJoystickSetupServices* activeSetup = nullptr;
void __fastcall pushWrapper(NativeJoystickDeviceWrapper* self, void*, lua_State* state) {
    PushJoystickDeviceWrapper(self, state);
}
const NativeJoystickDeviceWrapperMethods wrapperMethods{
    reinterpret_cast<decltype(NativeJoystickDeviceWrapperMethods::pushLua)>(&pushWrapper)};

std::int32_t appendConfig(ScoreNativeTable<NativeJoystickConfig>& table) {
    auto at = table.count;
    const auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 1u);
    if (table.capacity >= required) table.count = required;
    else {
        const auto growth = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.capacity) + 8u);
        const auto requested = required > growth ? required : growth;
        auto* previous = table.entries;
        const auto fits = table.allocator->methods->hasCapacity(table.allocator,
            previous, static_cast<std::uint32_t>(requested) * 0x60u);
        const auto bytes = table.allocator->methods->blockSize(table.allocator, previous);
        if (fits) {
            //00408cff MOVZX ECX,CL: the capacity-success branch publishes the
            //Boolean byte as the storage pointer, as the original actually does.
            at = table.count;
            table.capacity = bytes / 0x60;
            table.entries = reinterpret_cast<NativeJoystickConfig*>(static_cast<std::uintptr_t>(fits));
            table.count = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 1u);
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, table.allocator, table.count, 1, 0x60, nullptr, 8);
            if (at < 0) return at;
        }
    }
    auto* config = reinterpret_cast<NativeJoystickConfig*>(
        reinterpret_cast<std::uintptr_t>(table.entries) + static_cast<std::uint32_t>(at) * 0x60u);
    if (config) config->Initialize(); //sets methods and String, not parameters/flag+5c
    return at;
}
float storedId(std::int32_t value) {
    float result;
    __asm {
        fild value
        fstp result
    }
    return result;
}
}
GameJoystickSetupServices::~GameJoystickSetupServices() { Deactivate(); }
void GameJoystickSetupServices::Activate() {
    if (activeSetup && activeSetup != this) throw std::logic_error("Joystick setup is already composed");
    activeSetup = this;
}
void GameJoystickSetupServices::Deactivate() noexcept {
    if (activeSetup == this) activeSetup = nullptr;
}
GameJoystickSetupServices& GameJoystickSetupServices::Required() {
    if (!activeSetup) throw std::logic_error("Joystick setup is not composed");
    return *activeSetup;
}
void RefreshGameJoystickConfigs() {
    auto& services = GameJoystickSetupServices::Required();
    auto& configs = services.profiles.configs;
    auto* devices = services.devices;
    auto index = devices->methods->deviceCount(devices) - 1;
    for (; index >= 0; --index) {
        devices = services.devices; //native reloads the canonical owner each iteration
        auto* device = devices->methods->device(devices, index);
        const auto* name = device->methods->name(device);
        const auto count = configs.count;
        auto found = -1;
        for (std::int32_t i = 0; i < count; ++i) {
            if (std::strcmp(name, track_storage::Text(configs.entries[i].name)) == 0) {
                found = i;
                break;
            }
        }
        if (found >= 0) continue;
        const auto at = appendConfig(configs);
        //The negative insertion result is still used by the native continuation.
        auto* config = reinterpret_cast<NativeJoystickConfig*>(
            reinterpret_cast<std::uintptr_t>(configs.entries) + static_cast<std::uint32_t>(at) * 0x60u);
        lrc_score_host::assignString(&config->name, name);
        foundation::DataBlock empty;
        config->parameters.Load(empty, device); //the existing typed408fcc owner
    }
}
void EnterGameJoystickSetup() {
    RefreshGameJoystickConfigs();
    auto& services = GameJoystickSetupServices::Required();
    auto& configs = services.profiles.configs;
    auto& wrappers = services.wrappers;
    const auto required = configs.count;
    if (required <= wrappers.capacity) wrappers.count = required;
    else {
        auto* memory = wrappers.allocator;
        auto* replacement = static_cast<NativeJoystickDeviceWrapper**>(memory->methods->reallocate(
            memory, wrappers.entries, static_cast<std::uint32_t>(required) * 4u));
        const auto bytes = memory->methods->blockSize(memory, replacement);
        if (replacement) {
            wrappers.count = required;
            wrappers.capacity = bytes >> 2;
            wrappers.entries = replacement;
        }
        //Failure leaves the old count/capacity/storage and continues unchecked.
    }
    for (std::int32_t i = 0; i < configs.count; ++i) {
        const auto* name = track_storage::Text(configs.entries[i].name);
        NativeJoystickDeviceWrapper* wrapper = nullptr;
        auto* devices = services.devices;
        for (auto index = devices->methods->deviceCount(devices) - 1; index >= 0; --index) {
            devices = services.devices;
            auto* device = devices->methods->device(devices, index);
            if (std::strcmp(name, device->methods->name(device)) != 0) continue;
            auto* memory = lrc_score_host::temporaryAllocator;
            wrapper = static_cast<NativeJoystickDeviceWrapper*>(memory->methods->allocate(memory, 0x0c));
            if (wrapper) {
                wrapper->methods = &wrapperMethods;
                wrapper->device = device;
                //+04..07 are untouched until407ff4 publishes the Lua wrapper.
            }
            break;
        }
        //Re-entry overwrites the old pointers without first freeing wrappers.
        wrappers.entries[i] = wrapper;
    }
}
void LeaveGameJoystickSetup() {
    auto& wrappers = GameJoystickSetupServices::Required().wrappers;
    auto* entries = wrappers.entries;
    auto count = wrappers.count;
    for (std::int32_t i = 0; i < count; ++i) {
        if (!entries[i]) continue;
        lrc_score_host::releaseAnyMemory(entries[i]);
        count = wrappers.count;
        entries = wrappers.entries; //00409e23/29 reload only after a release call
    }
    if (entries) wrappers.allocator->methods->release(wrappers.allocator, entries);
    wrappers.entries = nullptr;
    wrappers.count = wrappers.capacity = 0;
}
void WriteGameJoystickParameters(const NativeJoystickParameters& params, foundation::DataBlock& block) {
    block.SetReal("steerId", storedId(params.steerId));
    block.SetReal("brakeId", storedId(params.brakeId));
    block.SetReal("throttleId", storedId(params.throttleId));
    block.SetReal("steerDeadzone", params.steerDeadzone);
    if (params.singleBrakeThrottle) {
        block.SetReal("btCenter", params.btCenter);
        block.SetReal("btDeadzone", params.btDeadzone);
    } else {
        block.SetReal("brakeDeadzone", params.brakeDeadzone);
        block.SetReal("throttleDeadzone", params.throttleDeadzone);
    }
    block.SetBool("digitalGasBrake", params.digitalGasBrake);
    block.SetBool("digitalSteering", params.digitalSteering);
}
}
