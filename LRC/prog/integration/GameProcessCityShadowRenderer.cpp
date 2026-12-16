#include "GameProcessCityShadowRenderer.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderMaterials.h"
#include "GameNativeShaderBuffer.h"
#include "include/native_dx9_driver_dispatch.h"
#include <exception>
#include <limits>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace dx=dagor_native::dx9;
static_assert(offsetof(NativeGameSceneShadowRenderer,target)==0x08);
static_assert(offsetof(NativeGameSceneShadowRenderer,targetId)==0x0c);
static_assert(offsetof(NativeGameSceneShadowRenderer,material)==0x10);
static_assert(offsetof(NativeGameSceneShadowRenderer,element)==0x14);
static_assert(offsetof(NativeGameSceneShadowRenderer,declaration)==0x18);
static_assert(offsetof(NativeGameSceneShadowRenderer,dynamicLightMaterial)==0x1c);
static_assert(offsetof(NativeGameSceneShadowRenderer,dynamicLightNames)==0x24);
static_assert(offsetof(NativeGameSceneShadowRenderer,blurredTarget)==0x38);
static_assert(offsetof(NativeGameSceneShadowRenderer,blurredTargetId)==0x3c);
static_assert(offsetof(NativeGameSceneShadowRenderer,blurMaterial)==0x40);

struct GameProcessCityShadowRenderer::State {
    GameProcessFoundation& foundation;
    GameProcessShaderMaterials& materials;
    GameRenderCacheServices& render;
    GameNativeShaderBufferServices& buffers;
    NativeGameSceneShadowRenderer* renderer=nullptr; //sole0093503c,not a DObject
    bool active=false;

    State(GameProcessFoundation& f,GameProcessShaderMaterials& m,
        GameRenderCacheServices& r,GameNativeShaderBufferServices& b)
        :foundation(f),materials(m),render(r),buffers(b){}

    void RequireOwners() {
        auto& native=materials.Materials();auto& dynamic=buffers.backend;
        auto& actors=GameActorEngineServices::Required();
        if(&GameFoundationBridge::Required()!=&foundation.Bridge()||
            &GameShaderMaterialServices::Required()!=&native||
            &GameMaterialSourceServices::Required()!=&materials.Sources()||
            &GameNativeShaderBufferServices::Required()!=&buffers||
            &native.foundation!=&foundation.Bridge()||
            &materials.Sources().foundation!=&foundation.Bridge()||
            &actors.textures!=&native.textures||&actors.renderCache!=&native.renderCache||
            &render.foundation!=&foundation.Bridge()||
            &render.state.scalar!=&native.renderCache||
            &render.matrices!=&native.matrices||&render.script!=&native.script||
            &render.declarations.driver!=&native.driver||
            &dynamic.declarations!=&render.declarations||&dynamic.driver!=&native.driver||
            !dynamic.wrappers||!dynamic.deleteWrapper||
            !dynamic.driverFailure||!dynamic.capacityFailure||
            lrc_score_host::defaultAllocator!=foundation.Bridge().DefaultAllocator()||
            lrc_score_host::scoreAllocator!=foundation.Bridge().ScoreAllocator()||
            lrc_score_host::temporaryAllocator!=foundation.Bridge().TemporaryAllocator())
            throw std::logic_error("Native shadow renderer requires the sole Foundation/material/managed/render-cache/declaration/buffer/driver owners");
        //The native constructor consumes that exact source cache and the
        //same captured allocator cells; it does not own another shader pool.
        (void)materials.SourcePool();
        if(!lrc_score_host::defaultAllocator||!lrc_score_host::scoreAllocator||
            !lrc_score_host::temporaryAllocator)
            throw std::logic_error("Native shadow renderer captured allocator cells are unavailable");
    }
    void RequireActive() {
        if(!active)throw std::logic_error("Native shadow renderer leaf is not active");
        RequireOwners();
    }
    void RequireCreationDriver() {
        auto* driver=materials.Materials().driver;
        if(!driver||!dx::Methods(*driver).GetDriverDevice(driver))
            throw std::logic_error("Native shadow renderer0066d980 requires the actual initialized DX9 render targets, native materials, declarations and blur-quad buffers");
    }
};

GameProcessCityShadowRenderer::GameProcessCityShadowRenderer(GameProcessFoundation& f,
    GameProcessShaderMaterials& m,GameRenderCacheServices& r,GameNativeShaderBufferServices& b)
    :state_(std::make_unique<State>(f,m,r,b)){}
GameProcessCityShadowRenderer::~GameProcessCityShadowRenderer(){
    //Silently releasing external scene borrowers would leave dangling native
    //pointers. Explicit Shutdown reports misuse; destruction must not hide it.
    try{Shutdown();}catch(...){std::terminate();}
}
void GameProcessCityShadowRenderer::Activate(){
    auto& state=*state_;state.RequireOwners();
    BindNativeCityShadowRendererLeaf(*this);state.active=true;
}
NativeGameSceneShadowRenderer* GameProcessCityShadowRenderer::Acquire(){
    auto& state=*state_;state.RequireActive();
    if(state.renderer){
        if(state.renderer->references<=0||state.renderer->references==(std::numeric_limits<std::int32_t>::max)())
            throw std::logic_error("Native shadow renderer has an invalid manual reference count");
    }else state.RequireCreationDriver(); //reject before any native allocation or shader/managed mutation
    auto* result=AcquireGameSceneShadowRenderer(); //genuine shared-cell branch and FH3 cleanup
    if(!result)throw std::bad_alloc();
    return result;
}
void GameProcessCityShadowRenderer::Release(NativeGameSceneShadowRenderer* renderer){
    auto& state=*state_;state.RequireActive();
    if(!renderer||renderer!=state.renderer||renderer->references<=0)
        throw std::logic_error("Cannot release an unknown or unowned native shadow renderer");
    //0066d719..2e decrements+A4 and invokes the native deleting destructor
    //only for the last borrower. The destructor itself clears0093503c.
    if(--renderer->references==0)DestroyGameSceneShadowRenderer(renderer,nullptr,1);
}
void GameProcessCityShadowRenderer::Shutdown(){
    auto& state=*state_;
    if(state.renderer)
        throw std::logic_error("Release all native scene shadow renderer borrowers before Shutdown");
    if(!state.active)return;
    UnbindNativeCityShadowRendererLeaf(*this);state.active=false;
}
bool GameProcessCityShadowRenderer::Active() const noexcept{return state_->active;}
std::int32_t GameProcessCityShadowRenderer::LiveReferences() const noexcept {
    return state_->renderer?state_->renderer->references:0;
}
NativeGameSceneShadowRenderer*& GameProcessCityShadowRenderer::RendererCell() noexcept{return state_->renderer;}
GameProcessFoundation& GameProcessCityShadowRenderer::Foundation() noexcept{return state_->foundation;}
GameShaderMaterialServices& GameProcessCityShadowRenderer::Materials() noexcept{return state_->materials.Materials();}
GameRenderCacheServices& GameProcessCityShadowRenderer::RenderCache() noexcept{return state_->render;}
GameNativeShaderBufferServices& GameProcessCityShadowRenderer::Buffers() noexcept{return state_->buffers;}
}
