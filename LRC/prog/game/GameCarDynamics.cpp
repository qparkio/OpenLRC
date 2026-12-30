#include "GameCarDynamics.h"
#include "GameVehiclePhysicsWorld.h"
#include "GamePhysicalVector.h"
#include <algorithm>
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_datablock.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
GameCarDynamicsServices* currentDynamics = nullptr;
constexpr int sampleLimit = 6000;
constexpr float sampleTime = 0.01f;
constexpr float turnSpeed = 16.666668f; // 60 km/h
constexpr float targetSpeed = 27.777779f; // 100 km/h
constexpr float quarterTurn = 1.57079637f;

template<class T> void releaseTable(ScoreNativeTable<T>*& table) {
    if (!table) return;
    table->release();
    GameFoundationBridge::Required().ReleaseAnyMemory(table);
    table = nullptr;
}

void setFlag(std::uint32_t& word, std::uint8_t value) {
    word = (word & 0xffffff00u) | value;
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
    vehicle.gearShiftRemaining = value;
}
void callPhysicalSlot2c(NativeScoreVehicle* vehicle) {
    using Function = void (__thiscall*)(NativeScoreVehicle*);
    Function function;
    std::memcpy(&function, reinterpret_cast<const unsigned char*>(vehicle->methods) + 0x2c, 4);
    function(vehicle);
}
void resetDynamicsVehicle(NativeScoreVehicle* vehicle) {
    auto& storage = *reinterpret_cast<NativePhysicalVehicleStorage*>(vehicle);
    clearDynamicsWheels(storage);
    resetDynamicsGearbox(storage, 0);
    SetPhysicalVehicleResetValue(vehicle, nullptr, 0);
    SetPhysicalVehicleResetRates(vehicle, nullptr, 1);
    callPhysicalSlot2c(vehicle);
    clearDynamicsWheels(storage);
    resetDynamicsGearbox(storage, 0);
}

void prepareRoad(NativeCarDynamicsStorage& state) {
    const Vector road = Vector(state.to) - state.from;
    const auto direction = road.unit();
    state.roadLength = float(road.length());
    state.direction = direction.store();
    const auto ground = Vector{direction.x, 0, direction.z}.unit();
    state.directionXZ[0] = float(ground.x);
    state.directionXZ[1] = float(ground.z);
    state.accumulatedY = 0;
}

double headingError(const NativeScoreTransform& pose, const float* target) {
    const auto front = vehicle_math::axis(pose, 2);
    const auto facing = Vector{front.x, 0, front.z}.unit();
    return std::atan2(facing.z * target[0] - facing.x * target[1],
                      facing.x * target[0] + facing.z * target[1]);
}

void accelerate(NativeScoreVehicle* vehicle) {
    SetPhysicalVehicleResetValue(vehicle, nullptr, 1);
    SetPhysicalVehicleResetRates(vehicle, nullptr, 0);
    SetPhysicalVehicleTurn(vehicle, nullptr, 0);
    StepPhysicalVehicle(vehicle, nullptr, sampleTime);
}

// Move both time samples together to preserve the measured velocity.
void moveBody(NativeScoreVehicle* vehicle, Vector offset) {
    for (int i = 0; i < vehicle->bodyCount; ++i) {
        auto& body = vehicle->bodies[i];
        body.position = (Vector(body.position) + offset).store();
        body.previous = (Vector(body.previous) + offset).store();
    }
}

void wrapRoad(const NativeCarDynamicsStorage& state, double height) {
    const Vector position = state.vehicle->position;
    const double progress = (position - state.from).dot(state.direction);
    if (progress > double(state.roadLength) - 10)
        moveBody(state.vehicle, Vector{state.from.x, height, state.from.z} - position);
}
}

GameCarDynamicsServices::GameCarDynamicsServices(NativeCarDynamicsStorage& native,
    std::int32_t& mode) : state(native), physicalMode(mode) {}
