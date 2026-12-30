#include "GameRendererRoutines.h"
#include "ScoreReplayServices.h"
#include "GamePhysicalVector.h"

namespace lrc::game {
std::uint32_t EngineHdrTextureFlags00657188(const NativeGameHdrTextureOwner* owner) {
    return owner->floatingPoint ? 0x04000030u : 0x30u;
}
NativeScoreVector* __fastcall ReplayVehicleRoadPosition(NativeScoreVector* output,
    NativeScoreVehicle* vehicle, std::int32_t parameter) {
    auto& replay = ScoreReplayServices::Required();
    const auto& state = replay.NativeState();
    const auto key = static_cast<std::uint32_t>(parameter);
    const auto* sample = replay.SampleFromStorage(state.storage, state.currentFrame, vehicle, key);
    *output = sample->position;
    const auto transition = replay.ResetTransition(vehicle);
    auto* storage = state.storage;
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(storage->frameCount) - 1u);
    if (state.currentFrame < last && transition != -1) {
        const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.currentFrame) + 1u);
        sample = replay.SampleFromStorage(storage, next, vehicle, key);
        if (transition == 1) {
            *output = sample->position;
        } else {
            using vehicle_math::Vector;
            const double t = state.interpolation;
            *output = (Vector(*output) * (1 - t) + Vector(sample->position) * t).store();
        }
    }
    return output;
}
}
