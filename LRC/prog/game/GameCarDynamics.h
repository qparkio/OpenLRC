#pragma once
#include "GamePlayerCar.h"
#include "GameVehiclePhysicalStorage.h"
#include "ScoreReplayServices.h"

namespace lrc::foundation { class DataBlock; }
namespace lrc::game {

struct NativeDynamicsGearChange {
    std::int32_t from, to, sample;
};

// Contiguous storage00931a80..00931b5b. The test owner borrows the vehicle;
// snapshot and graph Tab headers are separately allocated native objects.
struct NativeCarDynamicsStorage {
    NativeScoreVehicle* vehicle; //+00
    std::uint32_t flags; //+04, low byte is the requested turning measurement
    float accumulatedY; //+08
    std::int32_t sampleCount, previousGear; //+0c/+10
    float turnAngle; //+14
    std::int32_t turnSteps, turnTrials; //+18/+1c
    std::uint32_t turnStarted; //+20, low-byte accesses are intentional
    float turnDirection[2]; //+24
    std::uint32_t unknown2c;
    float averageY; //+30
    NativeScoreVector direction; //+34
    float directionXZ[2]; //+40
    float roadLength; //+48
    NativeGarageDynamicData result; //+4c
    std::uint32_t accelerationReached; //+5c, native low-byte flag
    std::int32_t steps; //+60
    std::uint32_t unknown64;
    std::int32_t stage; //+68
    std::uint32_t unknown6c;
    NativeScoreVector from, to; //+70/+7c, configured by the native world owner
    std::uint32_t unknown88;
    std::uint32_t active; //+8c, native setter writes only the low byte
    ScoreNativeTable<NativeReplayBody>* snapshot; //+90
    ScoreNativeTable<float>* graphs[3]; //+94, RPM/speed/torque
    ScoreNativeTable<NativeDynamicsGearChange>* gearChanges; //+a0
    std::int32_t savedMode; //+a4
    std::uint32_t savedActiveDistance; //+a8, original vehicle+12c bits
    NativeScoreTransform savedTransform; //+ac
};

class GameCarDynamicsServices {
public:
    GameCarDynamicsServices(NativeCarDynamicsStorage&, std::int32_t& physicalMode);
    ~GameCarDynamicsServices();
    void Activate();
    void Deactivate() noexcept;
    static GameCarDynamicsServices& Required();
    NativeCarDynamicsStorage& state;
    std::int32_t& physicalMode; //0092a768, shared with the physical world
};

void WriteGarageDynamics(const NativeGarageDynamicData&, foundation::DataBlock&); //004cd49c
void ReadGarageDynamics(NativeGarageDynamicData&, const foundation::DataBlock&); //004cd4f4
std::uint8_t IsCarDynamicsActive(); //004cd54c
std::uint8_t __fastcall MeasureCarDynamics(NativeScoreVehicle*,
    NativeGarageDynamicData*, std::uint8_t measureTurns); //004cd554,RET04
void BeginNextDynamicsStage(); //004cd620
void __fastcall PlaceVehicleForDynamics(NativeScoreVehicle*); //004cd744
std::uint8_t MeasureDynamicsTurn(); //004cda34
void FinishDynamicsStage(); //004cddec
void StepCarDynamics(); //004cddfc
void __fastcall WriteDynamicsVehicleAngle(NativeScoreVehicle*,
    const float* directionXZ, float* angle); //004ce144,RET04
void __fastcall PrepareCarDynamics(NativeScoreVehicle*, std::uint8_t); //004ce28c
std::uint8_t UpdateCarDynamics(); //004ce6fc
void __fastcall FinishCarDynamics(NativeGarageDynamicData*); //004ce780
void AllocateDynamicsGraphs(); //004cea70
ScoreNativeTable<float>** GetDynamicsGraphs(); //004ceb9c, pointer to three native headers
ScoreNativeTable<NativeDynamicsGearChange>* GetDynamicsGearChanges(); //004ceba4
void ReleaseDynamicsGraphs(); //004cebac

static_assert(sizeof(NativeDynamicsGearChange) == 0x0c);
static_assert(sizeof(NativeCarDynamicsStorage) == 0xdc);
static_assert(offsetof(NativeCarDynamicsStorage, result) == 0x4c);
static_assert(offsetof(NativeCarDynamicsStorage, from) == 0x70);
static_assert(offsetof(NativeCarDynamicsStorage, active) == 0x8c);
static_assert(offsetof(NativeCarDynamicsStorage, snapshot) == 0x90);
static_assert(offsetof(NativeCarDynamicsStorage, savedTransform) == 0xac);
}
