#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicalCallbacks.h"
#include "GameVehiclePhysicalInertia.h"
#include "GameVehiclePhysicalParticles.h"
#include "GameCarPlayerClasses.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameVehiclePhysicalRuntime* activePhysicalRuntime;
NativeGameCarNetwork* canonicalCarNetwork;
NativeGameCarNetworkMetadata* canonicalCarNetworkMetadata;
void ValidateCarNetworkRuntimeStorage(NativeGameCarNetwork& network,NativeGameCarNetworkMetadata& metadata) {
    if(canonicalCarNetwork && (canonicalCarNetwork!=&network || canonicalCarNetworkMetadata!=&metadata))
        throw std::logic_error("Physical runtime must borrow the canonical CRT CarNetwork storage");
}

}

void BindGameCarNetworkStorage(NativeGameCarNetwork& network,NativeGameCarNetworkMetadata& metadata) {
    if(canonicalCarNetwork && (canonicalCarNetwork!=&network || canonicalCarNetworkMetadata!=&metadata))
        throw std::logic_error("Another canonical CRT CarNetwork is already bound");
    if(activePhysicalRuntime && (&activePhysicalRuntime->state.carNetwork!=&network ||
        &activePhysicalRuntime->state.carNetworkMetadata!=&metadata))
        throw std::logic_error("CRT CarNetwork storage differs from the active physical runtime");
    canonicalCarNetwork=&network;canonicalCarNetworkMetadata=&metadata;
}
void UnbindGameCarNetworkStorage(NativeGameCarNetwork& network) {
    if(canonicalCarNetwork!=&network)return;
    if(activePhysicalRuntime)
        throw std::logic_error("Physical runtime must deactivate before CRT CarNetwork storage");
    canonicalCarNetwork=nullptr;canonicalCarNetworkMetadata=nullptr;

}

GameVehiclePhysicalRuntime::GameVehiclePhysicalRuntime(NativePhysicalRuntimeState nativeState,
    GameVehiclePhysicsWorld& nativeWorld, GameVehiclePhysicsControls& nativeControls,
    GameVehicleFactory& nativeFactory, GameVehicleSceneServices& nativeScene,
    GameVehicleWheelEffects& nativeWheelEffects, GameCubemapServices& nativeCubemap,
    GameApplicationSceneServices& nativeApplicationScene,physics::PhysicalMaterials& nativeMaterials)
    : state(nativeState), world(nativeWorld), controls(nativeControls), factory(nativeFactory),
      scene(nativeScene), wheelEffects(nativeWheelEffects), cubemap(nativeCubemap),
      applicationScene(nativeApplicationScene),materialViews(nativeMaterials) {}
GameVehiclePhysicalRuntime::~GameVehiclePhysicalRuntime() { Deactivate(); }
void GameVehiclePhysicalRuntime::Activate() {
    if (activePhysicalRuntime && activePhysicalRuntime != this)
        throw std::logic_error("Another physical runtime binding is already active");
    ValidateCarNetworkRuntimeStorage(state.carNetwork, state.carNetworkMetadata);
    activePhysicalRuntime = this;
}
void GameVehiclePhysicalRuntime::Deactivate() noexcept {
    if (activePhysicalRuntime == this) activePhysicalRuntime = nullptr;
}
GameVehiclePhysicalRuntime& GameVehiclePhysicalRuntime::Required() {
    if (!activePhysicalRuntime)
        throw std::logic_error("The physical runtime binding is not active");
    return *activePhysicalRuntime;
}

NativeGameCarNetwork* CurrentGameCarNetwork() {
    return canonicalCarNetwork ? canonicalCarNetwork :
        (activePhysicalRuntime ? &activePhysicalRuntime->state.carNetwork : nullptr);
}
void __cdecl InitializeGameCarNetworkCRT() {
    auto* network = CurrentGameCarNetwork();
    if (!network) throw std::logic_error("CarNetwork storage is not bound");
    auto& metadata = canonicalCarNetworkMetadata ? *canonicalCarNetworkMetadata :
        activePhysicalRuntime->state.carNetworkMetadata;
    metadata = {{0, 1, 0xd89b17a4u, 0x37db46e3u, 0x20cb50aeu, 0x7ae6fd70u, 0xc03e9cc2u, 0x44594e50u}};
    ConstructGameCarNetwork(network);
    auto& exits = GameCarPlayerClassServices::Required().exits;
    exits.add(exits.context, [](void*) { DestroyStaticGameCarNetwork(); }, nullptr);
}

void AdvanceGamePhysicalVehicle(NativeScoreVehicle* vehicle, float deltaTime) {
    GameVehiclePhysicalRuntime::Required();
    UpdatePhysicalVelocities(vehicle, nullptr, deltaTime);
}
void* ActiveGameSceneContext() {
    return GameVehiclePhysicalRuntime::Required().state.sceneContext;
}
void AdvanceGamePhysicalImpactEffects(NativeVehicleImpactEffects* effects, float deltaTime) {
    GameVehiclePhysicalRuntime::Required();
    AdvancePhysicalParticles(effects, nullptr, deltaTime);
}
void ApplyGameReplayVehicleState(NativeScoreVehicle* vehicle) {
    GameVehiclePhysicalRuntime::Required();
    SetPhysicalDriverVisible(vehicle);
}
}
