#include "GameVehiclePhysicsWorld.h"
#include "GameRendererRoutines.h"
#include "ScoreReplayServices.h"
#include "integration/GameFoundationBridge.h"
#include "GamePhysicalSpatialTree.h"
#include "GamePhysicalCapsuleMath.h"
#include <climits>
#include <new>
#include <stdexcept>
#include "GameVehiclePhysicalStorage.h"
#include "GameVehiclePhysicalFrame.h"
#include "ScoreAffineTransform.h"
#include <algorithm>
#include <float.h>

namespace { lrc::game::GameVehiclePhysicsWorld* activeWorld; }

namespace lrc::game {
GameVehiclePhysicsWorld::GameVehiclePhysicsWorld(NativePhysicalWorldState native,
    NativePhysicalSpatialState& spatialState, NativePhysicalClasses& restClasses,
    NativeScoreVector& camera) noexcept
    : state(native), spatial(spatialState), classes(restClasses), cameraPosition(camera) {}
GameVehiclePhysicsWorld::~GameVehiclePhysicsWorld() { Deactivate(); }
void GameVehiclePhysicsWorld::Activate() {
    if (activeWorld && activeWorld != this)
        throw std::logic_error("The native physical world is already active");
    activeWorld = this;
}
void GameVehiclePhysicsWorld::Deactivate() noexcept {
    if (activeWorld == this) activeWorld = nullptr;
}
GameVehiclePhysicsWorld& GameVehiclePhysicsWorld::Required() {
    if (!activeWorld) throw std::logic_error("The native physical world is not bound");
    return *activeWorld;
}
namespace {
using VehicleList = ScoreNativeTable<NativeScoreVehicle*>;
using VehicleAction = void (__thiscall*)(NativeScoreVehicle*);
using SolveContacts = std::uint8_t (__thiscall*)(NativeScoreVehicle*, int);
using OwnerAdvance = void (__thiscall*)(NativeScoreModifierOwner*, float);
using OwnerCanPark = std::uint8_t (__thiscall*)(NativeScoreModifierOwner*);

constexpr unsigned sleeping = 1, predicting = 2, fixedBody = 0x800;
constexpr unsigned inStep = 0x02000000, tooFar = 0x04000000, settling = 0x08000000;
constexpr unsigned playerBody = 0x10000001;

NativePhysicalObjectStorage& physicalObject(NativeScoreVehicle* vehicle) {
    return *reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
}

void eraseLastVehicle(VehicleList& vehicles, NativeScoreVehicle* vehicle) {
    for (int i = vehicles.count - 1; i >= 0; --i) {
        if (vehicles.entries[i] != vehicle) continue;
        vehicles.erase(i);
        return;
    }
}

void rescaleMotion(VehicleList& active, double ratio) {
    // The point solver represents velocity as a displacement over the last step.
    auto rescale = [ratio](float current, float previous) {
        return float(current + ratio * (double(previous) - current));
    };
    for (int i = 0; i < active.count; ++i) {
        auto* vehicle = active.entries[i];
        for (int j = 0; j < vehicle->bodyCount; ++j) {
            auto& point = vehicle->bodies[j];
            auto& p = point.previous;
            p = {rescale(point.position.x, p.x), rescale(point.position.y, p.y), rescale(point.position.z, p.z)};
        }
    }
}

void wakeOverlaps(VehicleList& vehicles) {
    for (int i = 0; i < vehicles.count; ++i)
        if (auto* v = vehicles.entries[i]) v->flags250 &= ~inStep;
    for (int i = 0; i < vehicles.count; ++i) {
        auto* v = vehicles.entries[i];
        if (!v || (v->flags250 & playerBody) != playerBody) continue;
        for (int j = 0; j < vehicles.count; ++j) {
            auto* other = vehicles.entries[j];
            if (other && v != other && (other->flags250 & fixedBody) && PhysicalVehiclesOverlap(v, other)) {
                v->methods->activate(v);
                break;
            }
        }
    }
}

void collectStepVehicles(GameVehiclePhysicsWorld& world) {
    auto& state = world.state;
    auto& active = world.spatial.activeVehicles;
    state.stepVehicles.count = 0;
    for (int i = 0; i < active.count; ++i) {
        auto* v = active.entries[i];
        if (!v) continue;
        state.currentVehicleIndex = reinterpret_cast<std::int32_t>(v);
        auto& body = physicalObject(v);
        if (body.flags & fixedBody) {
            body.flags = (body.flags | inStep) & ~tooFar;
            state.stepVehicles.append(v);
            continue;
        }
        NativeScoreTransform pose;
        v->methods->writeTransform(v, &pose);
        const double x = double(pose.columns[9]) - world.cameraPosition.x;
        const double y = double(pose.columns[10]) - world.cameraPosition.y;
        const double z = double(pose.columns[11]) - world.cameraPosition.z;
        const double distance = x*x + y*y + z*z;
        if (distance > body.activeDistanceSquared) {
            body.flags |= tooFar;
            continue;
        }
        // Keep the current mode in the two-unit hysteresis band.
        const double nearLimit = state.distanceCoefficient;
        const double farLimit = nearLimit + 2;
        if (!state.flag9312fc && distance < nearLimit*nearLimit) body.collisionMask = 1;
        else if ((state.flag9312fc || distance > farLimit*farLimit) && (body.availableCollisionMasks & 2)) body.collisionMask = 2;
        state.stepVehicles.append(v);
        body.flags = (body.flags & ~tooFar) | inStep;
        reinterpret_cast<VehicleAction>(v->methods->unknown14[1])(v);
    }
}

void predict(VehicleList& step, bool begin) {
    for (int i = 0; i < step.count; ++i) {
        auto* v = step.entries[i];
        if (!v || (v->flags250 & fixedBody)) continue;
        reinterpret_cast<VehicleAction>(v->methods->unknown24[begin ? 0 : 2])(v);
        if (begin) step.entries[i]->flags250 |= predicting;
        else step.entries[i]->flags250 &= ~predicting;
    }
}

void solveStep(GameVehiclePhysicsWorld& world) {
    auto& list = world.state.stepVehicles;
    auto& counts = world.state.stepCounters;
    bool converged = false;
    for (int pass = 0; pass < world.spatial.physicalMode; ++pass) {
        if (converged) ++counts[1];
        predict(list, true);
        if (!converged) {
            ++counts[0];
            converged = true;
            for (int i = 0; i < list.count; ++i) {
                auto* v = list.entries[i];
                if (v && !reinterpret_cast<SolveContacts>(v->methods->unknown24[1])(v, i))
                    converged = false;
            }
        }
        predict(list, false);
    }
    counts[2] += list.count;
}

double speedSquared(const NativeScoreVector& v) {
    return double(v.x)*v.x + double(v.y)*v.y + double(v.z)*v.z;
}

void settleVehicle(GameVehiclePhysicsWorld& world, NativeScoreVehicle* v) {
    auto& body = physicalObject(v);
    const auto& limits = world.classes.entries[body.field264];
    if (speedSquared(body.velocity) >= limits.linearSpeedSquaredThreshold ||
        speedSquared(body.angularVelocity) >= limits.angularSpeedSquaredThreshold) {
        body.resetField260 = 0;
        body.flags &= ~settling;
        return;
    }
    if (!(body.flags & settling)) {
        body.flags |= settling;
        body.resetField260 = 0;
        return;
    }
    if (int(++body.resetField260) <= limits.settlingSteps) return;
    body.resetField260 = 0;
    RecomputePhysicalVehicle(v);
}

void finishStep(GameVehiclePhysicsWorld& world) {
    auto& state = world.state;
    for (int i = state.stepVehicles.count - 1; i >= 0; --i) {
        auto* v = state.stepVehicles.entries[i];
        if (!v || (v->flags250 & fixedBody)) continue;
        state.currentVehicleIndex = reinterpret_cast<std::int32_t>(v);
        v->methods->refreshPose(v);
        settleVehicle(world, v);
    }
    for (int i = state.vehicles931260.count - 1; i >= 0; --i) {
        auto* v = state.vehicles931260.entries[i];
        if (v && (v->flags250 & (fixedBody | sleeping))) {
            state.currentVehicleIndex = reinterpret_cast<std::int32_t>(v);
            reinterpret_cast<VehicleAction>(v->methods->unknown14[2])(v);
        }
    }
}

using vehicle_math::invalidBounds;
using vehicle_math::intersects;

void updateBounds(NativeScoreVehicle* v, bool force = false) {
    auto& body = physicalObject(v);
    if (force || (body.flags & fixedBody)) {
        body.minimum = {FLT_MAX, FLT_MAX, FLT_MAX};
        body.maximum = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
    } else if (!invalidBounds(body.minimum, body.maximum)) return;
    NativeScoreTransform pose;
    v->methods->writeTransform(v, &pose);
    auto& lo = body.minimum;
    auto& hi = body.maximum;
    for (int i = 0; i < body.segments.count; ++i) {
        const auto& segment = body.segments.entries[i];
        if (invalidBounds(segment.minimum, segment.maximum)) continue;
        for (int corner = 0; corner < 8; ++corner) {
            const auto p = TransformLocalPoint(pose, {
                (corner & 4 ? segment.maximum : segment.minimum).x,
                (corner & 2 ? segment.maximum : segment.minimum).y,
                (corner & 1 ? segment.maximum : segment.minimum).z});
            lo.x = (std::min)(lo.x, p.x);
            lo.y = (std::min)(lo.y, p.y);
            lo.z = (std::min)(lo.z, p.z);
            hi.x = (std::max)(hi.x, p.x);
            hi.y = (std::max)(hi.y, p.y);
            hi.z = (std::max)(hi.z, p.z);
        }
    }
}

void reportWorldError(int line, const char* message) {
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/car\\physobj.cpp", line);
    diagnostics.FatalWithShutdown(message);
}

template<class T>
T* allocateNode(NativeScoreAllocator* memory) {
    void* data = memory->methods->allocate(memory, sizeof(T));
    if (!data) {
        reportWorldError(0x125, "no mem");
        throw std::bad_alloc();
    }
    return ::new(data) T{};
}

VehicleList& ensureLeaf(GameVehiclePhysicsWorld& world, int x, int y, int z) {
    auto& spatial = world.spatial;
    auto& cells = spatial.cells;
    auto* memory = world.state.spatialAllocator;
    auto* root = vehicle_math::findRoot(spatial, x, y, z);
    const int mask = spatial.span - 1;
    if (!root) {
        int i = 0;
        while (i < cells.count && cells.entries[i]) ++i;
        if (i == cells.count) cells.append(nullptr);
        root = allocateNode<NativePhysicalSpatialRoot>(memory);
        root->coordinates[0] = x & ~mask;
        root->coordinates[1] = y & ~mask;
        root->coordinates[2] = z & ~mask;
        cells.entries[i] = root;
    }

    auto* branch = &root->branch;
    x &= mask;
    y &= mask;
    z &= mask;
    for (int bit = (1 << spatial.depth) >> 1; bit > 1; bit >>= 1) {
        auto& next = branch->children[vehicle_math::childIndex(x, y, z, bit)].branch;
        if (!next) next = allocateNode<NativePhysicalSpatialBranch>(memory);
        branch = next;
    }
    auto& leaf = branch->children[vehicle_math::childIndex(x, y, z, 1)].leaf;
    if (!leaf) {
        leaf = allocateNode<VehicleList>(memory);
        // Nodes belong to the spatial arena. The growable array has a separate owner.
        leaf->initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    }
    return *leaf;
}

void includeCell(NativePhysicalWorldState& state, int x, int y, int z) {
    auto& bounds = state.spatialBounds;
    const int point[] = {x, y, z};
    for (int axis = 0; axis < 3; ++axis) {
        if (state.boundsPending || point[axis] < bounds.minimum[axis]) bounds.minimum[axis] = point[axis];
        if (state.boundsPending || point[axis] > bounds.maximum[axis]) bounds.maximum[axis] = point[axis];
    }
    state.boundsPending = 0;
}

void clearVehicleSlots(NativePhysicalWorldState& state, NativeScoreVehicle* v) {
    for (int j = 0; j < state.stepVehicles.count; ++j) {
        if (state.stepVehicles.entries[j] == v) { state.stepVehicles.entries[j] = nullptr; break; }
    }
    auto& render = state.vehicles931290;
    for (int j = 0; j < render.count; ++j) {
        if (render.entries[j].vehicle == v) { render.entries[j].vehicle = nullptr; break; }
    }
}

void removeFallenVehicles(GameVehiclePhysicsWorld& world) {
    auto& state = world.state;
    auto& active = world.spatial.activeVehicles;
    for (int i = 0; i < state.stepVehicles.count; ++i) {
        auto* v = state.stepVehicles.entries[i];
        if (!v || std::uint8_t(v->methods->command(v, playerBody)) || (v->flags250 & fixedBody)) continue;
        NativeScoreVector position = v->position;
        if (ScoreReplayServices::Required().PlaybackEnabled()) ReplayVehicleRoadPosition(&position, v, v->replayParameter);
        if (position.y >= -500) continue;
        if (ScoreReplayServices::Required().PlaybackEnabled()) ReplayVehicleRoadPosition(&position, v, v->replayParameter);
        eraseLastVehicle(state.vehicles931260, v);
        v->methods->command(v, playerBody);
        const auto previous = active.count;
        eraseLastVehicle(active, v);
        if (active.count == previous) RemovePhysicalVehicleFromSpatialTree(v);
        auto& vehicles = state.vehicles93130c;
        for (int j = 0; j < vehicles.count; ++j) {
            if (vehicles.entries[j] == v) { vehicles.erase(j); break; }
        }
        clearVehicleSlots(state, v);
    }
}
}

void __stdcall StepPhysicalWorld(float dt) {
    auto& world = GameVehiclePhysicsWorld::Required();
    auto& state = world.state;
    auto& spatial = world.spatial;
    if (state.stepSuppressed || ++state.stepCounter < state.stepInterval) return;
    if (dt == 0) {
        reportWorldError(3116, "dt=0");
    }
    constexpr unsigned exceptions = 0x8001f;
    _clearfp();
    const unsigned saved = _controlfp(0, 0);
    _controlfp(3, exceptions);
    if (state.previousDeltaTime != dt) {
        rescaleMotion(spatial.activeVehicles, double(dt) / state.previousDeltaTime);
        state.previousDeltaTime = dt;
    }
    wakeOverlaps(state.vehicles93130c);
    state.stepCounter = 0;
    const int steps = state.substepCount;
    const double interval = double(dt) / steps;
    spatial.timestep = float(interval);
    spatial.timestepSquared = float(interval * interval);
    for (int step = 0; step < steps; ++step) {
        collectStepVehicles(world);
        solveStep(world);
        finishStep(world);
    }
    for (int i = 0; i < state.vehicles93130c.count; ++i) {
        auto* v = state.vehicles93130c.entries[i];
        if (auto* owner = v->collisionOwner)
            reinterpret_cast<OwnerAdvance>(owner->methods->unknown00[2])(owner, state.previousDeltaTime);
        updateBounds(v);
    }
    removeFallenVehicles(world);
    _statusfp();
    _controlfp(saved & exceptions, exceptions);
    auto& queued = spatial.queuedVehicles;
    const NativeScoreVector parking{1000, 100000, 1000};
    for (int i = 0; i < queued.count; ++i) {
        if (auto* v = queued.entries[i]) {
            PlacePhysicalVehicle(v, nullptr, &parking);
            queued.entries[i] = nullptr;
        }
    }
    queued.count = 0;
}
void __fastcall StepPhysicalVehicle(NativeScoreVehicle*, void*, float deltaTime) {
    StepPhysicalWorld(deltaTime);
}
void __fastcall RecomputePhysicalVehicle(NativeScoreVehicle* v) {
    auto& world = GameVehiclePhysicsWorld::Required();
    auto& body = physicalObject(v);
    if (body.flags & (fixedBody | sleeping)) return;
    auto* owner = body.collisionOwner;
    if (owner && reinterpret_cast<OwnerCanPark>(owner->methods->unknown10[6])(owner)) {
        SetPhysicalVehicleFlag800(v);
        return;
    }
    if (body.flags & 0x2000) return;
    eraseLastVehicle(world.spatial.activeVehicles, v);
    InsertPhysicalVehicleInSpatialTree(v);
    body.flags = (body.flags | sleeping) & ~settling;
    body.velocity = body.angularVelocity = {};
    body.resetField260 = 0;
    for (int i = body.bodies.count - 1; i >= 0; --i)
        body.bodies.entries[i].previous = body.bodies.entries[i].position;
    reinterpret_cast<VehicleAction>(v->methods->unknown24[0])(v);
    body.flags |= predicting;
}

void __fastcall InsertPhysicalVehicleInSpatialTree(NativeScoreVehicle* v) {
    auto& world = GameVehiclePhysicsWorld::Required();
    auto& body = physicalObject(v);
    updateBounds(v, true);
    ++world.state.spatialUpdates;

    // Include a margin of one cell around the projected box.
    const auto cell = [&](double value, int margin) {
        const double index = std::floor(value / world.spatial.cellSize) + margin;
        // An empty shape stores +/-FLT_MAX. The native integer conversion
        // puts both limits in the sentinel cell in this case.
        return index >= INT_MIN && index <= INT_MAX ? int(index) : INT_MIN;
    };
    auto& lo = body.spatialMinimum;
    auto& hi = body.spatialMaximum;
    lo[0] = cell(body.minimum.x, -1);
    lo[1] = cell(body.minimum.y, -1);
    lo[2] = cell(body.minimum.z, -1);
    hi[0] = cell(body.maximum.x, 1);
    hi[1] = cell(body.maximum.y, 1);
    hi[2] = cell(body.maximum.z, 1);
    for (int x = lo[0]; x <= hi[0]; ++x)
        for (int y = lo[1]; y <= hi[1]; ++y)
            for (int z = lo[2]; z <= hi[2]; ++z) {
                if (ensureLeaf(world, x, y, z).append(v) < 0) throw std::bad_alloc();
                includeCell(world.state, x, y, z);
            }
}

// Inactive placements still take part in collision queries. Their first
// contact can wake them without inheriting motion from the previous pose.
void PlaceSleepingPhysicalObject(NativeScoreVehicle* v) {
    auto& object = physicalObject(v);
    InsertPhysicalVehicleInSpatialTree(v);
    PreparePhysicalSegments(&object);
    object.flags = (object.flags | sleeping | predicting) & ~settling;
    object.velocity = object.angularVelocity = {};
    object.resetField260 = 0;
    for (int i = 0; i < object.bodies.count; ++i)
        object.bodies.entries[i].previous = object.bodies.entries[i].position;
    v->methods->refreshPose(v);
    updateBounds(v, true);
}

void __fastcall SetPhysicalVehicleFlag800(NativeScoreVehicle* v) {
    auto& active = GameVehiclePhysicsWorld::Required().spatial.activeVehicles;
    if (v->flags250 & fixedBody) return;
    if (v->flags250 & sleeping) v->methods->activate(v);
    eraseLastVehicle(active, v);
    active.append(v);
    v->flags250 |= fixedBody;
}

void __fastcall PlacePhysicalVehicle(NativeScoreVehicle* v, void*, const NativeScoreVector* position) {
    auto& world = GameVehiclePhysicsWorld::Required();
    auto& body = physicalObject(v);
    // The parking pose uses X, Z, Y axes in that order.
    const NativeScoreTransform pose{{1,0,0, 0,0,1, 0,1,0, position->x,position->y,position->z}};
    v->methods->activate(v);
    for (int i = 0; i < v->bodyCount; ++i) {
        auto& point = v->bodies[i];
        point.previous = point.position = body.initialBodyPositions.entries[i];
    }
    v->methods->applyTransform(v, &pose);
    NativeScoreTransform current;
    v->methods->writeTransform(v, &current);
    v->methods->refreshPose(v);
    for (int i = v->bodyCount - 1; i >= 0; --i) v->bodies[i].previous = v->bodies[i].position;
    v->methods->writeTransform(v, &current);
    body.velocity = body.angularVelocity = {};
    v->methods->refreshPose(v);
    if (std::uint8_t(v->methods->command(v, playerBody))) {
        SetPhysicalVehicleResetValue(v, nullptr, 0);
        SetPhysicalVehicleResetRates(v, nullptr, 1);
        for (int i = 0; i < v->wheelCount; ++i) v->wheels[i].replayValueD4 = 0;
        v->speedLimitWarning = 0;
    }
    body.flags |= 0x10000;
    RecomputePhysicalVehicle(v);
    auto& active = world.spatial.activeVehicles;
    const int count = active.count;
    eraseLastVehicle(active, v);
    if (count == active.count) RemovePhysicalVehicleFromSpatialTree(v);
    clearVehicleSlots(world.state, v);
}

std::uint8_t __fastcall PhysicalVehiclesOverlap(NativeScoreVehicle* first, NativeScoreVehicle* second) {
    GameVehiclePhysicsWorld::Required();
    NativeScoreVector p, q;
    ModifierVehiclePosition(first, &p);
    ModifierVehiclePosition(second, &q);
    const double radius = double(first->boundingRadius) + second->boundingRadius;
    if (first->boundingRadius < 0 || second->boundingRadius < 0 ||
        radius * radius <= (vehicle_math::Vector(p) - q).squared()) return 0;
    const auto& a = physicalObject(first);
    const auto& b = physicalObject(second);
    if (!intersects(a.minimum, a.maximum, b.minimum, b.maximum)) return 0;
    auto& left = *VehicleSelectedSegment(first);
    auto& right = *VehicleSelectedSegment(second);
    vehicle_math::updateCapsule(left.capsule, left.referenceTransform);
    vehicle_math::updateCapsule(right.capsule, right.referenceTransform);
    return vehicle_math::capsulesOverlap(left.capsule, right.capsule);
}
}
