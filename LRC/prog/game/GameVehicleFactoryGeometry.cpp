#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleSceneServices.h"
#include "GameVehicleFactoryHelpers.h"
#include "GameVehicleFactoryLoaders.h"
#include "GameVehicleWheelEffects.h"
#include "GameVehiclePhysicalFrame.h"
#include "GamePhysicalCapsuleMath.h"
#include "GamePhysicalIniBindings.h"
#include "GamePlayerActors.h"
#include "integration/GameFoundationBridge.h"
#include "car/VehicleScoreDamage.h"
#include "recovery/physical_materials.h"
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstring>
#include <new>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Object = NativePhysicalObjectStorage;
using Segment = NativeReplaySegment;
using Bounds = NativePhysicalBounds;
constexpr auto* carSource = "../..\\LRC/prog/resFactory\\Car.cpp";
constexpr auto* objectSource = "../..\\LRC/prog/car\\physobj.cpp";

const foundation::DataBlock& property(const foundation::DataBlock& document) {
    const auto* key = GameVehicleFactory::Required().state.propertyName;
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* selected = document.GetBlockByName(key);
    return selected ? *selected : empty;
}

const char* text(const NativeScoreString& s) {
    return s.characters && s.count > 0 ? s.characters : "";
}

Bounds emptyBounds() {
    return {{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
}

void includeBounds(Bounds& box, const NativeScoreVector& lo, const NativeScoreVector& hi) {
    if (vehicle_math::invalidBounds(lo, hi)) return;
    auto& a = box.minimum;
    auto& b = box.maximum;
    a = {(std::min)(a.x, lo.x), (std::min)(a.y, lo.y), (std::min)(a.z, lo.z)};
    b = {(std::max)(b.x, hi.x), (std::max)(b.y, hi.y), (std::max)(b.z, hi.z)};
}

int longestAxis(Vector extent) {
    if (extent.x >= extent.y && extent.x >= extent.z) return 0;
    return extent.y >= extent.z ? 1 : 2;
}

void boundSegment(Segment& part, unsigned masks) {
    if (part.capsule.radius != 0) return;
    // A single level-1 element already describes the coarse collision shape.
    if (masks & 2) {
        int candidate = -1;
        for (int i = 0; i < part.storageCount; ++i) {
            if (!(part.storage[i].flags & 2)) continue;
            if (candidate >= 0) { candidate = -1; break; }
            candidate = i;
        }
        if (candidate >= 0) {
            part.capsule = part.elements[candidate];
            return;
        }
    }
    Bounds bounds = emptyBounds();
    for (int i = 0; i < part.elementCount; ++i) {
        const auto& shape = part.elements[i];
        const float r = shape.radius;
        for (const auto& p : {shape.first, shape.second})
            includeBounds(bounds, {p.x-r, p.y-r, p.z-r}, {p.x+r, p.y+r, p.z+r});
    }
    if (!vehicle_math::invalidBounds(bounds.minimum, bounds.maximum))
        BuildPhysicalSegmentElement(&part.capsule, &bounds);
}

void bindScene(Object& object, bool car) {
    auto* scene = static_cast<NativeActorSceneInstance*>(object.setup);
    auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(&object);
    for (int i = 0; i < object.segments.count; ++i) {
        auto& part = object.segments.entries[i];
        if (scene) {
            part.visualNode = FindActorSceneNode(scene, text(part.name));
            if (car && &part == VehicleSelectedSegment(vehicle) && part.visualNode == -1)
                part.visualNode = FindActorSceneNode(scene, "@root");
        }
        const int material = vehicle->methods->segmentMaterial(vehicle, i);
        for (int j = 0; j < part.storageCount; ++j) {
            auto& target = part.storage[j].material;
            if (target == -1) target = material;
        }
    }
}

void scaleBodies(Object& object, bool car, void* ini, const foundation::DataBlock* settings) {
    foundation::Vector3 scale{1,1,1};
    double multiplier = 1;
    if (!car && ini) {
        const auto fallback = scale;
        PhysicalIniPoint3(ini, nullptr, &scale, "mass_pt_k", &fallback);
        multiplier = PhysicalIniReal(ini, nullptr, "mass_mul", 1);
    } else if (settings) {
        scale = settings->GetPoint3("MassPointK", scale);
        multiplier = settings->GetReal("MassMultiplier", 1);
    }
    if (!car) {
        if (multiplier < .001) multiplier = .001f;
        else if (multiplier > 1000) multiplier = 1000;
    }
    object.mass = 0;
    for (int i = 0; i < object.bodies.count; ++i) {
        auto& body = object.bodies.entries[i];
        if (!car) {
            body.weight = float(body.weight * multiplier);
            body.inverseWeight = float(body.inverseWeight / multiplier);
            body.position.x *= scale.x;
            body.position.y *= scale.y;
            body.position.z *= scale.z;
        }
        object.mass += body.weight;
        body.previous = body.position;
    }
    object.inverseTotalWeight = object.mass == 0 ? 0 : 1.f / object.mass;
}

Segment* prepareSegments(Object& object, bool car) {
    auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(&object);
    auto* main = VehicleSelectedSegment(vehicle);
    if (!main && object.segments.count > 0) {
        object.replayParameter = 0;
        main = object.segments.entries;
    }
    if (main) main->remainingLife = object.initialLife * 2;
    for (int i = 0; i < object.segments.count; ++i) {
        auto& part = object.segments.entries[i];
        if (!car) InitializePhysicalSegment(&part, nullptr, object.bodies.entries);
        if (part.storageCount != part.elementCount) {
            auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext(car ? carSource : objectSource, car ? 0x51f : 0x8ae);
            diagnostics.FatalWithShutdown("PAL.count=%d != clipcap.count=%d",
                part.storageCount, part.elementCount);
            return nullptr;
        }
    }
    if (!main) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(car ? carSource : objectSource, car ? 0x533 : 0x8d4);
        diagnostics.FatalWithShutdown("obj_part(%d) is illegal! (part.count=%d)",
            object.replayParameter, object.segments.count);
        return nullptr;
    }
    if (!car) CalculatePhysicalConstraintLengths(object);
    return main;
}

// In the car's center-of-mass calculation two determinant products were
// stored in single precision. Other points use the standard affine inverse.
InverseAxes centerAxes(const NativeScoreTransform& frame) {
    const auto* m = frame.columns;
    const double a=m[0], b=m[3], c=m[6], d=m[1], e=m[4], f=m[7], g=m[2], h=m[5], i=m[8];
    const double det = c*(d*h) + i*float(a*e) + b*f*g - float(e*g*c) - d*b*i - a*(h*f);
    return {(e*i-f*h)/det, (f*g-d*i)/det, (float(d*h)-e*g)/det,
            (c*h-b*i)/det, (a*i-c*g)/det, (b*g-a*h)/det,
            (float(b*f)-c*e)/det, (c*d-a*f)/det, (float(a*e)-b*d)/det};
}

enum class PointKind { Rest, BoundsCenter, MassCenter };

NativeScoreVector localPoint(const InverseAxes& inv, Vector origin, Vector p, PointKind kind) {
    const auto rounded = p.store();
    auto row = [&](int i) {
        const double a = float(inv[i]);
        const double b = i == 1 ? inv[i+3] : float(inv[i+3]);
        const double c = inv[i+6];
        double shift = -origin.z * c - origin.y * b - origin.x * a;
        if (kind != PointKind::Rest && i == 2) shift = float(shift);
        const auto v = i == 0 ? p : Vector(rounded);
        const double zScale = i == 2 && kind != PointKind::MassCenter ? c : float(c);
        return float(shift + v.z * zScale + v.y * b + v.x * a);
    };
    return {row(0), row(1), row(2)};
}

void saveRestPositions(Object& object, const NativeScoreTransform& frame) {
    auto& points = object.initialBodyPositions;
    const int count = object.bodies.count;
    if (count > points.capacity) {
        auto* allocator = points.allocator;
        auto* data = allocator->methods->reallocate(allocator, points.entries, count * sizeof(*points.entries));
        const auto bytes = allocator->methods->blockSize(allocator, data);
        if (!data) throw std::bad_alloc();
        points.entries = static_cast<NativeScoreVector*>(data);
        points.capacity = bytes / sizeof(*points.entries);
    }
    points.count = count;
    const auto inverse = inverseAxes(frame);
    const auto origin = vehicle_math::axis(frame, 3);
    for (int i = 0; i < count; ++i)
        points.entries[i] = localPoint(inverse, origin, object.bodies.entries[i].position, PointKind::Rest);
}

Vector massCenter(const Object& object, Vector fallback) {
    Vector center;
    double mass = 0;
    for (int i = 0; i < object.bodies.count; ++i) {
        const auto& body = object.bodies.entries[i];
        if (body.weight == 0) continue;
        center = center + Vector(body.position) * body.weight;
        mass += body.weight;
    }
    return mass == 0 ? fallback : Vector(center.store()) / float(mass);
}

void measure(Object& object, const NativeScoreTransform& frame, NativePhysicalVehicleStorage* vehicle) {
    Bounds all = emptyBounds(), ground = emptyBounds();
    for (int i = 0; i < object.segments.count; ++i) {
        auto& part = object.segments.entries[i];
        const auto pose = PhysicalSegmentFrame(object, part);
        for (int j = 0; j < part.elementCount; ++j) {
            auto& shape = part.elements[j];
            vehicle_math::updateCapsule(shape, pose);
            includeBounds(all, shape.minimum, shape.maximum);
            if (vehicle && !car::VehicleScoreDamageServices::Required().materials.Material(
                    part.storage[j].material).physicalObjectsOnly)
                includeBounds(ground, shape.minimum, shape.maximum);
        }
    }

    const Vector origin = vehicle_math::axis(frame, 3);
    const Vector middle = (Vector(all.minimum) + all.maximum) * .5;
    const auto axes = inverseAxes(frame);
    const auto center = vehicle ? massCenter(object, middle) : middle;
    object.localCenter = localPoint(vehicle ? centerAxes(frame) : axes, origin, center,
        vehicle ? PointKind::MassCenter : PointKind::BoundsCenter);
    if (vehicle) {
        const auto& bounds = vehicle_math::invalidBounds(ground.minimum, ground.maximum) ? all : ground;
        vehicle->height = float(origin.y - bounds.minimum.y);
    }

    // Radius and longest axis use the geometric center even for an uneven mass distribution.
    const Vector half = (middle - all.minimum).store();
    const int axis = longestAxis(half);
    const float span = float(axis == 0 ? half.x : axis == 1 ? half.y : half.z);
    const int column = axis * 3;
    object.localDirection = {float(axes[column])*span, float(axes[column+1])*span, float(axes[column+2])*span};
    const Vector reference = middle.store();
    double radius = 0;
    for (int i = 0; i < object.segments.count; ++i) {
        const auto& part = object.segments.entries[i];
        for (int j = 0; j < part.elementCount; ++j) {
            const auto& shape = part.elements[j];
            radius = (std::max)(radius, (Vector(shape.firstCopy) - reference).length() + shape.radius);
            radius = (std::max)(radius, (Vector(shape.secondCopy) - reference).length() + shape.radius);
        }
    }
    object.field1b0 = float(radius);
}

void configureSounds(Object& object) {
    auto& factory = GameVehicleFactory::Required();
    factory.PhysicsConfiguration().SelectSection("sfx");
    auto kick = factory.PhysicsConfiguration().GetPoint2("dvnorm_kick_values",
        {object.impactThreshold, object.impactPeak});
    auto slide = factory.PhysicsConfiguration().GetPoint2("dvt_slide_values",
        {object.scrapeThreshold, object.scrapePeak});
    object.impactThreshold = kick.x;
    object.impactPeak = kick.y;
    object.scrapeThreshold = slide.x;
    object.scrapePeak = slide.y;
}

void finishGeometry(Object& object, NativePhysicalVehicleStorage* vehicle, void* ini,
                    const foundation::DataBlock* settings = nullptr) {
    const bool car = vehicle != nullptr;
    bindScene(object, car);
    scaleBodies(object, car, ini, settings);
    auto* main = prepareSegments(object, car);
    if (!main) return;

    const auto frame = PhysicalSegmentFrame(object, *main);
    saveRestPositions(object, frame);
    measure(object, frame, vehicle);
    object.velocity = object.angularVelocity = {};
    for (int i = 0; i < object.segments.count; ++i)
        boundSegment(object.segments.entries[i], object.availableCollisionMasks);
    if (!(object.availableCollisionMasks & 1)) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(car ? carSource : objectSource, car ? 0x5a1 : 0x926);
        diagnostics.FatalImmediate("object <%s> has not LOD 0 (lods_present=%d)!",
            text(object.name), object.availableCollisionMasks);
    }
    if (auto* scene = static_cast<NativeActorSceneInstance*>(object.setup)) {
        const int node = main->visualNode;
        scene->centerIndex = node >= 0 && node < scene->nodeCount ? node : -1;
    }
    configureSounds(object);
    const int count = (std::min)(object.segments.count, int(std::size(object.collisionOrder)));
    for (int i = 0; i < count; ++i) object.collisionOrder[i] = i;
}
} // namespace

