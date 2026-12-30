#include "GameVehiclePhysicalSolver.h"
#include "GameVehiclePhysicalCollision.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicalFrame.h"
#include "GameVehiclePhysicalInertia.h"
#include "GamePhysicalContact.h"
#include "GameVehiclePhysicsWorld.h"
#include "GameVehicleGroundClone.h"
#include "GameVehicleCarStorage.h"
#include "GamePhysicalCapsuleMath.h"
#include "integration/GameFoundationBridge.h"
#include "car/VehicleScoreDamage.h"
#include <algorithm>
#include <cfloat>
#include <climits>
#include <cmath>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Object = NativePhysicalObjectStorage;
using Segment = NativeReplaySegment;
using Shape = NativePhysicalSegmentElement;
using Material = NativePhysicalSegmentMaterial;
using Point = NativeScoreVector;
using Bounds = NativeScoreBoundingBox;
using VehicleList = ScoreNativeTable<NativeScoreVehicle*>;
constexpr unsigned sleeping = 1, predicting = 2, perSegment = 0x400, fixedBody = 0x800;
constexpr unsigned isolated = 0x4000, immovable = 0x8000;

NativeScoreVehicle* vehicle(Object& obj) {
    return reinterpret_cast<NativeScoreVehicle*>(&obj);
}

Point position(Object& obj) {
    Point result;
    ModifierVehiclePosition(vehicle(obj), &result);
    return result;
}

void solveConstraints(Object& obj) {
    using Solve = void (__thiscall*)(Object*);
    reinterpret_cast<Solve>(obj.methods->unknown24[6])(&obj);
}

