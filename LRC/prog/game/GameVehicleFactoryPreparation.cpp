#include "GameVehicleFactoryPreparation.h"
#include "GameVehicleGroundClone.h"
#include "integration/GameApplicationSceneLoading.h"
#include "ScoreAffineTransform.h"
#include "GameVehicleSceneServices.h"
#include "GamePlayerActors.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_datablock.h"
#include "GamePhysicalVector.h"
#include <algorithm>
#include <cfloat>
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
// Canonical scene owner is reconstructed in GameActorEngine.cpp.
std::int32_t FindActorSceneNode(NativeActorSceneInstance*, const char*);
}

namespace {
using namespace lrc::game;

struct NativeFactoryHelperTransforms {
    NativeScoreTransform relative;
    NativeScoreTransform configured;
};
static_assert(sizeof(NativeFactoryHelperTransforms) == 0x60);
static_assert(offsetof(NativeFactoryHelperTransforms, configured) == 0x30);

void helperRelativeTransform(const NativePhysicalFactoryCar* car,
        const NativeReplaySegment* segment, NativeDriverTransformOwner* helper,
        const NativeScoreVector* position) {
    auto& transforms = *reinterpret_cast<NativeFactoryHelperTransforms*>(helper);
    auto* p = transforms.configured.columns + 9;
    p[0] = position->x - car->modelOrigin.x;
    p[1] = position->y - car->modelOrigin.y;
    p[2] = position->z - car->modelOrigin.z;
    transforms.relative = RelativePhysicalTransform(segment->referenceTransform, transforms.configured);
}

void partRelativeTransform(const NativeScoreTransform* transform, NativePhysicalObjectStorage& body,
        NativeReplaySegment* segment) {
    segment->referenceTransform = *transform;
    segment->localTransform = RelativePhysicalTransform(body.initialTransform, *transform, true);
    segment->independentTransform = 1;
    segment->collisionMask = &body.collisionMask;
    segment->capsule.radius = 0;
}

void appendHelper(ScoreNativeTable<NativeDriverTransformOwner*>& table,
    NativeDriverTransformOwner* helper) {
    //0055eca7 reloads count after successful reallocation before writing.
    const auto count = table.count;
    if (table.capacity < count + 1) {
        const auto requested = ((count + 8) / 8) * 8;
        auto* allocator = table.allocator;
        auto* entries = static_cast<NativeDriverTransformOwner**>(allocator->methods->reallocate(
            allocator, table.entries, requested * 4));
        const auto bytes = allocator->methods->blockSize(allocator, entries);
        if (!entries) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, allocator, table.count, 1, 4, &helper, 8);
            return;
        }
        table.capacity = bytes >> 2;
        table.entries = entries;
    }
    table.entries[table.count] = helper;
    ++table.count;
}
}

