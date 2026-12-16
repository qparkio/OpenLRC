#include "GameCareerLua.h"
#include "GameLuaDataBlock.h"
#include "GameLuaNumbers.h"
#include "GameLuaStrings.h"
#include "GameGarageTransactions.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include "game/GameVehicleFactory.h"
#include "game/LadaGameMode.h"
#include "game/PlayerTab.h"
#include "memory/MathCpuDispatch.h"
#include "recovery/game_resources.h"
#include <new>
#include <utility>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::game {
namespace {
template<class T> const char* className();
template<> const char* className<NativeCareerRace>() { return "Race"; }
template<> const char* className<NativeCareerStage>() { return "GameStage"; }
template<> const char* className<NativeGameCareer>() { return "LadaGame"; }
void pushName(lua_State* state, const char* value) {
    GameLuaString text(value);
    lua_pushstring(state, text.CStr());
}
//004f45bc/004f2240/004edd38: borrowed userdata, original __parent recursion.
void* findNamedUserdata(lua_State* state, std::int32_t index, const char* name) {
    if (!name || !*name) return nullptr;
    if (auto* value = luaL_checkudata(state, index, name)) return value;
    const auto previous = lua_gettop(state);
    lua_pushstring(state, name);
    lua_gettable(state, LUA_REGISTRYINDEX);
    if (lua_gettop(state) == previous) return nullptr;
    lua_pushliteral(state, "__parent");
    lua_gettable(state, -2);
    GameLuaString parent("");
    if (!lua_isnil(state, -1)) parent.Assign(lua_tostring(state, -1));
    lua_pop(state, 2);
    return parent.Empty() ? nullptr : findNamedUserdata(state, index, parent.CStr());
}
template<class T> T* argument(lua_State* state, std::int32_t index) {
    if (lua_isnil(state, index)) return nullptr;
    void* userdata;
    {
        GameLuaString type(className<T>());
        userdata = luaL_checkudata(state, index, type.CStr());
    }
    if (!userdata && lua_getmetatable(state, index)) {
        lua_pushliteral(state, "__name");
        lua_gettable(state, -2);
        GameLuaString type("");
        if (!lua_isnil(state, -1)) type.Assign(lua_tostring(state, -1));
        lua_pop(state, 2);
        if (!type.Empty()) userdata = findNamedUserdata(state, index, type.CStr());
    }
    if (!userdata) {
        GameLuaString type(className<T>());
        luaL_typerror(state, index, type.CStr());
    }
    return *static_cast<T**>(userdata);
}
//00615abc is shared by all three generated class registrars.
int equalObjects(lua_State* state) {
    const auto* first = static_cast<void**>(lua_touserdata(state, 1));
    const auto* second = static_cast<void**>(lua_touserdata(state, 2));
    lua_pushboolean(state, first == second || (first && second && *first == *second));
    return 1;
}
template<class T> int writeField(lua_State* state) {
    argument<T>(state, 1);
    lua_remove(state, 1);
    GameLuaString field(lua_tostring(state, 1));
    GameLuaString type(className<T>());
    luaL_error(state, "can't set '%s' in class '%s'!", field.CStr(), type.CStr());
    return 1;
}
template<class T> int readField(lua_State* state) {
    argument<T>(state, 1);
    lua_remove(state, 1);
    GameLuaString field(lua_tostring(state, 1));
    pushName(state, className<T>());
    lua_gettable(state, LUA_GLOBALSINDEX);
    lua_pushstring(state, field.CStr());
    lua_gettable(state, -2);
    if (lua_isnil(state, -1)) {
        GameLuaString type(className<T>());
        luaL_error(state, "field or method '%s' in class '%s' does not exist!",
                   field.CStr(), type.CStr());
    }
    return 1;
}
template<class T> int objectToString(lua_State* state) {
    const auto* userdata = static_cast<T**>(lua_touserdata(state, 1));
    auto* object = userdata ? *userdata : nullptr;
    GameLuaString formatted;
    {
        GameLuaString type(className<T>());
        const std::int32_t values[] = {reinterpret_cast<std::int32_t>(type.CStr()),
                                      reinterpret_cast<std::int32_t>(object)};
        lrc_score_host::formatString(&formatted.value, object ? 512 : 256,
            object ? "<%s (%X)>" : "<%s (NULL)>", values);
    }
    lua_pushstring(state, formatted.CStr());
    return 1;
}
template<class T> struct MethodRecord {
    const char* name;
    std::int32_t (__thiscall* method)(T*, lua_State*);
};
template<class T> int callMethod(lua_State* state) {
    auto* object = argument<T>(state, 1);
    lua_remove(state, 1);
    const auto* entry = static_cast<MethodRecord<T>*>(lua_touserdata(state, lua_upvalueindex(1)));
    return entry->method(object, state);
}
void setFunction(lua_State* state, std::int32_t table, const char* key, lua_CFunction value) {
    lua_pushstring(state, key);
    lua_pushcfunction(state, value);
    lua_settable(state, table);
}
template<class T, std::size_t Count>
void registerClass(lua_State* state, const MethodRecord<T> (&records)[Count]) {
    lua_newtable(state);
    const auto methods = lua_gettop(state);
    pushName(state, className<T>());
    lua_pushvalue(state, methods);
    lua_settable(state, LUA_GLOBALSINDEX);
    { GameLuaString type(className<T>()); luaL_newmetatable(state, type.CStr()); }
    const auto metatable = lua_gettop(state);
    { GameLuaString parent(""); } //all three descriptors have an empty parent
    lua_pushliteral(state, "__metatable");
    lua_pushvalue(state, methods);
    lua_settable(state, metatable);
    setFunction(state, metatable, "__eq", &equalObjects);
    setFunction(state, metatable, "__index", &readField<T>);
    setFunction(state, metatable, "__newindex", &writeField<T>);
    setFunction(state, metatable, "__tostring", &objectToString<T>);
    lua_pushliteral(state, "__name");
    pushName(state, className<T>());
    lua_settable(state, metatable);
    lua_pushliteral(state, "__parent");
    pushName(state, "");
    lua_settable(state, metatable);
    for (const auto& entry : records) {
        lua_pushstring(state, entry.name);
        lua_pushlightuserdata(state, const_cast<MethodRecord<T>*>(&entry));
        lua_pushcclosure(state, &callMethod<T>, 1);
        lua_settable(state, methods);
    }
    lua_pop(state, 2);
}
int __fastcall raceGet(NativeCareerRace* self, void*, lua_State* state) { //004e21e4
    foundation::DataBlock result;
    self->Save(result);
    PushDataBlockTable(state, result);
    return 1;
}
int __fastcall commonCount(NativeCareerStage* self, void*, lua_State* state) { //004e2c14
    lua_pushnumber(state, self->commonRaces.count);
    return 1;
}
int __fastcall finalCount(NativeCareerStage* self, void*, lua_State* state) { //004e2c30
    lua_pushnumber(state, self->finalRaces.count);
    return 1;
}
int __fastcall commonRace(NativeCareerStage* self, void*, lua_State* state) { //004e2c4c
    const auto index = lua_numbers::TruncateOneBased(state, 1);
    auto* race = self->commonRaces.entries + index;
    race->methods->pushLua(race, state);
    return 1;
}
int __fastcall finalRace(NativeCareerStage* self, void*, lua_State* state) { //004e2cb4
    const auto index = lua_numbers::TruncateOneBased(state, 1);
    auto* race = self->finalRaces.entries + index;
    race->methods->pushLua(race, state);
    return 1;
}
int __fastcall winPoints(NativeCareerStage* self, void*, lua_State* state) { //004e2d1c
    lua_pushnumber(state, self->winPoints);
    return 1;
}
struct MissingUpgradeList {
    ScoreNativeTable<const char*> values;
    MissingUpgradeList() { values.initialize(lrc_score_host::scoreAllocator); } //009b6a28
    ~MissingUpgradeList() noexcept(false) {
        if (values.entries) values.allocator->methods->release(values.allocator, values.entries);
    }
};
int __fastcall remainingUpgrades(NativeCareerStage* self, void*, lua_State* state) { //004e2d38
    MissingUpgradeList list;
    self->MissingUpgrades(list.values);
    lua_newtable(state);
    for (std::int32_t index = 0; index < list.values.count; ++index) {
        lua_pushnumber(state, lua_numbers::OneBased(index));
        lua_pushstring(state, list.values.entries[index]);
        lua_settable(state, -3);
    }
    return 1;
}
int __fastcall playerData(NativeCareerStage* self, void*, lua_State* state) { //004e33f0
    foundation::DataBlock result;
    self->SavePlayerData(result);
    PushDataBlockTable(state, result);
    return 1;
}
int __fastcall stageCount(NativeGameCareer* self, void*, lua_State* state) { //004ea568
    lua_pushnumber(state, self->stages.count);
    return 1;
}
int __fastcall currentStageIndex(NativeGameCareer* self, void*, lua_State* state) { //004ea584
    lua_pushnumber(state, lua_numbers::OneBased(self->currentStage));
    return 1;
}
int __fastcall setCurrentStageIndex(NativeGameCareer* self, void*, lua_State* state) { //004ea5b0
    const auto next = lua_numbers::TruncateOneBased(state, 1);
    const auto previous = self->currentStage;
    if (next == previous) return 0;
    if (next < 0 || next >= self->stages.count || next > self->maximumStage
        || previous < 0 || previous >= self->stages.count)
        throw std::out_of_range("Career stage selection is outside the unlocked stages");
    auto* local = lrc_score_players::getLocalPlayer();
    auto* originalCar = local ? local->getSelectedCar() : nullptr;
    if (!originalCar || !originalCar->equipment || !local->score)
        throw std::logic_error("Career stage selection requires a selected garage car");
    auto* registry = GamePlayerCarServices::Required().ModelRegistry();
    if (next >= registry->classes.count)
        throw std::out_of_range("Career stage has no corresponding garage class");
    const auto& carClass = registry->classes.entries[next];
    auto& stage = self->stages.entries[next];
    auto* model = stage.playerCarModel.count > 1
        ? ModelIndex(track_storage::Text(stage.playerCarModel)) : nullptr;
    // Older failed transitions may have stored another class's model. Resolve
    // a valid class model before tearing down or changing the player's row.
    if (!GarageClassContainsModel(carClass, model))
        model = carClass.civilianModels.count ? carClass.civilianModels.entries[0] : nullptr;
    if (!model) throw std::logic_error("Career stage has no usable civilian model");
    GameLuaString savedModel(track_storage::Text(originalCar->equipment->modelName));
    GameLuaString selectedModel(track_storage::Text(model->modelName));
    if (savedModel.value.count != static_cast<std::int32_t>(
        std::strlen(track_storage::Text(originalCar->equipment->modelName)) + 1)
        || selectedModel.value.count != static_cast<std::int32_t>(
        std::strlen(track_storage::Text(model->modelName)) + 1))
        throw std::bad_alloc();
    auto* mode = GameModeServices::Required().state.mode;
    const bool showModel = mode->methods->current(mode) != 1;
    GarageProfileWritePause profile;
    GarageCarListCheckpoint cars(*local);
    auto* originalVehicle = model->resource.vehicle;
    std::int32_t selection;
    try {
        // Build a complete row and visual while the old class/model is still
        // selected and its displayed placement remains alive.
        selection = PrepareGarageSelection(*local, *model, originalCar, showModel);
    } catch (...) {
        if (model != originalCar->equipment) DiscardPreparedGarageModel(*model, originalVehicle);
        cars.Rollback();
        profile.Complete();
        throw;
    }

    // Destruction is the commit boundary. If native cleanup itself fails,
    // profile saving stays paused instead of persisting a partial transition.
    local->releaseCarResources();
    ClearGaragePlacedVehiclesExcept(showModel ? model : nullptr);
    local->selectedCarIndex = selection;
    local->score->importEquipmentLevels(local);
    std::swap(self->stages.entries[previous].playerCarModel, savedModel.value);
    std::swap(self->stages.entries[next].playerCarModel, selectedModel.value);
    self->currentStage = next;
    profile.Complete();
    GameVehicleFactory::Required().Resources().FreeUnused();
    return 0;
}
int __fastcall maximumStageIndex(NativeGameCareer* self, void*, lua_State* state) { //004ea7ec
    lua_pushnumber(state, lua_numbers::OneBased(self->maximumStage));
    return 1;
}
int __fastcall stageByIndex(NativeGameCareer* self, void*, lua_State* state) { //004ea818
    const auto index = lua_numbers::TruncateOneBased(state, 1);
    auto* stage = self->stages.entries + index;
    stage->methods->pushLua(stage, state);
    return 1;
}
int __fastcall currentStage(NativeGameCareer* self, void*, lua_State* state) { //004ea880
    auto* stage = self->stages.entries + self->currentStage;
    stage->methods->pushLua(stage, state);
    return 1;
}
int __fastcall setCurrentRace(NativeGameCareer* self, void*, lua_State* state) { //004ea8ac
    if (!lua_gettop(state) || lua_type(state, 1) == LUA_TNIL) self->currentRace = nullptr;
    else self->currentRace = argument<NativeCareerRace>(state, 1);
    return 0;
}
int __fastcall currentRace(NativeGameCareer* self, void*, lua_State* state) { //004eaf98
    auto* race = self->currentRace;
    if (race) race->methods->pushLua(race, state);
    else lua_pushnil(state);
    return 1;
}
int __fastcall simulateWin(NativeGameCareer* self, void*, lua_State*) { //004eafbc
    foundation::DataBlock result;
    lrc_score_players::getLocalPlayer()->raceStatus = 1;
    lrc_score_players::getLocalPlayer()->cancelledRace = 0;
    self->WriteRaceResult(result, 1, 1);
    return 0;
}
int __fastcall setStake(NativeGameCareer* self, void*, lua_State* state) { //004ec248
    __asm {
        push 1
        push state
        call lua_tonumber
        add esp, 8
        mov eax, self
        fstp dword ptr [eax + 14h]
    }
    return 0;
}
double __cdecl careerPow(double base, double exponent) {
    return math::PowDouble(GameCareerServices::Required().math, base, exponent);
}
int __fastcall stakeRate(NativeGameCareer* self, void*, lua_State* state) { //004ec264
    const auto count = self->statistics.count;
    if (count == 0) { lua_pushnumber(state, 1.0); return 1; }
    std::uint32_t sum = 0;
    std::int32_t index = 0;
    for (; index < count; ++index)
        sum += static_cast<std::uint32_t>(self->statistics.entries[index])
            * (10u - static_cast<std::uint32_t>(index));
    for (; index < 10; ++index)
        sum += (static_cast<std::uint32_t>(index) & 1u)
            * (10u - static_cast<std::uint32_t>(index));
    const auto weighted = static_cast<std::int32_t>(sum);
    const float middle = 27.5f, weight = 55.0f, divisor = 10.0f;
    const double base = 10.0;
    double exponent, result;
    std::int32_t scaled;
    std::uint16_t saved, truncating;
    __asm {
        fild weighted
        fsubr middle
        fdiv weight
        fstp exponent
        sub esp, 16
        fld base
        fstp qword ptr [esp]
        fld exponent
        fstp qword ptr [esp + 8]
        call careerPow
        add esp, 16
        fmul base
        fnstcw saved
    }
    truncating = saved | 0x0c00;
    __asm {
        fldcw truncating
        fistp scaled
        fldcw saved
        fild scaled
        fdiv divisor
        fstp result
    }
    lua_pushnumber(state, result);
    return 1;
}
#define CAREER_METHOD(T, name, function) {name, reinterpret_cast<decltype(MethodRecord<T>::method)>(&function)}
const MethodRecord<NativeCareerRace> raceRecords[] = {
    CAREER_METHOD(NativeCareerRace, "get", raceGet),
};
const MethodRecord<NativeCareerStage> stageRecords[] = {
    CAREER_METHOD(NativeCareerStage, "getNumCommonRaces", commonCount),
    CAREER_METHOD(NativeCareerStage, "getNumFinalRaces", finalCount),
    CAREER_METHOD(NativeCareerStage, "getCommonRace", commonRace),
    CAREER_METHOD(NativeCareerStage, "getFinalRace", finalRace),
    CAREER_METHOD(NativeCareerStage, "getWinPoints", winPoints),
    CAREER_METHOD(NativeCareerStage, "getRemainingUpgradesToWin", remainingUpgrades),
    CAREER_METHOD(NativeCareerStage, "getPlayerData", playerData),
};
const MethodRecord<NativeGameCareer> careerRecords[] = {
    CAREER_METHOD(NativeGameCareer, "getNumStages", stageCount),
    CAREER_METHOD(NativeGameCareer, "getCurStageIndex", currentStageIndex),
    CAREER_METHOD(NativeGameCareer, "setCurStageIndex", setCurrentStageIndex),
    CAREER_METHOD(NativeGameCareer, "getMaxReachedStageIndex", maximumStageIndex),
    CAREER_METHOD(NativeGameCareer, "getStage", stageByIndex),
    CAREER_METHOD(NativeGameCareer, "getCurStage", currentStage),
    CAREER_METHOD(NativeGameCareer, "setCurRace", setCurrentRace),
    CAREER_METHOD(NativeGameCareer, "getCurRace", currentRace),
    CAREER_METHOD(NativeGameCareer, "simWinCurRace", simulateWin),
    CAREER_METHOD(NativeGameCareer, "setStake", setStake),
    CAREER_METHOD(NativeGameCareer, "getStakeRate", stakeRate),
};
#undef CAREER_METHOD
}
NativeCareerRace* CareerRaceLuaArgument(lua_State* state, std::int32_t index) {
    return argument<NativeCareerRace>(state, index);
}
NativeCareerStage* CareerStageLuaArgument(lua_State* state, std::int32_t index) {
    return argument<NativeCareerStage>(state, index);
}
NativeGameCareer* CareerLuaArgument(lua_State* state, std::int32_t index) {
    return argument<NativeGameCareer>(state, index);
}
void RegisterRaceLuaClass(lua_State* state) { registerClass(state, raceRecords); }
void RegisterGameStageLuaClass(lua_State* state) { registerClass(state, stageRecords); }
void RegisterLadaGameLuaClass(lua_State* state) {
    RegisterRaceLuaClass(state);
    RegisterGameStageLuaClass(state);
    registerClass(state, careerRecords);
    lua_pushliteral(state, "lada_game");
    auto* career = NativeCareerOwner();
    career->methods->pushLua(career, state);
    lua_settable(state, LUA_GLOBALSINDEX);
}
}
static_assert(sizeof(lrc::game::MethodRecord<lrc::game::NativeCareerRace>) == 8);
