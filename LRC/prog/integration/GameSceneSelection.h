#pragma once
#include "game/scoreholder_native.h"
#include <cstdint>

namespace lrc::game {
void __fastcall ResolveConfiguredScene(NativeScoreString* output);
//00430740 resolves a scene configuration. The second argument is a native
// String output in EDX, and the force-default byte is on the caller's stack.
void __fastcall ResolveNativeSceneConfiguration(const char* scene,
    NativeScoreString* output, std::uint8_t forceDefault);
}