namespace lrc::game {

// Express a world transform in the frame of a physical parent. Projecting
// a configured part uses the opposite accumulation order from a scene node.
// Keep that order for the last bits of the local translation.
NativeScoreTransform RelativePhysicalTransform(const NativeScoreTransform& parent,
        const NativeScoreTransform& world, bool configuredPart) {
    const auto axes = inverseAxes(parent);
    const auto* t = parent.columns + 9;
    NativeScoreTransform result;
    for (int row = 0; row < 3; ++row) {
        const double a = float(axes[row]);
        const double b = row == 1 ? axes[4] : float(axes[row + 3]);
        const double c = axes[row + 6];
        double shift = -(c * t[2] + b * t[1]) - a * t[0];
        if (row != 0) shift = float(shift);
        for (int k = 0; k < 12; k += 3) {
            const auto* v = world.columns + k;
            const double x = float(a) * double(v[0]);
            const double y = float(b) * double(v[1]);
            const double z = float(c) * double(v[2]);
            double value = configuredPart ? z : x;
            if (k == 9) value += shift;
            value += y;
            value += configuredPart ? x : z;
            result.columns[k + row] = float(value);
        }
    }
    return result;
}

NativeReplaySegment* ConstructPhysicalSegment(NativeReplaySegment* self) {
    self->name.capacity = self->name.count = 0;
    self->name.characters = nullptr;
    self->name.allocator = lrc_score_host::stringAllocator;
    if (!self->name.allocator)
        self->name.allocator = lrc_score_host::requiredStringAllocator();
    self->transformOwner = nullptr;
    self->independentTransform = 0;
    self->bodyIndexCapacity = self->bodyIndexCount = 0;
    self->bodyIndices = nullptr;
    self->bodyIndexAllocator = lrc_score_host::scoreAllocator;
    self->elementCapacity = self->elementCount = 0;
    self->elements = nullptr;
    self->elementAllocator = lrc_score_host::scoreAllocator;
    self->storageCapacity = self->storageCount = 0;
    self->storage = nullptr;
    self->storageAllocator = lrc_score_host::scoreAllocator;
    self->wheelIndex = -1;
    const auto positive = FLT_MAX;
    const auto negative = -FLT_MAX;
    self->minimum = {positive, positive, positive};
    self->maximum = {negative, negative, negative};
    self->capsule.minimum = {positive, positive, positive};
    self->capsule.maximum = {negative, negative, negative};
    self->collisionMask = nullptr;
    self->remainingLife = 1.f;
    self->skipContacts = 0;
    self->visualNode = -1;
    //0046eeec leaves all three transforms, mass and opaque fields unwritten.
    return self;
}

static int appendSegment(ScoreNativeTable<NativeReplaySegment>& table) {
    auto at = table.count;
    const auto required = at + 1;
    bool construct = true;
    if (table.capacity < required) {
        const auto requested = required <= table.capacity + 8 ? table.capacity + 8 : required;
        auto* allocator = table.allocator;
        auto* oldEntries = table.entries;
        const auto capacity = allocator->methods->hasCapacity(allocator, oldEntries, requested * sizeof(NativeReplaySegment));
        const auto bytes = allocator->methods->blockSize(allocator, oldEntries);
        if (capacity) {
            //Allocator+1c (007a8814) returns bool. The original00563adf/
            //00563b09 byte-to-pointer store cannot represent its retained
            //allocation; the host's true capacity branch keeps that address.
            table.entries = oldEntries;
            table.capacity = bytes / sizeof(NativeReplaySegment);
            at = table.count;
            table.count = at + 1;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, allocator, table.count, 1, sizeof(NativeReplaySegment), nullptr, 8);
            construct = at >= 0;
        }
    } else table.count = required;
    if (construct) {
        auto* address = table.entries + at;
        if (address) ConstructPhysicalSegment(address);
    }
    return at;
}

NativeReplaySegment* AddPhysicalFactoryPart(NativePhysicalFactoryCar* self,
    const NativeScoreTransform* transform, const NativeScoreString* name) {
    return AddPhysicalBodyPart(self->base.base.base, *transform, *name);
}

NativeReplaySegment* AddPhysicalBodyPart(NativePhysicalObjectStorage& object,
        const NativeScoreTransform& transform, const NativeScoreString& name) {
    auto& table = object.segments;
    const int at = appendSegment(table);
    if (at < 0) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/resFactory\\Car.cpp", 0x289);
        diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n",
            "../..\\LRC/prog/resFactory\\Car.cpp", 0x289, "Car::Loader::add_part", "pi>=0");
    }
    if (at < 0) throw std::bad_alloc();
    auto* segment = table.entries + at;
    segment->transformOwner = reinterpret_cast<NativeReplaySegmentTransformOwner*>(&object);
    const auto* text = name.characters && name.count > 0 ? name.characters : "";
    lrc_score_host::assignString(&segment->name, text);
    partRelativeTransform(&transform, object, segment);
    return segment;
}

int __fastcall AddPhysicalScenePart(NativePhysicalObjectStorage* body, void*,
        const NativeGameSectorNode* node) {
    auto& parts = body->segments;
    const char* text = node->name ? node->name : "";
    for (int i = 0; i < parts.count; ++i) {
        const auto& name = parts.entries[i].name;
        const char* current = name.characters && name.count > 0 ? name.characters : "";
        if (std::strcmp(current, text) == 0) return i;
    }
    const int index = appendSegment(parts);
    if (index < 0) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        constexpr auto* file = "../../\\LRC/prog/car\\physobj.cpp";
        diagnostics.SetContext(file, 562);
        diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n", file, 562,
            "BasePhysObj::add_part", "pi>=0");
        return index;
    }
    auto& segment = parts.entries[index];
    segment.transformOwner = reinterpret_cast<NativeReplaySegmentTransformOwner*>(body);
    segment.referenceTransform = node->world;
    segment.localTransform = RelativePhysicalTransform(body->initialTransform, node->world);
    lrc_score_host::assignString(&segment.name, text);
    segment.independentTransform = node->flags & 1;
    segment.collisionMask = &body->collisionMask;
    segment.capsule.radius = 0;
    if (std::strcmp(text, "car") == 0 || std::strcmp(text, "@root") == 0)
        body->replayParameter = index;
    return index;
}

