#pragma once
#include "GameSceneShadowServices.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessShaderMaterials;
class GameNativeShaderBufferServices;

//The sole process renderer cell0093503c. Native0066e1fc constructs0xa8 on
//first acquisition and increments its manual references+A4 thereafter. This
//leaf does not publish World, per-scene receiver trees or Queue/Draw services.
class GameProcessCityShadowRenderer final {
public:
    GameProcessCityShadowRenderer(GameProcessFoundation&,GameProcessShaderMaterials&,
        GameRenderCacheServices&,GameNativeShaderBufferServices&);
    ~GameProcessCityShadowRenderer();
    GameProcessCityShadowRenderer(const GameProcessCityShadowRenderer&)=delete;
    GameProcessCityShadowRenderer& operator=(const GameProcessCityShadowRenderer&)=delete;

    void Activate();
    NativeGameSceneShadowRenderer* Acquire(); //actual0066e1fc/0066d980,requires live DX9
    void Release(NativeGameSceneShadowRenderer*); //last borrower invokes0066e2a0/0066d81c
    //Every per-scene borrower must release first. This owner and all borrowed
    //services outlive those borrowers and Foundation's native exit callbacks.
    //Shutdown rejects a live renderer or an attached full ShadowServices.
    void Shutdown();
    bool Active() const noexcept;
    std::int32_t LiveReferences() const noexcept;

    //Borrow this same mutable cell for the future genuine full shadow owner;
    //it must never create a second0093503c or externally delete its renderer.
    NativeGameSceneShadowRenderer*& RendererCell() noexcept;
    GameProcessFoundation& Foundation() noexcept;
    GameShaderMaterialServices& Materials() noexcept;
    GameRenderCacheServices& RenderCache() noexcept;
    GameNativeShaderBufferServices& Buffers() noexcept;

private:
    struct State;
    std::unique_ptr<State> state_;
};

//Narrow host binding implemented beside the already recovered ASM kernels.
//These publish only renderer/driver/allocator cells and ctor/dtor imports.
void BindNativeCityShadowRendererLeaf(GameProcessCityShadowRenderer&);
void UnbindNativeCityShadowRendererLeaf(GameProcessCityShadowRenderer&);
}
