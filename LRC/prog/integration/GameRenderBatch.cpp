#include "GameRenderBatch.h"
#include "GameRenderCache.h"
#include "GameProjectionMath.h"
#include "game/GameRendererRoutines.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
namespace shaders = dagor_native::shaders;
GameRenderBatchServices* active;
}
GameRenderBatchServices::GameRenderBatchServices(NativeGameRenderBatchState state,
    shaders::ShaderScriptRuntime& script, shaders::ShaderMatrixRuntime& matrices,
    shaders::RenderElementCache& cache) noexcept
    : state(state), script(script), matrices(matrices), cache(cache) {}
GameRenderBatchServices::~GameRenderBatchServices() { Deactivate(); }
void GameRenderBatchServices::Activate() {
    if (active && active != this) throw std::logic_error("Game render batch is already active");
    active = this;
}
void GameRenderBatchServices::Deactivate() noexcept {
    if (active == this) active = nullptr;
}
GameRenderBatchServices& GameRenderBatchServices::Required() {
    if (!active) throw std::logic_error("Existing Engine render owners are required");
    return *active;
}
void EngineBeginRenderCall0064d138() {
    auto& owner = GameRenderBatchServices::Required();
    owner.script.inverseWorldViewValid = owner.script.worldValid = 0;
    auto& state = owner.state;
    auto mask = state.clipMask;
    if (mask) {
        auto*& driver = state.driver;
        dx9::MatrixTransform projectionMatrix{}, view{};
        dx9::Methods(*driver).GetMatrixTransform(driver, 3, &projectionMatrix);
        dx9::Methods(*driver).GetMatrixTransform(driver, 2, &view);
        const auto planes = projection::inverseTranspose(projection::multiply(view, projectionMatrix));
        for (std::uint32_t index = 0; mask; ++index, mask >>= 1) {
            if (!(mask & 1u)) continue;
            auto& saved = state.clipPlanes[index];
            dx9::Methods(*driver).GetClipPlane(driver, index, &saved);
            const auto transformed = projection::transform(saved, planes);
            dx9::Methods(*driver).SetClipPlane(driver, index, &transformed);
        }
    }
    shaders::ResetShaderMatrixState(owner.matrices);
}
void __fastcall SetGameShaderWorldTransform(const shaders::ShaderAffineMatrix* matrix) {
    auto& owner = GameRenderBatchServices::Required();
    if (!owner.script.cachedRenderingMode) {
        dx9::Methods(*owner.state.driver).SetAffineTransform(owner.state.driver, 0x100,
            reinterpret_cast<const dx9::AffineTransform*>(matrix));
        return;
    }
    if (matrix != &owner.matrices.identity) {
        ++owner.state.worldGeneration;
        owner.state.worldKey = owner.state.worldGeneration;
        for (std::uint32_t i=0; i<12; ++i)
            std::memcpy(&owner.state.cachedWorld.value[i], &matrix->value[i], 4);
    } else owner.state.worldKey = 0;
}
void EngineEndRenderCall0064d7ec() {
    auto& owner = GameRenderBatchServices::Required();
    if (static_cast<std::uint8_t>(GameRenderCacheEnabled()))
        FlushGameRenderCache();
    else {
        dx9::Methods(*owner.state.driver).BindPixelProgram(owner.state.driver, -1);
        dx9::Methods(*owner.state.driver).BindVertexProgram(owner.state.driver, -1);
    }
    auto mask = owner.state.clipMask;
    for (std::uint32_t index = 0; index < 32 && mask; ++index, mask >>= 1) {
        if (mask & 1u)
            dx9::Methods(*owner.state.driver).SetClipPlane(owner.state.driver, index, &owner.state.clipPlanes[index]);
    }
    //00453994 is a literal RET; there is no missing state update at this call.
    dx9::Methods(*owner.state.driver).EnableDepthWrite(owner.state.driver, 1);
    const auto* capabilities = dx9::Methods(*owner.state.driver).GetDriverCapabilities(owner.state.driver);
    if (capabilities->flags2 & 0x400u)
        dx9::Methods(*owner.state.driver).EnableSeparateAlphaBlend(owner.state.driver, 0);
    dx9::Methods(*owner.state.driver).SetFogPipeline(owner.state.driver, owner.state.fogPipeline);
    dx9::Methods(*owner.state.driver).SetFogColor(owner.state.driver, owner.state.fogColor);
}
}
