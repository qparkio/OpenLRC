#pragma once
#include "GameProcessPhysicalControls.h"

namespace lrc::game {
//Complete original 00495220, stdcall/RET10. The matrices are native affine
//3x4 transforms (48 bytes). Reads finish before output writes, including the
//original out==second call at0049520e. No clamp, identity, heap, device or
//scene state is supplied by this helper.
void __stdcall BlendPhysicalSceneCamera00495220(NativeScoreTransform* out,
    const NativeScoreTransform* first,const NativeScoreTransform* second,float fraction);

//Complete original PhysicalScene slot+28, ECX/RET04. This is a callable body,
//not a published14-slot table or an indication of scene/World readiness.
//It requires the existing full GameVehiclePhysicalRuntime binding, canonical
//Controls/CameraSelection/Environment owners and their same borrowed cells.
//Earlier CarNetwork CRT construction alone does not satisfy those owners.
//The original return1 does not guarantee a written output when scene+170 is
//null. That behavior is preserved; no fallback transform is fabricated.
std::uint32_t __fastcall GetPhysicalSceneCamera00493FAC(NativePhysicalSceneStorage*,
    void* unusedEDX,NativeScoreTransform* out);
}
