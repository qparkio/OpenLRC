#pragma once
#include "game/ScoreGameplayNative.h"
#include "game/GameVehicleFactory.h"
#include "game/ScoreGameplayContext.h"
#include "recovery/foundation_ini.h"
#include "GameTrackCamera.h"
#include "game/GameParticles.h"

namespace lrc::game {
struct PhysicalPlacement {
    const char* configuration;
    bool active, traceClip, grenade;
    float minimumImpulse, firstMinimumImpulse, touchRadius;
    NativeScoreVector velocity{};
};
NativeScoreVehicle* PlaceSimplePhysicalObject(const char* resource, const NativeScoreTransform& matrix,
    const char* instanceName, bool forceActive, const PhysicalPlacement* placement = nullptr);
void __fastcall SetSceneVehicleTransform00486438(NativeScoreVehicle*, void*, const NativeScoreTransform*);
void SetSceneVehicleMotion(NativeScoreVehicle&, const NativeScoreVector&, float step);
void __fastcall InitializeGamePostFX(foundation::IniReader&); //0042a128,actual PostFX owner
void __fastcall ConfigureSceneTextures0042a490(foundation::IniReader&);
void ApplyGameReflectionParameters(); //0042a480,shared GamePlayerParameters publication0092a624
void ReleaseSceneTextures0042a6fc();
void __fastcall LoadSceneLighting00423fd0(const char*);
void __fastcall ConfigureCarDynamicsTrack004cec48(foundation::IniReader&);
void ReleaseGamePostFX(); //00427ca8,actual PostFX owner
std::int32_t __fastcall ConfigureVehiclePlacements005048a4(NativeVehiclePlacementRegistry*, void*, foundation::IniReader*);
void __fastcall LoadScenePhysicalPoints0046edd8(const foundation::IniSection&);
void __fastcall ConfigurePhysicalNitroNode00466bf4(foundation::IniReader&);
void ReleasePhysicalNitroNode00465348();
void __fastcall InitializeScenePhysics004aa5ac(const foundation::IniSection&);
void __fastcall ConfigureSceneDamage0046a43c(const foundation::IniSection&);
void ResetGameRaceTimes(); //004dab08,same GameCarPlayerState raceElapsed/bestLap
void __fastcall InitializeSceneWheelEffects004cce54(const char* filename);
void ReleaseSceneWheelEffects004cc518();
void __fastcall ConfigureSceneEffects0042c734(foundation::IniReader&);
void ReleaseConfiguredSceneEffects0042c8c4();
void __fastcall ConfigurePhysicalEffects00465910(foundation::IniReader&);
void ReleasePhysicalEffects0046530c();
std::uint32_t __fastcall SceneProgressScreenLog00435e50(std::uint32_t, gui::ScreenLogEntry*);
void ReleaseLiveGamePlayerVehicles(); //004db390,does not remove player records
void ClearGamePhysicalRoad00469f70();
void ClearGamePhysicalPoints0046ed40();
void ClearGamePhysicalCameras004b5858();
void InitializeGameVehicleProjector(); //00421bb8,parent projector owner
void ReleaseGameVehicleProjector(); //00420b08,same owner
}
