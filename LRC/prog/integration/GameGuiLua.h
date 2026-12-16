#pragma once
#include <cstdint>
#include "game/ScoreNativeStorage.h"
struct lua_State;
namespace lrc::foundation { class DataBlock; }
namespace lrc::game {
class GameGuiLuaServices {
public:
    GameGuiLuaServices(std::uint8_t& initialRaceInformationPending,
        ScoreNativeTable<NativeScorePlayer*>& trainingOpponents,
        std::uint8_t& textureUpdateInProgress) noexcept
        : initialRaceInformationPending(initialRaceInformationPending),
          trainingOpponents(trainingOpponents), textureUpdateInProgress(textureUpdateInProgress) {}
    ~GameGuiLuaServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiLuaServices& Required();
    std::uint8_t& initialRaceInformationPending; //00931f50
    ScoreNativeTable<NativeScorePlayer*>& trainingOpponents; //009324ec..009324f8
    std::uint8_t& textureUpdateInProgress; //009305b4, same vehicle texture owner
};
void RegisterGameGuiLua(lua_State*); //0052e16c
void PublishFinalRaceInformation(lua_State*); //0052b780
// Required network owner endpoint005405f8, same owner as SavedProfileNetworkActive.
void SendNetworkRaceParameters(std::int32_t track, std::int32_t heat,
    const foundation::DataBlock&);
namespace GameGuiLua {
#define LRC_GAME_GUI_LUA(name, address) int name(lua_State*);
#include "GameGuiLuaCallbacks.inc"
#undef LRC_GAME_GUI_LUA
}
}
