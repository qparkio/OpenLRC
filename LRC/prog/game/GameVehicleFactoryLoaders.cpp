#include "GameVehicleFactoryLoaders.h"
#include "GameVehiclePhysicalLoader.h"
#include "GamePhysicalCapsuleMath.h"
#include "GameTrackStorage.h"
#include "GameVehicleFactoryVisual.h"
#include "integration/GameActorEngine.h"
#include "car/VehicleScoreDamage.h"
#include "recovery/physical_materials.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
using Block = foundation::DataBlock;
using Car = NativePhysicalFactoryCar;
using Wheel = NativePhysicalFactoryWheel;
using vehicle_math::Vector;
using track_storage::Text;

const Block& child(const Block& block, const char* name) {
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* found = block.GetBlockByName(name);
    return found ? *found : empty;
}

NativeScoreVector point(const Block& block, const char* key, foundation::Vector3 fallback = {}) {
    const auto p = block.GetPoint3(key, fallback);
    return {p.x, p.y, p.z};
}

NativeScoreVector modelPoint(const Car& car, const Block& block, const char* key = "pos") {
    return (Vector(point(block, key)) - car.modelOrigin).store();
}

NativeScoreTransform transform(const Block& block, NativeScoreVector origin, bool suspension = false) {
    const auto a = point(block, suspension ? "stm0" : "wtm0", {1, 0, 0});
    const auto b = point(block, suspension ? "stm1" : "wtm1", {0, 1, 0});
    const auto c = point(block, suspension ? "stm2" : "wtm2", {0, 0, 1});
    return {{a.x, a.y, a.z, b.x, b.y, b.z, c.x, c.y, c.z, origin.x, origin.y, origin.z}};
}

int materialIndex(const Block& block, int fallback) {
    const auto* name = block.GetStr("material", nullptr);
    return name && *name ? car::VehicleScoreDamageServices::Required().materials.FindMaterial(name) : fallback;
}

struct PartName {
    NativeScoreString value{};
    explicit PartName(const char* name) {
        track_storage::Initialize(value, true);
        lrc_score_host::assignString(&value, name);
    }
    PartName(const PartName&) = delete;
    PartName& operator=(const PartName&) = delete;
    ~PartName() { track_storage::Release(value); }
};

// Chassis points and named suspension links share the same mass-point table.
// Zero mass updates an existing point but never introduces a new one.
int loadPoint(Car& car, const Block& block, const char* name) {
    const auto length = std::strlen(name);
    if (length >= sizeof(NativeReplayBody::name))
        throw std::length_error("Vehicle mass-point name exceeds 31 bytes");
    auto& bodies = car.base.base.base.bodies;
    const auto mass = block.GetReal("mass", 0);
    int index = -1;
    if (length) {
        for (int i = 0; i < bodies.count; ++i) {
            if (std::strncmp(bodies.entries[i].name, name, sizeof(NativeReplayBody::name)) == 0) {
                index = i;
                break;
            }
        }
    }
    if (index < 0) {
        if (mass == 0) return -1;
        index = bodies.appendUninitialized(1);
        if (index < 0) throw std::bad_alloc();
    }
    const auto position = modelPoint(car, block);
    SetPhysicalBodyData(reinterpret_cast<NativeScoreVehicle*>(&car), nullptr, index, mass, &position);
    std::memcpy(bodies.entries[index].name, name, length + 1);
    return index;
}

int loadDamageGroup(VehicleScoreDamage& damage, const Block& block) {
    const int count = block.BlockCount();
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* nodes = static_cast<NativeVehicleDamageNode*>(
        allocator->methods->allocate(allocator, count * sizeof(NativeVehicleDamageNode)));
    if (count && !nodes) throw std::bad_alloc();
    try {
        for (int i = 0; i < count; ++i) {
            const auto& part = *block.GetBlock(i);
            const PartName name(part.GetStr("name", ""));
            const auto node = damage.mesh->methods->findPart(damage.mesh, &name.value);
            nodes[i] = {node, node == -1 ? 0.f : part.GetReal("level", 100.f) * .01f};
        }
        ScoreNativeTable<NativeVehicleDamageNodes> groups{damage.contactCapacity,
            damage.contactCount, damage.contacts, damage.contactAllocator};
        const int index = groups.append({nodes, count});
        if (index < 0) throw std::bad_alloc();
        damage.contactCapacity = groups.capacity;
        damage.contactCount = groups.count;
        damage.contacts = groups.entries;
        return index;
    } catch (...) {
        if (nodes) allocator->methods->release(allocator, nodes);
        throw;
    }
}

