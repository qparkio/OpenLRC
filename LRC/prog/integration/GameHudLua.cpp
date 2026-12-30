#include "GameHudLua.h"
#include "ScriptSys/ScriptRuntime.h"
#include "GameHudState.h"
#include "GameCarPlayerLuaNotifications.h"
#include "GameReplayLua.h"
#include "GameLuaDataBlock.h"
#include "GameLuaStrings.h"
#include "game/GamePlayer.h"
#include "game/GamePlayerCar.h"
#include "game/PlayerTab.h"
#include "game/TrackInfo.h"
#include "game/ScorePlayerRanking.h"
#include "game/ScoreGameplayContext.h"
#include "game/scoremods.h"
#include "car/VehicleScoreDamage.h"
#include "gui/GameMenuController.h"
#include "ScriptSys/GameLuaRuntime.h"
#include "GameLuaNumbers.h"
#include "game/GameTrackStorage.h"
#include "game/ScoreReplayServices.h"
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
void RegisterMinimapVisualLua(lua_State*); //00520fc4, first call of0052017c
void RegisterLifeBarVisualLua(lua_State*); //0052017c class portion, separate actual visual owner
namespace {
GameHudServices* activeHud = nullptr;

NativeGameCarPlayer* selectedDriver() {
    auto* car = SelectedGameHudVehicle();
    return car ? GameCarPlayerStorage(car->gameOwner) : nullptr;
}

NativeScorePlayer* sortedPlayer(lua_State* state) {
    const auto index = lua_numbers::RoundedFloatOneBased(state, 1);
    const auto& players = GameHudServices::Required().state.sortedPlayers;
    return index >= 0 && index < players.count ? players.entries[index] : nullptr;
}

double playerScore(const NativeScorePlayer* player) {
    if (!player || !player->score) return 0;
    const auto& pending = player->score->pending;
    return double(pending[0]) + pending[1] + pending[2];
}

float raceElapsed() {
    return GameCarPlayerServices::Required().state.raceElapsed;
}

int pushNumber(lua_State* state, double value) {
    lua_pushnumber(state, value);
    return 1;
}

int pushBoolean(lua_State* state, bool value) {
    lua_pushboolean(state, value);
    return 1;
}

int pushText(lua_State* state, const char* text) {
    lua_pushstring(state, text);
    return 1;
}

int pushTime(lua_State* state, float seconds) {
    GameLuaString text;
    FormatRaceTime(text.value, seconds);
    return pushText(state, text.CStr());
}

double speedLimitTime() {
    const auto* driver = selectedDriver();
    if (!driver || !(driver->belowLimitTime > 0)) return -1;
    const double seconds = double(driver->fallSpeedTime) - driver->belowLimitTime;
    return seconds >= 0 ? seconds : -1;
}

float ratingDistance(NativeCarPlayerRating& rating) {
    // All HUD redraws within one player update share the same opponent sample.
    constexpr unsigned distanceCached = 2;
    if (rating.events & distanceCached) return rating.distanceTime;
    rating.events |= distanceCached;
    auto* scene = CurrentGameHudTiming();
    if (!scene) return 0;
    struct ScenePlayers {
        ScoreNativeTable<NativeScoreModifierOwner*> cars{};
        ~ScenePlayers() { cars.release(); }
    } players;
    auto& cars = players.cars;
    cars.initialize(lrc_score_host::scoreAllocator);
    scene->methods->writeCarPlayers(scene, &cars);
    if (cars.count <= 1 || !rating.owner || !(rating.owner->progressc4 > 0))
        return rating.distanceTime;

    float best = -FLT_MAX;
    bool found = false;
    for (int i = 0; i < cars.count; ++i) {
        auto* other = cars.entries[i];
        if (!other || !static_cast<std::uint8_t>(other->methods->query(other, 0x5a845c54u))) continue;
        if (other != rating.owner && other->progressc4 >= best) {
            found = true;
            best = other->progressc4;
        }
    }
    const double progress = rating.owner->progressc4;
    if (found && progress > 0)
        rating.distanceTime = float((best - progress) / progress * raceElapsed());
    return rating.distanceTime;
}

double visualDamage(const VehicleScoreDamage& damage, const char* name) {
    if (!name) return 0;
    for (int i = 0; i < damage.groups.count; ++i) {
        const auto* group = damage.groups.entries[i];
        if (!group || std::strcmp(track_storage::Text(group->name), name) != 0) continue;
        const auto* owner = group->owner;
        if (!owner || !owner->nodeDamage || group->nodes.count <= 0) return 0;
        double sum = 0;
        for (int j = 0; j < group->nodes.count; ++j) {
            const int node = group->nodes.entries[j];
            if (node < 0 || node >= owner->nodeDamageCount) continue;
            const auto value = owner->nodeDamage[node];
            sum += value > 1 ? 1 : value;
        }
        return sum / group->nodes.count;
    }
    return 0;
}
}

