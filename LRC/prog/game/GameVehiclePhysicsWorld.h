#pragma once

#include "GameVehiclePhysicsControls.h"
#include "GameVehicleFactoryParameters.h"

namespace lrc::game {

struct NativePhysicalIntegerBounds {
    std::int32_t minimum[3], maximum[3];
};
struct NativePhysicalRenderRecord {
    NativeScoreVehicle* vehicle;
    float renderValue; //00476914/0047697c read the second word before dispatch
};
// Required references to the original world globals. Tables with unresolved
// registration semantics retain their addresses in the field names.
struct NativePhysicalWorldState {
    std::int32_t& stepCounter; //00931220
    NativeScoreAllocator*& spatialAllocator; //00931224, allocates0x2c roots
    ScoreNativeTable<NativeScoreVehicle*>& stepVehicles; //00931250..5c
    ScoreNativeTable<NativeScoreVehicle*>& vehicles931260; //00931260..6c
    NativePhysicalIntegerBounds& spatialBounds; //00931270..84
    std::uint32_t& spatialUpdates; //00931288
    std::uint8_t& boundsPending; //0093128c
    ScoreNativeTable<NativePhysicalRenderRecord>& vehicles931290; //00931290..9c,stride08
    std::int32_t& currentVehicleIndex; //009312b0
    std::uint32_t (&stepCounters)[3]; //009312b4/b8/bc
    std::uint8_t& flag9312fc; //009312fc
    std::uint8_t& stepSuppressed; //00931308
    ScoreNativeTable<NativeScoreVehicle*>& vehicles93130c; //0093130c..18
    float& previousDeltaTime; //0092a750
    float& distanceCoefficient; //0092a75c
    std::int32_t& substepCount; //0092a76c
    std::int32_t& stepInterval; //0092a770
};
class GameVehiclePhysicsWorld {
public:
    GameVehiclePhysicsWorld(NativePhysicalWorldState, NativePhysicalSpatialState&,
        NativePhysicalClasses&, NativeScoreVector& cameraPosition) noexcept;
    ~GameVehiclePhysicsWorld();
    void Activate();
    void Deactivate() noexcept;
    static GameVehiclePhysicsWorld& Required();
    NativePhysicalWorldState state;
    NativePhysicalSpatialState& spatial;
    NativePhysicalClasses& classes;
    NativeScoreVector& cameraPosition; //same009799c0..c8 as GameCubemap
};

void __stdcall StepPhysicalWorld(float deltaTime); //00474448,RET04; ECX is not read
void __fastcall StepPhysicalVehicle(NativeScoreVehicle* unusedVehicle, void*,
    float deltaTime); //ABI adapter used by the original Dynamics caller
void __fastcall RecomputePhysicalVehicle(NativeScoreVehicle*); //0048796c
void PlaceSleepingPhysicalObject(NativeScoreVehicle*);
void __fastcall InsertPhysicalVehicleInSpatialTree(NativeScoreVehicle*); //00472968
void __fastcall SetPhysicalVehicleFlag800(NativeScoreVehicle*); //0047281c
void __fastcall PlacePhysicalVehicle(NativeScoreVehicle*, void*,
    const NativeScoreVector*); //00472388,RET04
std::uint8_t __fastcall PhysicalVehiclesOverlap(NativeScoreVehicle*,
    NativeScoreVehicle*); //0047586c,RET0

}
static_assert(sizeof(lrc::game::NativePhysicalIntegerBounds) == 0x18);
static_assert(sizeof(lrc::game::NativePhysicalRenderRecord) == 0x08);
static_assert(offsetof(lrc::game::NativePhysicalRenderRecord, renderValue) == 0x04);