void __fastcall FinishPhysicalObject(NativePhysicalObjectStorage* object, void*, void* ini) {
    finishGeometry(*object, nullptr, ini);
}

void FinishSimplePhysicalObject(NativePhysicalObjectStorage& object, const foundation::DataBlock& settings) {
    finishGeometry(object, nullptr, nullptr, &settings);
}

void LoadPhysicalSegmentGeometry(NativePhysicalFactoryCar* self,
        const foundation::DataBlock& document) {
    (void)property(document);
    auto& vehicle = self->base.base;
    finishGeometry(vehicle.base, &vehicle, nullptr);
}

void __fastcall BuildPhysicalSegmentElement(NativePhysicalSegmentElement* shape,
        const NativePhysicalBounds* bounds) {
    const auto& lo = bounds->minimum;
    const auto& hi = bounds->maximum;
    const Vector extent = Vector(hi) - lo;
    const auto middle = ((Vector(lo) + hi) * .5).store();
    const auto [x,y,z] = extent;
    double radius;
    switch (longestAxis(extent)) {
    case 0:
        shape->first = {lo.x, middle.y, middle.z};
        shape->second = {hi.x, middle.y, middle.z};
        radius = std::sqrt((y*y + z*z) * .25);
        break;
    case 1:
        shape->first = {middle.x, lo.y, middle.z};
        shape->second = {middle.x, hi.y, middle.z};
        radius = std::sqrt((x*x + z*z) * .25);
        break;
    default:
        shape->first = {middle.x, middle.y, lo.z};
        shape->second = {middle.x, middle.y, hi.z};
        radius = std::sqrt((x*x + y*y) * .25);
        break;
    }
    const Vector delta = Vector(shape->second) - shape->first;
    const double squared = (std::max)(double(1.e-10f), delta.squared());
    const double length = std::sqrt(squared);
    shape->radius = float(radius);
    shape->radiusSquared = float(radius * radius);
    shape->length = float(length);
    shape->lengthSquared = float(squared);
    const Vector direction = Vector(delta.store()) / length;
    shape->direction = direction.store();
    shape->localStartPlane = float((-Vector{shape->direction.x, direction.y, direction.z}).dot(shape->first));
    shape->localEndPlane = float(Vector(shape->direction).dot(shape->second));
}

