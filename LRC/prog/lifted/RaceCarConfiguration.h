#pragma once
#include "car/VehicleScoreDamage.h"
#include "game/GameVehicleObjectSounds.h"
#include "game/GameVehicleCarStorage.h"
#include "game/GamePlayerCar.h"
#include "integration/GameProcessCameraGate.h"
#include "integration/GameIniFiles.h"
#include <cstdio>

namespace {
void __fastcall replaceGearSounds(NativePhysicalVehicleStorage* vehicle, void*, int transmission) {
    auto& sounds = vehicle->sounds;
    for (auto** sound : {&sounds.upshift, &sounds.downshift}) {
        if (*sound) (*sound)->methods->destroy(*sound, 1);
        *sound = nullptr;
    }
    char name[32];
    std::snprintf(name, sizeof(name), "gbox_%d_up", transmission+1);
    auto& bank = lrc::game::GameVehicleObjectSounds::Required();
    sounds.upshift = bank.Load(name, 0);
    sounds.downshift = bank.Load("gbox_down", 0);
}

float humanDamageScale(const lrc::foundation::DataBlock& damage, int difficulty) {
    const auto* settings = damage.GetBlockByName("settings");
    const auto* factors = settings ? settings->GetBlockByName("human_damage_mult") : nullptr;
    if (!factors) return 1;
    char key[24];
    std::snprintf(key, sizeof(key), "v%d", difficulty);
    return factors->GetReal(key, 1);
}
void __fastcall applyHumanDamageScale(VehicleScoreDamage* damage) {
    lrc::foundation::DataBlock block;
    lrc::game::LoadGameDataBlockFile(block, "resources/cars/cardamage.blk");
    damage->impulseScale *= humanDamageScale(block, trafficDifficulty());
}

void __fastcall configureCarCameras(unsigned char createGroup, NativeScoreVehicleController* target,
                                   unsigned char select, int selectedCamera) {
    using namespace lrc::game;
    auto& owner = GameProcessCameraGate::Required();
    auto* gate = NativeGameCameraGate();
    auto* group = createGroup ? owner.CreateGroup(select) : SelectedCameraGroup(gate);
    if (!target || !group) return;
    const auto& car = *reinterpret_cast<const NativePhysicalCarStorage*>(
        reinterpret_cast<const unsigned char*>(target)-offsetof(NativePhysicalCarStorage, controller));
    const auto& name = car.cameraConfig;
    const char* file = name.count > 1 ? track_storage::Text(name) : "resources/cars/cameras.cfg";
    GameIniFiles files(GameFoundationBridge::Required().Files());
    lrc::foundation::IniReader config;
    config.LoadFileAndSelect(file, "camera", files);
    config.LoadIncludes(files);
    // Keep all 100 slots, including absent cameraN sections. The saved
    // selection and cross-camera mode links are indices in this table.
    constexpr int slots = 100;
    const lrc::foundation::IniSection empty{};
    for (int i = 0; i < slots; ++i) {
        if (i) {
            char section[16];
            std::snprintf(section, sizeof(section), "camera%d", i);
            config.SelectSection(section);
        }
        const int index = config.SelectedSection();
        const auto* section = index >= 0 && std::size_t(index) < config.Sections().size()
            ? &config.Sections()[index] : &empty;
        auto* stage = static_cast<NativeReplaySceneStage*>(createRaceCamera(section, target, i == 0));
        owner.AddStage(*group, stage, select && i == selectedCamera);
        if (!i) CurrentGameCameraStage(gate);
    }
    for (int i = 0; i < slots; ++i) {
        auto* source = reinterpret_cast<camera_state::State*>(LookupCameraStage(gate, nullptr, i));
        if (!source || source->mask == 0xffff) continue;
        for (int j = 0; j < slots; ++j) {
            const auto* dest = reinterpret_cast<camera_state::State*>(LookupCameraStage(gate, nullptr, j));
            if (dest && source->mask == dest->mode) {
                source->identifier = j;
                break;
            }
        }
    }
}
}
