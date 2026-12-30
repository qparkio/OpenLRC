#include "GameVehiclePhysicalInertia.h"
#include "GameVehiclePhysicsWorld.h"
#include "GameVehicleFactory.h"
#include "GameVehiclePhysicalFrame.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicalCollision.h"
#include "GameVehicleGroundClone.h"
#include "GameVehicleSceneServices.h"
#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"
#include <algorithm>
#include <cfloat>

namespace lrc::game {
NativeScoreTransform PhysicalSegmentFrame(const NativePhysicalObjectStorage& obj, NativeReplaySegment& segment) {
    NativeScoreTransform basis;
    VehicleBodyTransform(&segment, nullptr, &basis, obj.bodies.entries);
    return ComposeLocalTransform(basis, segment.captureTransform);
}

namespace {
using Object = NativePhysicalObjectStorage;
using vehicle_math::Vector;

NativeScoreVehicle* vehicle(Object& obj) {
    return reinterpret_cast<NativeScoreVehicle*>(&obj);
}

void writePose(Object& obj, NativeReplaySegment* segment, NativeScoreTransform& result) {
    if (ScoreReplayServices::Required().PlaybackEnabled())
        ReplayPhysicalVehicleTransform(vehicle(obj), obj.replayParameter, &result);
    else if (segment)
        result = PhysicalSegmentFrame(obj, *segment);
    else
        result = obj.currentTransform;
    obj.position = TransformLocalPoint(result, obj.localCenter);
    obj.direction = vehicle_math::rotate(result, obj.localDirection).store();
}

void advanceHistory(NativePhysicalScratch& history) {
    auto& value = history.values[history.cursor];
    history.sum = float(double(history.sum) - value + history.sample);
    value = history.sample;
    if (++history.cursor >= history.capacity) history.cursor = 0;
    history.sample = 0;
}

Vector separationDirection() {
    auto& seed = GameVehiclePhysicalRuntime::Required().state.collisionRandom;
    auto random = [&] {
        seed = 0x41c64e6du * seed + 0x3039u;
        return (int((seed >> 16) & 0x7fff) * 2 - 32768) / 32768.0;
    };
    return {random(), random(), random()};
}

NativeScoreBoundingBox emptyBounds() {
    return {{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
}

} // namespace

void IncludePhysicalSegment(NativeScoreBoundingBox& bounds, const NativeReplaySegment& segment,
                    const NativeScoreTransform& frame) {
    const auto& a = segment.minimum;
    const auto& b = segment.maximum;
    if (a.x > b.x || a.y > b.y || a.z > b.z) return;
    auto& low = bounds.minimum;
    auto& high = bounds.maximum;
    for (float x : {a.x, b.x}) for (float y : {a.y, b.y}) for (float z : {a.z, b.z}) {
        const auto v = TransformLocalPoint(frame, {x,y,z});
        low.x = (std::min)(low.x, v.x); high.x = (std::max)(high.x, v.x);
        low.y = (std::min)(low.y, v.y); high.y = (std::max)(high.y, v.y);
        low.z = (std::min)(low.z, v.z); high.z = (std::max)(high.z, v.z);
    }
}

void __fastcall WritePhysicalTransform(NativePhysicalObjectStorage* obj, void*, NativeScoreTransform* result) {
    writePose(*obj, VehicleSelectedSegment(vehicle(*obj)), *result);
}

void __fastcall RefreshPhysicalPose(NativePhysicalObjectStorage* obj) {
    if (auto* segment = VehicleSelectedSegment(vehicle(*obj))) {
        InvalidatePhysicalSegmentTransform(segment);
        writePose(*obj, segment, segment->referenceTransform);
        obj->field90 = 1;
        obj->currentTransform = segment->referenceTransform;
        ComposePhysicalSegmentTransform(segment, nullptr, 1);
    }
    advanceHistory(obj->scratchB4);
    advanceHistory(obj->scratchD4);
}

void __fastcall ApplyPhysicalTransform(NativePhysicalObjectStorage* obj, void*, const NativeScoreTransform* transform) {
    for (int i = 0; i < obj->bodies.count; ++i) {
        auto& point = obj->bodies.entries[i];
        point.previous = point.position = TransformLocalPoint(*transform, point.position);
    }
    for (int i = 0; i < obj->fixedPoints.count; ++i) {
        auto& fixed = obj->fixedPoints.entries[i];
        fixed.position = TransformLocalPoint(*transform, fixed.position);
    }
    for (int i = 0; i < obj->segments.count; ++i) {
        auto& frame = obj->segments.entries[i].referenceTransform;
        frame = ComposeLocalTransform(*transform, frame);
    }
    if (auto* segment = VehicleSelectedSegment(vehicle(*obj)))
        obj->position = TransformLocalPoint(PhysicalSegmentFrame(*obj, *segment), obj->localCenter);
}

void __fastcall SolvePhysicalConstraints(NativePhysicalObjectStorage* obj) {
    const auto points = obj->bodies.entries;
    for (int i = 0; i < obj->fixedPoints.count; ++i) {
        const auto& fixed = obj->fixedPoints.entries[i];
        auto& point = points[fixed.index];
        point.position = point.previous = fixed.position;
    }
    for (int i = 0; i < obj->constraints.count; ++i) {
        const auto& link = obj->constraints.entries[i];
        auto& a = points[link.first];
        auto& b = points[link.second];
        Vector gap = Vector(b.position) - a.position;
        if (gap.squared() == 0) gap = separationDirection();
        const double length = gap.length();
        const double inverseMass = double(a.inverseWeight) + b.inverseWeight;
        if (length == 0 || inverseMass == 0) continue;
        const double correction = (length - link.length) / (length * inverseMass);
        a.position = (Vector(a.position) + gap * (a.inverseWeight * correction)).store();
        b.position = (Vector(b.position) - gap * (b.inverseWeight * correction)).store();
    }
}

void __fastcall PreparePhysicalSegments(NativePhysicalObjectStorage* obj) {
    if (obj->flags & 0x801) return;
    SolvePhysicalConstraints(obj);
    auto bounds = emptyBounds();
    for (int i = 0; i < obj->segments.count; ++i) {
        auto& segment = obj->segments.entries[i];
        const auto frame = PhysicalSegmentFrame(*obj, segment);
        if (std::uint32_t(i) == obj->replayParameter) {
            obj->position = TransformLocalPoint(frame, obj->localCenter);
            obj->direction = vehicle_math::rotate(frame, obj->localDirection).store();
        }
        segment.referenceTransform = frame;
        IncludePhysicalSegment(bounds, segment, frame);
        TransformPhysicalSegment(&segment, nullptr, &frame, obj->collisionMask);
    }
    GatherPhysicalGround(obj->ground, &bounds);
}

void __fastcall PreparePhysicalWheels(NativePhysicalVehicleStorage* car) {
    auto& obj = car->base;
    auto* owner = obj.collisionOwner;
    const bool local = (obj.flags & 1) && owner && std::uint8_t(owner->methods->query(owner, 0x434364ebu));
    if (!local) {
        PreparePhysicalSegments(&obj);
        obj.methods->refreshWheelState(vehicle(obj));
    }
    for (int i = 0; i < car->wheels.count; ++i)
        car->wheels.entries[i].driveImpulse = 0;
    // Rotate the starting segment to distribute the collision solver's ordering bias.
    const int count = (std::min)(8, obj.segments.count);
    if (count > 1)
        std::rotate(obj.collisionOrder, obj.collisionOrder + 1, obj.collisionOrder + count);
}
namespace {
struct Lift {
    double offset, slope;
};

Lift groundEffect(Object& obj, const NativeScoreTransform& pose, double step) {
    if (!obj.field268) return {obj.aerodynamicState0c, obj.aerodynamicState10};
    const double elapsed = obj.aerodynamicState08 + step;
    if (elapsed < obj.groundEffectTimeRate) {
        obj.aerodynamicState08 = float(elapsed);
        return {obj.aerodynamicState0c, obj.aerodynamicState10};
    }
    obj.aerodynamicState08 = 0;
    float distance = float(1.0 + obj.groundEffectFar);
    const auto down = (-vehicle_math::axis(pose, 1)).store();
    int material;
    TracePhysicalGround(&obj.position, &down, &distance, &material);
    const double nearHeight = obj.groundEffectNear, farHeight = obj.groundEffectFar;
    const auto atHeight = [&](double nearValue, double farValue) {
        if (distance < nearHeight) return nearValue;
        if (distance > farHeight || nearHeight == farHeight) return farValue;
        return (farValue - nearValue) * (distance - nearHeight) / (farHeight - nearHeight) + nearValue;
    };
    const Lift lift{atHeight(obj.aeroCY0, obj.aeroCY0Far), atHeight(obj.aeroCYa, obj.aeroCYaFar)};
    obj.aerodynamicState0c = float(lift.offset);
    obj.aerodynamicState10 = float(lift.slope);
    return lift;
}

NativeScoreVector acceleration(Object& obj, const NativeScoreTransform& pose,
                               const NativeScoreVector& gravity, double step) {
    const Vector velocity = obj.velocity;
    const Vector forward = vehicle_math::axis(pose, 2);
    const double speedSquared = velocity.x * velocity.x + velocity.z * velocity.z;
    const double horizontal = std::sqrt(speedSquared);
    const double forwardXZ = std::sqrt(forward.x * forward.x + forward.z * forward.z);
    const double speed = std::sqrt(horizontal * horizontal + velocity.y * velocity.y);
    const double length = std::sqrt(forwardXZ * forwardXZ + forward.y * forward.y);
    float incidence = 0;
    if (speed && length) {
        incidence = float((forwardXZ / length) * float(velocity.y / speed)
                        - (horizontal / speed) * (forward.y / length));
    }
    const auto lift = groundEffect(obj, pose, step);
    const double drag = float(std::abs(double(incidence)) * obj.aeroCXa + obj.aeroCX0);
    const double pressure = float(speedSquared);
    Vector force = -velocity.unit() * pressure * drag;
    force.y += (lift.offset + lift.slope * incidence) * pressure;
    return (force + gravity).store();
}

// Trace the center of mass from its old position to its prediction. Move all
// mass points back together to keep the specified clearance at the impact.
void clipAgainstGround(Object& obj) {
    Vector center, previous;
    for (int i = 0; i < obj.bodies.count; ++i) {
        const auto& p = obj.bodies.entries[i];
        center = center + Vector(p.position) * p.weight;
        previous = previous + Vector(p.previous) * p.weight;
        previous.z = float(previous.z);
    }
    previous = previous * obj.inverseTotalWeight;
    const auto origin = previous.store();
    const auto direction = (center * obj.inverseTotalWeight - previous).store();
    float fraction = 1;
    int material;
    if (!TracePhysicalGround(&origin, &direction, &fraction, &material)) return;

    const Vector delta = direction;
    const double length = delta.length();
    const double contact = length > 0 ? (std::max)(0., fraction - obj.traceClipRadius / length) : fraction;
    auto excess = delta * (1 - contact);
    excess.y = float(excess.y);
    excess.z = float(excess.z);
    for (int i = 0; i < obj.bodies.count; ++i) {
        auto& p = obj.bodies.entries[i].position;
        p = (Vector(p) - excess).store();
        excess.x = float(excess.x);
    }
}
} // namespace

void __fastcall PredictPhysicalMotion(NativePhysicalObjectStorage* obj) {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    const auto& state = runtime.world.spatial;
    const double step = state.timestep;
    const double stepSquared = state.timestepSquared;
    auto* v = vehicle(*obj);
    runtime.world.state.currentVehicleIndex = reinterpret_cast<std::int32_t>(v);
    UpdatePhysicalVelocities(v, nullptr, state.timestep);
    using BeginStep = void (__thiscall*)(NativeScoreVehicle*);
    reinterpret_cast<BeginStep>(v->methods->unknown14[2])(v);

    NativeScoreTransform pose;
    v->methods->writeTransform(v, &pose);
    auto bounds = emptyBounds();
    for (int i = 0; i < obj->segments.count; ++i)
        IncludePhysicalSegment(bounds, obj->segments.entries[i], pose);
    obj->minimum = bounds.minimum;
    obj->maximum = bounds.maximum;

    const Vector a = acceleration(*obj, pose, runtime.state.gravity, step);
    const double damping = float((std::max)(0., 1 - step * obj->field21c));
    for (int i = 0; i < obj->bodies.count; ++i) {
        auto& p = obj->bodies.entries[i];
        if (p.inverseWeight == 0) continue;
        const Vector delta = (Vector(p.position) - p.previous) * damping + a * stepSquared;
        p.previous = p.position;
        p.position = (delta + p.position).store();
    }
    if (obj->flags & 0x80) clipAgainstGround(*obj);
    if (auto* cache = obj->ground) {
        auto& base = cache->base;
        if (Vector(obj->velocity).squared() > 4 || base.methods->exceedsRatio(&base, 3))
            base.methods->reset(&base);
    }
}
} // namespace lrc::game