NativeDriverTransformOwner* CreatePhysicalFactoryHelper(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& block) {
    auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(self);
    if (!VehicleSelectedSegment(vehicle)) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/resFactory\\Car.cpp", 0x5c8);
        diagnostics.FatalWithShutdown("can't create helper %s - no object base part", block.BlockName());
    }
    auto* segment = VehicleSelectedSegment(vehicle); //second native selection after fatal/query
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* helper = static_cast<NativeDriverTransformOwner*>(allocator->methods->allocate(allocator, 0x60));
    if (!helper) throw std::bad_alloc();
    auto& table = self->base.base.helpers;
    const auto previousCount = table.count;
    try {
        auto& transforms = *reinterpret_cast<NativeFactoryHelperTransforms*>(helper);
        auto first = block.GetPoint3("wtm0", {1, 0, 0});
        std::memcpy(transforms.configured.columns, &first, 12);
        auto second = block.GetPoint3("wtm1", {0, 1, 0});
        std::memcpy(transforms.configured.columns + 3, &second, 12);
        auto third = block.GetPoint3("wtm2", {0, 0, 1});
        std::memcpy(transforms.configured.columns + 6, &third, 12);
        auto point = block.GetPoint3("pos", {0, 0, 0});
        NativeScoreVector position;
        std::memcpy(&position, &point, 12);
        helperRelativeTransform(self, segment, helper, &position);
        appendHelper(table, helper);
        if (table.count <= previousCount || !table.entries || table.entries[previousCount] != helper)
            throw std::bad_alloc();
    } catch (...) {
        //0055e7fc ends the native allocation FH state before BLK/math/append.
        //The semantic host's allocation/insertion may throw instead of the
        //native fatal path. Contain that exception without changing successful
        //allocation order or x87 math; published records belong to the Car Tab.
        bool published = false;
        if (table.entries)
            for (auto at = previousCount; at < table.count; ++at)
                if (table.entries[at] == helper) { published = true; break; }
        if (!published) lrc_score_host::releaseAnyMemory(helper);
        throw;
    }
    return helper;
}

void __fastcall SetPhysicalBodyData(NativeScoreVehicle* vehicle, void*,
        std::int32_t index, float weight, const NativeScoreVector* point) {
    auto& body = vehicle->bodies[index];
    body.previous = *point;
    body.position = body.previous;
    body.weight = weight;
    body.inverseWeight = weight == 0 ? 0 : 1.0f / weight;
}

NativePhysicalBodyConstraint* __fastcall SortPhysicalBodyConstraint(
        NativePhysicalBodyConstraint* constraint, void*, std::int32_t a, std::int32_t b) {
    constraint->first = (std::min)(a, b);
    constraint->second = (std::max)(a, b);
    return constraint;
}

std::int32_t __fastcall InsertPhysicalBodyConstraint(
        ScoreNativeTable<NativePhysicalBodyConstraint>* constraints, void*,
        const NativePhysicalBodyConstraint* item) {
    const auto first = (std::min)(item->first, item->second);
    const auto second = (std::max)(item->first, item->second);
    for (int i = 0; i < constraints->count; ++i) {
        const auto& edge = constraints->entries[i];
        if (edge.first == first && edge.second == second) return i;
    }
    return constraints->append(*item);
}

void __fastcall InitializePhysicalSegment(NativeReplaySegment* segment, void*,
        const NativeReplayBody* bodies) {
    using vehicle_math::Vector;
    const int count = segment->bodyIndexCount;
    if (count < 3) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/car\\part.cpp", 138);
        const auto& name = segment->name;
        diagnostics.FatalWithShutdown("not enough mass-points (%d) for \"%s\"", count,
            name.characters && name.count > 0 ? name.characters : "");
        return;
    }
    auto* indices = segment->bodyIndices;
    double mass = 0;
    for (int i = 0; i < count; ++i) mass += bodies[indices[i]].weight;
    segment->weight = float(mass);
    segment->inverseWeight = mass == 0 ? 0 : float(1 / mass);

    // Keep the first edge fixed. The most distant third point gives the
    // best-conditioned frame for reconstructing the pose on each step.
    const Vector origin = bodies[indices[0]].position;
    Vector axis = (Vector(bodies[indices[1]].position) - origin).unit();
    const auto squaredDistance = [&](int i) {
        const Vector delta = Vector(bodies[indices[i]].position) - origin;
        const double projected = delta.dot(axis);
        return delta.squared() - projected * projected;
    };
    int farthest = 2;
    double best = squaredDistance(2);
    axis.x = float(axis.x);
    for (int i = 3; i < count; ++i) {
        const double distance = squaredDistance(i);
        if (distance > best) {
            farthest = i;
            best = distance;
        }
    }
    std::swap(indices[2], indices[farthest]);
    NativeScoreTransform frame;
    VehicleBodyTransform(segment, nullptr, &frame, bodies);
    segment->captureTransform = RelativePhysicalTransform(frame, segment->referenceTransform, true);

    auto& lo = segment->minimum;
    auto& hi = segment->maximum;
    lo = {FLT_MAX, FLT_MAX, FLT_MAX};
    hi = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
    for (int i = 0; i < segment->elementCount; ++i) {
        const auto& element = segment->elements[i];
        for (const auto& point : {element.first, element.second}) {
            const float r = element.radius;
            const NativeScoreVector a{point.x - r, point.y - r, point.z - r};
            const NativeScoreVector b{point.x + r, point.y + r, point.z + r};
            if (a.x > b.x || a.y > b.y || a.z > b.z) continue;
            lo = {(std::min)(lo.x, a.x), (std::min)(lo.y, a.y), (std::min)(lo.z, a.z)};
            hi = {(std::max)(hi.x, b.x), (std::max)(hi.y, b.y), (std::max)(hi.z, b.z)};
        }
    }
}

