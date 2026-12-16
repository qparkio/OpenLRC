#pragma once
#include "include/native_dx9_driver_dispatch.h"
#include "include/native_shader_matrices.h"
#include "Shaders/RenderElementCache.h"

namespace lrc::game {
// Borrowed rendering cells shared by the original game and Engine. The two
// shader flags are supplied through ShaderScriptRuntime's existing fields.
struct NativeGameRenderBatchState {
    dagor_native::dx9::InitializingDriver*& driver; //009b560c
    std::uint32_t& clipMask; //00979a44
    dagor_native::dx9::ClipPlane9 (&clipPlanes)[32]; //00934580..0093477f
    std::uint32_t& fogPipeline; //00979a30
    std::uint32_t& fogColor; //00979a2c
    dagor_native::shaders::ShaderAffineMatrix& cachedWorld; //009348B0..DF,0064FF38
    std::uint32_t& worldKey; //009348E0
    std::uint32_t& worldGeneration; //009348E4
};
class GameRenderBatchServices {
public:
    GameRenderBatchServices(NativeGameRenderBatchState,
        dagor_native::shaders::ShaderScriptRuntime&,
        dagor_native::shaders::ShaderMatrixRuntime&,
        dagor_native::shaders::RenderElementCache&) noexcept;
    ~GameRenderBatchServices();
    void Activate();
    void Deactivate() noexcept;
    static GameRenderBatchServices& Required();
    NativeGameRenderBatchState state;
    dagor_native::shaders::ShaderScriptRuntime& script;
    dagor_native::shaders::ShaderMatrixRuntime& matrices;
    dagor_native::shaders::RenderElementCache& cache;
};
void __fastcall SetGameShaderWorldTransform(const dagor_native::shaders::ShaderAffineMatrix*); //0064FF38
}