void __fastcall ConfigurePhysicalDifferential(NativePhysicalFactoryCar* self, void*,
        const foundation::DataBlock*) {
    auto& vehicle = self->base.base;
    const auto* wheels = reinterpret_cast<const NativePhysicalSceneWheel*>(vehicle.wheels.entries);
    vehicle.drivenAxles = 0;
    int driven[4]{};
    int count = 0;
    for (int i = 0; i < vehicle.wheels.count; ++i) {
        const auto& wheel = wheels[i];
        if (!wheel.powered) continue;
        if (count < 4) driven[count] = i;
        ++count;
        if (wheel.segmentIndex < 0 || wheel.segmentIndex >= vehicle.base.segments.count) continue;
        const auto& part = vehicle.base.segments.entries[wheel.segmentIndex];
        vehicle.drivenAxles |= part.localTransform.columns[11] > 0 ? 1u : 2u;
    }

    vehicle.transferNode = 0;
    auto add = [&](int id, int left, int right, std::uint8_t kind, std::uint8_t children) {
        NativeReplayTransferNode node{};
        node.index = id;
        node.left = left;
        node.right = right;
        node.kind = kind;
        node.leftKind = node.rightKind = children;
        if (vehicle.transferNodes.append(node) < 0) throw std::bad_alloc();
    };
    if (count == 2) {
        add(1, driven[0], driven[1], 3, 1);
    } else if (count == 4) {
        add(0, 1, 2, 3, 2);
        add(1, 0, 1, 2, 1);
        add(2, 2, 3, 2, 1);
    } else {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(carSource, 0x4d5);
        diagnostics.FatalWithShutdown("can't create car diff gears");
    }
}