void loadCarCapsule(Car& car, NativeReplaySegment& segment, const Block& block) {
    auto& object = car.base.base.base;
    const int material = materialIndex(block, int(object.bodyMaterial));
    const auto world = transform(block, modelPoint(car, block));
    const auto local = RelativePhysicalTransform(segment.referenceTransform, world, true);
    const auto first = TransformLocalPoint(local, point(block, "p0"));
    const auto second = TransformLocalPoint(local, point(block, "p1"));
    const float scale = float(vehicle_math::axis(local, 0).length());
    const auto capsule = vehicle_math::makeCapsule(first, second, double(scale) * block.GetReal("radius", 0));
    const int group = car.base.damage ? loadDamageGroup(*car.base.damage, block) : -1;
    AssignPhysicalCapsule(object, segment, capsule, block.GetStr("name", ""),
        {material, 0, {}, std::uint32_t(group)});
}

void loadWheelScene(Car& car, Wheel& wheel, int slot) {
    // A freshly cloned secondary resource can start at zero references. The
    // scene constructor takes its first reference. Never release it beforehand.
    auto* resource = slot ? reinterpret_cast<NativeActorSceneResource*>(car.secondaryVisual)
                          : reinterpret_cast<NativeActorSceneResource*>(car.base.additionalResource);
    if (!resource) return;
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* scene = static_cast<NativeActorSceneInstance*>(
        allocator->methods->allocate(allocator, sizeof(NativeActorSceneInstance)));
    if (!scene) throw std::bad_alloc();
    try {
        wheel.scene = ConstructActorSceneInstance(scene, resource);
    } catch (...) {
        allocator->methods->release(allocator, scene);
        throw;
    }
    wheel.wheelNode = FindActorSceneNode(wheel.scene, "wheel");
    wheel.suspensionNode = FindActorSceneNode(wheel.scene, "suspension");
}

void configureWheel(Car& car, Wheel& wheel, const char* name, const Block& block) {
    auto& object = car.base.base.base;
    const auto& defaults = GameVehicleFactory::Required().state.wheelDefaults;
    const auto low = modelPoint(car, child(block, "pt_al"));
    const auto high = modelPoint(car, child(block, "pt_ah"));
    lrc_score_host::assignString(&wheel.name, name);
    wheel.configured = transform(block, modelPoint(car, block, "wtm3"));
    const auto& suspension = object.segments.entries[wheel.segmentIndex];
    wheel.local = RelativePhysicalTransform(suspension.referenceTransform, wheel.configured);
    wheel.replayValueD4 = 0;
    wheel.steerable = block.GetBool("control");
    wheel.powered = block.GetBool("powered");
    wheel.springCoefficient = block.GetReal("sprk", defaults.springCoefficient);
    wheel.maximumSpringOffset = block.GetReal("maxsprofs", defaults.maximumSpringOffset);
    wheel.maximumAmplitudeSpeed = block.GetReal("maxabsvel", defaults.maximumAmplitudeSpeed);
    wheel.positiveResistance = block.GetReal("abskpos", defaults.positiveResistance);
    wheel.negativeResistance = block.GetReal("abskneg", defaults.negativeResistance);
    wheel.inertia = block.GetReal("momj", defaults.inertia);
    constexpr float turn = 6.283185307179586f;
    wheel.maximumSpeed = turn * block.GetReal("maxwspeed", defaults.maximumSpeed / turn);
    wheel.mobility = block.GetReal("mobility", defaults.mobility);

    const auto* points = object.bodies.entries;
    const Vector start = points[wheel.bodyIndices[2]].position;
    const auto axis = (Vector(points[wheel.bodyIndices[3]].position) - start).unit();
    const auto project = [&](Vector p) { return float((p - start).dot(axis)); };
    wheel.springMinimum = project(low);
    wheel.springMaximum = project(high);
    wheel.springPosition = project(points[wheel.bodyIndices[0]].position);
    wheel.springPosition = float(double(block.GetReal("sprofs", 0)) + defaults.springOffset + wheel.springPosition);
    if (wheel.springMinimum > wheel.springMaximum) std::swap(wheel.springMinimum, wheel.springMaximum);
    wheel.replayValueCC = 0;
    wheel.capsuleHalfLength = block.GetReal("capsulesLength", .7f) * .5f;
    loadWheelScene(car, wheel, block.GetInt("modelSlot", 0));
}