GameCarDynamicsServices::~GameCarDynamicsServices() { Deactivate(); }
void GameCarDynamicsServices::Activate() {
    if (currentDynamics && currentDynamics != this)
        throw std::logic_error("GameCarDynamicsServices already active");
    currentDynamics = this;
}
void GameCarDynamicsServices::Deactivate() noexcept {
    if (currentDynamics == this) currentDynamics = nullptr;
}
GameCarDynamicsServices& GameCarDynamicsServices::Required() {
    if (!currentDynamics) throw std::logic_error("GameCarDynamicsServices not active");
    return *currentDynamics;
}
void WriteGarageDynamics(const NativeGarageDynamicData& data, foundation::DataBlock& block) {
    block.SetReal("vel", data.velocity * 3.6f);
    block.SetReal("acc", data.acceleration);
    block.SetReal("ctrl", data.control);
    block.SetReal("mass", data.mass);
}
void ReadGarageDynamics(NativeGarageDynamicData& data, const foundation::DataBlock& block) {
    data.velocity = block.GetReal("vel", 0.0f) / 3.6f;
    data.acceleration = block.GetReal("acc", 0.0f);
    data.control = block.GetReal("ctrl", 0.0f);
    data.mass = block.GetReal("mass", 0.0f);
}
void __fastcall PrepareCarDynamics(NativeScoreVehicle* vehicle, std::uint8_t measureTurns) {
    auto& services = GameCarDynamicsServices::Required();
    auto& state = services.state;
    std::memset(&state, 0, 0x6c); //original 27 word stores; road/graphs retain their contents
    setFlag(state.active, 1);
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
    resetDynamicsVehicle(vehicle);
    state.result.mass = physical->base.mass;
    std::memcpy(&state.savedActiveDistance, &physical->base.activeDistanceSquared, 4);
    state.result.acceleration = 999.0f;
    physical->base.activeDistanceSquared = 1.0e9f;
    prepareRoad(state);
    state.sampleCount = state.previousGear = 0;
    state.vehicle = vehicle;
    setFlag(state.flags, measureTurns);
}
void AllocateDynamicsGraphs() {
    auto& state = GameCarDynamicsServices::Required().state;
    for (std::int32_t index = 0; index < 3; ++index) {
        auto* graph = allocateDynamicsTable<float>();
        state.graphs[index] = graph;
        resizeDynamicsTable(*graph, sampleLimit);
    }
    state.gearChanges = allocateDynamicsTable<NativeDynamicsGearChange>();
}

std::uint8_t IsCarDynamicsActive() {
    return std::uint8_t(GameCarDynamicsServices::Required().state.active);
}

std::uint8_t __fastcall MeasureCarDynamics(NativeScoreVehicle* vehicle,
    NativeGarageDynamicData* output, std::uint8_t measureTurns) {
    PrepareCarDynamics(vehicle, measureTurns);
    while (!UpdateCarDynamics()) {}
    FinishCarDynamics(output);
    return 1;
}

void BeginNextDynamicsStage() {
    auto& state = GameCarDynamicsServices::Required().state;
    state.turnSpeed = 0;
    state.turnSteps = state.turnTrials = state.turnStarted = 0;
    PlaceVehicleForDynamics(state.vehicle);
    resetDynamicsVehicle(state.vehicle);
}

void __fastcall PlaceVehicleForDynamics(NativeScoreVehicle* vehicle) {
    const auto& state = GameCarDynamicsServices::Required().state;
    const double dx = double(state.to.x) - state.from.x;
    const double dz = double(state.to.z) - state.from.z;
    // A vertical test road uses the original unrotated, reflected X axis.
    const double yaw = dx == 0 ? 0 : quarterTurn - std::atan2(dz, dx);
    const float s = float(std::sin(yaw)), c = float(std::cos(yaw));
    const NativeScoreTransform pose{{-c,0,s, 0,1,0, s,0,c, state.from.x,0.7f,state.from.z}};
    const NativeScoreVector stopped{};
    SetPhysicalVehicleTransform(vehicle, nullptr, &pose, &stopped);
    vehicle->methods->activate(vehicle);
}

std::uint8_t MeasureDynamicsTurn() {
    auto& state = GameCarDynamicsServices::Required().state;
    auto* vehicle = state.vehicle;
    if (state.turnSpeed < turnSpeed) {
        accelerate(vehicle);
        state.turnSpeed = float(Vector(vehicle->velocity).length());
        wrapRoad(state, state.averageY);
    } else {
        if (!std::uint8_t(state.turnStarted)) {
            setFlag(state.turnStarted, 1);
            const double c = std::cos(double(quarterTurn)), s = std::sin(double(quarterTurn));
            state.turnDirection[0] = float(state.directionXZ[0] * c - state.directionXZ[1] * s);
            state.turnDirection[1] = float(state.directionXZ[0] * s + state.directionXZ[1] * c);
            state.turnTrials = 0;
        }
        NativeScoreTransform pose;
        vehicle->methods->writeTransform(vehicle, &pose);
        const double error = headingError(pose, state.turnDirection);
        if (std::abs(error) < 0.017453292f) return 1; // within one degree
        SetPhysicalVehicleResetValue(vehicle, nullptr,
            Vector(vehicle->velocity).length() < turnSpeed ? 1.0f : 0.0f);
        SetPhysicalVehicleTurn(vehicle, nullptr, float(error));
        StepPhysicalVehicle(vehicle, nullptr, sampleTime);
        if (++state.turnSteps % 8 != 0) {
            const Vector target{state.to.x, state.averageY, state.to.z};
            moveBody(vehicle, target - vehicle->position);
        }
    }
    if (++state.turnTrials <= 12000) return 0;
    state.turnSteps = 60000;
    return 1;
}

void FinishDynamicsStage() {
    auto& state = GameCarDynamicsServices::Required().state;
    state.result.control = float(state.turnSteps);
}

