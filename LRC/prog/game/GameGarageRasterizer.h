#pragma once

#include "GameGarageVisualServices.h"
#include "include/native_dx9_buffer_dispatch.h"

struct NativeGarageVertexChannel {
    std::int32_t usage;
    std::int32_t index;
    std::uint32_t componentType;
    std::uint32_t unknown0c[2];
    std::int32_t scale; // 3..7: short normalization divisor
};
struct NativeGarageShaderDefinition {
    std::uint8_t unknown00[0x50];
    std::int32_t channelCount;
    NativeGarageVertexChannel* channels;
};
struct NativeGarageVertexData {
    std::uint8_t unknown00[0x0c];
    dagor_native::dx9::VertexBufferRecord* vertices;
    dagor_native::dx9::IndexBufferRecord* indices;
};
struct NativeGarageBox { NativeScoreVector minimum, maximum; };
struct NativeGarageUvRect { float minimumU, minimumV, maximumU, maximumV; };
struct NativeGarageRgb { float red, green, blue; };

namespace lrc::game {

// Single process-lifetime globals from009a1d78/009a1d7c. The state owner
// outlives this service and the CRT exit callbacks registered by006e18cc.
void BindGarageRasterizerState(std::uint32_t&, NativeGarageBitMask&);
NativeGarageBitMask* ConstructNativeGarageBitMask(NativeGarageBitMask*, NativeScoreAllocator*); //006e4e88
bool ResizeNativeGarageBitMask(NativeGarageBitMask*, std::int32_t); //006e4eb0
void ClearNativeGarageBitMask(NativeGarageBitMask*); //006e5188

// 006e18cc: ECX box, EDX projection, twenty four-byte stack arguments,
// RET50. Option bytes are read from the low byte of their native stack word.
// The complete CPU implementation is compiled from the recovered x87 body;
// texture/buffer virtual dispatch uses existing native Engine owners.
bool __fastcall NativeGarageRasterize(const NativeGarageBox*, const NativeScoreTransform*,
    const NativeGarageUvRect*, NativeGarageTexture* source, NativeGarageTexture* destination,
    NativeGarageMeshPart*, std::int32_t channelUsage, std::int32_t channelIndex,
    std::uint8_t option18, std::uint8_t option1c, std::uint8_t option20,
    const NativeGarageRgb*, std::uint8_t tintEnabled, std::uint8_t writeAlpha,
    std::uint8_t usePixelMask, std::uint8_t unknown34, std::uint8_t unknown38,
    void* initialPixels, std::int32_t initialPitch, std::int32_t samplingMode,
    NativeGarageImage16*, NativeGarageBitMask*);

}

static_assert(sizeof(NativeGarageVertexChannel) == 0x18);
static_assert(offsetof(NativeGarageShaderDefinition, channelCount) == 0x50);
static_assert(offsetof(NativeGarageShaderDefinition, channels) == 0x54);
static_assert(offsetof(NativeGarageVertexData, vertices) == 0x0c);
static_assert(offsetof(NativeGarageVertexData, indices) == 0x10);
static_assert(sizeof(NativeGarageBox) == 0x18);
static_assert(sizeof(NativeGarageUvRect) == 0x10);
