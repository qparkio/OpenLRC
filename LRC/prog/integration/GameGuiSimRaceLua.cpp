#include "GameGuiLua.h"
#include "GameLuaStrings.h"
#include "GameFoundationBridge.h"
#include "game/TrackInfo.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include "game/PlayerTab.h"
#include "game/ScorePlayerRanking.h"
#include "game/scoreholder.h"
#include "game/LadaGameMode.h"
#include "ScriptSys/ScriptRuntime.h"
#include <cstring>

namespace lrc::game::GameGuiLua {
namespace {
constexpr float validScoreThreshold = 50.0f; //008fc5ac
std::int32_t integerArgument(lua_State* state, std::int32_t argument) {
    std::int32_t result;
    std::uint16_t saved, truncating;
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
        fistp result
        fldcw saved
    }
    return result;
}
void discardNumber(lua_State* state, std::int32_t argument) {
    __asm {
        push argument
        push state
        call lua_tonumber
        add esp, 8
        fstp st(0)
    }
}
float floatArgument(lua_State* state, std::int32_t argument) {
    float value;
    __asm {
        push argument
        push state
        call lua_tonumber
        add esp, 8
        fstp value
    }
    return value;
}
struct SortedPlayers {
    ScoreNativeTable<NativeScorePlayer*> values;
    SortedPlayers() { values.initialize(lrc_score_host::defaultAllocator); }
    ~SortedPlayers() noexcept(false) { values.release(); }
};
std::int32_t addWord(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + b);
}
std::int32_t subtractWord(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - b);
}
std::uint32_t nextRandom() {
    auto& state = GameModeServices::Required().state.random; //same0092d8f4
    state = state * 0x41c64e6du + 0x3039u;
    return (state >> 16) & 0x7fffu;
}
bool validScores(const float* scores) {
    bool valid;
    __asm {
        mov ecx, scores
        fld dword ptr [ecx]
        fadd dword ptr [ecx+4]
        fadd dword ptr [ecx+8]
        fcomp validScoreThreshold
        fnstsw ax
        sahf
        seta valid
    }
    return valid;
}
void accumulate(float* total, const float* value) {
    __asm {
        mov eax, total
        mov ecx, value
        fld dword ptr [eax]
        fadd dword ptr [ecx]
        fstp dword ptr [eax]
        fld dword ptr [eax+4]
        fadd dword ptr [ecx+4]
        fstp dword ptr [eax+4]
        fld dword ptr [eax+8]
        fadd dword ptr [ecx+8]
        fstp dword ptr [eax+8]
    }
}
//0052b4ae..545. Retain the human divisor and the live quotient copied to AI
// when no AI observations exist; do not reload the rounded human result.
void averageScores(float* human, float* ai, const float* humanTotal,
    const float* aiTotal, std::int32_t humanCount, std::int32_t aiCount) {
    __asm {
        mov edi, human
        mov esi, ai
        mov ecx, humanTotal
        mov ebx, aiTotal
        fild humanCount
        fld dword ptr [ecx]
        fdiv st(0), st(1)
        fst dword ptr [edi]
        cmp aiCount, 0
        je first_human
        fstp st(0)
        fild aiCount
        fdivr dword ptr [ebx]
    first_human:
        fstp dword ptr [esi]
        fld dword ptr [ecx+4]
        fdiv st(0), st(1)
        fst dword ptr [edi+4]
        cmp aiCount, 0
        je second_human
        fstp st(0)
        fild aiCount
        fdivr dword ptr [ebx+4]
    second_human:
        fstp dword ptr [esi+4]
        fld dword ptr [ecx+8]
        fdivrp st(1), st(0)
        fst dword ptr [edi+8]
        cmp aiCount, 0
        je third_human
        fstp st(0)
        fild aiCount
        fdivr dword ptr [ebx+8]
    third_human:
        fstp dword ptr [esi+8]
    }
}
void format(GameLuaString& string, std::int32_t size, const char* pattern,
    const std::int32_t* arguments) {
    string.Assign(nullptr);
    if (string.value.count != 0)
        lrc_score_host::formatString(&string.value, size, pattern, arguments);
}
}
int simRace(lua_State* state) { //0052ad48,708 native instructions
    const auto mode = integerArgument(state, 1);
    discardNumber(state, 2);
    discardNumber(state, 3);
    float human[3]{500.0f, 500.0f, 500.0f};
    if (lua_gettop(state) > 3) human[0] = floatArgument(state, 4);
    if (lua_gettop(state) <= 5) human[1] = human[2] = human[0];
    else {
        human[1] = floatArgument(state, 5);
        human[2] = floatArgument(state, 6);
    }
    float ai[3];
    std::memcpy(ai, human, sizeof(ai));
    auto& catalog = NativeTrackCatalog();
    auto* track = catalog.getGroup(catalog.selectedGroupIndex);
    auto* race = track ? track->getRace(track->selectedRaceIndex) : nullptr;
    const auto enemies = track->enemies; //the native contract requires a track here
    const auto desired = addWord(enemies, 1);
    {
        SortedPlayers sorted;
        lrc_score_players::SortRegisteredPlayers(0, &sorted.values);
        std::int32_t low = 0, high = subtractWord(sorted.values.count, 1);
        if (desired < sorted.values.count) {
            std::int32_t localIndex = -1;
            for (auto i = high; i >= 0; --i) {
                if (sorted.values.entries[i] == lrc_score_players::localPlayer) {
                    localIndex = i;
                    break;
                }
            }
            if (localIndex == -1) {
                auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
                diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0x79);
                diagnostics.FatalWithShutdown("current player %p not found in tab of players",
                    lrc_score_players::localPlayer);
            }
            high = addWord(localIndex, desired / 2);
            low = addWord(subtractWord(high, desired), 1);
            if (low < 0) { high = subtractWord(high, low); low = 0; }
            if (high >= sorted.values.count) {
                low = subtractWord(subtractWord(low, subtractWord(high, sorted.values.count)), 1);
                high = subtractWord(sorted.values.count, 1);
            }
        }
        for (auto i = subtractWord(sorted.values.count, 1); i >= 0; --i)
            sorted.values.entries[i]->loaderFlag7d = i >= low && i <= high;
    }
    std::int32_t flagged = 0;
    for (std::int32_t i = 0; i < lrc_score_players::PlayerCount(); ++i) {
        auto* player = lrc_score_players::PlayerAt(i);
        if (player && player->loaderFlag7d) ++flagged;
    }
    const auto chosen = nextRandom();
    if (!track || !race) return 0;
    GameLuaString config;
    track_storage::CopyConstruct(config.value, track->configPath);
    for (auto i = config.value.count - 2; i >= 0; --i)
        if (config.value.characters[i] == '\\') config.value.characters[i] = '/';
    auto* slash = std::strrchr(const_cast<char*>(config.CStr()), '/');
    auto* basename = slash + 1; //no missing-separator substitute in0052ad48
    const auto bytes = static_cast<std::int32_t>(std::strlen(basename));
    if (bytes > 4 && _stricmp(slash + bytes - 3, ".cfg") == 0) slash[bytes - 3] = 0;
    GameLuaString filename;
    const std::int32_t pathArguments[]{static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(basename))};
    format(filename, 256, "resources/RaceStatsData/%s.blk", pathArguments);
    foundation::DataBlock statistics;
    GamePlayerCarServices::Required().LoadBlock(statistics, filename.CStr());
    float humanTotal[3]{}, aiTotal[3]{};
    std::int32_t humanCount = 0, aiCount = 0;
    for (std::int32_t i = 0; i < statistics.BlockCount(); ++i) {
        auto* modeBlock = statistics.GetBlock(i);
        if (modeBlock->GetInt("race_mode", -1) != race->mode) continue;
        for (std::int32_t sampleIndex = 0; sampleIndex < modeBlock->BlockCount(); ++sampleIndex) {
            auto* sample = modeBlock->GetBlock(sampleIndex);
            float scores[3]{};
            for (std::int32_t channel = 0; channel < 3; ++channel) {
                GameLuaString key;
                const std::int32_t arguments[]{channel};
                format(key, 16, "score_race_%d", arguments);
                scores[channel] = sample->GetReal(key.CStr(), 0.0f);
            }
            if (!validScores(scores)) continue;
            if (_stricmp(sample->BlockName(), "human") == 0) {
                ++humanCount;
                accumulate(humanTotal, scores);
            } else {
                ++aiCount;
                accumulate(aiTotal, scores);
            }
        }
    }
    if (humanCount)
        averageScores(human, ai, humanTotal, aiTotal, humanCount, aiCount);
    std::int32_t ordinal = 0;
    for (std::int32_t i = 0; i < lrc_score_players::PlayerCount(); ++i) {
        auto* player = lrc_score_players::PlayerAt(i);
        if (!player || !player->loaderFlag7d) continue;
        player->beginRace();
        auto* score = player->score;
        const auto* values = player == lrc_score_players::localPlayer ? human : ai;
        for (std::int32_t channel = 0; channel < 3; ++channel)
            score->addScore(channel, values[channel]);
        const auto wins = mode == 1 || (mode == 0 &&
            ordinal == static_cast<std::int32_t>(chosen) % flagged);
        const auto first = static_cast<std::int32_t>(nextRandom()) % flagged;
        const auto second = static_cast<std::int32_t>(nextRandom()) % flagged;
        player->writeRaceResult(first * !wins + 1, second * !wins + 1);
        score->finishSession();
        ++ordinal;
    }
    for (std::int32_t i = 0; i < lrc_score_players::PlayerCount(); ++i)
        lrc_score_players::PlayerAt(i);
    if (race->finalRace) {
        PublishFinalRaceInformation(state);
        lua_getglobal(state, "knockoutPlayerAfterFinal");
        lua_call(state, 0, 0);
    }
    return 0;
}
}
