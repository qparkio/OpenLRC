#include "GameVehiclePhysicalReset.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicalDamage.h"
#include "GameVehiclePhysicalCollision.h"
#include "GameVehiclePhysicsWorld.h"
#include "GameVehicleFactory.h"
#include "GameAISourceBindings.h"
#include "GameCarPlayerPaths.h"
#include "GameCarPlayer.h"
#include "ScoreContactModifiers.h"
#include "ScoreModifierNames.h"
#include "scoremods.h"
#include "integration/GameCameraSelection.h"
#include "GamePhysicalCapsuleMath.h"
#include <algorithm>
#include <cfloat>
#include <cmath>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Car = NativePhysicalCarStorage;
using Point = NativeScoreVector;
using Transform = NativeScoreTransform;

NativeScoreVehicle* asVehicle(Car& car) {
    return reinterpret_cast<NativeScoreVehicle*>(&car);
}

// A reset occupies a radius of five. Compare it with the path swept by
// each other vehicle over the next three seconds, including stationary cars.
bool clearForReset(Car& car, const Point& point) {
    const auto& vehicles = GameVehiclePhysicalRuntime::Required().world.state.vehicles93130c;
    const Vector extent{5, 5, 5};
    const auto lo = (Vector(point) - extent).store(), hi = (Vector(point) + extent).store();
    for (int i = 0; i < vehicles.count; ++i) {
        auto* v = vehicles.entries[i];
        if (!v || v == asVehicle(car)) continue;
        const Point predicted = (Vector(v->position) + Vector(v->velocity) * 3).store();
        const float radius = std::uint8_t(v->methods->command(v, 0x10000001)) ? 10 : v->boundingRadius;
        const auto& p = v->position;
        const Point minimum{(std::min)(p.x, predicted.x) - radius, (std::min)(p.y, predicted.y) - radius,
                            (std::min)(p.z, predicted.z) - radius};
        const Point maximum{(std::max)(p.x, predicted.x) + radius, (std::max)(p.y, predicted.y) + radius,
                            (std::max)(p.z, predicted.z) + radius};
        if (!vehicle_math::intersects(lo, hi, minimum, maximum)) continue;
        const Vector start = v->position;
        const Vector delta = Vector(predicted) - start;
        const double length = std::sqrt((std::max)(delta.squared(), double(1.e-10f)));
        const Vector axis = (delta / length).store();
        const float along = std::clamp(float((Vector(point) - start).dot(axis)), 0.0f, float(length));
        const Vector offset = axis * along;
        const Vector nearest = start + Vector{offset.x, float(offset.y), float(offset.z)};
        if ((nearest - point).length() < 5.0 + radius) return false;
    }
    return true;
}

void place(Car& car, const Point& position, const Point& direction) {
    const double yaw = direction.x == 0 ? 0 : 1.57079637f - std::atan2(double(direction.z), double(direction.x));
    const float s = float(std::sin(yaw)), c = float(std::cos(yaw));
    const Transform pose{{-c,0,s, 0,1,0, s,0,c, position.x,position.y,position.z}};
    auto* vehicle = asVehicle(car);
    vehicle->methods->activate(vehicle);
    const Point stopped{};
    SetPhysicalVehicleTransform(vehicle, nullptr, &pose, &stopped);
}

// Reject gaps and autoreset materials at all three sample points. The
// center sample determines the restored ride height if the area is free.
bool tryGround(Car& car, Point& position, Vector direction, int forbidden, float lift) {
    const Point down{0, -1, 0};
    float centerDistance = 0;
    for (int i = -1; i <= 1; ++i) {
        const Point origin = (Vector(position) + direction * (2 * i) + Vector{0, 3, 0}).store();
        float distance = 100;
        int material;
        if (!TracePhysicalGround(&origin, &down, &distance, &material) || material == forbidden) return false;
        if (i == 0) centerDistance = distance;
        direction = direction.store();
    }
    if (!clearForReset(car, position)) return false;
    position.y = float(double(lift) + position.y + car.base.height - centerDistance);
    return true;
}

void resetOnPath(Car& car) {
    const auto forbidden = GameVehiclePhysicalRuntime::Required().materialViews.FindMaterial("autoreset");
    Transform pose;
    auto* vehicle = asVehicle(car);
    vehicle->methods->writeTransform(vehicle, &pose);
    auto* owner = car.gameOwner;
    auto* path = owner->path;
    Point position = vehicle->position;
    Point direction = vehicle_math::axis(pose, 2).store();
    float previous = owner->pathParameter;
    for (int attempt = 0; attempt < 500; ++attempt) {
        const auto from = position;
        float distance;
        const auto hint = FindGameCarPathParameter(path, nullptr, &from, &position, &distance);
        WriteGameCarPathTangent(path, nullptr, &direction, hint, distance);
        const auto tangent = Vector(direction).unit();
        direction = tangent.store();
        if (tryGround(car, position, tangent, forbidden, 3.2f)) break;
        // Move at least two units in path coordinates before retrying,
        // even at a junction where the projection can stay on one point.
        for (int step = 0; step < 20; ++step) {
            position = (Vector(position) - direction).store();
            Point projected;
            FindGameCarPathParameter(path, nullptr, &position, &projected, &distance);
            if (std::abs(double(distance) - previous) >= 2) break;
        }
        previous = distance;
    }
    place(car, position, direction);
    Point projected;
    owner = car.gameOwner;
    owner->roadSegment = FindGameCarPathParameter(path, nullptr, &position, &projected, &owner->pathParameter);
}

