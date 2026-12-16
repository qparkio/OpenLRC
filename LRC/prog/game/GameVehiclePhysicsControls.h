#pragma once

#include "ScoreGameplayNative.h"

struct NativePhysicalSpatialBranch;
union NativePhysicalSpatialLink {
    NativePhysicalSpatialBranch* branch;
    ScoreNativeTable<NativeScoreVehicle*>* leaf;
};
struct NativePhysicalSpatialBranch {
    NativePhysicalSpatialLink children[8]; //x + 2*y + 4*z; level determines the pointer type
};
struct NativePhysicalSpatialRoot {
    NativePhysicalSpatialBranch branch;
    std::int32_t coordinates[3]; //+20/+24/+28, cell coordinates before the span mask
};

namespace lrc::game {

// Borrowed native spatial storage. The world owner supplies the actual tables;
// these references never create a second octree or initialize its cells.
struct NativePhysicalSpatialState {
    ScoreNativeTable<NativePhysicalSpatialRoot*>& cells; //00931228..34
    std::int32_t& depth; //00931238
    std::int32_t& span; //0093123c
    ScoreNativeTable<NativeScoreVehicle*>& activeVehicles; //00931240..4c
    ScoreNativeTable<NativeScoreVehicle*>& queuedVehicles; //009312a0..ac
    float& cellSize; //0092a74c
    float& timestep; //0092a764, the same cell used by NativeVehicleFactoryState
    std::int32_t& physicalMode; //0092a768, the same cell used by GameCarDynamicsServices
    float& timestepSquared; //00931300, world step stores (dt/substepCount)^2
};
class GameVehiclePhysicsControls {
public:
    explicit GameVehiclePhysicsControls(NativePhysicalSpatialState& nativeState)
        : state(nativeState) {}
    ~GameVehiclePhysicsControls();
    void Activate();
    void Deactivate() noexcept;
    static GameVehiclePhysicsControls& Required();
    NativePhysicalSpatialState& state;
};

void __fastcall SetPhysicalVehicleResetValue(NativeScoreVehicle*, void*, float); //00492c24,RET04
void __fastcall SetPhysicalVehicleTurn(NativeScoreVehicle*, void*, float); //00492c8c,RET04
void __fastcall SetPhysicalVehicleFlag300(NativeScoreVehicle*, void*, float unusedValue,
    std::uint8_t); //00492d58,RET08; observed field name until its semantics are established
void __fastcall SetPhysicalVehicleResetRates(NativeScoreVehicle*, void*, float); //004a2074,RET04
void __fastcall SetPhysicalVehicleResetRate(NativeScoreVehicle*, void*, std::int32_t,
    float); //004a20d4,RET08; only negative indices are rejected by the original
void __fastcall QueuePhysicalVehicleUpdate(NativeScoreVehicle*); //00487288,plainRET
void __fastcall ActivatePhysicalVehicle(NativeScoreVehicle*); //00487390,vehicle slot+7c
void __fastcall RemovePhysicalVehicleFromSpatialTree(NativeScoreVehicle*); //00473d80,plainRET
ScoreNativeTable<NativeScoreVehicle*>* __fastcall FindPhysicalSpatialLeaf(
    NativePhysicalSpatialBranch*,void*,std::int32_t x,std::int32_t y,
    std::int32_t z,std::int32_t span); //0047418c,RET10; borrowed leaf, no allocation
void __fastcall WakePhysicalVehiclesInRadius(const NativeScoreVector*, void*, float); //00487618,RET04
NativeScoreBoundingBox* __fastcall PhysicalVehicleSegmentBounds(NativeScoreVehicle*); //004720b8,RET0
void __fastcall RefreshPhysicalVehicleWheelState(NativeScoreVehicle*); //0049feb0,RET0
float __fastcall PhysicalVehicleTorque(NativeScoreVehicle*, void*, float rpm); //0049cf54,RET04/liveST0
float __fastcall PhysicalVehicleSpeed(NativeScoreVehicle*); //00487be0,RET00/liveST0,vehicle slot+88
void __fastcall SetPhysicalVehicleTransform(NativeScoreVehicle*, void*,
    const NativeScoreTransform*, const NativeScoreVector*); //004864e8,RET08
void BindPhysicalVehicleControlMethods(NativeScoreVehicleMethods&); //source slots+7c/+88/+8c/+b8

}

static_assert(sizeof(NativePhysicalSpatialLink) == 4);
static_assert(sizeof(NativePhysicalSpatialBranch) == 0x20);
static_assert(sizeof(NativePhysicalSpatialRoot) == 0x2c);
static_assert(offsetof(NativePhysicalSpatialRoot, coordinates) == 0x20);
