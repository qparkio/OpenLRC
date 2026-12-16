#include "GamePlayerLua.h"
#include "GameFoundationBridge.h"
#include "GameGuiLua.h"
#include "GameLuaBlockUserdata.h"
#include "GameLuaDataBlock.h"
#include "GameLuaNumbers.h"
#include "GameLuaStrings.h"
#include "game/GamePlayer.h"
#include "game/GamePlayerCar.h"
#include "game/PlayerTab.h"
#include "game/TrackInfo.h"
#include "ScriptSys/LuaMathValues.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GamePlayerLuaServices* activePlayerLua = nullptr;

std::int32_t increment(std::int32_t value) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 1u);
}
const char* stringText(const NativeScoreString& text) noexcept {
    return text.characters && text.count > 0 ? text.characters : "";
}
float integerFloat(std::int32_t value) {
    float stored;
    __asm {
        fild value
        fstp stored
    }
    return stored; //explicit FSTP float32 under the current x87 control word
}
std::int32_t truncateArgument(lua_State* state, std::int32_t argument) {
    std::uint16_t saved, truncating;
    std::int32_t value;
    __asm {
        push argument
        push state
        call lua_tonumber
        add esp, 8
        fnstcw saved
    }
    truncating = saved | 0x0c00;
    __asm {
        fldcw truncating
        fistp value
        fldcw saved
    }
    return value;
}
void pushProfile(lua_State* state, NativeScoreProfileBlock* profile) {
    PushBorrowedDataBlock(state, profile ? &ProfileObject(*profile) : nullptr);
}
void formatLocal(GameLuaString& text, std::int32_t maximum, const char* format,
                 std::int32_t argument) {
    //Native formatted String starts with a one-byte empty allocation. Format
    //is skipped when that realloc failed; the empty fallback still names a row.
    if (text.value.characters) lrc_score_host::formatString(&text.value, maximum, format, &argument);
}
struct ScopedNameHandle {
    std::int32_t value;
    explicit ScopedNameHandle(const char* text) : value(GamePlayerServices::Required().names->Acquire(text)) {}
    ~ScopedNameHandle() {
        if (value != -1) GamePlayerServices::Required().names->Release(value);
    }
};
//Resource slot+78 constructs a returned String in the caller's uninitialized
//storage. Do not preconstruct it or capture a different allocator before call.
struct ReturnedUpgradeName {
    NativeScoreString value;
    ReturnedUpgradeName(NativeGarageUpgradeResource* resource, std::int32_t index, std::int32_t level) {
        resource->methods->writeUpgradeName(resource, &value, index, level);
    }
    ~ReturnedUpgradeName() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const noexcept { return stringText(value); }
};

void __fastcall pushWrapper(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) {
    PushGamePlayerLuaWrapper(self, state);
}
const NativeGamePlayerLuaWrapperMethods wrapperMethods = {
    reinterpret_cast<decltype(NativeGamePlayerLuaWrapperMethods::pushLua)>(&pushWrapper)};

