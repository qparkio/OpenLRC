#include "GameWorldRendering.h"
#include "GameApplicationScene.h"
#include "GameProcessCityScenes.h"
#include "game/GameVehicleFlareRenderer.h"
#include <stdexcept>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
GameWorldRenderingServices* active;
dx9::InitializingDriver** worldRenderDriverCell;
streaming::StreamingScene** worldRenderSkyCell;
NativeScoreVector* worldRenderSkyPosition;
std::uint32_t* worldRenderFogCell;
std::uint32_t* worldRenderClipCell;
ScoreNativeTable<NativeScoreVehicle*>* worldRenderVehicles;
void requireWorldRendering() { (void)GameWorldRenderingServices::Required(); }
#include "GameWorldReflectionInverse.inc"
void __fastcall renderSky(streaming::StreamingScene* scene) {
    GameWorldRenderingServices::Required().scenes.Render(*scene);
}
void __fastcall renderSkyAdditionalPass(streaming::StreamingScene* scene) {
    GameWorldRenderingServices::Required().scenes.RenderAdditionalPass(*scene);
}
//The real sky body already brackets both submissions with0064D138/0064D7EC.
//Delegate those SAME brackets to the sole scene host, which executes the
//original Batch bodies while retaining its raw-lightmap resolver through
//queued End/Flush. A direct Batch call bypassed that necessary host lifetime.
void beginWorldSceneRender() {
    GameWorldRenderingServices::Required().scenes.BeginRender();
}
void endWorldSceneRender() {
    GameWorldRenderingServices::Required().scenes.EndRender();
}
#define EngineBeginRenderCall0064d138 beginWorldSceneRender
#define EngineEndRenderCall0064d7ec endWorldSceneRender
#include "GameWorldRenderingMath.inc"
#undef EngineEndRenderCall0064d7ec
#undef EngineBeginRenderCall0064d138
}
GameWorldRenderingServices::GameWorldRenderingServices(NativeGameWorldRenderState state,
    GameCubemapServices& cubemap, GameRenderBatchServices& batch, ScoreReplayServices& replay,
    streaming::StreamingSceneHost& scenes) noexcept
    : state(state), cubemap(cubemap), batch(batch), replay(replay), scenes(scenes) {}
GameWorldRenderingServices::~GameWorldRenderingServices() { Deactivate(); }
void GameWorldRenderingServices::Activate() {
    if (active && active != this) throw std::logic_error("Game world rendering is already active");
    active = this;
    worldRenderDriverCell = &cubemap.state.driver;
    worldRenderSkyCell = &state.sky;
    worldRenderSkyPosition = &state.skyPosition;
    worldRenderFogCell = &batch.state.fogPipeline;
    worldRenderClipCell = &batch.state.clipMask;
    worldRenderVehicles = &replay.NativeState().vehicles;
}
void GameWorldRenderingServices::Deactivate() noexcept {
    if (active == this) {
        active = nullptr;
        worldRenderDriverCell = nullptr;
        worldRenderSkyCell = nullptr;
        worldRenderSkyPosition = nullptr;
        worldRenderFogCell = nullptr;
        worldRenderClipCell = nullptr;
        worldRenderVehicles = nullptr;
    }
}
GameWorldRenderingServices& GameWorldRenderingServices::Required() {
    if (!active) throw std::logic_error("Existing Engine world rendering owners are required");
    return *active;
}
__declspec(naked) void DrawGameBackground() {
    __asm {
        call requireWorldRendering
        jmp nativeDrawBackground
    }
}
__declspec(naked) void DrawGameRoadGeometry() {
    __asm {
        call requireWorldRendering
        jmp nativeDrawRoadFlares
    }
}
void __fastcall DrawGameWorld(std::int32_t vertexThreshold) { //004357bc
    auto& owner=GameWorldRenderingServices::Required();
    auto& scene=GameApplicationSceneServices::Required();
    auto* actual=dynamic_cast<GameProcessCityScenes*>(&owner.scenes);
    if(!actual)throw std::logic_error("Reflection world requires the canonical native city scene provider");
    auto*& driver=owner.cubemap.state.driver;
    float scaleX,scaleY,nearPlane,farPlane;
    dx9::Methods(*driver).GetPerspective(driver,&scaleX,&scaleY,&nearPlane,&farPlane);
    scene.engine.SetCameraFrustum(owner.cubemap.state.camera,scaleX,scaleY,nearPlane,0);
    scene.ApplyFog();
    actual->BeginRender();
    try {
        for(auto* identity:scene.state.worldScenes.Scenes())if(identity){
            dx9::Methods(*driver).SetMatrixTransform(driver,0x100,&owner.cubemap.state.worldMatrix);
            dx9::MatrixTransform projection,view;
            float extents[4];
            dx9::Methods(*driver).GetWorldViewProjection(driver,&projection,extents);
            dx9::Methods(*driver).GetMatrixTransform(driver,2,&view);
            foundation::PerspectiveFrustum frustum;
            static_assert(offsetof(foundation::PerspectiveFrustum,halfWidth)==sizeof(NativeScoreTransform));
            inverseWorldReflectionView(&view,reinterpret_cast<NativeScoreTransform*>(&frustum));
            dx9::Methods(*driver).GetPerspective(driver,&scaleX,&scaleY,&frustum.nearDistance,&frustum.farDistance);
            //00435D94..435DB6 keeps near live in x87 across both half-size stores.
            float* destination=&frustum.halfWidth;
            __asm {
                fld frustum.nearDistance
                fld scaleX
                fdivr st(0),st(1)
                mov eax,destination
                fstp dword ptr [eax]
                fld scaleY
                fdivp st(1),st(0)
                fstp dword ptr [eax+4]
            }
            actual->RenderReflection(*identity,vertexThreshold,projection,extents,frustum);
        }
        actual->EndRender();
    }catch(...){
        //Rows can borrow scene/lightmap data until the real Batch Flush ends.
        //Never abandon or discard those borrows on a submission exception.
        if(actual->RenderScopeActive())actual->EndRender();
        throw;
    }
}
}

