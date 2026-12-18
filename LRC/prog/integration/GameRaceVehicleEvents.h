#pragma once

#include "GameApplicationSceneCalls.h"
#include "GameCameraSelection.h"
#include "GameState.h"
#include "car/VehicleScoreDamage.h"
#include "game/GameRendererRoutines.h"
#include "game/ScoreReplayServices.h"
#include <cstdint>
#include <cstring>

extern "C" {
void lrcExp_004c98f4();
void lrcExp_004c8030();
void lrcExp_00465124();
}

namespace lrc::game::race_events {
// Event records are byte-packed. The caller supplies the byte count in EDX
// and the auxiliary word on the stack for both live and recorded events.
using Byte = std::uint8_t;
using Word = std::uint32_t;
template<class T> T read(const void* payload, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(payload) + offset, sizeof(value));
    return value;
}
template<class Method> Method method(void* owner, unsigned offset) {
    return read<Method>(read<const void*>(owner, 0), offset);
}
inline NativeScoreVehicle* vehicle(const void* data, unsigned offset = 0) {
    const auto index = read<int>(data, offset);
    const auto& list = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    return index >= 0 && index < list.count && list.entries ? list.entries[index] : nullptr;
}

inline void __fastcall damage(const void* data, int, Word) {
    auto* car = vehicle(data);
    auto* model = car ? car->scoreDamage : nullptr;
    if (!model || !model->deformEnabled || !model->mesh) return;
    auto* mesh = model->mesh;
    mesh->methods->beginUpdate(mesh);
    mesh->methods->setNodeDamage(mesh, read<int>(data, 4), read<float>(data, 8));
}
inline void __fastcall window(const void* data, int, Word) {
    auto* car = vehicle(data);
    if (!car) return;
    auto* effects = read<void*>(car, 0x784);
    using Apply = void (__thiscall*)(void*, Word, Word);
    if (effects) reinterpret_cast<Apply>(lrcExp_004c98f4)(effects, read<Word>(data, 4), read<Word>(data, 8));
}
inline void __fastcall flare(const void* data, int, Word) {
    auto* car = vehicle(data);
    if (!car || !car->transientState) return;
    auto* flags = reinterpret_cast<Byte*>(car->transientState) + 0xa;
    flags[0] = read<Byte>(data, 4);
    flags[3] = read<Byte>(data, 5);
    flags[2] = read<Byte>(data, 6);
    flags[1] = read<Byte>(data, 7);
}
inline void __fastcall reset(const void* data, int, Word) {
    auto* car = vehicle(data);
    if (!car || !car->gameOwner) return;
    car->resetting = 0;
    auto* stage = CurrentGameCameraStage(NativeGameCameraGate());
    if (stage && static_cast<void*>(stage->methods->queryController(stage)) == &car->controller)
        stage->methods->start(stage);
}
inline void __fastcall zeroDamage(const void* data, int, Word) {
    auto* car = vehicle(data);
    using Repair = void (__thiscall*)(VehicleScoreDamage*, int);
    if (car && car->scoreDamage) reinterpret_cast<Repair>(lrcExp_004c8030)(car->scoreDamage, 1);
}
inline void __fastcall driver(const void* data, int, Word) {
    auto* car = vehicle(data);
    if (!car || !car->driver) return;
    using Get = void* (__thiscall*)(void*);
    auto* state = method<Get>(car->driver, 0x54)(car->driver);
    const auto slot = read<Byte>(data, 5) ? 0x2c : 0x30;
    using Change = void (__thiscall*)(void*, int);
    if (state) method<Change>(state, slot)(state, read<std::int8_t>(data, 4));
}
inline void __fastcall trash(const void*, int, Word) {
    // This handler only queries playback, including the service lifetime check.
    (void)ScoreReplayServices::Required().PlaybackEnabled();
}
inline void __fastcall explosion(const void* data, int, Word) {
    auto* car = vehicle(data, 4);
    if (!car) return;
    car->methods->command(car, 0x10000001u);
    const auto mode = read<Byte>(data, 0);
    if (mode != 1) {
        car->resetting = mode == 0;
        return;
    }
    NativeScoreVector position{}, velocity{};
    ReplayVehicleRoadPosition(&position, car, car->replayParameter);
    ReplayVehicleVelocity(&velocity, car);
    if (!car->methods->impactEffects(car)) return;
    auto* impacts = car->methods->impactEffects(car);
    NativeScoreVector up{0.0f, 1.0f, 0.0f};
    using Trigger = void (__thiscall*)(NativeVehicleImpactEffects*, NativeScoreVector*, NativeScoreVector*);
    reinterpret_cast<Trigger>(lrcExp_00465124)(impacts, &position, &up);
}
} // namespace lrc::game::race_events