std::int32_t __fastcall getPlayerIndex(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517490
    lrc_score_players::PlayerAt(self->player->registryIndex); //native ignores the returned pointer
    lua_pushnumber(state, static_cast<double>(self->player->registryIndex));
    return 1;
}
std::int32_t __fastcall getMoney(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //005174c4
    lua_pushnumber(state, static_cast<double>(self->player->money));
    return 1;
}
std::int32_t __fastcall addMoney(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //005174e4
    const auto amount = truncateArgument(state, 1);
    self->player->money = static_cast<std::int32_t>(static_cast<std::uint32_t>(self->player->money)
        + static_cast<std::uint32_t>(amount));
    return 0;
}
std::int32_t __fastcall subMoney(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517528
    const auto amount = truncateArgument(state, 1);
    self->player->money = static_cast<std::int32_t>(static_cast<std::uint32_t>(self->player->money)
        - static_cast<std::uint32_t>(amount));
    return 0;
}
std::int32_t __fastcall numOpenedTracks(NativeGamePlayerLuaWrapper*, void*, lua_State* state) { //0051756c
    auto* last = LastOpenedNativeTrack(NativeTrackCatalog());
    const auto count = last ? increment(NativeTrackIndex(NativeTrackCatalog(), last)) : 0;
    lua_pushnumber(state, static_cast<double>(count));
    return 1;
}
std::int32_t __fastcall getLastOpenedTrackCost(NativeGamePlayerLuaWrapper*, void*, lua_State* state) { //00517fbc
    auto* last = LastOpenedNativeTrack(NativeTrackCatalog());
    lua_pushnumber(state, static_cast<double>(last ? last->openCost : 0));
    return 1;
}
std::int32_t __fastcall getLastRaceResult(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517ffc
    pushProfile(state, self->player->raceResult);
    return 1;
}
std::int32_t __fastcall getCarPaintHistory(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //005175b8
    pushProfile(state, self->player->profileBlockB8);
    return 1;
}
std::int32_t __fastcall getCurCarColors(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //005175d4
    pushProfile(state, self->player->getSelectedCar()->colors); //no null-car guard
    return 1;
}
std::int32_t __fastcall getGameStage(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //005175f4
    lua_pushnumber(state, static_cast<double>(self->player->currentGameStage));
    return 1;
}
std::int32_t __fastcall getParticipant(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517614
    lua_pushboolean(state, self->player->loaderFlag7d); //byte+7d, distinct from finished+7c
    return 1;
}
std::int32_t __fastcall getLocName(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //0051762c
    lua_pushstring(state, stringText(self->player->name));
    return 1;
}
std::int32_t __fastcall getPilotName(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517654 ->004dd1e8
    lua_pushstring(state, stringText(pilotDefinitions.entries[self->player->characterIndex].suffix));
    return 1;
}
std::int32_t __fastcall getPlace(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517678
    foundation::DataBlock result;
    result.SetInt("totalRatingPlace", self->player->totalScoreRank);
    PushDataBlockTable(state, result);
    return 1;
}
std::int32_t __fastcall getFanGroups(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //005176f8
    auto* holder = self->player->score;
    float base[3], equipment[3];
    for (std::int32_t channel = 0; channel < 3; ++channel) {
        base[channel] = integerFloat(holder->getLevel(channel, ScoreLevelType::Base));
        equipment[channel] = integerFloat(holder->getLevel(channel, ScoreLevelType::Equipment));
    }
    dagor::script::pushVector3(state, {base[0], base[1], base[2]});
    dagor::script::pushVector3(state, {equipment[0], equipment[1], equipment[2]});
    return 2;
}
std::int32_t __fastcall getCarList(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517768
    PushGamePlayerCars(self->player, state);
    return 1;
}
std::int32_t __fastcall getAdrDevices(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //0051777c
    foundation::DataBlock devices;
    LoadGameDataBlockFile(devices, "resources/cars/AdrDevices.blk");
    for (std::int32_t index = 0; index < devices.BlockCount(); index = increment(index)) {
        auto& child = *devices.GetBlock(index);
        ScopedNameHandle handle(child.BlockName());
        child.SetBool("owned", self->player->hasDevice(&handle.value));
    }
    PushDataBlockTable(state, devices);
    return 1;
}
std::int32_t __fastcall buyCar(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517870
    auto* model = ModelIndex(lua_tostring(state, 1));
    AddGarageCar(self->player, model, true);
    return 0;
}
std::int32_t __fastcall noOperation(NativeGamePlayerLuaWrapper*, void*, lua_State*) { //0048fda8,RET4
    return 0;
}
std::int32_t __fastcall buyAdrDevice(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //0051789c
    const auto* name = lua_tostring(state, 1);
    self->player->addDevice(name);
    return 0;
}
std::int32_t __fastcall getUpgrades(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //005178ec
    foundation::DataBlock result;
    auto* car = self->player->getSelectedCar();
    auto* model = car->equipment;
    for (std::int32_t tuner = 0; tuner < 3; ++tuner) {
        auto* resource = model->tunerResources[tuner];
        if (!resource) continue;
        for (std::int32_t index = 0; index < resource->methods->upgradeCount(resource); index = increment(index)) {
            if (resource->methods->upgradeLevelCount(resource, index) <= 1) continue;
            const auto id = static_cast<std::int32_t>(static_cast<std::uint32_t>(index)
                | static_cast<std::uint32_t>(tuner) << 16);
            auto& part = result.GetOrAddBlock(stringText(*resource->methods->upgradeName(resource, index)));
            part.SetInt("id", id);
            part.SetStr("name", stringText(*resource->methods->upgradeName(resource, index)));
            part.SetInt("numUpgrades", resource->methods->upgradeLevelCount(resource, index));
            part.SetInt("typeIndex", increment(resource->methods->upgradeType(resource, index)));
            auto& upgrades = part.GetOrAddBlock("upgrades");
            for (std::int32_t level = 0; level < resource->methods->upgradeLevelCount(resource, index);
                 level = increment(level)) {
                foundation::DataBlock* row;
                { ReturnedUpgradeName name(resource, index, level); row = &upgrades.GetOrAddBlock(name.text()); }
                row->SetInt("level", increment(resource->methods->upgradeLevel(resource, index, level)));
                { ReturnedUpgradeName name(resource, index, level); row->SetStr("name", name.text()); }
                row->SetReal("cost", integerFloat(resource->methods->upgradePrice(resource, index, level)));
                //Native indexes the owned rows by upgrade index only, even for
                //tuner1/2. Retain this observed choice rather than correcting it.
                const auto& owned = car->upgrades->entries[index].owned;
                bool found = false;
                for (std::int32_t at = 0; at < owned.count; ++at)
                    if (level == owned.entries[at]) { found = true; break; }
                row->SetBool("owned", found);
            }
        }
    }
    PushDataBlockTable(state, result);
    return 1;
}
std::int32_t __fastcall setActiveUpgrade(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517c5c
    lua_gettop(state); //observed ignored result
    const auto packed = truncateArgument(state, 1);
    const auto resource = packed >> 16;
    const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(packed) & 0xffffu);
    const auto level = lua_numbers::TruncateOneBased(state, 2);
    SetActiveGarageUpgrade(self->player->getSelectedCar()->upgrades, resource, index, level);
    return 0;
}
std::int32_t __fastcall setCurrentUpgrade(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517cf8
    lua_gettop(state);
    const auto packed = truncateArgument(state, 1);
    const auto resource = packed >> 16;
    const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(packed) & 0xffffu);
    const auto level = lua_numbers::TruncateOneBased(state, 2);
    SetCurrentGarageUpgrade(self->player->getSelectedCar()->upgrades, resource, index, level);
    return 0;
}
std::int32_t __fastcall selectCar(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517efc
    auto* model = ModelIndex(lua_tostring(state, 1));
    SelectGarageCarModel(self->player, model, false);
    return 0;
}
std::int32_t __fastcall getStylePrefs(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) { //00517f28 ->004dd228
    float values[3];
    for (std::int32_t channel = 0; channel < 3; ++channel)
        values[channel] = pilotDefinitions.entries[self->player->characterIndex].stylePreference[channel];
    dagor::script::pushVector3(state, {values[0], values[1], values[2]});
    return 1;
}
std::int32_t __fastcall pushCurrentPaintPreset(NativeGamePlayerLuaWrapper* self, void*, lua_State*) { //005178bc
    if (auto* car = self->player->getSelectedCar()) PushGarageCarPaintPreset(car);
    return 0;
}
std::int32_t __fastcall applyRandomPaintPreset(NativeGamePlayerLuaWrapper* self, void*, lua_State*) { //005178d4
    if (auto* car = self->player->getSelectedCar()) ApplyRandomGarageCarPaintPreset(car);
    return 0;
}
}

