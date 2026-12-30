#include "GameJoystickProfiles.h"
#include "GameLuaStrings.h"
#include "game/GameTrackStorage.h"
#include "ScriptSys/ScriptRuntime.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameJoystickProfileServices* activeJoystick = nullptr;
std::int32_t truncateId(float value) {
    // x87 FISTP returns the integer indefinite for NaN and overflow.
    if (!(value >= -2147483648.f && value < 2147483648.f)) return INT32_MIN;
    return static_cast<std::int32_t>(value);
}
void __fastcall pushJoystick(NativeJoystickConfig* config, void*, lua_State* state) {
    if (config) config->PushLua(state); else lua_pushnil(state);
}
const NativeJoystickConfigMethods configMethods{
    reinterpret_cast<decltype(NativeJoystickConfigMethods::pushLua)>(&pushJoystick)};
std::int32_t appendConfig(ScoreNativeTable<NativeJoystickConfig>& table) {
    auto at = table.count;
    const auto required = at + 1;
    if (table.capacity >= required) table.count = required;
    else {
        const auto requested = required > table.capacity + 8 ? required : table.capacity + 8;
        auto* previous = table.entries;
        const auto fits = table.allocator->methods->hasCapacity(table.allocator,
            previous, requested * 0x60);
        const auto bytes = table.allocator->methods->blockSize(table.allocator, previous);
        if (fits) {
            //0040963e zero-extends CL and publishes it as the storage word.
            at = table.count;
            table.capacity = bytes / 0x60;
            table.entries = reinterpret_cast<NativeJoystickConfig*>(static_cast<std::uintptr_t>(fits));
            ++table.count;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, table.allocator, table.count, 1, 0x60, nullptr, 8);
            if (at < 0) return at;
        }
    }
    auto* result = table.entries + at;
    if (result) result->Initialize();
    return at;
}
}