void buildWheelCapsules(Car& car, NativeReplaySegment& segment, const Block& wheel, int material) {
    auto& object = car.base.base.base;
    const auto length = wheel.GetReal("capsulesLength", .7f);
    const auto radius = wheel.GetReal("capsulesRadius", .1f);
    const int count = wheel.GetInt("capsulesCount", 6);
    const float span = length * .5f - radius;
    constexpr float pi = 3.141592653589793f;
    // Rotate a diameter through half a turn. Compare the next angle before
    // rounding it for the next iteration, including the original final spoke.
    float angle = 0;
    for (;;) {
        const double s = std::sin(double(angle));
        const float c = float(std::cos(double(angle)));
        const NativeScoreVector first{float(s * span), c * span, 0};
        const NativeScoreVector second{float(s) * -span, c * -span, 0};
        AssignPhysicalCapsule(object, segment, vehicle_math::makeCapsule(first, second, radius, true),
            "wheelCapsule@10", {material, 0, {}, ~0u});
        if (count <= 0) break;
        const double next = angle + double(pi) / float(count);
        if (next >= pi || float(next) <= angle) break;
        angle = float(next);
    }
    AssignPhysicalCapsule(object, segment, vehicle_math::makeCapsule({}, {}, .5 * length),
        "wheelCapsule@01", {material, 0, {}, ~0u});
}

NativeScoreVector wheelOffset(const NativeScoreTransform& matrix, Vector delta) {
    const auto inverse = inverseAxes(matrix);
    // The first row uses the unrounded displacement. The two other rows
    // project the stored single-precision offset.
    const NativeScoreVector d = delta.store();
    return {float(float(inverse[0])*delta.x + float(inverse[3])*delta.y + inverse[6]*delta.z),
            float(double(float(inverse[1]))*d.x + double(float(inverse[4]))*d.y + inverse[7]*d.z),
            float(double(float(inverse[2]))*d.x + double(float(inverse[5]))*d.y + double(float(inverse[8]))*d.z)};
}