std::int32_t __fastcall PhysicalSegmentMaterial(NativeScoreVehicle* self, void*,
    std::int32_t segment) {
    auto& vehicle = *reinterpret_cast<NativePhysicalVehicleStorage*>(self);
    const auto material = segment == vehicle.base.replayParameter
        ? static_cast<std::int32_t>(vehicle.base.bodyMaterial) : 0; //00489d3c
    if (material > 0) return material;
    const auto count = vehicle.wheels.count;
    if (count <= 0) return 0;
    const auto* wheels = reinterpret_cast<const NativePhysicalSceneWheel*>(vehicle.wheels.entries);
    for (std::int32_t i = 0; i < count; ++i)
        if (wheels[i].segmentIndex == segment) return static_cast<std::int32_t>(vehicle.wheelMaterial);
    return 0;
}
std::int32_t __fastcall PhysicalWheelIndexByName(NativeScoreVehicle* self, void*, const char* name) {
    if (!name) return -1;
    auto& table = reinterpret_cast<NativePhysicalVehicleStorage*>(self)->wheels;
    for (std::int32_t i = 0; i < table.count; ++i) {
        const auto& wheel = reinterpret_cast<const NativePhysicalFactoryWheel*>(table.entries)[i];
        if (std::strcmp(text(wheel.name), name) == 0) return i;
    }
    return -1;
}
void ConfigurePhysicalWheelPresentation(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& document) {
    const auto& configuration = property(document);
    auto& vehicle = self->base.base;
    auto* native = reinterpret_cast<NativeScoreVehicle*>(self);
    vehicle.field4cc = vehicle.field4d0 = -1;
    for (std::int32_t i = 0;; ++i) {
        const auto* wheel = document.GetBlock(i);
        if (!wheel) break;
        const auto* name = wheel->BlockName();
        if (!name || std::strcmp(name, "wheel") != 0 ||
            !wheel->GetBool("handBrake", false)) continue;
        const auto index = native->methods->wheelIndexByName(native,
            wheel->GetStr("name", ""));
        if (vehicle.field4cc == -1) vehicle.field4cc = index;
        else if (vehicle.field4d0 == -1) vehicle.field4d0 = index;
    }
    const float requested = configuration.GetReal("vis_wheelang_smooth", 16);
    const int samples = requested >= 2 && requested < 2147483648.f ? (std::min)(int(requested), 200) : 1;
    if (samples > 1) {
        auto* allocator = GameFoundationBridge::Required().RequiredScoreAllocator();
        auto* history = static_cast<float*>(allocator->methods->allocate(allocator, samples * sizeof(float)));
        if (!history) throw std::bad_alloc();
        std::fill_n(history, samples, 0.f);
        if (vehicle.wheelAngleSamples) lrc_score_host::releaseAnyMemory(vehicle.wheelAngleSamples);
        vehicle.wheelAngleSamples = history;
        vehicle.wheelAngleSampleCount = samples;
        vehicle.wheelAngleSampleCursor = 0;
        vehicle.wheelAngleSampleValue = 0;
    }
    const auto life = configuration.GetReal("wheel_life",
        vehicle.base.initialLife * .125f);
    for (std::int32_t i = 0; i < vehicle.base.segments.count; ++i)
        if (i != vehicle.base.replayParameter) vehicle.base.segments.entries[i].remainingLife = life;
}
void PostInitializePhysicalFactoryGeometry(NativePhysicalFactoryCar* self) {
    LoadPhysicalSegmentGeometry(self, ProfileObject(*self->segmentDefinition));
    auto* native = reinterpret_cast<NativeScoreVehicle*>(self);
    auto* segment = VehicleSelectedSegment(native);
    if (!segment) return;
    auto& vehicle = self->base.base;
    vehicle.initialCenter = vehicle_math::axis(segment->referenceTransform, 3).store();
    const auto inverse = inverseAxes(segment->referenceTransform);
    vehicle.localUp = {float(inverse[3]), float(inverse[4]), float(inverse[5])};
    vehicle.worldUp = {0, 1, 0};
    const auto& wheels = ProfileObject(*self->wheelDefinition);
    ConfigurePhysicalDifferential(self, nullptr, &wheels);
    for (std::int32_t index = 0; index < vehicle.wheels.count; ++index) {
        InitializePhysicalWheel(vehicle.wheels.entries + index, nullptr, native);
        if (vehicle.materialControl.storage.append(index) < 0) throw std::bad_alloc();
    }
    if (vehicle.wheels.count > 8) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(carSource, 0x426);
        diagnostics.FatalImmediate("%s too many wheels %d (only %d allowed)", text(vehicle.base.name),
            vehicle.wheels.count, 8);
    }
    ConfigurePhysicalWheelPresentation(self, wheels);
    ConfigurePhysicalFactorySounds(self, property(ProfileObject(*self->definition)));
}
} // namespace lrc::game
