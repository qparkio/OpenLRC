#include "GameProcessApplicationSceneEngine.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderMaterials.h"
#include "GameProcessCityScenes.h"
#include "GameProcessApplicationWorldEngine.h"
#include "GameProcessPortalVisibility.h"
#include "GameProcessSceneController.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameProcessVehicleLighting.h"
#include "projector.h"
#include "include/native_shader_functions.h"
#include "include/native_shader_globals.h"
#include <exception>
#include <stdexcept>

namespace lrc::game {
namespace sh=dagor_native::shaders;
namespace {
[[noreturn]]void Fail(const char* message){
    throw std::logic_error(std::string("Original application scene bridge: ")+message);
}
void ValidateDiagnostic(NativeGameSceneDiagnosticEnvironment* value){
    if(!value)Fail("diagnostic forward-loop received a null native environment");
    //Positive count is the original gate; negative/zero count makes no call.
    if(value->objects.count>0&&!value->objects.entries)
        Fail("diagnostic native object Tab has no actual entries");
}
}
void __fastcall AdvanceNativeGameSceneDiagnosticEnvironment(
    NativeGameSceneDiagnosticEnvironment* environment,void*,float deltaTime){
    ValidateDiagnostic(environment);
    //006A86C3..E7 reads count again after each virtual callback. Preserve
    //that behavior rather than copying the collection or precomputing its end.
    for(std::int32_t i=0;i<environment->objects.count;++i){
        auto* object=environment->objects.entries[i];
        if(!object||!object->methods||!object->methods->advance)
            Fail("genuine diagnostic object virtual+18 is unavailable");
        object->methods->advance(object,deltaTime);
    }
}
void __fastcall DrawNativeGameSceneDiagnosticEnvironment(
    NativeGameSceneDiagnosticEnvironment* environment,void*,std::int32_t stage){
    ValidateDiagnostic(environment);
    for(std::int32_t i=0;i<environment->objects.count;++i){
        auto* object=environment->objects.entries[i];
        if(!object||!object->methods||!object->methods->draw)
            Fail("genuine diagnostic object virtual+1C is unavailable");
        object->methods->draw(object,stage);
    }
}
void DrawNativeGameSceneAdditionalGeometryPrefix(const NativeGameSceneAdditionalGeometryState& state){
    //006A6A38..4D uses TEST/JE, not a fabricated <=0 renderer result.
    if(!state.lensFlareCount||!state.lensFlareRenderer)return;
    Fail("populated LensFlares006A6A34 requires the genuine00722284/007220A4/0072215C/0072281C/007221C8/00722C40 batch/buffer owners");
}

struct GameProcessApplicationSceneEngine::State {
    GameProcessFoundation& foundation;
    GameProcessShaderMaterials& materials;
    GameProcessCityScenes& scenes;
    GameProcessApplicationWorldEngine& world;
    GameProcessPortalVisibility& portals;
    GameProcessSceneController& controller;
    GameProcessStreamingEnvironment& environment;
    GameCubemapServices& cubemap;
    ScoreReplayServices& replay;
    GameProcessVehicleLighting& lighting;
    GameRenderBatchServices& batch;
    NativeScoreVector& skyPosition;
    NativeGameSceneAdditionalGeometryState additional;
    GameApplicationSceneServices scene;
    GameWorldRenderingServices worldRendering;
    bool active=false,recordsInitialized=false,registered=false;

    State(GameProcessApplicationSceneEngine& api,GameProcessFoundation& f,
        GameProcessShaderMaterials& m,GameProcessCityScenes& s,
        GameProcessApplicationWorldEngine& w,GameProcessPortalVisibility& p,
        GameProcessSceneController& c,GameProcessStreamingEnvironment& e,
        GameCubemapServices& cube,ScoreReplayServices& r,GameProcessVehicleLighting& l,
        GameRenderBatchServices& b,NativeGameApplicationSceneState cells,
        NativeScoreVector& sky,NativeGameSceneAdditionalGeometryState other)
        :foundation(f),materials(m),scenes(s),world(w),portals(p),controller(c),
        environment(e),cubemap(cube),replay(r),lighting(l),batch(b),skyPosition(sky),
        additional(other),scene(cells,f.Bridge(),api),
        worldRendering({w.RenderSkyIdentity(),sky},cube,b,r,s){}

