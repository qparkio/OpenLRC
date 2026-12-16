#pragma once

#include "GameProcessCarComponentResources.h"
#include "game/GameGarageVisualServices.h"
#include <memory>
#include <string>
#include <vector>

namespace lrc::game {
class GameProcessCarPhysicalResources;
struct NativeCarPhysicalResourceMethods {
    void (__thiscall* initialize)(void*, const std::int32_t*, std::int32_t);
    void (__thiscall* destroy)(void*, std::uint32_t);
    void* (__thiscall* getResource)(void*); //00546228: returns this, not visual+14
};
struct NativeCarShassiResource {
    const NativeCarPhysicalResourceMethods* methods; //009dc2b8
    std::int32_t resourceId, canonicalId;
    NativeCarDataDefinition* definition;
    std::uint32_t references; //factory acquisitions, separate from DObjects
    NativeGarageVisualResource* primary; //+14, genuine WheelModel
    NativeGarageVisualResource* secondary; //+18, genuine optional visual
};
struct NativeCarPhysicalResource {
    const NativeCarPhysicalResourceMethods* methods; //009dc3f0
    std::int32_t resourceId, canonicalId;
    NativeCarDataDefinition* definition;
    std::uint32_t references; //+10, also the original factory's cloneMode view
    NativeGarageVisualResource* visual; //+14, one genuine retained DObject
    NativeActorReferenceObject* secondaryVisual; //+18, original reserved member
    NativeCarDataResource* control; //+1c, retained factory handles
    NativeCarDataResource* damage; //+20
    NativeCarEngineResource* engine; //+24
    resources::ResourceHandle reservedResource28; //original init ignores ref1
    NativeCarDataResource* gearbox; //+2c
    NativeCarDataResource* physics; //+30
    NativeCarShassiResource* shassi; //+34
};

// This callback must validate ownership of a genuine initialized CarModel or
// WheelModel handle and return that owner's actual0x60 native visual. A CPU
// graph, prefix-only object or semantic DObject cannot satisfy this boundary.
// Its owner must outlive all Shassi/Car instances and retained model DObjects.
struct GameCarPhysicalVisualBindings {
    void* context;
    NativeGarageVisualResource& (*requireOwnedVisual)(void*, resources::ResourceHandle, std::uint32_t classId);
};
struct CarPhysicalReferenceData {
    std::int32_t resourceId;
    std::uint32_t classId;
    std::string name;
};

// Genuine definition/BLK preparation, separately named and never a Car handle.
// Destroy this object while the shared Foundation/Profile bridge is alive.
class CarPhysicalPreparedData final {
public:
    ~CarPhysicalPreparedData();
    CarPhysicalPreparedData(const CarPhysicalPreparedData&) = delete;
    CarPhysicalPreparedData& operator=(const CarPhysicalPreparedData&) = delete;
    const NativeCarDataDefinition& Definition() const noexcept;
    const foundation::DataBlock& Properties() const;
    std::uint32_t classId = 0;
    std::int32_t resourceId = -1, canonicalId = -1, endPosition = 0;
    std::vector<CarPhysicalReferenceData> references;
private:
    friend class GameProcessCarPhysicalResources;
    explicit CarPhysicalPreparedData(NativeCarDataDefinition*) noexcept;
    NativeCarDataDefinition* definition_;
};

// Real acquisitions of the five available leaf/Engine components of a Car
// descriptor. This is an independent CPU lease, not a0x38 Car instance. It
// retains the original resource-factory handles and releases them at teardown.
// Destroy it before CarComponent/Data/Tuner resource owners and GameResources.
class CarPhysicalComponentLease final {
public:
    ~CarPhysicalComponentLease();
    CarPhysicalComponentLease(const CarPhysicalComponentLease&) = delete;
    CarPhysicalComponentLease& operator=(const CarPhysicalComponentLease&) = delete;
    const NativeCarDataResource& Control() const;
    const NativeCarDataResource& Damage() const;
    const NativeCarEngineResource& Engine() const;
    const NativeCarDataResource& Gearbox() const;
    const NativeCarDataResource& Physics() const;
private:
    friend class GameProcessCarPhysicalResources;
    struct State;
    explicit CarPhysicalComponentLease(std::unique_ptr<State>) noexcept;
    std::unique_ptr<State> state_;
};

// Native Car0B801831 and CarShassiC07BA322 resource factories. This owner does
// not construct physicalCar0xa5c, register bodies/wheels, step World, or own a
// second ground/currentVehicle/scene cell. Original0055f14c remains the sole
// physical constructor and still requires its actual downstream services.
class GameProcessCarPhysicalResources final {
public:
    GameProcessCarPhysicalResources(GameProcessFoundation&, resources::GameResources&,
        GameProcessCarDataResources&, GameProcessCarComponentResources&);
    ~GameProcessCarPhysicalResources();
    GameProcessCarPhysicalResources(const GameProcessCarPhysicalResources&) = delete;
    GameProcessCarPhysicalResources& operator=(const GameProcessCarPhysicalResources&) = delete;
    void BindVisualOwner(GameCarPhysicalVisualBindings);
    bool VisualOwnerBound() const noexcept;
    void Register(); //rejects before publishing either factory without visuals
    resources::GameResourceFactory& Factory(std::uint32_t classId);
    std::unique_ptr<CarPhysicalPreparedData> PrepareCpuData(std::uint32_t classId,
        std::int32_t resourceId, std::int32_t canonicalId, resources::ResourcePackInput&,
        const std::int32_t* referenceIds, std::int32_t referenceCount);
    std::unique_ptr<CarPhysicalComponentLease> PrepareAvailableComponents(const CarPhysicalPreparedData&);
    const NativeCarPhysicalResource& CarView(resources::ResourceHandle) const;
    const NativeCarShassiResource& ShassiView(resources::ResourceHandle) const;
    std::size_t DefinitionCount(std::uint32_t classId) const;
    std::size_t InstanceCount(std::uint32_t classId) const;
    void FreeUnused(); //Car first, then Shassi; canonical/factory refs separate
    void Shutdown(); //after physical borrowers; before models/components/data
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeCarPhysicalResourceMethods) == 0x0c);
static_assert(sizeof(NativeCarShassiResource) == 0x1c);
static_assert(sizeof(NativeCarPhysicalResource) == 0x38);
static_assert(offsetof(NativeCarShassiResource, definition) == 0x0c);
static_assert(offsetof(NativeCarShassiResource, primary) == 0x14);
static_assert(offsetof(NativeCarPhysicalResource, references) == 0x10);
static_assert(offsetof(NativeCarPhysicalResource, control) == 0x1c);
static_assert(offsetof(NativeCarPhysicalResource, engine) == 0x24);
static_assert(offsetof(NativeCarPhysicalResource, physics) == 0x30);
static_assert(offsetof(NativeCarPhysicalResource, shassi) == 0x34);
static_assert(offsetof(NativeCarPhysicalResource, visual) == offsetof(NativeVehicleFactoryResource, visual));
static_assert(offsetof(NativeCarPhysicalResource, references) == offsetof(NativeVehicleFactoryResource, cloneMode));
static_assert(offsetof(NativeCarPhysicalResource, shassi) == offsetof(NativeVehicleFactoryResource, component34));
}
