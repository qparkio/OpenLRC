#include "GameApplicationSceneLoadingCalls.h"
#include "GameFoundationBridge.h"
#include "GameProcessSimplePhysicalResources.h"
#include "game/GameVehicleFactoryLoaders.h"
#include "game/GameVehicleFactoryParameters.h"
#include "game/GameVehicleFactoryVisual.h"
#include "game/GameVehicleGroundClone.h"
#include "game/GameVehiclePhysicalLifecycle.h"
#include "game/GameVehiclePhysicalMethods.h"
#include "game/GameVehiclePhysicalStorage.h"
#include <cstddef>
#include <cstring>
#include <new>
#include "game/ScoreReplayServices.h"

namespace lrc::game {

namespace {
// Unlike a drivable car, a simple object owns a single scene instance
// and keeps its SimplePhysObject resource until the physics world drops it.
struct SimpleBody {
    NativePhysicalObjectStorage object;
    NativeSimplePhysicalResource* resource;
};
static_assert(sizeof(SimpleBody) == 0x2a8);

void __fastcall destroySimpleBody(NativeScoreVehicle* vehicle, void*, std::uint32_t flags) {
    auto* body = reinterpret_cast<SimpleBody*>(vehicle);
    if (body->resource) {
        GameVehicleFactory::Required().Resources().Release(
            reinterpret_cast<resources::ResourceHandle>(body->resource));
        body->resource = nullptr;
    }
    DestroyPhysicalObject(vehicle, nullptr, flags);
}

const NativeScoreVehicleMethods& simpleMethods() {
    static const auto methods = [] {
        NativeScoreVehicleMethods entry{};
        // Only the base object's slots are present in this table.
        std::memcpy(&entry, &PhysicalObjectMethods(), offsetof(NativeScoreVehicleMethods, wheelIndexByName));
        entry.destroy = reinterpret_cast<decltype(entry.destroy)>(&destroySimpleBody);
        return entry;
    }();
    return methods;
}

void configureSimpleBody(NativePhysicalObjectStorage& object,
                         const foundation::DataBlock& document, const foundation::DataBlock& property) {
    if (property.GetBool("TraceClip", false)) object.flags |= 0x80;
    const auto minimum = property.GetReal("MinimalImpulse", 0);
    const auto first = property.GetReal("FirstMinimalImpulse", 0);
    object.wakeDuration = minimum * minimum;
    object.wakeTimer = first * first;
    object.wakeRadius = property.GetReal("TouchActivateRadius", 0);
    ConfigurePhysicalBody(object, document, property, document);
    object.remainingLife = object.initialLife;
    LoadSimplePhysicalGeometry(object, document, property);
    auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(&object);
    vehicle->methods->activate(vehicle);
    object.initiallyActive = property.GetBool("Active", false);
}

void refreshPose(NativeScoreVehicle* vehicle, const NativeScoreVector* velocity = nullptr) {
    NativeScoreTransform current;
    vehicle->methods->writeTransform(vehicle, &current);
    if (velocity) {
        auto& physical = *reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
        physical.velocity = *velocity;
        physical.angularVelocity = {};
    }
    vehicle->methods->refreshPose(vehicle);
}
}

// 004864e8. The solver computes velocity from two samples. Reconstruct
// the previous sample using the same timestep as the next physics tick.
void SetSceneVehicleMotion(NativeScoreVehicle& vehicle, const NativeScoreVector& velocity, float step) {
    const double dx = double(velocity.x) * step;
    const double dy = double(velocity.y) * step;
    const double dz = double(velocity.z) * step;
    for (int index = vehicle.bodyCount; index > 0; --index) {
        auto& body = vehicle.bodies[index - 1];
        body.previous = {float(body.position.x - dx), float(body.position.y - dy),
                         float(body.position.z - dz)};
    }
    refreshPose(&vehicle, &velocity);
}

// The physical solver keeps both samples. Resetting only position would
// introduce an impulse on the first frame after placing the object.
void __fastcall SetSceneVehicleTransform00486438(
    NativeScoreVehicle* vehicle, void*, const NativeScoreTransform* transform) {
    const auto& initial = reinterpret_cast<NativePhysicalObjectStorage*>(vehicle)->initialBodyPositions;
    for (int i = 0; i < vehicle->bodyCount; ++i) {
        auto& body = vehicle->bodies[i];
        body.position = body.previous = initial.entries[i];
    }

    vehicle->methods->applyTransform(vehicle, transform);
    refreshPose(vehicle);
}

NativeScoreVehicle* PlaceSimplePhysicalObject(const char* resource, const NativeScoreTransform& matrix,
                                               const char* instanceName, bool forceActive) {
    if (!resource || !*resource) return nullptr;
    auto& resources = GameVehicleFactory::Required().Resources();
    if (resources.ClassId(resource) != 0x83a18609u) return nullptr;
    const auto lease = resources.Acquire(resource, true);
    if (!lease) return nullptr;
    auto* asset = reinterpret_cast<NativeSimplePhysicalResource*>(lease);
    SimpleBody* body = nullptr;
    try {
        if (!asset->definition || !asset->definition->block || !asset->visual) {
            resources.Release(lease);
            return nullptr;
        }
        const auto& document = ProfileObject(*asset->definition->block);
        const auto* property = document.GetBlockByName("Property");
        if (!property) {
            resources.Release(lease);
            return nullptr;
        }
        auto* allocator = lrc_score_host::requiredScoreAllocator();
        void* storage = allocator->methods->allocate(allocator, sizeof(SimpleBody));
        if (!storage) throw std::bad_alloc();
        body = new (storage) SimpleBody{};
        body->resource = asset;
        auto& object = body->object;
        ConstructPhysicalObjectStorage(&object, simpleMethods());
        auto* scene = CreateActorSceneInstance(asset->visual);
        if (!scene) throw std::bad_alloc();
        object.setup = scene;
        scene->renderOwner = VehicleProjectorRenderer();
        object.ground = CreatePhysicalGroundCache();
        if (!object.ground) throw std::bad_alloc();
        configureSimpleBody(object, document, *property);

        auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(body);
        SetSceneVehicleTransform00486438(vehicle, nullptr, &matrix);
        if (instanceName) lrc_score_host::assignString(&object.name, instanceName);
        auto& world = GamePlayerCarServices::Required();
        if (forceActive || object.initiallyActive) world.RegisterActiveVehicle(vehicle);
        else world.RegisterSleepingVehicle(vehicle);
        return vehicle;
    } catch (...) {
        if (body) destroySimpleBody(reinterpret_cast<NativeScoreVehicle*>(body), nullptr, 1);
        else resources.Release(lease);
        throw;
    }
}

}
