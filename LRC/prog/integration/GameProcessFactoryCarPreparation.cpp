#include "GameProcessFactoryCarPreparation.h"
#include "GameProcessFoundation.h"
#include "GameProcessVehicleDamageMaterials.h"
#include "GameProcessCarPhysicalResources.h"
#include "GameActorEngine.h"
#include "game/GameVehicleFactory.h"
#include "game/GameVehiclePhysicalLifecycle.h"
#include "game/GameVehicleFactoryLoaders.h"
#include "game/GameVehicleObjectSounds.h"
#include "game/GamePlayer.h"
#include "UserPrefs.h"
#include "recovery/physical_materials.h"
#include <new>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
struct GameProcessFactoryCarPreparation::Storage {
    GameProcessFoundation& foundation;
    GameVehicleFactory& factory;
    GameProcessVehicleDamageMaterials& damage;
    GamePlayerServices& players;
    GamePlayerCarServices& garage;
    GameProcessCarPhysicalResources& resources;
    NativePhysicalFactoryCar* car = nullptr;
    FactoryCarConstructionCloneLease clones;

    Storage(GameProcessFoundation& memory, GameVehicleFactory& vehicles,
        GameProcessVehicleDamageMaterials& damageOwner, GamePlayerServices& pilotNames,
        GamePlayerCarServices& constructedVehicles, GameProcessCarPhysicalResources& carResources)
        : foundation(memory), factory(vehicles), damage(damageOwner), players(pilotNames),
          garage(constructedVehicles), resources(carResources) {}
    void CheckLifetime() const {
        if (&GameFoundationBridge::Required() != &foundation.Bridge() ||
            &GameVehicleFactory::Required() != &factory || &GamePlayerServices::Required() != &players ||
            &GamePlayerCarServices::Required() != &garage || !players.names || !damage.Active() ||
            &car::VehicleScoreDamageServices::Required() != &damage.Services())
            throw std::logic_error("Factory body/wheel storage requires its canonical Foundation/Factory/Garage/player names/damage owners");
        if (damage.Services().materials.ClassCount() <= 0)
            throw std::logic_error("Factory body/wheel storage requires loaded original PhysicalMaterials");
    }
    void CheckPreparation() const {
        if (!resources.VisualOwnerBound())
            throw std::logic_error("Factory body/wheel storage requires genuine CarModel/WheelModel GPU resources; CPU descriptors are not visuals");
        CheckLifetime();
        //These are actual canonical services already composed by the host.
        //No alternate actor registry, math mode, sound cache or World is made.
        (void)GameActorEngineServices::Required();
        (void)UserPreferenceServices::Required();
        (void)GameVehicleObjectSounds::Required();
    }
};

GameProcessFactoryCarPreparation::GameProcessFactoryCarPreparation(GameProcessFoundation& foundation,
    GameVehicleFactory& factory, GameProcessVehicleDamageMaterials& damage, GamePlayerServices& players,
    GamePlayerCarServices& garage, GameProcessCarPhysicalResources& resources)
    : storage_(std::make_unique<Storage>(foundation, factory, damage, players, garage, resources)) {}
GameProcessFactoryCarPreparation::~GameProcessFactoryCarPreparation() { Clear(); }

void GameProcessFactoryCarPreparation::PrepareBodyWheelStorage(const char* name,
    std::uint8_t constructionMode, std::uint8_t enabled) {
    auto& s = *storage_;
    if (s.car) throw std::logic_error("Factory body/wheel storage is already prepared");
    if (!name || !*name) throw std::invalid_argument("Factory body/wheel storage requires an actual Car resource name");
    s.CheckPreparation();
    if (!s.factory.EnsurePhysicsConfiguration())
        throw std::logic_error("Factory body/wheel storage requires actual lazy carcommon.cfg");

    auto& catalog = s.factory.Resources();
    resources::ResourceHandle lease = 0;
    NativePhysicalFactoryCar* address = nullptr;
    bool prefixCompleted = false;
    if (constructionMode) s.factory.state.constructing = 1; //same sole00932a5c
    try {
        lease = catalog.Acquire(name, true);
        if (!lease) throw resources::ResourceError("Original factory Car resource is unavailable");
        const auto& resource = s.resources.CarView(lease); //validate genuine live0x38 owner
        if (!resource.visual || !resource.shassi || !resource.shassi->primary)
            throw resources::ResourceError("Original factory Car requires actual body and wheel visuals");
        (void)s.resources.ShassiView(reinterpret_cast<resources::ResourceHandle>(resource.shassi));
        auto* allocator = s.foundation.Bridge().RequiredScoreAllocator();
        address = static_cast<NativePhysicalFactoryCar*>(allocator->methods->allocate(allocator, 0xa5c));
        if (!address) throw std::bad_alloc();
        ConstructPhysicalFactoryCarStoragePrefix(address,
            reinterpret_cast<NativeVehicleFactoryResource*>(lease), constructionMode, enabled);
        prefixCompleted = true;
        //The finite stage stops before body visual setup. Keep newly cloned
        //outer body/secondary graphs alive separately from native0xa5c storage;
        //source visuals remain borrowed through the acquired Car resource.
        s.clones.Capture(*address);
        PreparePhysicalFactoryBodyWheelStorage(address);

        //The finite result has the descriptor count the real Shassi supplied;
        //allocation failure cannot become an empty successful body/wheel owner.
        const auto& wheelDefinition = ProfileObject(*address->wheelDefinition);
        std::int32_t expectedWheels = 0;
        for (std::int32_t i = 0; i < wheelDefinition.BlockCount(); ++i) {
            const auto* block = wheelDefinition.GetBlock(i);
            if (block && block->BlockName() && !std::strcmp(block->BlockName(), "wheel")) ++expectedWheels;
        }
        if (!expectedWheels || address->base.base.wheels.count != expectedWheels ||
            !address->base.base.base.bodies.count || !address->base.base.base.segments.count)
            throw std::logic_error("Original body/wheel loading did not produce its actual descriptor storage");
        auto* wheels = reinterpret_cast<NativePhysicalFactoryWheel*>(address->base.base.wheels.entries);
        for (std::int32_t i = 0; i < expectedWheels; ++i)
            if (!wheels[i].scene)
                throw std::logic_error("Original wheel SceneInstance construction is incomplete");
        s.car = address;
        lease = 0; //normal derived destruction now owns the factory resource lease
    } catch (...) {
        if (prefixCompleted) UnwindPhysicalFactoryCarConstruction(address);
        s.clones.Clear();
        if (address) lrc_score_host::releaseAnyMemory(address);
        if (lease) catalog.Release(lease);
        if (constructionMode) s.factory.state.constructing = 0;
        throw;
    }
    if (constructionMode) s.factory.state.constructing = 0;
}

bool GameProcessFactoryCarPreparation::BodyWheelPrepared() const noexcept { return storage_->car != nullptr; }
const NativePhysicalFactoryCar* GameProcessFactoryCarPreparation::BodyWheelStorage() const noexcept { return storage_->car; }
void GameProcessFactoryCarPreparation::Clear() {
    auto& s = *storage_;
    if (!s.car) return;
    s.CheckLifetime();
    auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(s.car);
    s.garage.RemoveConstructedVehicleStorage(vehicle);
    DestroyPhysicalFactoryCar(vehicle, nullptr, 1);
    s.car = nullptr;
    s.clones.Clear(); //after real mesh/SceneInstance/member cleanup; never Release(refs0)
}
}