void CalculatePhysicalConstraintLengths(NativePhysicalFactoryCar* car) {
    CalculatePhysicalConstraintLengths(car->base.base.base);
}

void CalculatePhysicalConstraintLengths(const NativePhysicalObjectStorage& object) {
    const auto* bodies = object.bodies.entries;
    for (int i = 0; i < object.constraints.count; ++i) {
        auto& edge = object.constraints.entries[i];
        if (unsigned(edge.first) >= unsigned(object.bodies.count) ||
            unsigned(edge.second) >= unsigned(object.bodies.count))
            throw std::out_of_range("Vehicle constraint references an unknown mass point");
        const vehicle_math::Vector delta = vehicle_math::Vector(bodies[edge.second].position)
            - bodies[edge.first].position;
        edge.length = float(delta.length());
    }
}

void __fastcall BindPhysicalIndicator(NativeVehicleParameterBinding* self, void*, const char* name,
    NativeActorSceneInstance* setup, const foundation::DataBlock* range) {
    auto* source = reinterpret_cast<NativeActorReferenceObject*>(setup->resource);
    if (source) AddActorReference(source);
    auto* old = reinterpret_cast<NativeActorReferenceObject*>(self->owner);
    self->owner = reinterpret_cast<NativeVehicleParameterOwner*>(source);
    if (source) AddActorReference(source);
    if (old) ReleaseActorReference(old);
    if (source) ReleaseActorReference(source);
    self->handle = FindActorSceneNode(setup, name);
    self->scale = range->GetReal(name, 1.f);
}
void ConfigurePhysicalIndicators(NativePhysicalFactoryCar* self, NativeActorSceneInstance* setup,
        const foundation::DataBlock& range) {
    // Bind in the scene's lookup order, including the shared tachometer node.
    struct Indicator { int index; const char* name; };
    static constexpr Indicator indicators[] = {
        {0, "speedometer"}, {1, "tachometer"}, {2, "turbine_press"}, {3, "oil_press"},
        {4, "fuel"}, {5, "steering_wheel"}, {6, "wiper_r"}, {7, "wiper_l"},
        {8, "gear_arm"}, {9, "handbrake"}, {10, "aramatizator"}, {11, "door_r"},
        {12, "door_l"}, {21, "wheel_left"}, {22, "wheel_right"},
        {13, "def__arrow_fuel"}, {14, "dev_tachometer"}, {15, "def__arrow_spidometr"},
        {16, "def__arrow_water"}, {17, "dev_tachometer"}, {18, "dev_turbine_press"},
        {19, "dev_oil_press"}, {20, "dev_water"}
    };
    auto& bindings = self->base.bindings;
    for (const auto& item : indicators)
        BindPhysicalIndicator(&bindings[item.index], nullptr, item.name, setup, &range);

    auto& seed = GameVehicleFactory::Required().state.indicatorRandom;
    auto random = [&] {
        seed = 0x41c64e6du * seed + 12345u;
        return double((seed >> 16) & 0x7fff) / 32768;
    };
    auto update = [&](int index, double value) {
        const auto& binding = bindings[index];
        UpdateVehicleSceneParameter(binding.owner, nullptr, binding.handle, float(value / binding.scale));
    };
    const float oil = float(random() * 0.3f + 0.3f);
    const double fuel = 1 - random() * 0.2f;
    update(4, fuel);
    update(13, float(fuel));
    update(3, oil);
    update(19, oil);
    update(20, random() * 0.3f + 0.3f);
}

} // namespace lrc::game
