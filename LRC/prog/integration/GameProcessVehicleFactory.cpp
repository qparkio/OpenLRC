#include "GameProcessVehicleFactory.h"
#include "GameProcessFoundation.h"
#include "GameProcessScenePreparation.h"
#include "game/GamePlayer.h"
#include "LrcLog.h"
#include <stdexcept>

namespace lrc::game {
namespace {
//00503fcc installs a real CRT exit callback that retains this address. Keep
//these two native globals outside the semantic owner's allocated State.
struct PlacementProcessStorage {
    std::uint32_t initialized = 0; //0093202c, PE BSS
    NativeVehiclePlacementRegistry registry{}; //00932034, PE BSS
    bool exitRegistered = false;
};
PlacementProcessStorage placementStorage;

void releasePlacementStorage(void* context) {
    auto& storage = *static_cast<PlacementProcessStorage*>(context);
    auto& table = storage.registry.placements;
    if (!table.entries) return;
    LrcLog("[VEHICLE_FACTORY] Releasing native placement storage: count=%d capacity=%d\n",
        table.count, table.capacity);
    //00503f70 releases only the Tab allocation. The process host drains its
    //exit registrations before ExitProcess, which skips std::atexit. Clear
    //the released pointer so a later CRT callback cannot release it twice.
    table.release();
}
}

struct GameProcessVehicleFactory::State {
    GameProcessFoundation& foundation;
    std::uint8_t constructing = 0; //00932a5c, PE BSS
    std::uint8_t toggleSoundOnCreate = 1; //0092a778
    float timestep = 0.01f; //0092a764, stored0x3c23d70a
    //CRT00438d6c..00438d78 ->006df30c(filename009c3980, preload0).
    //Scene004aa5ac uses a separate local resources/phys.cfg reader.
    const char* physicsConfigFile = "resources/cars/carcommon.cfg"; //00930c54
    std::uint8_t physicsConfigLoaded = 0; //00930c58, PE BSS
    const char* propertyName = "Property"; //0092adf8 ->009dc6b8
    float windowBreakDamage = 3.0f; //0092a7b0
    float windowNoneDamage = 5.0f; //0092a7b4
    NativeVehicleWheelDefaults wheelDefaults{}; //009317f4..00931814, PE BSS
    std::uint8_t useWheelLimit = 1; //0092a798
    float physicsVisibilityCoefficient = 1.0f; //0092a744
    NativePhysicalClasses physicalClasses{}; //009312c0..cc, scene-owned initialization
    GameVehicleFactory factory;
    bool active = false;

    State(GameProcessFoundation& memory, resources::GameResources& resources,
        GamePlayerCarServices& garage, NativeVehicleGroundRegistry& ground)
        : foundation(memory), factory({placementStorage.initialized, placementStorage.registry,
            constructing, toggleSoundOnCreate, timestep, ground.meshes, ground.revision,
            physicsConfigFile, physicsConfigLoaded, propertyName, windowBreakDamage,
            windowNoneDamage, wheelDefaults, useWheelLimit, physicsVisibilityCoefficient,
            physicalClasses, memory.AnimationRandom()}, memory.Bridge(), resources, garage) {}
};

GameProcessVehicleFactory::GameProcessVehicleFactory(GameProcessFoundation& foundation,
    resources::GameResources& resources, GamePlayerCarServices& garage,
    GameProcessScenePreparation& scene)
    : state_(std::make_unique<State>(foundation, resources, garage, scene.GroundRegistry())) {}
GameProcessVehicleFactory::~GameProcessVehicleFactory() = default;

void GameProcessVehicleFactory::Activate() {
    auto& state = *state_;
    if (state.active) return;
    //BindPhysicalLifecycleOwners captures this exact player-name map. Check
    //it before Factory::Activate publishes its service pointer.
    (void)GamePlayerServices::Required();
    (void)state.foundation.Bridge().RequiredScoreAllocator();
    if (!placementStorage.exitRegistered) {
        const auto exits = state.foundation.Exits();
        exits.add(exits.context, &releasePlacementStorage, &placementStorage);
        placementStorage.exitRegistered = true;
    }
    state.factory.Activate();
    state.active = true;
    LrcLog("[VEHICLE_FACTORY] Native owner composed: shared ground=%p revision=%p random=%p; placements remain lazy\n",
        static_cast<void*>(&state.factory.state.groundMeshes),
        static_cast<void*>(&state.factory.state.groundRevision),
        static_cast<void*>(&state.factory.state.indicatorRandom));
}
void GameProcessVehicleFactory::Shutdown() {
    releasePlacementStorage(&placementStorage);
    //Native profile/garage exit callbacks can still release physical cars
    //through GameVehicleFactory::Required(). Keep it active until process exit.
}
GameVehicleFactory& GameProcessVehicleFactory::Factory() noexcept { return state_->factory; }
NativeVehiclePlacementRegistry& GameProcessVehicleFactory::PlacementRegistry() {
    if (!state_->active) throw std::logic_error("The process physical factory must be active before placement access");
    return state_->factory.PlacementRegistry();
}
}
