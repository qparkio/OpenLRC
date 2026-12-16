#include "GameGuiLua.h"
#include "GameLuaNumbers.h"
#include "GameLuaStrings.h"
#include "GameLuaDataBlock.h"
#include "GameFoundationBridge.h"
#include "game/ScorePlayerRanking.h"
#include "game/GameTrackStorage.h"
#include "game/scoreholder.h"
#include "ScriptSys/LuaMathValues.h"

namespace lrc::game::GameGuiLua {
namespace {
struct SortedPlayers {
    ScoreNativeTable<NativeScorePlayer*> records;
    SortedPlayers() { records.initialize(lrc_score_host::defaultAllocator); }
    ~SortedPlayers() noexcept(false) {
        if (records.entries) records.allocator->methods->release(records.allocator, records.entries);
    }
};
std::int32_t savedRating(const ScoreHolder& score) {
    const auto* savedValues = score.saved;
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm fnstcw saved
    truncating = saved | 0x0c00;
    __asm {
        mov ecx, savedValues
        fld dword ptr [ecx]
        fadd dword ptr [ecx+4]
        fadd dword ptr [ecx+8]
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
void indexName(GameLuaString& name, std::int32_t index) {
    const std::int32_t arguments[]{index};
    lrc_score_host::formatString(&name.value, 8, "_%d", arguments);
}
void numberField(lua_State* state, std::int32_t table, const char* name, double value) {
    lua_pushstring(state, name);
    lua_pushnumber(state, value);
    lua_settable(state, table);
}
}
int getPlayersTotalInfo(lua_State* state) { //0052a844, registered ranking0
    lua_newtable(state);
    const auto output = lua_gettop(state);
    SortedPlayers sorted;
    lrc_score_players::SortRegisteredPlayers(0, &sorted.records);
    for (std::int32_t i = 0; i < sorted.records.count; ++i) {
        auto* player = sorted.records.entries[i];
        const auto index = lua_numbers::OneBased(i);
        lua_pushnumber(state, static_cast<double>(index));
        lua_newtable(state);
        const auto record = lua_gettop(state);
        lua_pushlstring(state, "isCurrent", 9);
        lua_pushboolean(state, player->isLocal());
        lua_settable(state, record);
        numberField(state, record, "index", static_cast<double>(index));
        lua_pushlstring(state, "name", 4);
        lua_pushstring(state, track_storage::Text(player->name));
        lua_settable(state, record);
        auto* score = player->score;
        lua_pushlstring(state, "level", 5);
        dagor::script::PropertyVector levels;
        for (std::int32_t channel = 0; channel < 3; ++channel) {
            const auto value = score->getLevel(channel, ScoreLevelType::Total);
            float stored;
            __asm {
                fild value
                fstp stored
            }
            (&levels.x)[channel] = stored;
        }
        dagor::script::pushVector3(state, levels);
        lua_settable(state, record);
        numberField(state, record, "rating", static_cast<double>(savedRating(*score)));
        numberField(state, record, "money", static_cast<double>(player->money));
        lua_settable(state, output);
    }
    return 1;
}
int getRacePlayersResults(lua_State* state) { //0053489c, active race ranking12
    SortedPlayers sorted;
    lrc_score_players::SortActivePlayers(12, &sorted.records);
    foundation::DataBlock output;
    for (std::int32_t i = 0; i < sorted.records.count; ++i) {
        GameLuaString name;
        indexName(name, lua_numbers::OneBased(i));
        auto* player = sorted.records.entries[i];
        auto& result = AddGameDataBlockCopy(output, ProfileObject(*player->raceResult), name.CStr());
        result.SetStr("name", track_storage::Text(player->name));
        result.SetBool("current", player == lrc_score_players::localPlayer);
    }
    output.SetInt("num", sorted.records.count);
    PushDataBlockTable(state, output);
    return 1;
}
int getTrainingOpponents(lua_State* state) { //0052ba34, num is Real in this table
    foundation::DataBlock output;
    auto& opponents = GameGuiLuaServices::Required().trainingOpponents;
    for (std::int32_t i = 0; i < opponents.count; ++i) {
        GameLuaString name;
        indexName(name, lua_numbers::OneBased(i));
        output.SetStr(name.CStr(), track_storage::Text(opponents.entries[i]->name));
    }
    const auto count = opponents.count;
    float storedCount;
    __asm {
        fild count
        fstp storedCount
    }
    output.SetReal("num", storedCount);
    PushDataBlockTable(state, output);
    return 1;
}
}
