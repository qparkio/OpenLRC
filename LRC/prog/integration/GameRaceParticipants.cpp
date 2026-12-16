#include "GameRaceParticipants.h"
#include "GameModeEnterGame.h"
#include "GameIniFiles.h"
#include "GameStartupSettings.h"
#include "game/GameCareer.h"
#include "game/GameCarPlayerPaths.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameGarageVinylSlots.h"
#include "game/GamePlayerCar.h"
#include "game/GameSavedProfiles.h"
#include "game/GameTrackStorage.h"
#include "game/PlayerTab.h"
#include "game/TrackInfo.h"
#include "net/GameNetworkNative.h"
#include <cstdlib>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
constexpr const char* aiConfiguration = "resources/game/ai_player.cfg"; //009c353c
constexpr const char* localConfiguration = "resources/game/local_player.cfg"; //009c34ec
constexpr const char* quickRaceModel = "vaz_revolution"; //009cdb70

NativeScoreEquipment* requireModel(NativeScoreEquipment* model) {
    if (!model) throw std::runtime_error("Native race participant requires a loaded car model");
    return model;
}

//0045f1ac: an occupied part is left intact. Pick a real vinyl, rejecting a
//random part that uses paint colour, for at most the original100 attempts.
//The linked x86 CRT rand is007be1aa, distinct from the animation/game LCG.
void addRandomVinyl(ScoreNativeTable<NativeGarageVinyl*>& slots) {
    if (slots.count != 0) return;
    auto* registry = GameGarageVisualServices::Required().VinylRegistry();
    if (!registry || registry->records.count == 0) return;
    for (std::int32_t attempt = 0; attempt < 100; ++attempt) {
        auto* record = registry->records.entries[std::rand() % registry->records.count];
        if (!record) continue;
        if (record->parts[std::rand() % 5].usePaintColor) continue;
        //0045f1ac allocates0x14, copies the record name and leaves color0.
        //The existing slot owner has that same constructor/Tab grow policy.
        SetGarageVinylSlot(&slots, nullptr, 0, &record->name, 0);
        return;
    }
}

void randomizeVinyls(NativeGarageVinylHolder& holder, bool apply) { //0045f0d0
    for (auto& slots : holder.parts) {
        for (std::int32_t i = 0; i < slots.count; ++i) {
            if (auto* vinyl = slots.entries[i]) {
                track_storage::Release(vinyl->name); //0045dc9c
                lrc_score_host::releaseAnyMemory(vinyl);
            }
        }
        slots.release();
    }
    addRandomVinyl(holder.parts[std::rand() % 5]);
    addRandomVinyl(holder.parts[std::rand() % 5]);
    if (apply) GameGarageVisualServices::Required().ApplyVinyls(holder);
}

//004fb068 is the random colour/vinyl body, not the paint-preset004fabf0.
void randomizeAppearance(NativeScoreCar& car) {
    const bool apply = car.equipment->resource.vehicle != nullptr;
    auto* palette = GameGarageVisualServices::Required().state.palette;
    if (!palette || palette->groups.count < 1 || !palette->groups.entries)
        throw std::runtime_error("Native random race-car appearance requires the loaded paint palette");
    const auto group = std::rand() % palette->groups.count; //004ceed4
    auto* colors = palette->groups.entries[group]->colors;
    if (!colors || colors->count < 1)
        throw std::runtime_error("Native random race-car appearance requires a nonempty paint group");
    const auto color = std::rand() % colors->count; //004cf068
    for (std::int32_t part = 0; part < 5; ++part)
        SetGarageCarColor(&car, part, group, color, apply);
    randomizeVinyls(car.vinyls, apply);
}

NativeScoreEquipment* configuredModel(GameIniFiles& files, const char* path,
    const char* fallback) {
    foundation::IniReader configuration;
    configuration.LoadFileAndSelect(path, "car", files); //009bc694 is "car"
    return requireModel(ModelIndex(configuration.GetString("model", fallback)));
}

NativeScoreEquipment* opponentModel(NativeLadaGameMode& mode,
    NativeRaceEntryPreparation& entry, NativeGarageModelRegistry& registry,
    const char* fallback, GameIniFiles& files) {
    if (mode.methods->startup(&mode) == 1) //004e0efe
        return configuredModel(files, aiConfiguration, fallback);
    auto& state = GameModeServices::Required().state;
    if (state.restoreProfile) return requireModel(ModelIndex(quickRaceModel)); //004e0e5d

    //004e0e6e: keep the original INI/model lookup even though its result is
    //discarded. The selected civilian model comes from the career's class.
    foundation::IniReader configuration;
    configuration.LoadFileAndSelect(aiConfiguration, "car", files);
    (void)ModelIndex(configuration.GetString("model", fallback));
    auto* career = NativeCareerOwner();
    if (!career || career->currentStage < 0 || career->currentStage >= registry.classes.count)
        throw std::runtime_error("Native opponent model requires the current career car class");
    auto& models = registry.classes.entries[career->currentStage].civilianModels;
    if (models.count < 1 || !models.entries)
        throw std::runtime_error("Native opponent car class has no civilian models");
    state.random = state.random * 0x41c64e6du + 0x3039u;
    return requireModel(models.entries[(state.random >> 16 & 0x7fffu) % models.count]);
}

