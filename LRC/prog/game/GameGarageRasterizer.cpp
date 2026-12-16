#include "GameGarageRasterizer.h"
#include "integration/GameFoundationBridge.h"
#include <cstdlib>
#include <cstring>
#include <stdexcept>

using lrc_score_host::defaultAllocator;

// These point at the one native world owner's process-lifetime mask. They
// relocate references to the original discontiguous globals, not their data.
static std::uint32_t* lrcGarageDecalInitialized = nullptr;
static NativeGarageBitMask* lrcGarageDecalMask = nullptr;

#include "GameGarageRasterizerConstants.inc"

extern "C" {

static NativeScoreAllocator* __cdecl lrcGarageDefaultAllocator() {
    // The Engine memory owner is initialized by GameFoundationBridge::Activate.
    return lrc::game::GameFoundationBridge::Required().DefaultAllocator();
}
static void* __cdecl lrcGarageMemset(void* data, int value, std::uint32_t bytes) {
    return std::memset(data, value, bytes);
}
static int __cdecl lrcGarageAtExit(void (__cdecl* callback)()) {
    return std::atexit(callback); // actual CRT exit callback registration007be280
}
static void __cdecl lrcGarageReleaseDecalMask() {
    // 006e51a4 does not reset the header after freeing its words.
    auto* words = lrcGarageDecalMask->words;
    if (words) {
        auto* memory = lrcGarageDecalMask->allocator;
        memory->methods->release(memory, words);
    }
}

__declspec(naked) static std::uint32_t __fastcall lrcGarageDecodeVertex(
    float*, const void*, std::uint32_t, std::int32_t, std::int32_t) {
    __asm {
#include "GameGarageNative006e4b54.inc"
    }
}
__declspec(naked) static bool __fastcall lrcGarageBoxIntersects(
    const NativeGarageBox*, void*, const NativeGarageBox*) {
    __asm {
#include "GameGarageNative00482c4c.inc"
    }
}
__declspec(naked) static float __fastcall lrcGarageRayTriangle(
    const NativeScoreVector*, const NativeScoreVector*, const NativeScoreVector*,
    const NativeScoreVector*, const NativeScoreVector*, float*, float*) {
    __asm {
#include "GameGarageNative006e4c90.inc"
    }
}
__declspec(naked) static NativeGarageBitMask* __fastcall lrcGarageConstructBitMask(
    NativeGarageBitMask*, void*, NativeScoreAllocator*) {
    __asm {
#include "GameGarageNative006e4e88.inc"
    }
}
__declspec(naked) static bool __fastcall lrcGarageResizeBitMask(
    NativeGarageBitMask*, void*, std::int32_t) {
    __asm {
#include "GameGarageNative006e4eb0.inc"
    }
}
__declspec(naked) static void __fastcall lrcGarageClearBitMask(NativeGarageBitMask*, void*) {
    __asm {
#include "GameGarageNative006e5188.inc"
    }
}

} // extern C

namespace lrc::game {
NativeGarageBitMask* ConstructNativeGarageBitMask(NativeGarageBitMask* mask, NativeScoreAllocator* allocator) {
    return lrcGarageConstructBitMask(mask, nullptr, allocator);
}
bool ResizeNativeGarageBitMask(NativeGarageBitMask* mask, std::int32_t count) {
    return lrcGarageResizeBitMask(mask, nullptr, count);
}
void ClearNativeGarageBitMask(NativeGarageBitMask* mask) {
    lrcGarageClearBitMask(mask, nullptr);
}

void BindGarageRasterizerState(std::uint32_t& initialized, NativeGarageBitMask& mask) {
    if (lrcGarageDecalMask && (lrcGarageDecalMask != &mask || lrcGarageDecalInitialized != &initialized))
        throw std::logic_error("garage decal mask must use the single process-lifetime native owner");
    lrcGarageDecalInitialized = &initialized;
    lrcGarageDecalMask = &mask;
}

__declspec(naked) bool __fastcall NativeGarageRasterize(
    const NativeGarageBox*, const NativeScoreTransform*, const NativeGarageUvRect*,
    NativeGarageTexture*, NativeGarageTexture*, NativeGarageMeshPart*,
    std::int32_t, std::int32_t, std::uint8_t, std::uint8_t, std::uint8_t,
    const NativeGarageRgb*, std::uint8_t, std::uint8_t, std::uint8_t,
    std::uint8_t, std::uint8_t, void*, std::int32_t, std::int32_t,
    NativeGarageImage16*, NativeGarageBitMask*) {
    __asm {
#include "GameGarageNative006e18cc.inc"
    }
}

} // namespace lrc::game
