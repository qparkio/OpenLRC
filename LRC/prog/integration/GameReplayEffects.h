#pragma once
#include "GameRaceVehicleEvents.h"
#include "GameRaceShockwave.h"
#include "GameReplayLua.h"
#include "game/GameModeRoutines.h"
#include "ScriptSys/ScriptRuntime.h"

namespace lrc::game::race_events {
struct ParticleReader {
    const Byte* next;
    int remaining;
    template<class T> bool take(T& result) {
        if (remaining < int(sizeof(T))) return false;
        result = read<T>(next, 0);
        next += sizeof(T);
        remaining -= sizeof(T);
        return true;
    }

    bool apply(int count, NativeTrashParticle* particle) {
        struct Channel { char tag[4]; Word type; };
        static constexpr Channel channels[] = {
            {{'s','p','w','n'}, 0}, {{'p','o','s',' '}, 3}, {{'n','r','m',' '}, 3},
            {{'c','o','l',' '}, 9}, {{'c','h','i','d'}, 0}, {{'d','d','s','t'}, 1},
            {{'p','o','w',' '}, 1}, {{'v','e','l','0'}, 3}, {{'t','r','i','g'}, 0}
        };
        for (int i = 0; i < count; ++i) {
            Byte slot;
            if (!take(slot)) return false;
            Word key, type;
            if (slot == 0xff) {
                if (!take(key) || !take(type)) return false;
            } else {
                if (slot >= sizeof(channels)/sizeof(channels[0])) return false;
                key = read<Word>(channels[slot].tag, 0);
                type = channels[slot].type;
            }
            int integer;
            float real;
            NativeScoreVector point;
            Word color;
            switch (type) {
            case 0:
                if (!take(integer)) return false;
                if (particle) particle->methods->setInteger(particle, key, integer);
                break;
            case 1:
                if (!take(real)) return false;
                if (particle) particle->methods->setReal(particle, key, real);
                break;
            case 3:
                if (!take(point)) return false;
                if (particle) particle->methods->setVector(particle, key, &point);
                break;
            case 9:
                if (!take(color)) return false;
                if (particle) particle->methods->setColor(particle, key, color);
                break;
            default: return false;
            }
        }
        return count >= 0;
    }
};

inline void __fastcall particle(const void* data, int size, Word) {
    if (!data || size < 12) return;
    auto* car = vehicle(data);
    auto* effects = car ? reinterpret_cast<NativeVehicleImpactEffects*>(car->transientState) : nullptr;
    if (!effects) return;
    const auto slot = read<int>(data, 4);
    // The effect owner reserves ten consecutive channels before the wheel counters.
    if (slot < 0 || slot >= 10) return;
    auto* effect = read<NativeTrashSource*>(effects, offsetof(NativeVehicleImpactEffects, activeTrash) + slot*4);
    if (!effect) return;
    const auto count = read<int>(data, 8);
    ParticleReader stream{static_cast<const Byte*>(data) + 12, size - 12};
    auto validation = stream;
    if (!validation.apply(count, nullptr)) return;
    auto* values = effect->methods->create(effect, 0);
    if (values && stream.apply(count, values)) effect->methods->commit(effect, values);
}

inline NativeScoreVehicle* selectedSmartVehicle() {
    const auto& sequence = raceReplay.get<ScoreNativeTable<NativeReplaySmartStep>, 0x70>();
    const int step = raceReplay.get<int, 0x80>();
    if (!sequence.entries || step < 0 || step >= sequence.count) return nullptr;
    const int index = sequence.entries[step].playerIndex;
    const auto* storage = raceReplay.get<NativeReplayStorage*, 0x94>();
    if (!storage || index < 0 || index >= storage->registeredVehicles.count) return nullptr;
    const auto* players = storage->registeredVehicles.entries;
    return players ? players[index] : nullptr;
}

inline bool watched(NativeScoreVehicle* car) {
    if (!car) return false;
    if (raceSmartMode) return car == selectedSmartVehicle();
    return static_cast<void*>(&car->controller) == CurrentCameraController(NativeGameCameraGate());
}

inline bool pushCallback(lua_State* script, const char* name) {
    if (!script || !raceReplayPaused) return false;
    lua_getglobal(script, name);
    if (!lua_isnil(script, -1)) return true;
    lua_pop(script, 1);
    return false;
}

inline void showLabel(lua_State* script, bool device, int id) {
    if (!pushCallback(script, "setCurTrickLabel")) return;
    lua_pushboolean(script, device);
    lua_pushnumber(script, id);
    lua_pushboolean(script, 1);
    lua_call(script, 3, 0);
    if (device) raceReplay.get<float, 0x58>() = 0;
    else raceReplay.get<float, 0x5c>() = 0;
}

inline void __fastcall trick(const void* data, int size, Word notify) {
    if (!data || size < 8 || !raceReplayPaused || !watched(vehicle(data, 4))) return;
    auto* script = GameMenuScript();
    const auto id = read<int>(data, 0);
    if (!notify) showLabel(script, false, id);
    else if (pushCallback(script, "onTrickEvent")) {
        lua_pushnumber(script, id);
        lua_call(script, 1, 0);
    }
}

inline void emitShock(NativeVehicleImpactEffects* effects) {
    if (effects) shockwave(effects->vehicle);
}

inline void shockNeighbours(NativeScoreVehicle* car) {
    emitShock(car->methods->impactEffects(car));
    const auto& cars = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    const double radius = raceControls.get<float, 0x120>();
    for (int i = 0; i < cars.count; ++i) {
        auto* other = cars.entries[i];
        if (!other || !(other->methods->command(other, 0x10000001u) & 0xff) || other == car) continue;
        NativeScoreVector a, b;
        ReplayVehicleRoadPosition(&a, car, car->replayParameter);
        ReplayVehicleRoadPosition(&b, other, other->replayParameter);
        const double x = double(a.x) - b.x, y = double(a.y) - b.y, z = double(a.z) - b.z;
        if (x*x + y*y + z*z <= radius*radius)
            emitShock(reinterpret_cast<NativeVehicleImpactEffects*>(other->transientState));
    }
}

inline void __fastcall adrenaline(const void* data, int size, Word notify) {
    if (!data || size < 8) return;
    auto* car = vehicle(data, 4);
    if (!watched(car)) return;
    auto* script = GameMenuScript();
    const auto id = read<Byte>(data, 0), active = read<Byte>(data, 1);
    if (notify) {
        if (pushCallback(script, "onAdrDevice")) {
            lua_pushnumber(script, id);
            lua_pushboolean(script, active);
            lua_call(script, 2, 0);
        }
        return;
    }
    auto* bytes = reinterpret_cast<Byte*>(car);
    if (id == 0xff) {
        bytes[0x300] = active;
        const float scale = 1;
        std::memcpy(bytes + 0x304, &scale, sizeof(scale));
        return;
    }
    if (id >= 12) return;
    auto& flags = bytes[0x5ec + id];
    flags = (flags & ~1u) | (active ? 1u : 0u);
    if (!active) return;
    if (id == 10) shockNeighbours(car);
    showLabel(script, true, id);
}
} // namespace lrc::game::race_events