const char gamePlayerLuaTypeName[] = "GamePlayerWrapper";
#define GAME_PLAYER_METHOD(name) {#name, reinterpret_cast<NativeGamePlayerLuaMethod>(&name)}
const NativeGamePlayerLuaMethodRecord nativeGamePlayerLuaMethods[30] = {
    GAME_PLAYER_METHOD(getPlayerIndex), GAME_PLAYER_METHOD(getMoney), GAME_PLAYER_METHOD(addMoney),
    GAME_PLAYER_METHOD(subMoney), GAME_PLAYER_METHOD(numOpenedTracks), GAME_PLAYER_METHOD(getLastOpenedTrackCost),
    GAME_PLAYER_METHOD(getLastRaceResult), GAME_PLAYER_METHOD(getCarPaintHistory), GAME_PLAYER_METHOD(getCurCarColors),
    GAME_PLAYER_METHOD(getGameStage), GAME_PLAYER_METHOD(getParticipant), GAME_PLAYER_METHOD(getLocName),
    GAME_PLAYER_METHOD(getPilotName), GAME_PLAYER_METHOD(getPlace), GAME_PLAYER_METHOD(getFanGroups),
    GAME_PLAYER_METHOD(getCarList), GAME_PLAYER_METHOD(getAdrDevices), GAME_PLAYER_METHOD(buyCar),
    {"repaintCurrentCar", reinterpret_cast<NativeGamePlayerLuaMethod>(&noOperation)},
    GAME_PLAYER_METHOD(buyAdrDevice), GAME_PLAYER_METHOD(getUpgrades), GAME_PLAYER_METHOD(setActiveUpgrade),
    GAME_PLAYER_METHOD(setCurrentUpgrade), GAME_PLAYER_METHOD(selectCar),
    {"getVinyls", reinterpret_cast<NativeGamePlayerLuaMethod>(&noOperation)},
    {"setVinyls", reinterpret_cast<NativeGamePlayerLuaMethod>(&noOperation)},
    GAME_PLAYER_METHOD(getStylePrefs), GAME_PLAYER_METHOD(pushCurrentPaintPreset),
    GAME_PLAYER_METHOD(applyRandomPaintPreset), {nullptr, nullptr}};