GameHudServices::~GameHudServices() { Deactivate(); }
void GameHudServices::Activate() {
    if (activeHud && activeHud != this) throw std::logic_error("Game HUD owner already bound");
    activeHud = this;
}
void GameHudServices::Deactivate() noexcept { if (activeHud == this) activeHud = nullptr; }
GameHudServices& GameHudServices::Required() {
    if (!activeHud) throw std::logic_error("Game HUD native state is not bound");
    return *activeHud;
}
void DestroyGameHudState() { //00521ad0
    GameHudServices::Required().state.sortedPlayers.release();
}
void InitializeGameHudState() { //00521a5c
    auto& service = GameHudServices::Required();
    static constexpr std::uint32_t keys[] = {0,1,0xd89b17a4,0x37db46e3,0x20cb50ae,0x7ae6fd70,0xc03e9cc2,0x44594e50};
    std::memcpy(service.state.classKeys, keys, sizeof(keys));
    service.state.sortedPlayers.initialize(lrc_score_host::scoreAllocator);
    service.exits.add(service.exits.context, [](void*) { DestroyGameHudState(); }, nullptr);
}
NativeHudSceneTiming* CurrentGameHudTiming() { return GameHudServices::Required().state.timing; }
NativeScoreVehicle* SelectedGameHudVehicle() { return GameHudServices::Required().state.selectedVehicle; }
void __fastcall SelectGameHudVehicle(NativeScoreVehicle* vehicle) { //0051fbb8
    auto& current = GameHudServices::Required().state.selectedVehicle;
    auto* previous = current;
    current = vehicle;
    if (previous != vehicle) InvokeGameMenuFunction("updateHudOnCarChange");
}
void ModeOwnerCall0051fbb8(void* vehicle) { SelectGameHudVehicle(static_cast<NativeScoreVehicle*>(vehicle)); }
void __fastcall HiliteSelectedAdrenalinDevice(NativeScoreVehicle* vehicle, const char* name) { //00520100
    if (vehicle != SelectedGameHudVehicle()) return;
    if (auto* vm = GetMenuLua()) {
        lua_pushlstring(vm, "hiliteSelectedAdrDevice", 23);
        lua_gettable(vm, LUA_GLOBALSINDEX);
        if (!lua_isfunction(vm, -1)) lua_settop(vm, -2);
        else { if (name) lua_pushstring(vm, name); else lua_pushnil(vm); lua_call(vm, 1, 0); }
    }
}
void LoadGameHudMenu() { //00521a44
    ScoreGameplayContext::Required().hud.release();
    //00521a58 ->005307f8. Both original HUD loads propagate script failures.
    LoadGameMenu("resources/gui/scripts/hud/hud.gui");
}

