#pragma once
#include "GameProcessFoundation.h"
#include "GameAudioRuntime.h"
#include "game/GamePhysicalMaterialViews.h"
#include "game/GameGroundRegistryServices.h"
#include "game/GameVehicleObjectSounds.h"
#include "recovery/physical_materials.h"
#include <memory>

namespace lrc::game {
// Finite data-loading part of original adrenalin_mod_once0042f2f4. The same
// canonical materials and ground registry can subsequently be borrowed by
// native physics/portal/world services. Completion means these tables loaded;
// it does not publish a world or read master.bin outside the DBLD listener.
class GameProcessScenePreparation final {
public:
    GameProcessScenePreparation(GameProcessFoundation&, GameAudioState&, const GameAudioImports&);
    ~GameProcessScenePreparation();
    void Activate();
    void InitializeGround(); //006d4e90, process static initializer 004360bc
    void Initialize();
    void Shutdown(); // call while FMOD and the foundation allocators still live
    bool Initialized() const noexcept;
    physics::PhysicalMaterials& Materials() noexcept;
    physics::PhysicalMaterialServices& MaterialServices() noexcept;
    GamePhysicalMaterialViews& MaterialViews() noexcept;
    GameVehicleObjectSounds& ObjectSounds() noexcept;
    NativeVehicleGroundRegistry& GroundRegistry() noexcept;
    GameGroundRegistryServices& GroundServices() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
