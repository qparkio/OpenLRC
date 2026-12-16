#pragma once
#include "GameApplicationScene.h"
#include "GameWorldRendering.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessShaderMaterials;
class GameProcessCityScenes;
class GameProcessApplicationWorldEngine;
class GameProcessPortalVisibility;
class GameProcessSceneController;
class GameProcessStreamingEnvironment;
class GameProcessVehicleLighting;

//Borrowed native prefixes ONLY. This component never constructs a diagnostic
//environment, invents its method table, or overlays a semantic Engine object.
struct NativeGameSceneDiagnosticObject;
struct NativeGameSceneDiagnosticObjectMethods {
    std::uintptr_t original00To14[6];
    void (__thiscall* advance)(NativeGameSceneDiagnosticObject*,float); //+18
    void (__thiscall* draw)(NativeGameSceneDiagnosticObject*,std::int32_t); //+1c
};
struct NativeGameSceneDiagnosticObject {
    const NativeGameSceneDiagnosticObjectMethods* methods;
};
struct NativeGameSceneDiagnosticEnvironment {
    const void* actualMethods; //+00,not called by these two original endpoints
    ScoreNativeTable<NativeGameSceneDiagnosticObject*> objects; //+04
};
void __fastcall AdvanceNativeGameSceneDiagnosticEnvironment(
    NativeGameSceneDiagnosticEnvironment*,void*,float); //006a86bc,RET4
void __fastcall DrawNativeGameSceneDiagnosticEnvironment(
    NativeGameSceneDiagnosticEnvironment*,void*,std::int32_t); //006a8680,RET4

struct NativeGameSceneAdditionalGeometryState {
    std::int32_t& lensFlareCount; //009a156c,actual Tab009a1568+04
    void*& lensFlareRenderer; //009a1578,actual native batch renderer
};
//Exact006A6A34 zero-count/null-renderer early exit. The populated native
//LensFlares pass still requires00722284/007220A4/0072215C/0072281C/
//007221C8/00722C40 and its genuine dynamic shader buffers. No success for
//that missing path is supplied; it fails BEFORE changing driver/buffer state.
void DrawNativeGameSceneAdditionalGeometryPrefix(
    const NativeGameSceneAdditionalGeometryState&);

//Composition of the existing0042E950/0042EC00/0042EEE4/0042F114 game bodies
//and the genuine sky body0042E6DC. ONE CityScenes map, World Registry, live
//streaming configuration, Portal camera and Batch are borrowed. No World,
//physics, driver, texture, shader, camera or resource owner is created here.
//This bridge does not assert complete game-frame/race readiness: the separate
//GameApplicationSceneStubs and populated LensFlares dependencies remain.
class GameProcessApplicationSceneEngine final:public GameApplicationSceneEngine {
public:
    GameProcessApplicationSceneEngine(GameProcessFoundation&,
        GameProcessShaderMaterials&,GameProcessCityScenes&,
        GameProcessApplicationWorldEngine&,GameProcessPortalVisibility&,
        GameProcessSceneController&,GameProcessStreamingEnvironment&,
        GameCubemapServices&,ScoreReplayServices&,GameProcessVehicleLighting&,
        GameRenderBatchServices&,NativeGameApplicationSceneState,
        NativeScoreVector& skyPosition,NativeGameSceneAdditionalGeometryState);
    ~GameProcessApplicationSceneEngine();
    GameProcessApplicationSceneEngine(const GameProcessApplicationSceneEngine&)=delete;
    GameProcessApplicationSceneEngine& operator=(const GameProcessApplicationSceneEngine&)=delete;

    void Activate(); //bindings only; no scalar reset/World-ready publication
    void ValidateBorrowedOwners()const;
    void InitializeRenderRecords(); //actual004360BC render slices,once
    void RegisterRenderRecords(); //actual0042F371..8A after real World bindings
    void RemoveRenderRecords(); //actual0043137C slices; retain registry capacity
    void Shutdown(); //remove both records BEFORE service deactivation
    bool Active()const noexcept;
    bool RenderRecordsRegistered()const noexcept;
    GameApplicationSceneServices& Scene()noexcept;
    GameWorldRenderingServices& WorldRendering()noexcept;
    const NativeGameSceneAdditionalGeometryState& AdditionalGeometry()const noexcept;
    void SynchronizeSkyIdentity(); //explicit native0xDC->semantic sidecar

    void SetShaderTimeMicroseconds(std::int32_t)override; //Advance00664C4C
    void SetCameraFrustum(const NativeGameCamera&,float,float,float,std::uint32_t)override;
    void UpdateEnvironment(void*,const NativeGameCamera&)override;
    void UpdateSceneController(void*)override;
    void AdvanceDiagnosticEnvironment(void*,float)override;
    void DrawDiagnosticEnvironment(void*,std::int32_t)override;
    void EnableHdrShader(std::int32_t,std::uint32_t)override;
    void DrawSceneAdditionalGeometry()override;
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeGameSceneDiagnosticObjectMethods)==0x20);
static_assert(offsetof(NativeGameSceneDiagnosticObjectMethods,advance)==0x18);
static_assert(offsetof(NativeGameSceneDiagnosticObjectMethods,draw)==0x1c);
static_assert(offsetof(NativeGameSceneDiagnosticEnvironment,objects)==4);
static_assert(offsetof(NativeGameSceneDiagnosticEnvironment,objects)+
    offsetof(ScoreNativeTable<NativeGameSceneDiagnosticObject*>,count)==8);
static_assert(offsetof(NativeGameSceneDiagnosticEnvironment,objects)+
    offsetof(ScoreNativeTable<NativeGameSceneDiagnosticObject*>,entries)==0xc);
}
