#include "OrdinaryReplayPose.h"

#include "game/GamePhysicalContact.h"
#include "game/GamePhysicalCapsuleMath.h"
#include "game/GameVehicleGroundClone.h"
#include "game/GameVehiclePhysicalCollision.h"
#include "game/GameVehiclePhysicalFrame.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/GameVehiclePhysicsWorld.h"
#include "game/GameVehicleSceneServices.h"
#include "game/ReplaySampling.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameReplayLua.h"

#include <algorithm>
#include <cfloat>
#include <stdexcept>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Point = NativeScoreVector;
using Vehicle = NativeScoreVehicle;

const NativePhysicalMaterial* replayMaterial(int index) {
    if (index < 0) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\prog/engine/core\\physmat.cpp", 0x200);
        diagnostics.FatalWithShutdown("invalid phys-material: %d", index);
    }
    return GameVehiclePhysicalRuntime::Required().materialViews.Material(index);
}

NativePhysicalObjectStorage& physical(Vehicle* car) {
    return *reinterpret_cast<NativePhysicalObjectStorage*>(car);
}

struct ReplayStep {
    NativeReplayStorage& storage;
    const ScoreNativeTable<Vehicle*>& vehicles;
    int frame;
    float blend;
    bool paused;
    float dt;

    bool present(int key) const {
        if (key < 0 || key >= storage.vehicleSampleCount) return false;
        const auto* samples = reinterpret_cast<const NativeReplaySample*>(storage.vehicleWriter->data);
        const int offset = frame * storage.vehicleSampleCount + key;
        return (samples[offset].flags & 1) || (frame + 1 < storage.frameCount &&
            (samples[offset + storage.vehicleSampleCount].flags & 1));
    }

    bool active(Vehicle* car) const {
        return ReplayEligible(car) && present(ReplayKeyIndex(storage, car, car->replayParameter));
    }

    // Recording stores one initial pose per eligible vehicle, in key order.
    // Vehicles excluded from the recording may still be in the scene registry.
    const NativeReplayInitialPose* pose(Vehicle* car) const {
        int index = -1;
        Vehicle* last = nullptr;
        for (int i = 0; i < storage.keys.count; ++i) {
            Vehicle* current = storage.keys.entries[i].vehicle;
            if (current != last) {
                ++index;
                last = current;
            }
            if (current == car) {
                return storage.initialPoses.entries && index >= 0 && index < storage.initialPoses.count
                    ? &storage.initialPoses.entries[index] : nullptr;
            }
        }
        return nullptr;
    }

    Vector velocity(Vehicle* car) const {
        if (!frame || paused) return {};
        auto& replay = ScoreReplayServices::Required();
        const auto current = replay.SampleFromStorage(&storage, frame, car, car->replayParameter)->velocity;
        const auto previous = replay.SampleFromStorage(&storage, frame - 1, car, car->replayParameter)->velocity;
        return Vector(previous) * (1.0 - blend) + Vector(current) * blend;
    }

    Vector gravity() const { return {0, double(dt) * (-9.8f * double(dt)) / 2, 0}; }

