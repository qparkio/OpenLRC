#include "GameCareer.h"
#include "integration/GameState.h"
#include "GamePlayerCar.h"
#include "GameTrackStorage.h"
#include "TrackInfo.h"
#include "integration/GameLuaStrings.h"
#include "ScriptSys/ScriptRuntime.h"
#include "memory/MathCpuDispatch.h"
#include "integration/LrcLog.h"
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>

namespace lrc::game {
namespace {
GameCareerServices* activeCareer = nullptr;
void __fastcall pushRace(NativeCareerRace* self, void*, lua_State* state) {
    if (self) self->PushLua(state); else lua_pushnil(state);
}
void __fastcall pushStage(NativeCareerStage* self, void*, lua_State* state) {
    if (self) self->PushLua(state); else lua_pushnil(state);
}
void __fastcall pushCareer(NativeGameCareer* self, void*, lua_State* state) {
    if (self) self->PushLua(state); else lua_pushnil(state);
}
const NativeCareerRaceMethods raceMethods{
    reinterpret_cast<decltype(NativeCareerRaceMethods::pushLua)>(&pushRace)};
const NativeCareerStageMethods stageMethods{
    reinterpret_cast<decltype(NativeCareerStageMethods::pushLua)>(&pushStage)};
const NativeGameCareerMethods careerMethods{
    reinterpret_cast<decltype(NativeGameCareerMethods::pushLua)>(&pushCareer)};
template<class T> void pushObject(lua_State* state, T* object, const char* className) {
    *static_cast<T**>(lua_newuserdata(state, sizeof(void*))) = object;
    {
        GameLuaString name(className); //009b6a34 captured without lazy getter
        lua_pushstring(state, name.CStr());
        lua_gettable(state, LUA_REGISTRYINDEX);
    }
    lua_setmetatable(state, -2);
}
template<class T, class Construct, class Destroy>
void resizeRecords(ScoreNativeTable<T>& table, std::int32_t requested,
                   Construct construct, Destroy destroy) {
    if (table.capacity < requested) {
        auto* allocator = table.allocator;
        auto* replacement = static_cast<T*>(allocator->methods->reallocate(allocator,
            table.entries, static_cast<std::uint32_t>(requested) * sizeof(T)));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) return;
        table.capacity = bytes / sizeof(T);
        table.entries = replacement;
    }
    const auto previous = table.count;
    if (previous < requested) {
        for (auto i = previous; i < requested; ++i) {
            auto* record = table.entries + i;
            if (record) construct(*record);
        }
    } else {
        for (auto i = requested; i < table.count; ++i) destroy(table.entries[i]);
    }
    table.count = requested;
}
void destroyStrings(ScoreNativeTable<NativeScoreString>& table, bool releaseArray) {
    for (std::int32_t i = 0; i < table.count; ++i) track_storage::Release(table.entries[i]);
    if (releaseArray && table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
void clearStrings(ScoreNativeTable<NativeScoreString>& table) {
    destroyStrings(table, true);
    table.entries = nullptr; table.capacity = table.count = 0;
}
void resizeStrings(ScoreNativeTable<NativeScoreString>& table, std::int32_t count) {
    resizeRecords(table, count,
        [](NativeScoreString& text) { track_storage::Initialize(text, true); },
        [](NativeScoreString& text) { track_storage::Release(text); });
}
class NumberedName {
public:
    explicit NumberedName(std::int32_t number) : text("") {
        if (text.value.count != 0) lrc_score_host::formatString(&text.value, 8, "%d", &number);
    }
    GameLuaString text;
};
std::int32_t nextNumber(std::int32_t value) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 1u);
}
void saveStringList(foundation::DataBlock& block, const ScoreNativeTable<NativeScoreString>& table) {
    block.SetInt("num", table.count);
    for (std::int32_t i = 0; i < table.count; ++i) {
        NumberedName key(nextNumber(i));
        block.SetStr(key.text.CStr(), track_storage::Text(table.entries[i]));
    }
}
void loadStringList(ScoreNativeTable<NativeScoreString>& table, const foundation::DataBlock& block,
                    bool releaseArray) {
    const auto count = block.GetInt("num", 0);
    if (releaseArray) clearStrings(table);
    else { destroyStrings(table, false); table.count = 0; }
    resizeStrings(table, count);
    for (std::int32_t i = 0; i < count; ++i) {
        NumberedName key(nextNumber(i));
        lrc_score_host::assignString(&table.entries[i], block.GetStr(key.text.CStr(), nullptr));
    }
}
const foundation::DataBlock& childOrEmpty(const foundation::DataBlock& parent, const char* name) {
    // Every native getBlockByNameEx resets the shared empty block before lookup.
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* result = parent.GetBlockByName(name);
    return result ? *result : empty;
}
std::int32_t truncateRating(float value) {
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm fnstcw saved
    truncating = saved | 0x0c00;
    __asm {
        fld value
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
float storedRating(std::int32_t value) {
    float result;
    __asm {
        fild value
        fstp result
    }
    return result;
}
void destroyRaces(ScoreNativeTable<NativeCareerRace>& table, bool releaseArray) {
    for (std::int32_t i = 0; i < table.count; ++i) table.entries[i].Destroy();
    if (releaseArray && table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
void loadRaces(ScoreNativeTable<NativeCareerRace>& table, const foundation::DataBlock& source) {
    resizeRecords(table, source.BlockCount(), [](NativeCareerRace& race) { race.Initialize(); },
        [](NativeCareerRace& race) { race.Destroy(); });
    for (std::int32_t i = 0; i < source.BlockCount(); ++i) table.entries[i].Load(*source.GetBlock(i));
}
}

GameCareerServices::~GameCareerServices() { Deactivate(); }
void GameCareerServices::Activate() {
    if (activeCareer && activeCareer != this) throw std::logic_error("Career owner already composed");
    activeCareer = this;
}
void GameCareerServices::Deactivate() noexcept { if (activeCareer == this) activeCareer = nullptr; }
GameCareerServices& GameCareerServices::Required() {
    if (!activeCareer) {
        LrcLog("[WARN] GameCareerServices::Required() activeCareer is null - initializing default!\n");
        static NativeGameCareer*& s_defCareer = racePlayers.get<NativeGameCareer*, 0x1e4>(); //shared with lifted original code
        static std::uint32_t s_defClassification = 0;
        static math::MathDispatchProvider s_defMath{
            nullptr, &s_defClassification,
            [](void*, std::uint32_t&) {},
            [](void*, std::uint32_t, float v) { return v; },
            [](void*, std::uint32_t, double v) { return v; },
            [](void*, std::uint32_t, float a, float) { return a; },
            [](void*, std::uint32_t, double a, double) { return a; },
            [](void*, std::uint32_t, double v, int* e) { return std::frexp(v, e); },
            [](void*, std::uint32_t, double v, int e) { return std::ldexp(v, e); }
        };
        static GameCareerServices s_defaultCareerService(s_defCareer, s_defMath);
        s_defaultCareerService.Activate();
    }
    return *activeCareer;
}
NativeGameCareer* NativeCareerOwner() { return GameCareerServices::Required().owner; }
void InitializeGameCareer() {
    auto& pointer = GameCareerServices::Required().owner;
    if (pointer) return;
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* result = static_cast<NativeGameCareer*>(allocator->methods->allocate(allocator, 0x38));
    if (result) {
        result->methods = &careerMethods;
        result->statistics.initialize(lrc_score_host::scoreAllocator);
        result->stages.initialize(lrc_score_host::scoreAllocator);
    }
    pointer = result;
    result->ResetProgress(); //native also calls004ee264 after a failed allocation
}
void ClearCareerCurrentRace() { NativeCareerOwner()->currentRace = nullptr; }
void LoadSavedCareer(const foundation::DataBlock& block) { NativeCareerOwner()->Load(block); }
void SaveSavedCareer(foundation::DataBlock& block) { NativeCareerOwner()->Save(block); }

void GameCareerParameters::Initialize() { object = new foundation::DataBlock; }
void GameCareerParameters::Destroy() { delete object; }
void GameCareerParameters::Assign(const foundation::DataBlock& source) {
    if (object == &source) return;
    auto replacement = std::make_unique<foundation::DataBlock>();
    AppendGameDataBlockCopy(*replacement, source);
    delete object;
    object = replacement.release();
}
NativeCareerRace* NativeCareerRace::Initialize() {
    methods = &raceMethods;
    NativeScoreString* strings[] = {&layout, &trafficConfig, &freeRideTrafficConfig,
        &prizeUpgrade, &prizeTextBonus, &name, &description};
    std::int32_t initialized = 0;
    bool tables = false;
    try {
        for (; initialized < 5;) { auto* value = strings[initialized++]; track_storage::Initialize(*value, true); }
        upgrades.initialize(lrc_score_host::scoreAllocator);
        textBonuses.initialize(lrc_score_host::scoreAllocator);
        tables = true;
        for (; initialized < 7;) { auto* value = strings[initialized++]; track_storage::Initialize(*value, true); }
        parameters.Initialize();
    } catch (...) {
        for (; initialized > 5;) track_storage::Release(*strings[--initialized]);
        if (tables) { destroyStrings(textBonuses, true); destroyStrings(upgrades, true); }
        while (initialized > 0) track_storage::Release(*strings[--initialized]);
        throw;
    }
    return this;
}
void NativeCareerRace::Destroy() {
    parameters.Destroy();
    track_storage::Release(description);
    track_storage::Release(name);
    destroyStrings(textBonuses, true);
    destroyStrings(upgrades, true);
    track_storage::Release(prizeTextBonus);
    track_storage::Release(prizeUpgrade);
    track_storage::Release(freeRideTrafficConfig);
    track_storage::Release(trafficConfig);
    track_storage::Release(layout);
}
void NativeCareerRace::PushLua(lua_State* state) {
    pushObject(state, this, "Race");
    luaWrapperFlag = 0;
}
void NativeCareerRace::Save(foundation::DataBlock& destination) const {
    ClearProfileContents(*ProfileHandle(destination));
    destination.SetInt("winPlace", winPlace);
    destination.SetStr("raceMode", NativeRaceModeName(mode));
    destination.SetStr("layout", track_storage::Text(layout));
    destination.SetStr("trafficCfg", track_storage::Text(trafficConfig));
    destination.SetStr("trafficCfgFreeRide", track_storage::Text(freeRideTrafficConfig));
    auto& conditions = destination.GetOrAddBlock("conditions");
    conditions.SetReal("minStake", minimumStake);
    conditions.SetReal("maxStake", maximumStake);
    conditions.SetReal("cost", cost);
    conditions.SetReal("winRating", storedRating(winRating));
    saveStringList(conditions.GetOrAddBlock("upgrades"), upgrades);
    saveStringList(conditions.GetOrAddBlock("textBonuses"), textBonuses);
    auto& prize = destination.GetOrAddBlock("prize");
    prize.SetPoint3("money", {prizeMoney.x, prizeMoney.y, prizeMoney.z});
    prize.SetStr("upgrade", track_storage::Text(prizeUpgrade));
    prize.SetStr("textBonus", track_storage::Text(prizeTextBonus));
    destination.GetOrAddBlock("status").SetBool("completed", completed);
    auto& descriptionBlock = destination.GetOrAddBlock("desc");
    descriptionBlock.SetStr("name", track_storage::Text(name));
    descriptionBlock.SetStr("desc", track_storage::Text(description));
    destination.RemoveBlocks("params");
    AddGameDataBlockCopy(destination, parameters.Get(), "params");
}
void NativeCareerRace::Load(const foundation::DataBlock& source) {
    winPlace = source.GetInt("winPlace", 1);
    mode = DecodeNativeRaceMode(source.GetStr("raceMode", NativeRaceModeName(0)));
    lrc_score_host::assignString(&layout, source.GetStr("layout", nullptr));
    lrc_score_host::assignString(&trafficConfig, source.GetStr("trafficCfg", nullptr));
    lrc_score_host::assignString(&freeRideTrafficConfig,
        source.GetStr("trafficCfgFreeRide", track_storage::Text(trafficConfig)));
    const auto& conditions = childOrEmpty(source, "conditions");
    minimumStake = conditions.GetReal("minStake", 0);
    maximumStake = conditions.GetReal("maxStake", 0);
    cost = conditions.GetReal("cost", 0);
    winRating = truncateRating(conditions.GetReal("winRating", 0));
    clearStrings(upgrades);
    clearStrings(textBonuses);
    if (const auto* list = conditions.GetBlockByName("upgrades")) loadStringList(upgrades, *list, false);
    if (const auto* list = conditions.GetBlockByName("textBonuses")) loadStringList(textBonuses, *list, false);
    const auto upgradeName = conditions.FindName("upgrade");
    const auto textBonusName = conditions.FindName("textBonus");
    for (std::int32_t i = 0; i < conditions.ParamCount(); ++i) {
        const auto id = conditions.FindName(conditions.ParamName(i));
        if (id == upgradeName) {
            GameLuaString value(conditions.GetStr(i));
            track_storage::AppendCopy(upgrades, value.value);
        } else if (id == textBonusName) {
            GameLuaString value(conditions.GetStr(i));
            track_storage::AppendCopy(textBonuses, value.value);
        }
    }
    const auto& prize = childOrEmpty(source, "prize");
    const auto money = prize.GetPoint3("money", {});
    std::memcpy(&prizeMoney, &money, sizeof(money));
    lrc_score_host::assignString(&prizeUpgrade, prize.GetStr("upgrade", ""));
    lrc_score_host::assignString(&prizeTextBonus, prize.GetStr("textBonus", ""));
    completed = childOrEmpty(source, "status").GetBool("completed", 0);
    const auto& desc = childOrEmpty(source, "desc");
    lrc_score_host::assignString(&name, desc.GetStr("name", "<no name>"));
    lrc_score_host::assignString(&description, desc.GetStr("desc", "<no desc>"));
    parameters.Assign(childOrEmpty(source, "params"));
}
void NativeCareerStage::Initialize() {
    methods = &stageMethods;
    commonRaces.initialize(lrc_score_host::scoreAllocator);
    finalRaces.initialize(lrc_score_host::scoreAllocator);
    track_storage::Initialize(playerCarModel, true);
    playerUpgrades.initialize(lrc_score_host::scoreAllocator);
    playerTextBonuses.initialize(lrc_score_host::scoreAllocator);
    winPoints = 0;
}
void NativeCareerStage::Destroy() {
    destroyStrings(playerTextBonuses, true);
    destroyStrings(playerUpgrades, true);
    track_storage::Release(playerCarModel);
    destroyRaces(finalRaces, true);
    destroyRaces(commonRaces, true);
}
void NativeCareerStage::PushLua(lua_State* state) {
    pushObject(state, this, "GameStage");
    luaWrapperFlag = 0;
}
void NativeCareerStage::SavePlayerData(foundation::DataBlock& destination) const {
    // Persist this stage's selection; a getter silently discarded it on save.
    destination.SetStr("carModel", track_storage::Text(playerCarModel));
    saveStringList(destination.GetOrAddBlock("upgrades"), playerUpgrades);
    saveStringList(destination.GetOrAddBlock("textBonuses"), playerTextBonuses);
}
void NativeCareerStage::LoadPlayerData(const foundation::DataBlock& source) {
    lrc_score_host::assignString(&playerCarModel, source.GetStr("carModel", ""));
    loadStringList(playerUpgrades, childOrEmpty(source, "upgrades"), false);
    loadStringList(playerTextBonuses, childOrEmpty(source, "textBonuses"), false);
}
void NativeCareerStage::Load(const foundation::DataBlock& source) {
    destroyRaces(commonRaces, false);
    commonRaces.count = 0;
    destroyRaces(finalRaces, false);
    finalRaces.count = 0;
    loadRaces(commonRaces, childOrEmpty(source, "common_races"));
    loadRaces(finalRaces, childOrEmpty(source, "final_races"));
    winPoints = childOrEmpty(source, "stats").GetInt("winPoints", 0);
    LoadPlayerData(childOrEmpty(source, "player_data"));
}
void NativeGameCareer::ResetProgress() noexcept { currentStage = maximumStage = 0; stake = 0.0f; }
void NativeGameCareer::Clear() {
    for (std::int32_t i = 0; i < stages.count; ++i) stages.entries[i].Destroy();
    if (stages.entries) stages.allocator->methods->release(stages.allocator, stages.entries);
    stages.entries = nullptr; stages.capacity = stages.count = 0;
    currentRace = nullptr;
}
void NativeGameCareer::PushLua(lua_State* state) {
    pushObject(state, this, "LadaGame");
    luaWrapperFlag = 0;
}
void NativeGameCareer::Save(foundation::DataBlock& destination) const {
    ClearProfileContents(*ProfileHandle(destination));
    destination.SetInt("curStage", currentStage);
    destination.SetInt("maxStage", maximumStage);
    for (std::int32_t i = 0; i < stages.count; ++i) {
        const auto& stage = stages.entries[i];
        auto& block = destination.AddBlock("stage");
        auto& common = block.GetOrAddBlock("common_races");
        for (std::int32_t j = 0; j < stage.commonRaces.count; ++j) stage.commonRaces.entries[j].Save(common.AddBlock("race"));
        auto& final = block.GetOrAddBlock("final_races");
        for (std::int32_t j = 0; j < stage.finalRaces.count; ++j) stage.finalRaces.entries[j].Save(final.AddBlock("race"));
        block.GetOrAddBlock("stats").SetInt("winPoints", stage.winPoints);
        stage.SavePlayerData(block.GetOrAddBlock("player_data"));
    }
    auto& stats = destination.GetOrAddBlock("stats");
    stats.SetInt("count", statistics.count);
    std::uint32_t code = 0;
    for (std::int32_t i = 0; i < statistics.count; ++i)
        if (statistics.entries[i]) code |= 1u << (static_cast<std::uint32_t>(i) & 31u);
    stats.SetInt("code", static_cast<std::int32_t>(code));
}
void NativeGameCareer::Load(const foundation::DataBlock& source) {
    Clear();
    currentStage = source.GetInt("curStage", 0);
    maximumStage = source.GetInt("maxStage", currentStage);
    const auto stageName = source.FindName("stage");
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < source.BlockCount(); ++i)
        if (source.FindName(source.GetBlock(i)->BlockName()) == stageName) ++count;
    resizeRecords(stages, count, [](NativeCareerStage& stage) { stage.Initialize(); },
        [](NativeCareerStage& stage) { stage.Destroy(); });
    std::int32_t destination = 0;
    for (std::int32_t i = 0; i < source.BlockCount(); ++i) {
        const auto* child = source.GetBlock(i);
        if (source.FindName(child->BlockName()) == stageName) stages.entries[destination++].Load(*child);
    }
    const auto& stats = childOrEmpty(source, "stats");
    const auto entries = stats.GetInt("count", 0);
    if (statistics.capacity < entries) {
        auto* allocator = statistics.allocator;
        auto* replacement = static_cast<std::uint8_t*>(allocator->methods->reallocate(allocator,
            statistics.entries, static_cast<std::uint32_t>(entries)));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (replacement) { statistics.count = entries; statistics.capacity = bytes; statistics.entries = replacement; }
    } else statistics.count = entries;
    const auto code = static_cast<std::uint32_t>(stats.GetInt("code", 0));
    for (std::int32_t i = 0; i < entries; ++i)
        statistics.entries[i] = (code & (1u << (static_cast<std::uint32_t>(i) & 31u))) != 0;
}
}