void refreshContact(Object& obj, int index) {
    auto& part = obj.segments.entries[index];
    const auto frame = PhysicalSegmentFrame(obj, part);
    if (std::uint32_t(index) == obj.replayParameter) {
        obj.position = TransformLocalPoint(frame, obj.localCenter);
        obj.direction = vehicle_math::rotate(frame, obj.localDirection).store();
    }
    part.referenceTransform = frame;
    Bounds bounds{{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
    IncludePhysicalSegment(bounds, part, frame);
    GatherPhysicalGround(obj.ground, &bounds);
    TransformPhysicalSegment(&part, nullptr, &frame, obj.collisionMask);
}

using contact::Contact;
using contact::ContactMass;

// The solver works in displacements per step. Only the leading 3x3 of these
// column-major transforms participates in the impulse calculation.
using Matrix = NativeScoreTransform;

Matrix inverseTensor(const Matrix& tensor) {
    const auto axes = inverseAxes(tensor);
    Matrix result{};
    for (int i = 0; i < 9; ++i) result.columns[i] = float(axes[i]);
    return result;
}

struct BodyState : contact::ContactState {
    BodyState(Object& obj, Segment& segment, bool local) {
        if (local) {
            SegmentWeightedState(&segment, nullptr, &center, &previous, inertia.columns,
                &momentum, obj.bodies.entries);
        } else {
            VehicleWeightedState(vehicle(obj), nullptr, &center, &previous, inertia.columns, &momentum);
        }
        inverseMass = segment.inverseWeight;
        inverse = inverseTensor(inertia);
    }

    Point angularResponse(Point point, Vector force) const {
        const auto torque = (Vector(point) - center).cross(force);
        auto angular = vehicle_math::rotate(inverse, torque.store()).store();
        angular.x = float(vehicle_math::rotate(inverse, torque).x);
        return angular;
    }

    void displace(Object& obj, const Segment& segment, Point contact, Vector correction,
                  Vector impulse, bool includeFixed) const {
        const Vector shift = (correction * inverseMass).store();
        const Vector speed = (impulse * inverseMass).store();
        const Vector rotation = angularResponse(contact, correction);
        const Vector spin = angularResponse(contact, impulse);
        for (int i = 0; i < segment.bodyIndexCount; ++i) {
            auto& point = obj.bodies.entries[segment.bodyIndices[i]];
            if (!includeFixed && point.inverseWeight == 0) continue;
            const auto offset = Vector(point.position) - center;
            const auto change = rotation.cross(offset) + shift;
            point.position = (Vector(point.position) + change).store();
            auto prev = change - speed;
            prev.y = float(prev.y);
            prev.z = float(prev.z);
            auto velocity = spin.cross(offset);
            velocity.x = float(velocity.x);
            point.previous = (prev - velocity + point.previous).store();
        }
    }
};

void resolveGround(Object& obj, int index, float dt, Contact& hit, int ground, int material,
                   std::uint32_t node) {
    auto& part = obj.segments.entries[index];
    const BodyState state(obj, part, (obj.flags & perSegment) != 0);
    const ContactMass mass(state, hit);
    Point relative = (-state.motionAt(hit.first)).store();
    const auto impulse = contact::respondToGround(obj, index, dt, hit, state, mass, relative, ground, material);
    const auto correction = mass.separate(hit);
    using Report = void (__thiscall*)(Object*, const Point*, int, Segment*);
    reinterpret_cast<Report>(obj.methods->unknown24[7])(&obj, &impulse, ground, &part);
    if (std::uint8_t(obj.methods->command(vehicle(obj), 0x10000001)) && Vector(impulse).squared() > 1) {
        auto* damage = reinterpret_cast<NativePhysicalCarStorage&>(obj).damage;
        if (damage) {
            std::uint8_t destroyed = 0;
            const auto projected = Vector(obj.velocity).dot(hit.normal);
            const Point zero{};
            damage->process(nullptr, int(node), obj.mass,
                float(projected * projected), material, ground, &zero, &zero, 1, &destroyed,
                &hit.first, &hit.normal);
        }
    }
    state.displace(obj, part, hit.first, correction, impulse, false);
}

void reportPair(Object& a, Object& b, const Contact& hit, const Point& impulse) {
    using Report = void (__thiscall*)(Object*, NativeScoreVehicle*, const Point*, const Point*);
    const Point opposite = (-Vector(impulse)).store();
    reinterpret_cast<Report>(a.methods->unknown24[8])(&a, vehicle(b), &opposite, &impulse);
    reinterpret_cast<Report>(b.methods->unknown24[8])(&b, vehicle(a), &impulse, &opposite);
    const Point midpoint = ((Vector(hit.first) + hit.second) * .5).store();
    Point outA, outB;
    const auto part = [](const Material& m) {
        return NativeVehicleCollisionPart{m.material, m.flags, int(m.contactNode)};
    };
    const auto first = part(*hit.own);
    const auto second = part(*hit.other);
    ProcessVehicleScoreCollision(vehicle(a), &first, &impulse, vehicle(b), &second,
        &opposite, &hit.normal, &outA, &outB, &midpoint, &hit.normal);
}

void resolvePair(Object& obj, int index, Object& other, int otherIndex, float dt, Contact& hit,
                 int* cellIndex, bool& awakened) {
    auto& part = obj.segments.entries[index];
    auto& otherPart = other.segments.entries[otherIndex];
    const BodyState a(obj, part, false), b(other, otherPart, false);
    const ContactMass mass(a, b, hit, cellIndex != nullptr);
    const Vector secondMotion = b.motionAt(hit.second).store();
    Point relative = (secondMotion - a.motionAt(hit.first)).store();
    auto impulse = contact::respondToPair(obj, index, other, otherIndex, dt, hit, a, mass, relative);
    const double vertical = double(impulse.y) * .3f;
    impulse.y = float(vertical);
    if (cellIndex && !awakened && double(impulse.x)*impulse.x + vertical*vertical +
            double(impulse.z)*impulse.z > other.wakeTimer) {
        other.methods->activate(vehicle(other));
        --*cellIndex;
        awakened = true;
    }
    auto movable = [&] { return cellIndex ? awakened : !(other.flags & immovable); };
    const Point correction = movable() ? mass.separate(hit) :
        ((Vector(hit.second) - hit.first) / a.inverseMass).store();
    reportPair(obj, other, hit, impulse);
    a.displace(obj, part, hit.first, correction, impulse, cellIndex != nullptr);
    if (movable()) {
        b.displace(other, otherPart, hit.second, -Vector(correction), -Vector(impulse), cellIndex != nullptr);
    }
}
bool groundContact(Object& obj, int index, float dt, bool& converged) {
    auto& part = obj.segments.entries[index];
    Contact hit;
    int ground = -1, material = -1;
    std::uint32_t node = ~0u;
    if (!ContactSegmentGround(&part, nullptr, &hit.first, &hit.second, &hit.normal,
                              &obj, &ground, &material, &node)) return false;
    auto& materials = GameVehiclePhysicalRuntime::Required().materialViews;
    if (ground < 0 || ground >= materials.MaterialCount()) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/car\\physobj.cpp", 0x3cb);
        diagnostics.FatalWithShutdown("phys mat id=%d is invalid (matnum=%d)", ground, materials.MaterialCount());
        return true;
    }
    if (part.wheelIndex >= 0 && !materials.Material(ground)->invisibleClipping) {
        if (contact::wheelContact(obj, part.wheelIndex, &hit.first, &hit.second)) return true;
    }
    converged = false;
    resolveGround(obj, index, dt, hit, ground, material, node);
    solveConstraints(obj);
    refreshContact(obj, index);
    return false;
}

bool inRange(Object& obj, Object& other) {
    if (!vehicle_math::intersects(obj.minimum, obj.maximum, other.minimum, other.maximum)) return false;
    const auto center = position(other);
    const float r = other.field1b0;
    if (r < 0) return false;
    const Point lo{center.x-r, center.y-r, center.z-r};
    const Point hi{center.x+r, center.y+r, center.z+r};
    if (!vehicle_math::intersects(obj.minimum, obj.maximum, lo, hi)) return false;
    const Vector a = position(obj);
    const Vector b = position(other);
    const double limit = double(obj.field1b0) + other.field1b0;
    return (a - b).squared() <= limit * limit;
}

int moveFixedToBack(VehicleList& list, int before) {
    for (int i = before - 1; i >= 0; --i) {
        auto* v = list.entries[i];
        if (!v || !(v->flags250 & fixedBody)) continue;
        list.erase(i);
        list.append(v);
        --before;
    }
    return before;
}

bool prepareFixed(Object& obj, Object& other, int& stepIndex, GameVehiclePhysicsWorld& world) {
    const Vector b = position(other);
    const Vector a = position(obj);
    const Vector cameraOffset = Vector(position(other)) - world.cameraPosition;
    if (cameraOffset.squared() > obj.visibleDistanceSquared * 1.21) return false;
    const double sum = double(obj.field1b0) + other.field1b0;
    if (obj.field1b0 >= 0 && other.field1b0 >= 0 && (b - a).squared() < sum * sum &&
        vehicle_math::intersects(obj.minimum, obj.maximum, other.minimum, other.maximum)) {
        other.flags &= ~fixedBody;
        PreparePhysicalCollision(vehicle(other));
        other.flags |= predicting;
        if (other.flags & immovable) {
            other.flags |= fixedBody;
        } else {
            auto& active = world.spatial.activeVehicles;
            int at = 0;
            while (at < active.count && active.entries[at] != vehicle(other)) ++at;
            moveFixedToBack(active, at);
            stepIndex = moveFixedToBack(world.state.stepVehicles, stepIndex);
        }
    }
    return (other.flags & immovable) != 0;
}

Object* visit(NativeScoreVehicle* candidate, bool skipIsolated, std::uint32_t pass) {
    if (!candidate || (skipIsolated && (candidate->flags250 & isolated))) return nullptr;
    auto* other = reinterpret_cast<Object*>(candidate);
    if (other->lastCollisionPass == pass) return nullptr;
    MarkPhysicalCollisionVisit(other);
    return other;
}

struct CollisionStep {
    Object& obj;
    GameVehiclePhysicsWorld& world;
    float dt;
    bool converged = true;

    void pairs(int index, Object& other, int* cellIndex) {
        auto& a = obj.segments.entries[index];
        bool awakened = false;
        for (int j = 0; j < other.segments.count; ++j) {
            auto& b = other.segments.entries[j];
            if (!cellIndex && a.capsule.radius != 0 && b.capsule.radius != 0 &&
                !vehicle_math::capsulesOverlap(a.capsule, b.capsule)) continue;
            Contact hit;
            // Each material filter tests the vehicle on the opposite side.
            if (!ContactSegments(&a, nullptr, &b, vehicle(other), &hit.first, &hit.second, &hit.normal,
                                 vehicle(obj), &hit.own, &hit.other)) continue;
            converged = false;
            resolvePair(obj, index, other, j, dt, hit, cellIndex, awakened);
            solveConstraints(obj);
            auto movable = [&] { return cellIndex ? awakened : !(other.flags & immovable); };
            if (movable()) solveConstraints(other);
            refreshContact(obj, index);
            if (movable()) refreshContact(other, j);
        }
    }

    void activeContacts(int index, int start, bool skipIsolated, std::uint32_t pass) {
        auto& step = world.state.stepVehicles;
        for (int i = start; i < step.count; ++i) {
            auto* other = visit(step.entries[i], skipIsolated, pass);
            if (!other) continue;
            if ((other->flags & fixedBody) && !prepareFixed(obj, *other, i, world)) continue;
            if (inRange(obj, *other)) pairs(index, *other, nullptr);
        }
    }

    void spatialContacts(int index, bool skipIsolated, std::uint32_t pass) {
        const auto& segment = obj.segments.entries[index];
        const auto& matrix = segment.referenceTransform;
        const double cellSize = world.spatial.cellSize;
        if (!(cellSize > 0) || vehicle_math::invalidBounds(segment.minimum, segment.maximum)) return;
        auto cell = [&](double value) {
            const double n = std::floor(value / cellSize);
            return n >= INT_MIN && n <= INT_MAX ? int(n) : INT_MIN;
        };
        int x0, x1, y0, y1, z0, z1;
        const Vector span = Vector(segment.minimum) - segment.maximum;
        if (span.squared() > cellSize * cellSize * .25) {
            Bounds bounds{{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
            IncludePhysicalSegment(bounds, segment, matrix);
            x0 = cell(bounds.minimum.x); x1 = cell(bounds.maximum.x);
            y0 = cell(bounds.minimum.y); y1 = cell(bounds.maximum.y);
            z0 = cell(bounds.minimum.z); z1 = cell(bounds.maximum.z);
        } else {
            // Spatial insertion adds a one-cell margin, so short shapes need only their center cell.
            const auto middle = (Vector(segment.minimum) + segment.maximum) * .5;
            const auto origin = vehicle_math::axis(matrix, 3);
            const auto point = vehicle_math::rotate(matrix, middle.store()) + origin;
            x0 = x1 = cell(vehicle_math::rotate(matrix, middle).x + origin.x);
            y0 = y1 = cell(point.y);
            z0 = z1 = cell(point.z);
        }
        for (std::int64_t x = x0; x <= x1; ++x)
            for (std::int64_t y = y0; y <= y1; ++y)
                for (std::int64_t z = z0; z <= z1; ++z) {
                    auto* list = FindPhysicalCollisionCell(&world.state.spatialAllocator, nullptr,
                        int(x), int(y), int(z));
                    if (!list) continue;
                    for (int i = 0; i < list->count; ++i) {
                        auto* other = visit(list->entries[i], skipIsolated, pass);
                        if (other && inRange(obj, *other)) pairs(index, *other, &i);
                    }
                }
    }
};
} // namespace

std::uint8_t __fastcall SolvePhysicalContacts(NativePhysicalObjectStorage* obj, void*, int stepIndex) {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    auto& world = runtime.world;
    world.state.currentVehicleIndex = reinterpret_cast<std::int32_t>(obj);
    if (obj->flags & (sleeping | fixedBody)) return 1;
    CollisionStep step{*obj, world, world.spatial.timestep};
    for (int i = 0; i < obj->segments.count; ++i) {
        const int index = i < int(std::size(obj->collisionOrder)) ? obj->collisionOrder[i] : i;
        if (index < 0 || index >= obj->segments.count) continue;
        if (groundContact(*obj, index, step.dt, step.converged)) continue;
        BeginPhysicalCollisionPass();
        const auto pass = runtime.state.collisionPass;
        const bool skipIsolated = (obj->flags & isolated) != 0;
        step.activeContacts(index, stepIndex + 1, skipIsolated, pass);
        step.spatialContacts(index, skipIsolated, pass);
    }
    return step.converged;
}
} // namespace lrc::game