GameJoystickProfileServices::~GameJoystickProfileServices() { Deactivate(); }
void GameJoystickProfileServices::Activate() {
    if (activeJoystick && activeJoystick != this) throw std::logic_error("Joystick profiles already composed");
    activeJoystick = this;
}
void GameJoystickProfileServices::Deactivate() noexcept {
    if (activeJoystick == this) activeJoystick = nullptr;
}
GameJoystickProfileServices& GameJoystickProfileServices::Required() {
    if (!activeJoystick) throw std::logic_error("Joystick profiles are not composed");
    return *activeJoystick;
}
void NativeJoystickParameters::apply(NativeJoystickDevice& device) const {
    device.setAxisRange(steerId, steerMin, steerMax);
    if (singleBrakeThrottle) device.setAxisRange(brakeId, btMin, btMax);
    else {
        device.setAxisRange(brakeId, brakeMin, brakeMax);
        device.setAxisRange(throttleId, throttleMin, throttleMax);
    }
}
void NativeJoystickParameters::Load(const foundation::DataBlock& block, NativeJoystickDevice* device) {
    steerId = brakeId = throttleId = -1;
    if (device) {
        steerId = device->axisId("X Axis");
        brakeId = device->axisId("Y Axis");
        throttleId = device->axisId("Throttle");
        if (throttleId < 0) throttleId = device->axisId("Z Axis");
    }
    steerId = truncateId(block.GetReal("steerId", static_cast<float>(steerId)));
    brakeId = truncateId(block.GetReal("brakeId", static_cast<float>(brakeId)));
    throttleId = truncateId(block.GetReal("throttleId", static_cast<float>(throttleId)));
    singleBrakeThrottle = block.GetBool("singleBrakeThrottle", throttleId == brakeId);
    steerMin = block.GetReal("steerMin", -1.0f);
    steerMax = block.GetReal("steerMax", 1.0f);
    steerDeadzone = block.GetReal("steerDeadzone", 0.02f);
    if (singleBrakeThrottle) {
        throttleId = brakeId;
        btCenter = block.GetReal("btCenter", 0.0f);
        btDeadzone = block.GetReal("btDeadzone", 0.01f);
        btMin = block.GetReal("btMin", 1.0f);
        btMax = block.GetReal("btMax", -1.0f);
    } else {
        brakeDeadzone = block.GetReal("brakeDeadzone", 0.01f);
        throttleDeadzone = block.GetReal("throttleDeadzone", 0.01f);
        throttleMin = block.GetReal("throttleMin", 1.0f);
        throttleMax = block.GetReal("throttleMax", 0.0f);
        brakeMin = block.GetReal("brakeMin", 1.0f);
        brakeMax = block.GetReal("brakeMax", 0.0f);
    }
    digitalGasBrake = block.GetBool("digitalGasBrake", false);
    digitalSteering = block.GetBool("digitalSteering", false);
}
void NativeJoystickConfig::Initialize() {
    methods = &configMethods;
    track_storage::Initialize(name, true);
}
void NativeJoystickConfig::PushLua(lua_State* state) {
    *static_cast<NativeJoystickConfig**>(lua_newuserdata(state, 4)) = this;
    {
        GameLuaString className("JoystickParams");
        lua_pushstring(state, className.CStr());
        lua_gettable(state, LUA_REGISTRYINDEX);
    }
    lua_setmetatable(state, -2);
    luaWrapperFlag = 0;
}
void LoadSavedJoystick(const foundation::DataBlock& block) {
    auto& services = GameJoystickProfileServices::Required();
    auto& table = services.configs;
    for (std::int32_t i = 0; i < table.count; ++i) track_storage::Release(table.entries[i].name);
    table.release();
    if (block.BlockCount() > table.capacity) {
        auto* memory = table.allocator;
        auto* entries = static_cast<NativeJoystickConfig*>(memory->methods->reallocate(
            memory, nullptr, static_cast<std::uint32_t>(block.BlockCount()) * 0x60));
        const auto bytes = memory->methods->blockSize(memory, entries);
        if (entries) { table.capacity = bytes / 0x60; table.entries = entries; }
    }
    const auto joystickName = block.FindName("joystick");
    for (std::int32_t i = 0; i < block.BlockCount(); ++i) {
        const auto& source = *block.GetBlock(i);
        if (block.FindName(source.BlockName()) != joystickName) continue;
        const auto at = appendConfig(table);
        {
            GameLuaString defaultName("");
            if (defaultName.value.count) lrc_score_host::formatString(&defaultName.value, 32, "Joy %d", &i);
            lrc_score_host::assignString(&table.entries[at].name, source.GetStr("name", defaultName.CStr()));
        }
        table.entries[at].parameters.Load(source, nullptr);
    }
    lrc_score_host::assignString(&services.current, block.GetStr("curJoystick", ""));
}
void SaveSavedJoystick(foundation::DataBlock& block) {
    auto& services = GameJoystickProfileServices::Required();
    for (std::int32_t i = 0; i < services.configs.count; ++i) {
        auto& result = block.AddBlock("joystick");
        const auto& config = services.configs.entries[i];
        const auto& params = config.parameters;
        result.SetReal("steerId", static_cast<float>(params.steerId));
        result.SetReal("brakeId", static_cast<float>(params.brakeId));
        result.SetReal("throttleId", static_cast<float>(params.throttleId));
        result.SetReal("steerDeadzone", params.steerDeadzone);
        if (params.singleBrakeThrottle) {
            result.SetReal("btCenter", params.btCenter);
            result.SetReal("btDeadzone", params.btDeadzone);
        } else {
            result.SetReal("brakeDeadzone", params.brakeDeadzone);
            result.SetReal("throttleDeadzone", params.throttleDeadzone);
        }
        result.SetBool("digitalGasBrake", params.digitalGasBrake);
        result.SetBool("digitalSteering", params.digitalSteering);
        result.SetStr("name", track_storage::Text(config.name));
    }
    block.SetStr("curJoystick", track_storage::Text(services.current));
}
}