void configureHuman(NativeLadaGameMode& mode, const NativeRaceEntryPreparation& entry,
    const char* fallback, GameIniFiles& files) { //004e16c3
    if (entry.noHuman) return;
    if (mode.methods->startup(&mode) == 1) {
        foundation::IniReader settings;
        LoadSettingsSection(settings, files, "game");
        const auto* resource = settings.GetString("load_car_from_resource", nullptr);
        auto* model = resource ? requireModel(ModelIndex(resource)) :
            configuredModel(files, localConfiguration, fallback);
        auto* player = lrc_score_players::getLocalPlayer();
        if (!player) throw std::runtime_error("Native race entry requires the local player");
        if (!player->hasGarageModel(model)) AddGarageCar(player, model, true);
    } else if (GameModeServices::Required().state.restoreProfile) {
        auto* player = lrc_score_players::getLocalPlayer();
        if (!player) throw std::runtime_error("Native quick race requires the local player");
        AddGarageCar(player, requireModel(ModelIndex(quickRaceModel)), true); //004e16f5
    }
}
}

bool IsNativeClassRaceModel(const NativeScoreEquipment* model) { //004f88b4
    auto* registry = GamePlayerCarServices::Required().ModelRegistry();
    if (!registry) throw std::runtime_error("Native garage model registry is not loaded");
    for (std::int32_t i = 0; i < registry->classes.count; ++i)
        if (model == registry->classes.entries[i].raceModel) return true;
    return false;
}

void InitializeNativeRaceParticipants(NativeLadaGameMode& mode, NativeRaceEntryPreparation& entry) {
    auto& garage = GamePlayerCarServices::Required();
    (void)garage.ModelRegistry(); //004e0db0, original double getter
    auto* registry = garage.ModelRegistry();
    if (!registry || registry->models.count < 1 || !registry->models.entries || !registry->models.entries[0])
        throw std::runtime_error("Native race participants require the original carlist model registry");
    const auto* fallback = track_storage::Text(registry->models.entries[0]->modelName);
    auto& state = GameModeServices::Required().state;
    GameIniFiles files(GameModeServices::Required().foundation.Files());
    if (!SavedProfileNetworkActive()) {
        if (state.quickRace) entry.opponentCount = 0; //00932598: actual free ride
        else {
            if (!state.mode) throw std::runtime_error("Native race entry requires the mode dispatcher");
            if (state.mode->methods->startup(state.mode) != 1) {
                if (!entry.careerRace) throw std::runtime_error("Native race entry requires its career race");
                entry.opponentCount = entry.careerRace->parameters.Get().GetInt("numOpponents", 3);
            }
        }
        std::int32_t slot = 0;
        for (std::int32_t opponent = 0; opponent < entry.opponentCount; ++opponent) {
            while (slot < lrc_score_players::PlayerCount() && lrc_score_players::PlayerAt(slot)) ++slot;
            auto* model = opponentModel(mode, entry, *registry, fallback, files);
            if (!lrc_score_players::CreatePlayer(slot, aiConfiguration)) //004e0f51
                throw std::runtime_error("Racers::addPlayer(playerIndex, aiConfig) failed in native enterRace");
            if (auto* player = lrc_score_players::PlayerAt(slot)) {
                AddGarageCar(player, model, true);
                auto* car = player->findGarageCar(model);
                if (!car || !car->equipment)
                    throw std::runtime_error("Native race opponent garage car was not created");
                if (!IsNativeClassRaceModel(car->equipment) &&
                    ::_stricmp(track_storage::Text(car->equipment->modelName), quickRaceModel) != 0)
                    randomizeAppearance(*car);
            }
        }
        //004e1499 applies to every occupied slot, including the local player.
        for (std::int32_t i = 0; i < lrc_score_players::PlayerCount(); ++i)
            if (auto* player = lrc_score_players::PlayerAt(i)) {
                player->loaderFlag7d = 1;
                player->setCharacter(0);
            }
    } else {
        lrc_score_players::ClearPlayers(); //004e0fe2
        if (!SynchronizeNetworkTrackTable()) //004e0fe7
            throw std::runtime_error("cannot retrive track table from server");
        if (!SaveNetworkGarageCars(1, 1)) //004e1001, true original ECX/EDX
            throw std::runtime_error("cannot sync players from server");
    }
    configureHuman(mode, entry, fallback, files);
}

void LoadNativeRaceParticipantPaths(const NativeRaceEntryPreparation& entry) { //004e101c
    auto& catalog = NativeTrackCatalog();
    auto* race = catalog.getCurrentRace(); //00500b94, null selects mode0
    const auto mode = race ? catalog.getCurrentRace()->mode : 0;
    const auto requested = mode == 7 ? lrc_score_players::PlayerCount() : 1;
    if (!entry.careerRace) throw std::runtime_error("Native path loading requires its selected career race");
    LoadGameCarPlayerPaths(track_storage::Text(entry.careerRace->layout), requested, mode);
}
}
