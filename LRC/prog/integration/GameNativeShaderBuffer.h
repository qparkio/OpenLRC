#pragma once
#include "GameShaderMaterialBridge.h"
#include "Shaders/DynamicShaderBuffer.h"

namespace lrc::game {
//0064dfd0, native1c record. Its element participates in the canonical native
//DObject registry, and cannot be passed to semantic Engine ShaderElement.
struct NativeGameShaderBuffer {
    std::int32_t maxVertices,maxFaces;
    dagor_native::shaders::DynamicShaderVertices* vertices;
    dagor_native::shaders::DynamicShaderIndices* indices;
    NativeGameShaderElement* element;
    std::int32_t queuedVertices,queuedFaces;
};
class GameNativeShaderBufferServices {
public:
    explicit GameNativeShaderBufferServices(dagor_native::shaders::DynamicShaderBufferRuntime&) noexcept;
    ~GameNativeShaderBufferServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNativeShaderBufferServices& Required();
    dagor_native::shaders::DynamicShaderBufferRuntime& backend;
};
void ConstructNativeShaderBuffer(NativeGameShaderBuffer*,
    const dagor_native::shaders::ShaderVertexChannel*,std::int32_t channels,
    std::int32_t vertices,std::int32_t faces); //0064dfd0
void SetNativeShaderBufferElement(NativeGameShaderBuffer*,NativeGameShaderElement*); //0064e0ac
void FlushNativeShaderBuffer(NativeGameShaderBuffer*); //0064e148
void AppendNativeShaderBufferGeometry(NativeGameShaderBuffer*,const void*,std::int32_t,
    const std::int32_t*,std::int32_t); //0064e338
void DestroyNativeShaderBuffer(NativeGameShaderBuffer*,std::uint32_t flags); //00415284→0064e048
//Source element +24 is supplied by the canonical material owner. This is a
//typed native protocol, not DynamicShaderBufferRuntime's semantic callback.
void RenderNativeGameShaderElement(NativeGameShaderElement*,std::int32_t firstVertex,
    std::int32_t vertices,std::int32_t firstFace,std::int32_t faces); //0066a2c0
}
static_assert(sizeof(lrc::game::NativeGameShaderBuffer)==0x1c);
static_assert(offsetof(lrc::game::NativeGameShaderBuffer,element)==0x10);