void resetOnRoad(Car& car) {
    auto* vehicle = asVehicle(car);
    Transform pose;
    vehicle->methods->writeTransform(vehicle, &pose);
    Point direction = vehicle_math::axis(pose, 2).store();
    Point position = vehicle->position;
    auto* owner = car.gameOwner;
    int road = car.resetRoad;
    float parameter;
    if (road < 0) {
        road = owner->methods->roadId(owner);
        parameter = owner->methods->roadParameter(owner);
    } else parameter = car.resetRoadParameter;
    parameter -= 1;
    auto* registry = aiRoadRegistry();
    const auto& areas = registry->resetAreas;
    for (int i = 0; i < areas.count; ++i) {
        const auto& area = areas.entries[i];
        if (road == area.roadIndex && parameter > area.startParameter &&
            parameter < area.endParameter) parameter = area.flag0c ? area.endParameter : area.startParameter;
    }
    aiTrackLength(registry, nullptr, road);
    const int forbidden = GameVehiclePhysicalRuntime::Required().materialViews.FindMaterial("autoreset");
    for (int attempt = 0; attempt < 500; ++attempt) {
        if (!std::uint8_t(WriteGameRoadFrame(registry, nullptr, parameter, &position, &direction, road))) return;
        const auto tangent = Vector(direction).unit();
        direction = tangent.store();
        if (tryGround(car, position, tangent, forbidden, 3)) break;
        int nextRoad, nextParameter;
        if (tangent.squared() == 0) return;
        do {
            position = (Vector(position) - direction).store();
            nextRoad = FindGameCarPlayerNearestRoad(registry, nullptr, &position);
            nextParameter = int(aiRoadParameter(registry, nullptr, &position, nextRoad));
        } while (nextRoad == road && std::abs(double(nextParameter) - parameter) < 2);
        road = nextRoad;
        parameter = float(nextParameter);
    }
    place(car, position, direction);
    CarPlayerMethods(car.gameOwner).selectRoad(car.gameOwner, &position);
}

bool resetAtCheckpoint(Car& car) {
    auto* paths = CurrentGameCarPlayerPaths();
    if (!paths->checkpoints.count || paths->orderedCheckpoints) return false;
    Transform transform;
    auto* vehicle = asVehicle(car);
    vehicle->methods->writeTransform(vehicle, &transform);
    const auto origin = vehicle_math::axis(transform, 3).store();
    NativeScorePathSegment* nearest = nullptr;
    float best = FLT_MAX;
    Point position{};
    for (int i = 0; i < paths->paths.count; ++i) {
        auto* piece = paths->paths.entries[i];
        const float parameter = piece->closestParameter(&origin);
        Point p;
        piece->position(&p, parameter);
        const double distance = (Vector(p) - origin).squared();
        if (distance < best) {
            best = float(distance);
            nearest = piece;
            position = p;
        }
    }
    if (!nearest || !clearForReset(car, position)) return false;
    const float parameter = nearest->closestParameter(&position);
    Point direction;
    nearest->direction(&direction, parameter);
    place(car, position, direction);
    return true;
}

bool query(NativeScoreModifierOwner* owner, std::uint32_t id) {
    return std::uint8_t(owner->methods->query(owner, id)) != 0;
}
} // namespace

void __fastcall ResetPhysicalCar(NativeScoreVehicle* vehicle) {
    auto& car = *reinterpret_cast<Car*>(vehicle);
    auto* owner = car.gameOwner;
    if (!owner || query(owner, 0x70637274u) || car.base.base.flags & 0x10000) return;
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    if (query(owner, 0x434364ebu)) runtime.state.field009317f0 = runtime.state.field0092a780;
    vehicle->speedLimitWarning = 0;
    GameCarPlayerStorage(owner)->recalculateRoadPosition = 0;
    if (!owner->path) resetOnRoad(car);
    else if (!resetAtCheckpoint(car)) resetOnPath(car);

    auto& wheels = car.base.wheels;
    for (int i = 0; i < wheels.count; ++i) {
        auto& wheel = wheels.entries[i];
        wheel.driveImpulse = wheel.replayValueD4 = 0;
    }
    owner = car.gameOwner;
    if (query(owner, 0x434364ebu)) {
        auto* stage = CurrentGameCameraStage(&runtime.state.replayGate);
        if (stage && static_cast<void*>(stage->methods->queryController(stage)) == &car.controller)
            stage->methods->start(stage);
    }
    if (query(owner, 0x5a845c54u) && !query(owner, 0x70637274u)) {
        for (int i = 0; i < aiActivePlayerCount(); ++i) {
            auto* other = aiActivePlayer(i)->liveCar;
            if (!other || other == owner) continue;
            auto* mod = other->modifiers->find(lrc_score_names::knockout);
            if (mod) reinterpret_cast<ScoreKnockoutModifier*>(mod)->onVehicleReset(
                aiPlayerVehicle(owner->player, nullptr));
        }
    }
    if (owner->modifiers) owner->modifiers->resetModifiers();
    auto& replay = ScoreReplayServices::Required();
    const auto index = replay.VehicleIndex(vehicle);
    replay.Emit(0x20747372, &index, sizeof(index));
    vehicle->methods->activate(vehicle);
    PreparePhysicalCollision(vehicle);
    owner = car.gameOwner;
    if (owner && !owner->scorePaused && GameCarPlayerServices::Required().state.raceElapsed > 0)
        owner->resetRequested = 0;
    if (car.resetting) {
        RepairPhysicalVehicle(car.damage, nullptr, 0);
        car.gameOwner->durability = 100;
    }
    car.resetting = 0;
    car.base.gearboxRatioIndex = 0;
    car.base.replayMultiplier = car.base.working.entries[0].x;
}
} // namespace lrc::game