#undef GAME_PLAYER_METHOD

GamePlayerLuaServices::GamePlayerLuaServices(GameFoundationBridge& foundation,
    NativeGamePlayerLuaWrapper*& wrapper, std::int32_t& references) noexcept
    : foundation(foundation), currentWrapper(wrapper), references(references) {}
GamePlayerLuaServices::~GamePlayerLuaServices() { Deactivate(); }
void GamePlayerLuaServices::Activate() {
    if (activePlayerLua && activePlayerLua != this)
        throw std::logic_error("Only one GamePlayer Lua owner can be active");
    activePlayerLua = this;
}
void GamePlayerLuaServices::Deactivate() noexcept { if (activePlayerLua == this) activePlayerLua = nullptr; }
GamePlayerLuaServices& GamePlayerLuaServices::Required() {
    if (!activePlayerLua) throw std::logic_error("The native GamePlayer Lua owner is not bound");
    return *activePlayerLua;
}
NativeGamePlayerLuaWrapper* InitializeGamePlayerLuaWrapper(NativeGamePlayerLuaWrapper* wrapper,
                                                          NativeScorePlayer* player) { //0051747c
    wrapper->methods = &wrapperMethods;
    wrapper->player = player;
    return wrapper; //+08 and padding are deliberately not initialized
}
void PushGamePlayerLuaWrapper(NativeGamePlayerLuaWrapper* wrapper, lua_State* state) { //00517320
    if (!wrapper) { lua_pushnil(state); return; }
    *static_cast<NativeGamePlayerLuaWrapper**>(lua_newuserdata(state, 4)) = wrapper;
    {
        GameLuaString type(gamePlayerLuaTypeName);
        lua_pushstring(state, type.CStr());
        lua_gettable(state, LUA_REGISTRYINDEX); //00613cac, not a lazy registration
    } //native frees the local String before lua_setmetatable
    lua_setmetatable(state, -2);
    wrapper->pushedFlag = 0;
}