    void Validate()const{
        auto& material=materials.Materials();auto& portal=portals.Services();
        if(&GameFoundationBridge::Required()!=&foundation.Bridge()||
            &GameShaderMaterialServices::Required()!=&material||
            &GameRenderBatchServices::Required()!=&batch||
            &GamePortalVisibilityServices::Required()!=&portal||
            &GameCubemapServices::Required()!=&cubemap||
            &ScoreReplayServices::Required()!=&replay||
            !lighting.Active()||&GameVehicleSceneServices::Required()!=&lighting.Scene()||
            &GameProjectorServices::Required()!=&lighting.Projector())
            Fail("all SAME native Foundation/shader/Batch/Portal/Cubemap/replay/lighting services must remain active");
        if(&scene.foundation!=&foundation.Bridge()||&scene.state.worldScenes!=&world.Registry()||
            &scene.state.renderModules!=&portal.state.renderModules||
            &cubemap.state.camera!=&portal.state.camera||
            &cubemap.state.driver!=&portal.state.driver||&cubemap.state.driver!=&batch.state.driver||
            &cubemap.state.driver!=&material.driver||&batch.script!=&material.script||
            &batch.matrices!=&material.matrices||&batch.cache!=&material.renderCache||
            &cubemap.foundation!=&foundation.Bridge()||&cubemap.textures!=&material.textures||
            &worldRendering.state.sky!=&world.RenderSkyIdentity()||
            &worldRendering.state.skyPosition!=&skyPosition||&worldRendering.scenes!=&scenes)
            Fail("a second camera/driver/shader/resource/scene-map/render registry was supplied");
        //The World registry is semantic; verify its actual native payloads
        //against this SAME provider map before any frame uses them. Never
        //reinterpret an identity as a ShaderScene or accept a second map.
        for(auto* identity:world.Registry().Scenes())if(identity){
            auto& native=world.ShaderScene(*identity);
            if(!scenes.OwnsScene(native)||scenes.FindIdentity(&native)!=identity)
                Fail("World registry payload belongs to another native/semantic scene map");
        }
        if(auto* identity=world.RenderSkyIdentity()){
            auto& native=world.ShaderScene(*identity);
            if(!scenes.OwnsScene(native)||scenes.FindIdentity(&native)!=identity)
                Fail("World sky payload belongs to another native/semantic scene map");
        }
        if(active&&(&GameApplicationSceneServices::Required()!=&scene||
            &GameWorldRenderingServices::Required()!=&worldRendering))
            Fail("application scene/world-render service bindings were replaced");
    }
    void RequireActive()const{if(!active)Fail("application scene bridge is inactive");Validate();}
    GameApplicationWorldServices& World()const{
        RequireActive();if(!world.Initialized())Fail("actual World storage has not been initialized");
        auto& value=GameApplicationWorldServices::Required();
        if(&value.engine!=&world||&value.foundation!=&foundation.Bridge()||
            &value.state.scenes!=&scene.state.worldScenes||
            &value.state.environment!=&scene.state.environment||
            &value.state.sceneController!=&scene.state.sceneController||
            &value.state.skyPosition!=&skyPosition)
            Fail("World/frame borrowed BSS cells do not share one actual owner");
        return value;
    }
    NativeGameSceneDiagnosticEnvironment* Diagnostic(void* value)const{
        RequireActive();if(!value||value!=scene.state.diagnosticEnvironment)
            Fail("diagnostic callback requires this frame's actual borrowed native environment");
        return static_cast<NativeGameSceneDiagnosticEnvironment*>(value);
    }
};
GameProcessApplicationSceneEngine::GameProcessApplicationSceneEngine(GameProcessFoundation& f,
    GameProcessShaderMaterials& m,GameProcessCityScenes& s,GameProcessApplicationWorldEngine& w,
    GameProcessPortalVisibility& p,GameProcessSceneController& c,GameProcessStreamingEnvironment& e,
    GameCubemapServices& cube,ScoreReplayServices& r,GameProcessVehicleLighting& l,
    GameRenderBatchServices& b,NativeGameApplicationSceneState cells,NativeScoreVector& sky,
    NativeGameSceneAdditionalGeometryState other)
    :state_(std::make_unique<State>(*this,f,m,s,w,p,c,e,cube,r,l,b,cells,sky,other)){}
GameProcessApplicationSceneEngine::~GameProcessApplicationSceneEngine(){
    try{Shutdown();}catch(...){std::terminate();}
}
void GameProcessApplicationSceneEngine::Activate(){auto& s=*state_;s.Validate();if(s.active)return;
    s.worldRendering.Activate();try{s.scene.Activate();s.active=true;}
    catch(...){s.worldRendering.Deactivate();throw;}
}
void GameProcessApplicationSceneEngine::ValidateBorrowedOwners()const{state_->Validate();}
void GameProcessApplicationSceneEngine::InitializeRenderRecords(){auto& s=*state_;s.RequireActive();
    if(s.registered)Fail("remove live render records before reinitialization");
    if(!s.recordsInitialized){s.scene.InitializeRenderRecords();s.recordsInitialized=true;}
}
void GameProcessApplicationSceneEngine::RegisterRenderRecords(){auto& s=*state_;(void)s.World();
    if(s.registered)return;if(!s.recordsInitialized)Fail("initialize actual render records before registration");
    try{s.scene.RegisterRenderRecords();s.registered=true;}
    catch(...){
        //An insertion can fail after the background record was appended.
        //Original00696AF4 safely ignores absent records and leaves holes for
        //the SAME pipeline to compact; do not retain a callback into this owner.
        s.scene.RemoveRenderRecords();throw;
    }
}
void GameProcessApplicationSceneEngine::RemoveRenderRecords(){auto& s=*state_;if(!s.registered)return;
    s.RequireActive();if(s.scenes.RenderScopeActive())Fail("finish SAME native queued Batch before removing scene callbacks");
    s.scene.RemoveRenderRecords();s.registered=false;
}
void GameProcessApplicationSceneEngine::Shutdown(){auto& s=*state_;if(!s.active)return;
    if(s.scenes.RenderScopeActive())Fail("finish actual sky/world End/Flush before service shutdown");
    RemoveRenderRecords();s.scene.Deactivate();s.worldRendering.Deactivate();s.active=false;
}
bool GameProcessApplicationSceneEngine::Active()const noexcept{return state_->active;}
bool GameProcessApplicationSceneEngine::RenderRecordsRegistered()const noexcept{return state_->registered;}
GameApplicationSceneServices& GameProcessApplicationSceneEngine::Scene()noexcept{return state_->scene;}
GameWorldRenderingServices& GameProcessApplicationSceneEngine::WorldRendering()noexcept{return state_->worldRendering;}
const NativeGameSceneAdditionalGeometryState& GameProcessApplicationSceneEngine::AdditionalGeometry()const noexcept{return state_->additional;}
void GameProcessApplicationSceneEngine::SynchronizeSkyIdentity(){auto& s=*state_;(void)s.World();s.world.SynchronizeSkyIdentity();}
void GameProcessApplicationSceneEngine::SetShaderTimeMicroseconds(std::int32_t micros){auto& s=*state_;s.RequireActive();
    //00664C4C ADD/ADC advances the SOLE signed64 shader clock; no assignment.
    sh::AdvanceShaderTime(s.materials.Functions(),micros);
}
void GameProcessApplicationSceneEngine::SetCameraFrustum(const NativeGameCamera& camera,
    float scaleX,float scaleY,float nearPlane,std::uint32_t flags){auto& s=*state_;s.RequireActive();
    if(&camera!=&s.portals.Services().state.camera)Fail("Portal camera must be the same canonical game camera");
    SetGamePortalCameraFrustum(&camera.view,&camera.position,scaleX,scaleY,nearPlane,flags);
}
void GameProcessApplicationSceneEngine::UpdateEnvironment(void* value,const NativeGameCamera& camera){auto& s=*state_;auto& world=s.World();
    if(!value||value!=world.state.environment||!s.environment.Active()||value!=&s.environment.Native()||
        &camera!=&s.cubemap.state.camera)Fail("UpdateEnvironment requires the same live native0x5C/controller/camera");
    //006A5880 copies XYZ and itself applies the original Y=0 policy.
    const streaming::Position observer{camera.position.x,camera.position.y,camera.position.z};
    s.environment.MoveObserver(observer);
}
void GameProcessApplicationSceneEngine::UpdateSceneController(void* value){auto& s=*state_;auto& world=s.World();
    if(!value||value!=world.state.sceneController||!s.controller.BackendBound()||value!=&s.controller.Native())
        Fail("UpdateSceneController requires the same complete original0x34/DBLD backend");
    s.controller.Update();s.world.SynchronizeSkyIdentity();
}
void GameProcessApplicationSceneEngine::AdvanceDiagnosticEnvironment(void* value,float deltaTime){
    AdvanceNativeGameSceneDiagnosticEnvironment(state_->Diagnostic(value),nullptr,deltaTime);
}
void GameProcessApplicationSceneEngine::DrawDiagnosticEnvironment(void* value,std::int32_t stage){
    DrawNativeGameSceneDiagnosticEnvironment(state_->Diagnostic(value),nullptr,stage);
}
void GameProcessApplicationSceneEngine::EnableHdrShader(std::int32_t name,std::uint32_t enabled){auto& s=*state_;s.RequireActive();
    //Native0042EDA6/EE1A ignores the setter's return; preserve that behavior.
    (void)sh::SetShaderGlobalInteger(s.materials.Materials().globals,name,static_cast<std::int32_t>(enabled));
}
void GameProcessApplicationSceneEngine::DrawSceneAdditionalGeometry(){auto& s=*state_;s.RequireActive();
    DrawNativeGameSceneAdditionalGeometryPrefix(s.additional);
}
}