void loadWheel(Car& car, const Block& block, const Block& properties) {
    auto& vehicle = car.base.base;
    auto& object = vehicle.base;
    const char* name = block.GetStr("name", "");
    const auto origin = modelPoint(car, child(block, "suspension"));
    const auto world = transform(block, origin, true);
    const PartName suspension((std::string("suspension") + name).c_str());
    auto& segment = *AddPhysicalFactoryPart(&car, &world, &suspension.value);
    buildWheelCapsules(car, segment, block, materialIndex(properties, vehicle.wheelMaterial));

    constexpr const char* links[] = {"linkpt_a", "linkpt_b", "linkpt_c", "linkpt_d", "linkpt_w"};
    int indices[5];
    for (int i = 0; i < 5; ++i)
        indices[i] = loadPoint(car, child(block, links[i]), (std::string(links[i]) + name).c_str());
    // An incomplete wheel still contributes its suspension geometry and mass
    // points. Publish the wheel only once all five links exist.
    for (int index : indices) if (index < 0) return;
    if (object.replayParameter >= unsigned(object.segments.count))
        throw std::logic_error("No chassis for the wheel suspension");
    const auto& chassis = object.segments.entries[object.replayParameter];
    const int at = vehicle.wheels.appendUninitialized(1);
    if (at < 0) throw std::bad_alloc();
    static_assert(sizeof(Wheel) == sizeof(NativeScoreWheel));
    auto& wheel = *new (vehicle.wheels.entries + at) Wheel{};
    track_storage::Initialize(wheel.name, true);
    wheel.wheelNode = wheel.suspensionNode = -1;
    std::copy_n(indices, 5, wheel.bodyIndices);
    wheel.segmentIndex = object.segments.count - 1;
    wheel.referenceSegment = int(object.replayParameter);
    segment.wheelIndex = at;

    const auto* points = object.bodies.entries;
    const Vector anchor = points[indices[0]].position;
    const Vector offset = Vector(points[indices[4]].position) - anchor;
    wheel.position = wheel.relativePosition = wheelOffset(chassis.referenceTransform, offset);
    configureWheel(car, wheel, name, block);
    const auto axle = Vector(points[indices[1]].position) - anchor;
    wheel.positiveOrientation = offset.unit().cross(axle.unit()).unit().z > 0;
}

bool isWheel(const Block& block) {
    const char* name = block.BlockName();
    return name && std::strcmp(name, "wheel") == 0;
}
} // namespace

// A simple prop has one rigid part. Its capsules already use part-local
// coordinates and line indices directly address the mass points in the file.
void LoadSimplePhysicalGeometry(NativePhysicalObjectStorage& object,
                                const Block& document, const Block& property) {
    const auto& base = child(document, "basePart");
    const auto& physics = child(document, "phys");
    const auto& points = child(physics, "points");
    const auto& lines = child(physics, "lines");
    if (points.BlockCount() < 3)
        throw std::invalid_argument("Simple physical object needs at least three mass points");

    object.initialTransform = transform(base, point(base, "wtm3", {1, 0, 0}));
    lrc_score_host::assignString(&object.name, property.GetStr("BasePartName", ""));
    auto& part = *AddPhysicalBodyPart(object, object.initialTransform, object.name);
    object.replayParameter = 0;
    for (int i = 0; i < base.BlockCount(); ++i) {
        const auto& block = *base.GetBlock(i);
        if (!block.BlockName() || std::strcmp(block.BlockName(), "capsule") != 0) continue;
        const auto capsule = vehicle_math::makeCapsule(
            point(block, "p0"), point(block, "p1"), block.GetReal("radius", 0));
        AssignPhysicalCapsule(object, part, capsule, block.GetStr("name", ""),
            {materialIndex(block, -1), 0, {}, ~0u});
    }
    if (!part.elementCount)
        throw std::invalid_argument("Simple physical object has no collision capsules");

    double mass = 0;
    for (int i = 0; i < points.BlockCount(); ++i) {
        const auto& block = *points.GetBlock(i);
        const auto* name = block.GetStr("name", "");
        const auto length = std::strlen(name);
        NativeReplayBody body{};
        if (length >= sizeof(body.name))
            throw std::length_error("Object mass-point name exceeds 31 bytes");
        std::memcpy(body.name, name, length + 1);
        body.position = body.previous = point(block, "pos");
        body.weight = block.GetReal("mass", 0);
        body.inverseWeight = body.weight == 0 ? 0 : 1.f / body.weight;
        mass += body.weight;
        const int index = object.bodies.append(body);
        if (index < 0) throw std::bad_alloc();
        AppendPhysicalPointIndex(part, index);
    }
    if (mass <= 0) throw std::invalid_argument("Simple physical object has no mass");
    object.mass = float(mass);
    object.inverseTotalWeight = float(1 / mass);
    for (int i = 0; i < lines.ParamCount(); ++i) {
        if (lines.GetParamType(i) != foundation::ParamType::IPoint2) continue;
        const auto pair = lines.GetIPoint2(i);
        if (pair.x < 0 || pair.x >= object.bodies.count || pair.y < 0 || pair.y >= object.bodies.count)
            throw std::out_of_range("Physical constraint references an unknown mass point");
        NativePhysicalBodyConstraint edge{};
        SortPhysicalBodyConstraint(&edge, nullptr, pair.x, pair.y);
        if (InsertPhysicalBodyConstraint(&object.constraints, nullptr, &edge) < 0)
            throw std::bad_alloc();
    }
    InitializePhysicalSegment(&part, nullptr, object.bodies.entries);
    CalculatePhysicalConstraintLengths(object);
    FinishSimplePhysicalObject(object, property);
}

