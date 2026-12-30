#pragma once
#include "integration/GameRacePlayerVehicleBindings.h"
#include "integration/GameLuaStrings.h"
#include "game/GameSavedProfiles.h"
#include "game/GameTrackStorage.h"
#include "game/GameCareer.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameCarPlayer.h"
#include "game/LadaGameMode.h"
#include <stdexcept>
#include <string>

namespace {
namespace starting_grid {
using namespace lrc::game;
using namespace lrc_score_players;
using Grid = ScoreNativeTable<NativeScorePlayer*>;

struct Participants {
    Grid players;
    Participants() { players.initialize(raceEditor.get<NativeScoreAllocator*, 0x4428>()); }
    ~Participants() { players.release(); }
    Participants(const Participants&) = delete;
    Participants& operator=(const Participants&) = delete;
};

float stageProgress() {
    auto* career = racePlayers.get<NativeGameCareer*, 0x1e4>();
    auto* mode = racePlayers.get<NativeLadaGameMode*, 0x1c0>();
    if (!career || career->currentStage < 0 || career->currentStage >= career->stages.count ||
        mode->methods->startup(mode) == 1) return .8f;
    const auto& stage = career->stages.entries[career->currentStage];
    const int count = stage.commonRaces.count + stage.finalRaces.count;
    return count ? float(double(completedStageRaces(&stage)) / count) : .8f;
}

void arrange(Grid& grid) {
    for (int i = 0; i < allPlayers.count; ++i) {
        auto* player = allPlayers.entries[i];
        if (!player) continue;
        player->getSelectedCar();
        if (player->loaderFlag7d) grid.append(player);
    }
    const float progress = stageProgress();
    for (int i = 0; i < grid.count; ++i) {
        auto* player = grid.entries[i];
        if (player == localPlayer) continue;
        auto& car = *player->getSelectedCar();
        RandomizeGarageUpgrades(*car.upgrades, *car.equipment, progress);
    }
    if (commandLineReplayActive()) return;
    if (SavedProfileNetworkActive())
        sortRaceRecords(grid.entries, grid.count, sizeof(*grid.entries),
                        reinterpret_cast<NativeRecordComparison>(compareNetworkId));
    else rankStartingGrid(&grid);
}

void excludeUnusedParts(NativeScorePlayer& player) {
    const auto& car = *player.getSelectedCar();
    auto& equipment = *car.equipment;
    auto* tuner = equipment.tunerResources[0];
    if (!tuner) return;
    applyBaseCarUpgrades(car.upgrades, nullptr, reinterpret_cast<NativeVehicleDamageParameterSource*>(tuner));
    struct Exclusions {
        race_models::PartNames parts;
        ~Exclusions() { race_models::clearParts(parts); }
    } exclusions{};
    exclusions.parts.initialize(raceEditor.get<NativeScoreAllocator*, 0x4428>());
    using Collect = void (__thiscall*)(NativeGarageUpgradeResource*, race_models::PartNames*, std::uint8_t);
    reinterpret_cast<Collect>(tuner->methods->unknown68[1])(tuner, &exclusions.parts, &player != localPlayer);
    GameLuaString name;
    canonicalRaceResource(&name.value, &equipment.bodyName);
    race_models::intersectExclusions(&name.value, &exclusions.parts);
}

void setupGearSounds(NativeScoreVehicle& vehicle) {
    using Acquire = int (__fastcall*)(void*, void*, const char*);
    using Release = void (__fastcall*)(void*, void*, int);
    auto* names = racePlayers.get<void*, 8>();
    const int id = reinterpret_cast<Acquire>(lrcTarget_006df4d0)(names, nullptr, "transmission");
    replaceGearSounds(reinterpret_cast<NativePhysicalVehicleStorage*>(&vehicle), nullptr, 0);
    if (id != -1) reinterpret_cast<Release>(lrcTarget_006dfa3c)(names, nullptr, id);
}

void installDriver(NativeScoreVehicle& vehicle, NativeScorePlayer& player, bool network, const char* path) {
    NativeGameCarPlayer* controller = nullptr;
    if (&player == localPlayer) {
        auto* local = CreateLocalRaceCarPlayer(&vehicle, &player);
        if (local) controller = &local->base;
    } else if (network) {
        controller = createNetworkPlayer(&vehicle, &player, 0);
    } else {
        GameLuaString type("deathdrive");
        controller = CreateRegisteredRaceCarPlayer(&vehicle, &player, &type.value, path);
    }
    using Assign = void (__thiscall*)(NativeScoreVehicle*, NativeGameCarPlayer*);
    using SetFlag = void (__thiscall*)(NativeScoreVehicle*, int);
    guiMethod<Assign>(&vehicle, 0xc)(&vehicle, controller);
    guiMethod<SetFlag>(&vehicle, 0x64)(&vehicle, 0);
    if (&player == localPlayer) setupGearSounds(vehicle);
}

void loadingTick() {
    if (auto pump = raceEditor.get<void (__cdecl*)(), 0x2fec>()) pump();
}

void preparePlayer(NativeScorePlayer& player, int index, bool network, lrc::foundation::IniReader& ini,
                   GameIniFiles& files) {
    const bool local = &player == localPlayer;
    const std::string path = track_storage::Text(player.configPath);
    ini.Clear();
    if (!ini.LoadFile(path.c_str(), files, true))
        throw std::runtime_error("Cannot read player configuration " + path);
    loadingTick();
    auto* car = player.getSelectedCar();
    auto* vehicle = AcquireGarageRaceVehicle(car, nullptr, index, local);
    if (!vehicle) throw std::runtime_error("Cannot create race vehicle for " + path);
    applyGarageUpgrades(car->upgrades, nullptr, vehicle);
    prepareVehicleModel(vehicle);
    applyVehicleParameterMode(vehicle, nullptr, 0);
    loadingTick();
    NativeTrackCatalog().getCurrentRace();
    installDriver(*vehicle, player, network, path.c_str());
    vehicle->scoreDamage->owner = vehicle->gameOwner;
    if (local) applyHumanDamageScale(vehicle->scoreDamage);
    configureCarCameras(1, &vehicle->controller, local, player.currentCamera);
    if (!local) applyVehicleParameterMode(vehicle, nullptr, 0);
    player.progressRank = index + 1;
    player.beginRace();
    loadingTick();
}

void bindContacts() {
    for (int i = 0; i < getActivePlayerCount(); ++i) {
        auto* player = getActivePlayer(i);
        auto* vehicle = PhysicalPlayerVehicle(player);
        applyGarageAppearance(player->getSelectedCar(), nullptr, 1);
        auto* owner = vehicle->gameOwner;
        auto* methods = reinterpret_cast<const NativeGameCarPlayerMethods*>(owner->methods);
        methods->initializeScore(owner);
        vehicle->contacts->bind(vehicle->gameOwner->modifiers);
    }
}

void attachDrivers() {
    lrc::foundation::DataBlock drivers;
    LoadGameDataBlockFile(drivers, "resources/cars/drivers.blk");
    const char* name = track_storage::Text(localPlayer->getSelectedCar()->equipment->modelName);
    const bool racing = !std::strncmp(name, "race_", 5) || !_stricmp(name, "vaz_revolution");
    const char* racer = drivers.GetStr("racer");
    const char* driver = drivers.GetStr("driver");
    for (int i = 0; i < getActivePlayerCount(); ++i) {
        auto* player = getActivePlayer(i);
        auto* vehicle = PhysicalPlayerVehicle(player);
        const char* resource = player == localPlayer && racing && racer ? racer : driver;
        if (resource) {
            GameLuaString selected(resource);
            attachVehicleScene(reinterpret_cast<NativePhysicalCarStorage*>(vehicle), nullptr, &selected.value);
        }
    }
    if (auto* registry = raceVinylRegistry())
        GameGarageVisualServices::Required().UnloadVinylTextures(*registry);
}
} // namespace starting_grid
} // namespace

namespace lrc::game {
void RebuildRaceVehicles(std::uint8_t mode) {
    using namespace starting_grid;
    lrc_score_players::rebuildActivePlayers();
    GameIniFiles files(GameFoundationBridge::Required().Files());
    foundation::IniReader ini;
    Participants entrants;
    auto& grid = entrants.players;
    arrange(grid);
    // Shared models must see every exclusion list before the first car is loaded.
    for (int i = 0; i < grid.count; ++i) excludeUnusedParts(*grid.entries[i]);
    for (int i = 0; i < grid.count; ++i) preparePlayer(*grid.entries[i], i, mode != 0, ini, files);
    lrc_score_players::rebuildActivePlayers();
    bindContacts();
    race_models::clearExclusions();
    attachDrivers();
}
} // namespace lrc::game
