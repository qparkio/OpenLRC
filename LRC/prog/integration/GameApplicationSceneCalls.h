#pragma once
#include "game/ScoreGameplayNative.h"
#include "GameAmbientVideoMaterials.h"
#include "GameDynamicActors.h"
#include "GameSceneDiagnostics.h"
#include "game/GameParticles.h"
#include "game/GameDemoPlayback.h"

namespace lrc::game {
void AdvanceGameSparkTrails(float); //00418c50
void PrepareGameSparkTrails(float); //00418d40
void DrawGameSparkTrails(); //00419364
void __stdcall AdvanceSceneActors(float); //00426a98
void __fastcall PrepareSceneActors(std::int32_t); //00426ad8
void DrawSceneActorsOpaque(); //00426b20
void DrawSceneActorsTransparent(); //00426bc4
struct TrafficPedestrian;
struct MovingTrafficActor;
void __fastcall AdvanceTrafficPedestrian(TrafficPedestrian*, void*, float);
void __fastcall AdvanceMovingTrafficActor(MovingTrafficActor*, void*, float);
void __stdcall AdvanceGameSceneResources(float); //0040442c,RET04
void __fastcall PrepareGameSceneResources(std::int32_t); //004058ec,ECXmilliseconds
void DrawGameSceneResourcesOpaque(); //00405984
void DrawGameSceneResourcesTransparent(); //00405a30
void UpdateGameSceneTextures(); //0042a74c
void AdvanceGameSceneTextures(float); //0042a5b0
void DrawGameLighting2D(); //0042320c, projector.cpp LightGrid2D owner009306a0
void AdvanceGamePhysicalVehicle(NativeScoreVehicle*, float); //004780e8
void AdvanceGamePhysicalImpactEffects(NativeVehicleImpactEffects*, float); //00461f98
void ApplyGameReplayVehicleState(NativeScoreVehicle*); //004a44e8
void PrepareGamePhysicalVehicles(std::int32_t); //00476460
void DrawGamePhysicalVehiclesOpaque(); //00476914
void DrawGamePhysicalVehiclesTransparent(); //0047697c
void PrepareGamePhysicalWheelEffects(); //004cc910
void DrawGamePhysicalWheelEffects(); //004ccbdc
void __fastcall DrawGamePhysicalEnvironment(std::uint32_t); //004aaf94, ECX=0
void* ActiveGameSceneContext(); //0049d140, same native scene owner
NativeScoreVector* __fastcall ReplayVehicleVelocity(NativeScoreVector*, NativeScoreVehicle*); //0050d2bc
}