void LoadPhysicalFactorySegments(Car* self, const Block& document) {
    auto& object = self->base.base.base;
    const auto& base = child(document, "basePart");
    object.initialTransform = transform(base, modelPoint(*self, base, "wtm3"));
    lrc_score_host::assignString(&object.name, "car");
    auto& chassis = *AddPhysicalFactoryPart(self, &object.initialTransform, &object.name);
    object.replayParameter = object.segments.count - 1;

    const auto& physical = child(document, "phys");
    const auto& points = child(physical, "points");
    for (int i = 0; i < points.BlockCount(); ++i) {
        const auto& block = *points.GetBlock(i);
        loadPoint(*self, block, block.GetStr("name", ""));
    }
    const auto& lines = child(physical, "lines");
    for (int i = 0; i < lines.ParamCount(); ++i) {
        const auto link = lines.GetIPoint2(i);
        NativePhysicalBodyConstraint edge{};
        SortPhysicalBodyConstraint(&edge, nullptr, link.x, link.y);
        if (InsertPhysicalBodyConstraint(&object.constraints, nullptr, &edge) < 0)
            throw std::bad_alloc();
    }
    for (int i = 0; i < base.BlockCount(); ++i)
        loadCarCapsule(*self, chassis, *base.GetBlock(i));
}

void LoadPhysicalFactoryWheels(Car* self, const Block& document) {
    for (int i = 0; i < document.BlockCount(); ++i) {
        const auto& block = *document.GetBlock(i);
        if (isWheel(block)) loadWheel(*self, block,
            child(document, GameVehicleFactory::Required().state.propertyName));
    }
}

void LoadPhysicalFactoryHelperBodyLinks(Car* self, const Block&, const Block& document) {
    auto& object = self->base.base.base;
    const int initial = object.bodies.count;
    std::vector<NativeReplaySegment*> owners(initial);
    for (int i = 0; i < document.BlockCount(); ++i) {
        const auto& wheel = *document.GetBlock(i);
        if (!isWheel(wheel)) continue;
        const char* suffix = wheel.GetStr("name", "");
        const std::string name = std::string("suspension") + suffix;
        NativeReplaySegment* suspension = nullptr;
        for (int k = 0; k < object.segments.count; ++k) {
            auto& part = object.segments.entries[k];
            if (name == Text(part.name)) {
                suspension = &part;
                break;
            }
        }
        for (int j = 0; j < wheel.BlockCount(); ++j) {
            const auto& helper = *wheel.GetBlock(j);
            const auto* prefix = helper.BlockName();
            if (!prefix || !std::strcmp(prefix, "suspension") ||
                !std::strcmp(prefix, "pt_al") || !std::strcmp(prefix, "pt_ah")) continue;
            const int index = loadPoint(*self, helper, (std::string(prefix) + suffix).c_str());
            if (index < 0 || !suspension || !std::strcmp(prefix, "linkpt_c") ||
                !std::strcmp(prefix, "linkpt_d")) continue;
            if (index >= int(owners.size())) owners.resize(index + 1);
            owners[index] = suspension;
        }
    }
    auto* main = VehicleSelectedSegment(reinterpret_cast<NativeScoreVehicle*>(self));
    for (int i = 0; i < int(owners.size()); ++i) {
        auto* owner = owners[i];
        if (!owner && i >= initial) continue;
        if (!owner) owner = main;
        if (!owner) throw std::logic_error("No chassis for the mass point");
        AppendPhysicalPointIndex(*owner, i);
    }
}
} // namespace lrc::game
