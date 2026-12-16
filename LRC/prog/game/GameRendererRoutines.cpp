#include "GameRendererRoutines.h"
#include "ScoreReplayServices.h"
#include <cstring>

namespace lrc::game {
namespace {
const float replayRoadOne = 1.0f; //008fc1b8
//00509c34..67. ECX=destination, EDX=next sample, RET04. Keep all live
//operands and the three FSTP32 stores from the original PE sequence.
__declspec(naked) void __fastcall interpolateRoadPosition(NativeScoreVector*, const NativeScoreVector*, float) {
    __asm {
        fld dword ptr [esp + 4]
        fld dword ptr [replayRoadOne]
        fsub st(0), st(1)
        fld dword ptr [ecx]
        fmul st(0), st(1)
        fld dword ptr [ecx + 4]
        fmul st(0), st(2)
        fld dword ptr [ecx + 8]
        fmulp st(3), st(0)
        fld dword ptr [edx]
        fmul st(0), st(4)
        faddp st(2), st(0)
        fld dword ptr [edx + 4]
        fmul st(0), st(4)
        faddp st(1), st(0)
        fld dword ptr [edx + 8]
        fmulp st(4), st(0)
        fxch st(3)
        faddp st(2), st(0)
        fstp dword ptr [ecx]
        fxch st(1)
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
        ret 4
    }
}
__declspec(naked) void __stdcall consumeRoadInterpolation(float) {
    __asm {
        fld dword ptr [esp + 4]
        fstp st(0)
        ret 4
    }
}
}
std::uint32_t EngineHdrTextureFlags00657188(const NativeGameHdrTextureOwner* owner) {
    return owner->floatingPoint ? 0x04000030u : 0x30u;
}
NativeScoreVector* __fastcall ReplayVehicleRoadPosition(NativeScoreVector* output,
    NativeScoreVehicle* vehicle, std::int32_t parameter) {
    auto& replay = ScoreReplayServices::Required();
    const auto& state = replay.NativeState();
    const auto key = static_cast<std::uint32_t>(parameter);
    const auto* sample = replay.SampleFromStorage(state.storage, state.currentFrame, vehicle, key);
    std::memcpy(output, &sample->position, sizeof(*output));
    const auto transition = replay.ResetTransition(vehicle);
    auto* storage = state.storage;
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(storage->frameCount) - 1u);
    if (state.currentFrame < last && transition != -1) {
        const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.currentFrame) + 1u);
        sample = replay.SampleFromStorage(storage, next, vehicle, key);
        if (transition == 1) {
            consumeRoadInterpolation(state.interpolation);
            std::memcpy(output, &sample->position, sizeof(*output));
        } else interpolateRoadPosition(output, &sample->position, state.interpolation);
    }
    return output;
}
}
