#pragma once
#include "game/GameVehicleFactory.h"
#include "game/GameVehicleCarStorage.h"
#include "game/GameVehiclePhysicsControls.h"
#include "game/GameCareer.h"
#include "game/NativeNameString.h"
#include "game/ScoreNativeString.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/game_resources.h"
#include "car/VehicleScoreDamage.h"

namespace {
using lrc::game::PhysicalVehicleTorque;
using lrc::game::GameVehicleFactory;

NativeScoreVehicle* __fastcall createRaceVehicle(const char* name, const NativeScoreTransform* pose,
    unsigned instantiate, unsigned /*cabrio*/, unsigned constructionMode, unsigned enabled) {
    if (!static_cast<std::uint8_t>(instantiate)) return nullptr;
    auto* car = GameVehicleFactory::Required().CreateAt(name ? name : "", pose,
        static_cast<std::uint8_t>(constructionMode), static_cast<std::uint8_t>(enabled));
    if (!car) {
        auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(raceText_LRC_prog_resFactory_Car_cpp, 0x719);
        diagnostics.FatalWithShutdown(raceText_can_t_create_car_s_from_resorce, name ? name : "");
    }
    return car;
}

void __fastcall reloadRaceDriftSettings(NativePhysicalCarStorage* car) {
    lrc::game::LoadPhysicalCarDriftConfiguration(car);
}

NativeScoreString* __fastcall canonicalRaceResource(NativeScoreString* output, const NativeScoreString* name) {
    const auto& catalog = GameVehicleFactory::Required().Resources();
    const auto canonical = catalog.CanonicalName(name->count > 0 && name->characters ? name->characters : "");
    *output = {0, 0, nullptr, lrc_score_host::requiredStringAllocator()};
    lrc::game::AssignNativeName(*output, canonical.c_str());
    return output;
}
void __fastcall attachVehicleScene(NativePhysicalCarStorage* car, void*, const NativeScoreString* name) {
    auto& catalog = GameVehicleFactory::Required().Resources();
    const auto handle = catalog.Acquire(name->count > 0 && name->characters ? name->characters : "", true);
    if (!handle) return;
    struct Lease {
        lrc::resources::GameResources& catalog;
        lrc::resources::ResourceHandle handle;
        ~Lease() { catalog.Release(handle); }
    } lease{catalog, handle};
    auto* scene = lrc::game::CreateActorSceneInstance(reinterpret_cast<NativeActorSceneResource*>(handle));
    car->scene = reinterpret_cast<NativeVehicleScenePresentation*>(scene);
}

int __fastcall completedStageRaces(const lrc::game::NativeCareerStage* stage) {
    int completed = 0;
    for (auto* races : {&stage->commonRaces, &stage->finalRaces})
        for (int i = 0; i < races->count; ++i)
            if (races->entries[i].completed) ++completed;
    return completed;
}

void __fastcall applyBaseCarUpgrades(const NativeGarageUpgrades* upgrades, void*,
                                   NativeVehicleDamageParameterSource* source) {
    for (int i = 0; i < upgrades->count; ++i) {
        const auto& part = upgrades->entries[i];
        if (part.resourceIndex == 0)
            source->methods->selectUpgrade(source, part.upgradeIndex, part.ownedLevel, 0);
    }
}

NativeGameCarPlayer* __fastcall createNetworkPlayer(NativeScoreVehicle* car, NativeScorePlayer* player,
                                                 unsigned /*unused*/) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    auto* self = static_cast<NativeGameCarPlayer*>(heap->methods->allocate(heap, sizeof(NativeGameCarPlayer)));
    if (!self) return nullptr;
    createCarPlayer(self, nullptr, car, player, 0);
    self->methods = reinterpret_cast<const NativeGameCarPlayerMethods*>(lrcVt_009d85e0);
    startCarPlayer(self);
    return self;
}
} // namespace
