#pragma once
#include "GameShaderMeshBridge.h"
#include "include/native_shader_matrices.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeGameRenderCacheItem {
    NativeGameShaderGeometry* geometry;
    std::int32_t order;
    std::uint32_t transform[12];
    std::int32_t transformVersion;
    std::uint8_t stencilMode,padding3d[3];
    ScoreNativeTable<std::uint8_t> captured;
    std::uint32_t untouched50,untouched54;
    const void* capturedClass;
    std::uint8_t forceState,padding5d[3];
    std::int32_t dynamicTexture;
};
// Scalar policy/counter/matrix words are borrowed from the existing common
// Engine owner used by GUI and shader services. The two native tables are
// their sole PE resources; the semantic Engine tables are never populated.
struct NativeGameRenderCacheState {
    dagor_native::shaders::RenderElementCache& scalar;
    ScoreNativeTable<NativeGameRenderCacheItem>& items; //009348e8..f4
    ScoreNativeTable<std::int32_t>& sorted; //009348f8..00934904
    NativeGameGlobalVertexData*& boundVertices; //00934908
    std::uint32_t (&words934918)[3]; //00934918/1c/20, original CRT writes
};
class GameRenderCacheServices {
public:
    GameRenderCacheServices(NativeGameRenderCacheState state,
        GameFoundationBridge& foundation,
        dagor_native::shaders::ShaderMeshDeclarationRuntime& declarations,
        dagor_native::shaders::ShaderMatrixRuntime& matrices,
        dagor_native::shaders::ShaderScriptRuntime& script,
        foundation::LifecycleExitRegistration exits) noexcept
        :state(state),foundation(foundation),declarations(declarations),matrices(matrices),script(script),exits(exits) {}
    ~GameRenderCacheServices();
    void Activate();
    void Deactivate() noexcept;
    static GameRenderCacheServices& Required();
    NativeGameRenderCacheState state;
    GameFoundationBridge& foundation;
    dagor_native::shaders::ShaderMeshDeclarationRuntime& declarations;
    dagor_native::shaders::ShaderMatrixRuntime& matrices;
    dagor_native::shaders::ShaderScriptRuntime& script; //sole mode word0092b5c4
    foundation::LifecycleExitRegistration exits;
};
struct NativeGameDrawCall {
    NativeGameShaderElement* element;
    dagor_native::dx9::IndexBufferRecord* indices;
    dagor_native::dx9::VertexBufferRecord* vertices;
    std::int32_t declaration,stride,firstVertex,vertexCount,firstFace,faceCount;
};
void InitializeGameRenderCacheClassState(); //0064ffe8, original captured tables and two exits
void __fastcall RenderGameDrawCall(NativeGameDrawCall*,void*,std::uint8_t indexed); //00664f9c,RET04
void __fastcall DestroyGameDrawCall(NativeGameDrawCall*); //0065cbb0, native element reference only
void FlushGameRenderCache(); //0064f3d8
void ResetGameRenderCacheCounters(); //0064f134, before the native frame
std::uint32_t __fastcall SetGameRenderCacheEnabled(std::uint8_t); //0064f030
std::uint32_t GameRenderCacheEnabled(); //0064f180
NativeGameRenderCacheItem* ReserveGameRenderCacheItem(); //0064f188
std::uint32_t __fastcall CaptureGameRenderCacheItem(NativeGameRenderCacheItem*); //0064f08c
void __fastcall BindGameShaderMeshVertices(NativeGameGlobalVertexData*); //0064c0e0
//0064ce08 has one stack argument; this wrapper accepts it explicitly.
void __stdcall SubmitGameShaderGeometryRows(ScoreNativeTable<NativeGameShaderGeometry>*);
}
static_assert(sizeof(lrc::game::NativeGameRenderCacheItem)==0x64);
static_assert(offsetof(lrc::game::NativeGameRenderCacheItem,captured)==0x40);
static_assert(offsetof(lrc::game::NativeGameRenderCacheItem,capturedClass)==0x58);
static_assert(sizeof(lrc::game::NativeGameDrawCall)==0x24);
