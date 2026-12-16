#include "GameCarDynamics.h"
#include "GameVehiclePhysicsControls.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_datablock.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
// These bodies belong to the vehicle lifecycle owner. All stack arguments
// retain their original thiscall slots; transfer speed uses ScoreReplayServices.
void __fastcall StepPhysicalVehicle(NativeScoreVehicle*, void*, float); //00474448
void __fastcall SetPhysicalVehicleTransform(NativeScoreVehicle*, void*,
    const NativeScoreTransform*, const NativeScoreVector*); //004864e8,RET08
void __fastcall RecomputePhysicalVehicle(NativeScoreVehicle*); //0048796c
float __fastcall PhysicalVehicleTorque(NativeScoreVehicle*, void*, float); //0049cf54

namespace {
GameCarDynamicsServices* currentDynamics = nullptr;
NativeCarDynamicsStorage* dynamicsStorage = nullptr;
std::int32_t* dynamicsModeCell = nullptr;

std::int32_t __fastcall insertDynamicsArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at,
    std::int32_t added, std::int32_t stride, const void* items, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator,
        at, added, stride, items, growth);
}
void __fastcall deleteDynamicsTable(NativePhysicalRawTable* table, void*,
                                   std::uint32_t flags) { //00611e64
    if (table->entries) table->allocator->methods->release(table->allocator, table->entries);
    if (flags & 1u) GameFoundationBridge::Required().ReleaseAnyMemory(table);
}
template<class T> ScoreNativeTable<T>* allocateDynamicsTable() {
    auto* memory = lrc_score_host::temporaryAllocator;
    auto* result = static_cast<ScoreNativeTable<T>*>(memory->methods->allocate(memory, 0x10));
    if (result) result->initialize(lrc_score_host::defaultAllocator);
    return result;
}
template<class T> void resizeDynamicsTable(ScoreNativeTable<T>& table, std::int32_t count) {
    if (table.capacity >= count) { table.count = count; return; }
    auto* replacement = static_cast<T*>(table.allocator->methods->reallocate(
        table.allocator, table.entries, static_cast<std::uint32_t>(count) * sizeof(T)));
    const auto bytes = table.allocator->methods->blockSize(table.allocator, replacement);
    if (replacement) {
        table.count = count;
        table.capacity = bytes / sizeof(T);
        table.entries = replacement;
    }
}
void clearDynamicsWheels(NativePhysicalVehicleStorage& vehicle) {
    for (std::int32_t index = 0; index < vehicle.wheels.count; ++index) {
        auto* words = reinterpret_cast<unsigned char*>(vehicle.wheels.entries + index);
        const std::uint32_t zero = 0;
        std::memcpy(words + 0xd0, &zero, 4);
        std::memcpy(words + 0xd4, &zero, 4);
        std::memcpy(words, &zero, 4);
    }
}
void resetDynamicsGearbox(NativePhysicalVehicleStorage& vehicle, float value) {
    vehicle.gearboxRatioIndex = 0;
    std::memcpy(&vehicle.replayMultiplier, vehicle.working.entries, 4);
    std::memcpy(&vehicle.gearboxSwitchState, &value, 4);
}
void callPhysicalSlot2c(NativeScoreVehicle* vehicle) {
    using Function = void (__thiscall*)(NativeScoreVehicle*);
    Function function;
    std::memcpy(&function, reinterpret_cast<const unsigned char*>(vehicle->methods) + 0x2c, 4);
    function(vehicle);
}
float dynamicsVelocityScale(float velocity, bool reading) {
    const std::uint32_t readScale = 0x40666666u; //008fb968
    const std::uint32_t writeScale = 0x40666666u; //008fb960
    float result;
    if (reading) {
        __asm {
            fld velocity
            fdiv dword ptr [readScale]
            fstp result
        }
    } else {
        __asm {
            fld velocity
            fmul dword ptr [writeScale]
            fstp result
        }
    }
    return result;
}
#include "GameCarDynamicsRoadMath.inc"
}

GameCarDynamicsServices::GameCarDynamicsServices(NativeCarDynamicsStorage& native,
    std::int32_t& mode) : state(native), physicalMode(mode) {}