void WriteGarageModelLuaFields(NativeScoreEquipment* model, NativeScorePlayer* player,
                              foundation::DataBlock& output) { //004f8594,RET8
    output.SetStr("modelName", stringText(model->modelName));
    output.SetReal("cost", integerFloat(model->price));
    output.SetBool("enabledInShop", model->enabledInShop);
    constexpr char channels[] = {'s', 'a', 'e'};
    for (std::int32_t index = 0; index < 3; ++index) {
        GameLuaString key("");
        formatLocal(key, 16, "level_%c", channels[index]);
        output.SetInt(key.CStr(), model->levels[index]);
    }
    bool bought = false;
    const auto count = player->carCount;
    auto** cars = player->cars;
    for (std::int32_t index = 0; index < count; ++index)
        if (cars[index]->equipment == model) { bought = true; break; }
    auto& service = GamePlayerCarServices::Required();
    bool raceModel = false;
    if (service.ModelRegistry()->classes.count > 0) {
        for (std::int32_t index = 0;; index = increment(index)) {
            if (service.ModelRegistry()->classes.entries[index].raceModel == model) { raceModel = true; break; }
            if (increment(index) >= service.ModelRegistry()->classes.count) break;
        }
    }
    output.SetBool("isRaceModel", raceModel);
    output.SetBool("bought", bought);
    const bool current = player->getSelectedCar() && player->getSelectedCar()->equipment == model;
    output.SetBool("current", current);
    output.SetBool("newgame", 0);
}
void __fastcall PushGamePlayerCars(NativeScorePlayer* player, lua_State* state) { //004f7f10
    foundation::DataBlock result;
    auto& service = GamePlayerCarServices::Required();
    if (service.ModelRegistry()->models.count > 0) {
        for (std::int32_t index = 0;; index = increment(index)) {
            foundation::DataBlock* row;
            {
                GameLuaString key("");
                formatLocal(key, 8, "_%d", increment(index));
                row = &result.AddBlock(key.CStr());
            }
            WriteGarageModelLuaFields(service.ModelRegistry()->models.entries[index], player, *row);
            if (increment(index) >= service.ModelRegistry()->models.count) break;
        }
    }
    result.SetInt("num", result.BlockCount());
    PushDataBlockTable(state, result);
}
}

namespace lrc::game::GameGuiLua {
int acquireCurrentPlayer(lua_State* state) { //0052b948
    auto& services = GamePlayerLuaServices::Required();
    if (services.references == 0) {
        auto* memory = lrc_score_host::temporaryAllocator;
        auto* wrapper = static_cast<NativeGamePlayerLuaWrapper*>(memory->methods->allocate(memory, 0x0c));
        if (wrapper) {
            try { InitializeGamePlayerLuaWrapper(wrapper, lrc_score_players::getLocalPlayer()); }
            catch (...) { services.foundation.ReleaseAnyMemory(wrapper); throw; }
        }
        services.currentWrapper = wrapper;
    }
    const auto count = static_cast<std::int32_t>(static_cast<std::uint32_t>(services.references) + 1u);
    auto* wrapper = services.currentWrapper;
    const auto* methods = wrapper->methods; //native dereferences BEFORE publishing the increment
    services.references = count;
    methods->pushLua(wrapper, state);
    return 1;
}
int releaseCurrentPlayer(lua_State*) { //0052ba0c
    auto& services = GamePlayerLuaServices::Required();
    services.references = static_cast<std::int32_t>(static_cast<std::uint32_t>(services.references) - 1u);
    if (services.references == 0) {
        services.foundation.ReleaseAnyMemory(services.currentWrapper);
        services.currentWrapper = nullptr; //store only after the actual free callback
    }
    return 0;
}
}