void StepCarDynamics() {
    auto& state = GameCarDynamicsServices::Required().state;
    const int sample = state.steps;
    auto* vehicle = state.vehicle;
    accelerate(vehicle);
    const auto& car = *reinterpret_cast<NativePhysicalVehicleStorage*>(vehicle);
    const float speed = float(Vector(vehicle->velocity).length());
    if (state.graphs[0]) {
        const float rpm = float(VehicleTransferValue(vehicle, nullptr, vehicle->transferNode) * car.replayMultiplier);
        state.graphs[2]->entries[sample] = speed;
        state.graphs[0]->entries[sample] = rpm;
        state.graphs[1]->entries[sample] = PhysicalVehicleTorque(vehicle, nullptr, rpm);
    }
    const auto gear = std::int32_t(car.gearboxRatioIndex);
    if (state.gearChanges && gear != state.previousGear) {
        state.gearChanges->append({state.previousGear, gear, sample});
        state.previousGear = gear;
    }

    float angle;
    WriteDynamicsVehicleAngle(vehicle, state.directionXZ, &angle);
    state.result.velocity = (std::max)(state.result.velocity, speed);
    if (speed > targetSpeed && !std::uint8_t(state.accelerationReached)) {
        state.result.acceleration = sample * sampleTime;
        setFlag(state.accelerationReached, 1);
    }
    ++state.sampleCount;
    const double height = double(state.accumulatedY) + vehicle->position.y;
    state.accumulatedY = float(height);
    wrapRoad(state, height / state.sampleCount);
}

void __fastcall WriteDynamicsVehicleAngle(NativeScoreVehicle* vehicle,
    const float* directionXZ, float* angle) {
    NativeScoreTransform pose;
    vehicle->methods->writeTransform(vehicle, &pose);
    const double yaw = headingError(pose, directionXZ);
    const Vector origin = vehicle_math::axis(pose, 3);
    const float correction = float(yaw);
    for (int i = 0; i < vehicle->bodyCount; ++i) {
        auto& body = vehicle->bodies[i];
        const Vector relative = Vector(body.position) - origin;
        body.previous.x = float(body.previous.x - correction * relative.z);
        body.previous.z = float(body.previous.z + correction * relative.x);
    }
    *angle = correction;
}

std::uint8_t UpdateCarDynamics() {
    auto& state = GameCarDynamicsServices::Required().state;
    if (state.steps < sampleLimit) {
        StepCarDynamics();
        if (++state.steps != sampleLimit) return 0;
        state.averageY = state.accumulatedY / state.sampleCount;
        if (!std::uint8_t(state.flags)) return 1;
    } else {
        if (state.stage == 3) return 1;
        if (!MeasureDynamicsTurn()) return 0;
        FinishDynamicsStage();
        if (++state.stage >= 3) return 1;
    }
    BeginNextDynamicsStage();
    return 0;
}

void __fastcall FinishCarDynamics(NativeGarageDynamicData* output) {
    auto& services = GameCarDynamicsServices::Required();
    auto& state = services.state;
    auto* vehicle = state.vehicle;
    resetDynamicsVehicle(vehicle);
    SetPhysicalVehicleResetValue(vehicle, nullptr, 0);
    SetPhysicalVehicleResetRates(vehicle, nullptr, 1);
    auto& car = *reinterpret_cast<NativePhysicalVehicleStorage*>(vehicle);
    car.turning.steeringAngle = 0;
    for (int i = 0; i < vehicle->wheelCount; ++i) vehicle->wheels[i].replayValueCC = 0;
    vehicle->methods->refreshWheelState(vehicle);
    callPhysicalSlot2c(vehicle);
    const NativeScoreVector stopped{};
    SetPhysicalVehicleTransform(vehicle, nullptr, &state.savedTransform, &stopped);
    vehicle->methods->refreshPose(vehicle);
    RecomputePhysicalVehicle(vehicle);
    if (vehicle->bodyCount)
        std::copy_n(state.snapshot->entries, vehicle->bodyCount, vehicle->bodies);
    releaseTable(state.snapshot);
    vehicle->methods->writeTransform(vehicle, &state.savedTransform);
    std::memcpy(&car.base.activeDistanceSquared, &state.savedActiveDistance, sizeof(float));
    services.physicalMode = state.savedMode;
    setFlag(state.active, 0);
    *output = state.result;
}

ScoreNativeTable<float>** GetDynamicsGraphs() {
    return GameCarDynamicsServices::Required().state.graphs;
}

ScoreNativeTable<NativeDynamicsGearChange>* GetDynamicsGearChanges() {
    return GameCarDynamicsServices::Required().state.gearChanges;
}

void ReleaseDynamicsGraphs() {
    auto& state = GameCarDynamicsServices::Required().state;
    for (auto& table : state.graphs) releaseTable(table);
    releaseTable(state.gearChanges);
}
}
