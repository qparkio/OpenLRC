#include "GameApplicationSceneCalls.h"
#include "../lifted/Lifted_race.h"

namespace lrc::game {

// Explicit integration placeholders requested on 2026-10-10. These entries
// have no recovered, compiled body at their original addresses. They preserve
// the current C++ contracts and return without allocating, touching renderer
// state, invoking unbound services, or claiming original gameplay behavior.
// GameParticles.cpp's recovered flame/particle entries are separate functions;
// forwarding these explosion entries to them would duplicate frame work.
void AdvanceGameExplosions(float) {}                         //00426a98
void PrepareGameExplosions(std::int32_t milliseconds) { //00426ad8 also refreshes the shared actor frustum
    __asm {
        mov ecx,milliseconds
        call lrcFn_00426ad8
    }
}

__declspec(naked) void __stdcall AdvanceGameCheckpointActors(float) {
    __asm jmp lrcFn_004071f8
}
__declspec(naked) void __fastcall PrepareGameCheckpointActors(std::int32_t) {
    __asm jmp lrcFn_00407350
}
void DrawGameCheckpointActorsOpaque() { __asm call lrcFn_004073b4 }
void DrawGameCheckpointActorsTransparent() { __asm call lrcFn_0040742c }
void DrawGameExplosionsOpaque() {}                          //00426b20
void DrawGameExplosionsTransparent() {}                     //00426bc4

// Original scene-resource frame chain. The traffic DLL is initialized at race
// entry; its native0040442c update is what activates and advances pooled cars.
__declspec(naked) void __stdcall AdvanceGameSceneResources(float) {
    __asm jmp lrcFn_0040442c
}
__declspec(naked) void __fastcall PrepareGameSceneResources(std::int32_t) {
    __asm jmp lrcFn_004058ec
}
void DrawGameSceneResourcesOpaque() { __asm call lrcFn_00405984 }
void DrawGameSceneResourcesTransparent() { __asm call lrcFn_00405a30 }

void DrawGameSunFlares() {}                                 //0043953c
void DrawGameSceneProjectors() {}                           //0043c6ac
void DrawGamePhysicalDebugGeometry() {}                     //0049ce60

// Placeholder for 0050d2bc: the frame consumes this output even when it ignores
// the return value. Always initialize a supplied vector. Zero velocity is an
// explicit fallback, not recovered replay sampling or interpolation.
NativeScoreVector* __fastcall ReplayVehicleVelocity(NativeScoreVector* output,
    NativeScoreVehicle*) {
    if (output) *output = NativeScoreVector{0.0f, 0.0f, 0.0f};
    return output;
}

}
