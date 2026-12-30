#include "GameVehiclePhysicalCollision.h"
#include "GameVehicleGroundClone.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicsWorld.h"
#include "GamePhysicalCapsuleMath.h"
#include "GamePhysicalSpatialTree.h"
#include <cfloat>

namespace lrc::game {
namespace {
using vehicle_math::Vector;

struct Contact {
    NativeScoreVector first, second;
    float depth = FLT_MAX;
};

// Project onto the two finite axes in turn. Parallel axes use the original
// half-unit seed. Coincident centers use the common perpendicular, if any.
void closestContact(const NativePhysicalSegmentElement& a,
                    const NativePhysicalSegmentElement& b, Contact& best) {
    if (!vehicle_math::intersects(a.minimum, a.maximum, b.minimum, b.maximum)) return;
    const Vector u = a.normalizedDisplacement, v = b.normalizedDisplacement;
    const Vector first = a.firstCopy, second = b.firstCopy;
    const Vector gap = second - first;
    const double cosine = u.dot(v);
    const double determinant = 1 - cosine * cosine;
    const Vector offset{float(gap.x), float(gap.y), gap.z};
    const double start = determinant == 0 ? 0.5 : offset.dot(u - v * cosine) / determinant;
    const auto along = [](double d, float length) { return std::clamp(d, 0.0, double(length)); };
    const Vector seed = first + u * along(start, a.length);
    const Vector q = second + v * along((seed - second).dot(v), b.length);
    const Vector p = first + u * along((q - first).dot(u), a.length);

    // In the contact solver X/Y are stored before measuring the distance,
    // while Z stays in the precision of the projection until the final write.
    const Vector pointB{float(q.x), float(q.y), q.z};
    const Vector pointA{float(p.x), float(p.y), p.z};
    const double distance = (p - pointB).length();
    const float depth = float(distance - (double(a.radius) + b.radius));
    if (!(depth < 0 && depth < best.depth)) return;
    Vector normal;
    if (distance == 0) {
        const auto axis = u.cross(v);
        const float length = float(axis.length());
        if (length != 0) normal = Vector(axis.store()) / length;
    } else {
        normal = (pointB - pointA) / distance;
    }
    const Vector direction = normal.store();
    best.first = (pointA + direction * a.radius).store();
    best.second = (pointB - direction * b.radius).store();
    best.depth = depth;
}

bool excludePhysicalOnly(const NativePhysicalMaterial& material, NativeScoreVehicle* vehicle) {
    return material.physicalObjectsOnly &&
        std::uint8_t(vehicle->methods->command(vehicle, 0x10000001)) != 0;
}
} // namespace

void __fastcall TransformPhysicalSegment(NativeReplaySegment* segment, void*,
        const NativeScoreTransform* transform, std::uint32_t mask) {
    for (int i = 0; i < segment->elementCount; ++i) {
        if (mask & segment->storage[i].flags)
            vehicle_math::updateCapsule(segment->elements[i], *transform);
    }
    if (segment->capsule.radius != 0)
        vehicle_math::updateCapsule(segment->capsule, *transform);
}

int __fastcall PhysicalBoundsIntersect(const NativeScoreBoundingBox* a, void*,
        const NativeScoreBoundingBox* b) {
    return vehicle_math::intersects(a->minimum, a->maximum, b->minimum, b->maximum);
}

int __fastcall ContactSegmentGround(const NativeReplaySegment* segment, void*,
        NativeScoreVector* onElement, NativeScoreVector* onTriangle, NativeScoreVector* normal,
        NativePhysicalObjectStorage* body, int* groundMaterial, int* ownMaterial,
        std::uint32_t* part) {
    if (segment->skipContacts) return 0;
    const auto mask = *segment->collisionMask;
    auto& views = GameVehiclePhysicalRuntime::Required().materialViews;
    float best = FLT_MAX;
    for (int i = 0; i < segment->elementCount; ++i) {
        const auto& record = segment->storage[i];
        if (!(mask & record.flags)) continue;
        const auto& material = *views.Material(record.material);
        if (!material.clippable || material.physicalObjectsOnly) continue;
        NativeScoreVector a, b, n;
        // The ground query updates its material on every hit. Only the deepest
        // penetration selects the vehicle part and the two contact points.
        const float depth = TracePhysicalGroundCache(&segment->elements[i], &a, &b, &n,
            body->ground, groundMaterial);
        if (depth < 0 && depth < best) {
            best = depth;
            *onElement = a;
            *onTriangle = b;
            *normal = n;
            *ownMaterial = record.material;
            *part = record.contactNode;
        }
    }
    return best < 0;
}

int __fastcall ContactSegments(const NativeReplaySegment* a, void*,
        const NativeReplaySegment* b, NativeScoreVehicle* vehicleA,
        NativeScoreVector* onA, NativeScoreVector* onB, NativeScoreVector* normal,
        NativeScoreVehicle* vehicleB, NativePhysicalSegmentMaterial** partA,
        NativePhysicalSegmentMaterial** partB) {
    if (a->skipContacts) return 0;
    const auto maskA = *a->collisionMask, maskB = *b->collisionMask;
    auto& views = GameVehiclePhysicalRuntime::Required().materialViews;
    Contact best{};
    for (int i = 0; i < a->elementCount; ++i) {
        auto& first = a->storage[i];
        if (!(maskA & first.flags)) continue;
        const auto& materialA = *views.Material(first.material);
        if (!materialA.clippable) continue;
        for (int j = 0; j < b->elementCount; ++j) {
            auto& second = b->storage[j];
            if (!(maskB & second.flags)) continue;
            const auto& materialB = *views.Material(second.material);
            if (!materialB.clippable || excludePhysicalOnly(materialA, vehicleA) ||
                excludePhysicalOnly(materialB, vehicleB)) continue;
            const float previous = best.depth;
            closestContact(a->elements[i], b->elements[j], best);
            if (best.depth < previous) {
                *onA = best.first;
                *onB = best.second;
                *partA = &first;
                *partB = &second;
            }
        }
    }
    if (best.depth >= 0) return 0;
    *normal = (Vector(*onA) - *onB).unit().store();
    return 1;
}

// A vehicle can occupy several spatial cells. Zero denotes "never visited".
void __cdecl BeginPhysicalCollisionPass() {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    auto& stamp = runtime.state.collisionPass;
    if (++stamp != 0) return;
    stamp = 1;
    auto& vehicles = runtime.world.state.vehicles93130c;
    for (int i = 0; i < vehicles.count; ++i) {
        if (auto* v = vehicles.entries[i])
            reinterpret_cast<NativePhysicalObjectStorage*>(v)->lastCollisionPass = 0;
    }
}

void __fastcall MarkPhysicalCollisionVisit(NativePhysicalObjectStorage* body) {
    body->lastCollisionPass = GameVehiclePhysicalRuntime::Required().state.collisionPass;
}

void __fastcall PreparePhysicalCollision(NativeScoreVehicle* vehicle) {
    using Prepare = void (__thiscall*)(NativeScoreVehicle*);
    reinterpret_cast<Prepare>(vehicle->methods->unknown24[0])(vehicle);
}

void __fastcall ErasePhysicalVehicle(ScoreNativeTable<NativeScoreVehicle*>* vehicles, void*, int index) {
    vehicles->erase(index);
}

void __fastcall AppendPhysicalVehicle(ScoreNativeTable<NativeScoreVehicle*>* vehicles, void*,
        NativeScoreVehicle* vehicle) {
    vehicles->append(vehicle);
}

using CollisionVehicleList = ScoreNativeTable<NativeScoreVehicle*>;
CollisionVehicleList* __fastcall FindPhysicalCollisionCell(NativeScoreAllocator**, void*,
        int x, int y, int z) {
    return vehicle_math::findVehicles(GameVehiclePhysicsControls::Required().state, x, y, z);
}
} // namespace lrc::game