GameCarDynamicsServices::~GameCarDynamicsServices() { Deactivate(); }
void GameCarDynamicsServices::Activate() {
    if (currentDynamics && currentDynamics != this)
        throw std::logic_error("GameCarDynamicsServices already active");
    currentDynamics = this;
    dynamicsStorage = &state;
    dynamicsModeCell = &physicalMode;
}
void GameCarDynamicsServices::Deactivate() noexcept {
    if (currentDynamics == this) {
        currentDynamics = nullptr; dynamicsStorage = nullptr; dynamicsModeCell = nullptr;
    }
}
GameCarDynamicsServices& GameCarDynamicsServices::Required() {
    if (!currentDynamics) throw std::logic_error("GameCarDynamicsServices not active");
    return *currentDynamics;
}
void WriteGarageDynamics(const NativeGarageDynamicData& data, foundation::DataBlock& block) {
    block.SetReal("vel", dynamicsVelocityScale(data.velocity, false));
    block.SetReal("acc", data.acceleration);
    block.SetReal("ctrl", data.control);
    block.SetReal("mass", data.mass);
}
void ReadGarageDynamics(NativeGarageDynamicData& data, const foundation::DataBlock& block) {
    data.velocity = dynamicsVelocityScale(block.GetReal("vel", 0.0f), true);
    data.acceleration = block.GetReal("acc", 0.0f);
    data.control = block.GetReal("ctrl", 0.0f);
    data.mass = block.GetReal("mass", 0.0f);
}
void __fastcall PrepareCarDynamics(NativeScoreVehicle* vehicle, std::uint8_t measureTurns) {
    auto& services = GameCarDynamicsServices::Required();
    auto& state = services.state;
    std::memset(&state, 0, 0x6c); //original 27 word stores; road/graphs retain their contents
    reinterpret_cast<unsigned char*>(&state.active)[0] = 1;
    state.savedMode = services.physicalMode;
    services.physicalMode = 3;
    auto* physical = reinterpret_cast<NativePhysicalVehicleStorage*>(vehicle);
    auto* snapshot = allocateDynamicsTable<NativeReplayBody>();
    resizeDynamicsTable(*snapshot, physical->base.bodies.count);
    for (std::int32_t index = 0; index < physical->base.bodies.count; ++index)
        std::memcpy(snapshot->entries + index, physical->base.bodies.entries + index, 0x40);
    state.snapshot = snapshot;
    vehicle->methods->writeTransform(vehicle, &state.savedTransform);
    PlaceVehicleForDynamics(vehicle);
    clearDynamicsWheels(*physical);
    resetDynamicsGearbox(*physical, 0.0f);
    SetPhysicalVehicleResetValue(vehicle, nullptr, 0.0f);
    SetPhysicalVehicleResetRates(vehicle, nullptr, 1.0f);
    callPhysicalSlot2c(vehicle);
    state.accumulatedY = 0.0f;
    clearDynamicsWheels(*physical);
    physical->gearboxRatioIndex = 0;
    state.result.mass = physical->base.mass;
    std::memcpy(&physical->replayMultiplier, physical->working.entries, 4);
    std::memcpy(&state.savedActiveDistance, &physical->base.activeDistanceSquared, 4);
    physical->gearboxSwitchState = 0;
    reinterpret_cast<unsigned char*>(&state.accelerationReached)[0] = 0;
    state.result.velocity = 0.0f;
    const std::uint32_t initialAcceleration = 0x4479c000u;
    std::memcpy(&state.result.acceleration, &initialAcceleration, 4);
    state.result.control = 0.0f;
    const std::uint32_t activeDistance = 0x4e6e6b28u;
    std::memcpy(&physical->base.activeDistanceSquared, &activeDistance, 4);
    prepareDynamicsRoadMath();
    state.sampleCount = state.previousGear = 0;
    state.vehicle = vehicle;
    reinterpret_cast<unsigned char*>(&state.flags)[0] = measureTurns;
}
void AllocateDynamicsGraphs() {
    auto& state = GameCarDynamicsServices::Required().state;
    for (std::int32_t index = 0; index < 3; ++index) {
        auto* graph = allocateDynamicsTable<float>();
        state.graphs[index] = graph;
        resizeDynamicsTable(*graph, 6000);
    }
    state.gearChanges = allocateDynamicsTable<NativeDynamicsGearChange>();
}

#include "GameCarDynamicsMath.inc"
}