namespace GameHudLua {
int hud_getSpeed(lua_State* state) {
    auto* car = SelectedGameHudVehicle();
    return pushNumber(state, car ? car->methods->speed(car) : 0);
}

int hud_getRpm(lua_State* state) {
    auto* car = SelectedGameHudVehicle();
    if (!car) return pushNumber(state, 0);
    constexpr float radiansPerSecondToRpm = 9.54929638f;
    const double spin = VehicleTransferValue(car, nullptr, car->transferNode);
    return pushNumber(state, std::abs(spin * car->replayMultiplier) * radiansPerSecondToRpm);
}

int hud_getGear(lua_State* state) {
    const auto* car = SelectedGameHudVehicle();
    if (!car) return pushNumber(state, 1);
    return pushNumber(state, car->replayMultiplier >= 0 ? car->gearIndex + 1 : -car->gearIndex);
}

int hud_getAdrenalin(lua_State* state) {
    const auto* car = SelectedGameHudVehicle();
    return pushNumber(state, car ? TruncateToInt(car->energy) : 0);
}

int hud_getMaxNitro(lua_State* state) {
    const auto* car = SelectedGameHudVehicle();
    return pushNumber(state, car ? car->initialEnergy : 0);
}

int hud_removeBonus(lua_State* state) {
    ScoreGameplayContext::Required().hud.remove(lua_numbers::RoundedFloat(state, 1));
    return 0;
}

int hud_getLap(lua_State* state) {
    const auto* driver = selectedDriver();
    const auto* timing = CurrentGameHudTiming();
    if (!driver || !timing) return pushNumber(state, 1);
    const int lap = (std::min)(driver->lapCounter, timing->laps);
    return pushNumber(state, (std::max)(lap, 1));
}

int hud_getLaps(lua_State* state) {
    const auto* timing = CurrentGameHudTiming();
    return pushNumber(state, selectedDriver() && timing ? timing->laps : 1);
}

int hud_getDistTime(lua_State* state) {
    const auto* driver = selectedDriver();
    if (!driver) return pushText(state, "");
    const float gap = driver->rating ? ratingDistance(*driver->rating) : 0;
    if (!driver->player || NativeTrackCatalog().currentRaceMode() == 1) return pushText(state, "");
    constexpr float maxGap = 3599.9951171875f;
    return pushTime(state, (std::max)(-maxGap, (std::min)(maxGap, gap)));
}

int hud_numCompletedCheckpoints(lua_State* state) {
    const auto* driver = selectedDriver();
    return pushNumber(state, driver ? driver->rankingCounter : 0);
}

int hud_numTotalCheckpoints(lua_State* state) {
    const auto* driver = selectedDriver();
    return pushNumber(state, driver ? driver->visitedCheckpoints.count : 0);
}

int hud_getPlayersCount(lua_State* state) {
    return pushNumber(state, lrc_score_players::getActivePlayerCount());
}

int hud_getPlayerScore(lua_State* state) {
    return pushNumber(state, TruncateToInt(playerScore(sortedPlayer(state))));
}

int hud_getMaxPlayerScore(lua_State* state) {
    const auto& players = GameHudServices::Required().state.sortedPlayers;
    double best = 0;
    for (int i = 0; i < players.count; ++i)
        best = (std::max)(best, playerScore(players.entries[i]));
    return pushNumber(state, TruncateToInt(best));
}

int hud_getPlayerHealth(lua_State* state) {
    const auto* player = sortedPlayer(state);
    const auto* driver = player ? player->liveCar : nullptr;
    return pushNumber(state, driver ? TruncateToInt(driver->durability) : 0);
}

int hud_getPlayerAux2(lua_State* state) {
    const auto* driver = selectedDriver();
    if (!driver) return pushText(state, "");
    char text[64]{};
    const int mode = NativeTrackCatalog().currentRaceMode();
    if (mode == 1) std::snprintf(text, sizeof(text), "%d", driver->knockoutCount);
    if (mode == 3 || mode == 6) std::snprintf(text, sizeof(text), "%.f", driver->raceModeScore);
    return pushText(state, text);
}

int hud_getPlayerAuxScoreDelta(lua_State* state) {
    const auto* driver = selectedDriver();
    if (!driver) return 0;
    const int mode = NativeTrackCatalog().currentRaceMode();
    if (mode != 1 && mode != 3 && mode != 6) return 0;

    int bestKnockouts = 0;
    float bestScore = 0;
    const int count = lrc_score_players::getActivePlayerCount();
    for (int i = 0; i < count; ++i) {
        const auto* player = lrc_score_players::getActivePlayer(i);
        if (!player || player == driver->player || !player->liveCar) continue;
        const auto& other = *player->liveCar;
        if (mode == 1) bestKnockouts = (std::max)(bestKnockouts, other.knockoutCount);
        else bestScore = (std::max)(bestScore, other.raceModeScore);
    }
    char text[64];
    if (mode == 1) {
        const int delta = int(unsigned(driver->knockoutCount) - unsigned(bestKnockouts));
        std::snprintf(text, sizeof(text), "%+d", delta);
    } else {
        std::snprintf(text, sizeof(text), "%+.f", double(driver->raceModeScore) - bestScore);
    }
    return pushText(state, text);
}

int hud_isComboActive(lua_State* state) {
    const int channel = lua_numbers::RoundedFloatOneBased(state, 1);
    const auto* car = SelectedGameHudVehicle();
    const auto* player = car && car->collisionOwner ? car->collisionOwner->player : nullptr;
    const auto* mods = player && player->liveCar ? player->liveCar->modifiers : nullptr;
    return pushBoolean(state, mods && channel >= 0 && channel < 3 &&
        mods->combo.isActive(channel, ScoreGameplayContext::Required().parameters.combo));
}

int hud_getStartDelay(lua_State* state) {
    const auto* timing = CurrentGameHudTiming();
    return pushNumber(state, timing ? TruncateToInt(0.5 + timing->startDelay) : 0);
}

int hud_isWrongWay(lua_State* state) {
    const auto* driver = selectedDriver();
    const auto& races = NativeTrackCatalog();
    return pushBoolean(state, driver && driver->reverseDistance >= 10 &&
        races.currentRaceMode() != 1 && !races.directionBypassed());
}

int hud_getRemainTime(lua_State* state) {
    const auto* race = NativeTrackCatalog().getCurrentRace();
    if (!race) return pushText(state, "");
    if (race->timeLimit >= 0) {
        const double seconds = double(race->timeLimit) - raceElapsed();
        if (seconds >= 0) return pushTime(state, float(seconds));
    }
    const auto* driver = selectedDriver();
    if (race->mode == 7 && driver) return pushTime(state, driver->checkpointTime);
    return pushText(state, "");
}

int hud_getSpeedLimitTime(lua_State* state) {
    const auto seconds = speedLimitTime();
    return seconds >= 0 ? pushTime(state, float(seconds)) : pushText(state, "");
}

int hud_getSpeedLimitTime2(lua_State* state) {
    return pushNumber(state, speedLimitTime());
}

int hud_getSpeedLimit(lua_State* state) {
    auto* car = SelectedGameHudVehicle();
    const auto* driver = car ? GameCarPlayerStorage(car->gameOwner) : nullptr;
    const auto limit = driver ? driver->speedLimit : 0;
    char text[16]{};
    if (limit > 0) std::snprintf(text, sizeof(text), "%d", TruncateToInt(limit));
    const bool below = limit > 0 && limit > car->methods->speed(car);
    lua_pushstring(state, text);
    lua_pushboolean(state, below);
    return 2;
}

int hud_getSpeedLimitTries2(lua_State* state) {
    auto& hud = GameHudServices::Required().state;
    auto* car = hud.selectedVehicle;
    const auto* driver = car ? GameCarPlayerStorage(car->gameOwner) : nullptr;
    float result = -1;
    if (driver && driver->speedLimit > car->methods->speed(car)) {
        if (driver->speedLimitTries == hud.previousSpeedLimitTries)
            result = float(driver->speedLimitTries);
        hud.previousSpeedLimitTries = driver->speedLimitTries;
    }
    return pushNumber(state, result);
}

int hud_getRoadPos(lua_State* state) {
    const auto* driver = selectedDriver();
    return pushNumber(state, driver ? driver->pathParameter : 0);
}

int hud_getRoadLen(lua_State* state) {
    const auto* driver = selectedDriver();
    if (!driver || !driver->path) return pushNumber(state, 0);
    const auto length = driver->path->length;
    const bool quarterMile = NativeTrackCatalog().currentRaceMode() == 8 &&
                             std::abs(double(length) - 402) < 20;
    return pushNumber(state, quarterMile ? 402 : length);
}

int hud_killDriver(lua_State*) {
    if (auto* driver = selectedDriver()) {
        driver->scorePaused = driver->resetRequested = 1;
        if (driver->player) driver->player->raceStatus = 6;
    }
    return 0;
}

int hud_isCurPlayer(lua_State* state) {
    const auto* player = sortedPlayer(state);
    return pushBoolean(state, player && player == lrc_score_players::localPlayer);
}

int hud_sortPlayersByPlace(lua_State*) {
    lrc_score_players::SortActivePlayers(12, &GameHudServices::Required().state.sortedPlayers);
    return 0;
}

int hud_getPlace(lua_State* state) {
    const auto* driver = selectedDriver();
    return pushNumber(state, driver && driver->player ? driver->player->rankingField : 0);
}

int hud_getRating(lua_State* state) {
    const auto* driver = selectedDriver();
    const auto* score = driver && driver->player ? driver->player->score : nullptr;
    // The rating callback accepts a zero-based channel, unlike the combo callback.
    const int channel = lua_numbers::Truncate(state, 1);
    return pushNumber(state, score && channel >= 0 && channel < 3 ? score->getPendingScore(channel) : 0);
}

int hud_isActiveRating(lua_State* state) {
    const auto* car = SelectedGameHudVehicle();
    if (!car || !car->gameOwner) return pushBoolean(state, false);
    auto& ctx = ScoreGameplayContext::Required();
    const auto& owner = *car->gameOwner;
    return pushBoolean(state, !PlayerWentBack(owner, ctx.races, ctx.parameters) &&
                              PlayerCanScore(owner, ctx.races, ctx.playerParameters));
}

int hud_getTotalTime(lua_State* state) {
    return pushTime(state, raceElapsed());
}

int hud_getFragLimit(lua_State* state) {
    const auto* race = NativeTrackCatalog().getCurrentRace();
    return pushNumber(state, race ? race->fragLimit : 0);
}

int hud_getVisualDamage(lua_State* state) {
    const auto* car = SelectedGameHudVehicle();
    const auto* damage = car ? car->scoreDamage : nullptr;
    return pushNumber(state, damage ? visualDamage(*damage, lua_tostring(state, 1)) : 0);
}

int hud_isScriptReloadAllowed(lua_State* state) {
    return pushBoolean(state, GameHudServices::Required().state.scriptReloadAllowed != 0);
}

int hud_allowScriptReload(lua_State* state) {
    GameHudServices::Required().state.scriptReloadAllowed = lua_toboolean(state, 1) != 0;
    return 0;
}

int hud_getRaceMode(lua_State* state) {
    const auto* race = NativeTrackCatalog().getCurrentRace();
    return pushText(state, NativeRaceModeName(race ? race->mode : 0));
}

int hud_getPlaces(lua_State* state) { return hud_getPlayersCount(state); } //same0051e6b8 address
int hud_getPlayerAdrenalinDevices(lua_State* state) { //0051f7b0, explicit semantic DataBlock boundary
    foundation::DataBlock devices;
    GamePlayerCarServices::Required().LoadBlock(devices, "resources/cars/AdrDevices.blk");
    foundation::DataBlock result;
    std::int32_t count = 0;
    auto* vehicle = SelectedGameHudVehicle();
    if (vehicle && vehicle->gameOwner && vehicle->gameOwner->player) {
        auto* player = vehicle->gameOwner->player;
        for (std::int32_t i = 0; i < devices.BlockCount(); ++i) {
            const char* name = devices.GetBlock(i)->BlockName();
            struct Handle {
                std::int32_t value;
                explicit Handle(const char* text) : value(GamePlayerServices::Required().names->Acquire(text)) {}
                ~Handle() { if (value != -1) GamePlayerServices::Required().names->Release(value); }
            };
            bool owned;
            { Handle handle{name}; owned = player->hasDevice(&handle.value); }
            if (owned) {
                ++count;
                GameLuaString key("");
                if (key.value.characters) lrc_score_host::formatString(&key.value, 0x20, "_%d", &count);
                result.SetStr(key.CStr(), name);
            }
        }
    }
    result.SetInt("count", count);
    PushDataBlockTable(state, result);
    return 1;
}
}
void RegisterHudLua(lua_State* state) { //0052017c
    using namespace dagor::script;
    ensureGlobalTable(state, "hud", false); //global table the hud.* callbacks below are stored in
    RegisterMinimapVisualLua(state); //005201a9
    RegisterLifeBarVisualLua(state);
    struct Entry { const char* table; const char* name; lua_CFunction function; };
    const Entry entries[] = {
#define LRC_GAME_HUD_LUA(table, name, symbol, address) {#table, #name, &GameHudLua::symbol},
#include "GameHudLuaCallbacks.inc"
#undef LRC_GAME_HUD_LUA
    };
    for (const auto& entry : entries) registerTableFunction(state, entry.table, entry.name, entry.function);
}
}