    void prepare(Vehicle* car) const {
        auto& obj = physical(car);
        auto& cache = obj.ground->base;
        cache.methods->reset(&cache);
        NativeScoreBoundingBox bounds{{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
        const auto displacement = (velocity(car) * dt + gravity()).store();
        for (int i = 0; i < car->segmentCount; ++i) {
            auto& part = car->segments[i];
            NativeScoreTransform transform;
            ReplayPhysicalVehicleTransform(car, i, &transform);
            transform.columns[9] += displacement.x;
            transform.columns[10] += displacement.y;
            transform.columns[11] += displacement.z;
            part.referenceTransform = transform;
            IncludePhysicalSegment(bounds, part, transform);
            TransformPhysicalSegment(&part, nullptr, &transform, 0xff);
        }
        GatherPhysicalGround(obj.ground, &bounds);
        if (std::uint8_t(car->methods->command(car, 0x10000001))) {
            const auto& wheels = reinterpret_cast<NativePhysicalVehicleStorage*>(car)->wheels;
            for (int i = 0; i < wheels.count; ++i) contact::wheelContact(obj, i, nullptr, nullptr);
        }
    }

    // Replay stores local centers and inverse tensors. The capture has no
    // angular momentum sample. Use the same linear prediction for both poses.
    contact::ContactState state(Vehicle* car, const NativeReplayInitialPose& initial,
            Point speed, float inverseMass, Point* groundVelocity = nullptr) const {
        const auto& matrix = VehicleSelectedSegment(car)->referenceTransform;
        const auto p = initial.position;
        const Vector center = vehicle_math::axis(matrix, 0) * p.x + vehicle_math::axis(matrix, 3) +
            vehicle_math::axis(matrix, 1) * p.y + vehicle_math::axis(matrix, 2) * p.z;
        const Vector previous = center - Vector(speed) * dt - gravity();
        contact::ContactState result{};
        result.center = center.store();
        result.previous = previous.store();
        result.inertia.columns[0] = result.inertia.columns[4] = result.inertia.columns[8] = 1;
        std::copy_n(initial.matrix, 9, result.inverse.columns);
        result.inverseMass = inverseMass;
        if (groundVelocity) {
            // The ground response consumes the live X coordinate. The other
            // two coordinates have already passed through the stored center.
            *groundVelocity = (-(Vector{center.x, result.center.y, result.center.z} - previous)).store();
        }
        return result;
    }

    void groundContact(const NativeReplayKey& key) const {
        auto* car = key.vehicle;
        if (!car || car->segmentCount <= 0 || key.parameter >= unsigned(car->segmentCount) ||
            car->replayParameter >= unsigned(car->segmentCount)) return;
        const auto speed = velocity(car).store();
        auto& part = car->segments[key.parameter];
        auto& obj = physical(car);
        contact::Contact hit;
        int ground = -1, material = -1;
        std::uint32_t node = ~0u;
        if (!ContactSegmentGround(&part, nullptr, &hit.first, &hit.second, &hit.normal,
                                  &obj, &ground, &material, &node)) return;
        if (part.wheelIndex >= 0 && !replayMaterial(ground)->invisibleClipping &&
            contact::wheelContact(obj, part.wheelIndex, &hit.first, &hit.second)) return;
        const auto* initial = pose(car);
        if (!initial) return;
        Point relative;
        const auto body = state(car, *initial, speed, part.inverseWeight, &relative);
        const contact::ContactMass mass(body, hit);
        contact::respondToGround(obj, key.parameter, dt, hit, body, mass, relative, ground, material);
    }

    void pairContacts(Vehicle* car, Point speed, Vehicle* other) const {
        const auto& a = physical(car).ground->base;
        const auto& b = physical(other).ground->base;
        // Playback skips overlapping ground caches here, unlike the live solver.
        if (vehicle_math::intersects(a.minimum, a.maximum, b.minimum, b.maximum)) return;
        const auto otherSpeed = velocity(other).store();
        const auto* first = pose(car);
        const auto* second = pose(other);
        if (!first || !second) return;
        for (int i = 0; i < car->segmentCount; ++i) {
            for (int j = 0; j < other->segmentCount; ++j) {
                auto& part = car->segments[i];
                auto& otherPart = other->segments[j];
                contact::Contact hit;
                if (!ContactSegments(&part, nullptr, &otherPart, other, &hit.first, &hit.second,
                                     &hit.normal, car, &hit.own, &hit.other)) continue;
                const auto own = state(car, *first, speed, part.inverseWeight);
                const auto opponent = state(other, *second, otherSpeed, otherPart.inverseWeight);
                const contact::ContactMass mass(own, opponent, hit, false);
                const auto relative = (opponent.motionAt(hit.second) - own.motionAt(hit.first)).store();
                contact::respondToPair(physical(car), i, physical(other), j, dt, hit, own, mass, relative);
            }
        }
    }

    void apply() const {
        for (int i = 0; i < vehicles.count; ++i) {
            auto* car = vehicles.entries[i];
            if (active(car)) prepare(car);
        }
        for (int i = 0; i < storage.vehicleSampleCount; ++i)
            if (present(i)) groundContact(storage.keys.entries[i]);
        for (int i = 0; i < vehicles.count; ++i) {
            auto* car = vehicles.entries[i];
            if (!active(car)) continue;
            const auto speed = velocity(car).store();
            for (int j = i + 1; j < vehicles.count; ++j) {
                auto* other = vehicles.entries[j];
                if (active(other)) pairContacts(car, speed, other);
            }
        }
    }
};
} // namespace

void ApplyOrdinaryReplayPose(NativeReplaySceneActivation& scene, float dt) {
    const auto& replay=ScoreReplayServices::Required().NativeState();
    const auto& lua=GameReplayLuaServices::Required().state;
    const auto& vehicles=GameVehiclePhysicsWorld::Required().state.vehicles93130c;
    const auto* base=reinterpret_cast<const std::uint8_t*>(&scene);
    if (&vehicles!=&replay.vehicles ||
        reinterpret_cast<const std::uint8_t*>(&replay.currentFrame)!=base+0x28 ||
        reinterpret_cast<const std::uint8_t*>(&replay.interpolation)!=base+0x34) {
        throw std::logic_error("Replay pose requires canonical scene and vehicle owners");
    }
    auto* storage=replay.storage;
    if (!storage || !storage->keys.entries || !storage->vehicleWriter || !storage->vehicleWriter->data ||
        storage->vehicleWriter->length < 0 || storage->vehicleSampleCount <= 0 ||
        storage->vehicleSampleCount!=storage->keys.count ||
        replay.currentFrame < 0 || replay.currentFrame >= storage->frameCount) {
        throw std::logic_error("Replay pose requires an indexed recorded frame");
    }
    const auto frameBytes=static_cast<std::uint64_t>(storage->vehicleSampleCount)*sizeof(NativeReplaySample);
    if (static_cast<std::uint64_t>(storage->frameCount) >
        static_cast<std::uint64_t>(storage->vehicleWriter->length)/frameBytes) {
        throw std::logic_error("Replay pose recording has incomplete vehicle samples");
    }
    ReplayStep{*storage, vehicles, replay.currentFrame, replay.interpolation, lua.paused != 0, dt}.apply();
}
} // namespace lrc::game
