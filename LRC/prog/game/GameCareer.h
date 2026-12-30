#pragma once
#include "ScoreGameplayNative.h"
#include "integration/GameFoundationBridge.h"
struct lua_State;
namespace lrc::math { struct MathDispatchProvider; }

namespace lrc::game {
struct NativeCareerRace;
struct NativeCareerStage;
struct NativeGameCareer;
struct NativeCareerRaceMethods {
    void (__thiscall* pushLua)(NativeCareerRace*, lua_State*); //009d0178,004e1df8
};
struct NativeCareerStageMethods {
    void (__thiscall* pushLua)(NativeCareerStage*, lua_State*); //009d017c,004e1f44
};
struct NativeGameCareerMethods {
    void (__thiscall* pushLua)(NativeGameCareer*, lua_State*); //009d0180,004e2094
};

// The native inline DataBlock occupies0x30 bytes. This explicit game adapter
// owns a semantic Engine DataBlock and never reads its bytes as DataBlock32.
// Its pointer stays valid when the surrounding native Tab relocates records.
struct GameCareerParameters {
    foundation::DataBlock* object;
    std::uint8_t adapterReserved[0x2c];
    void Initialize();
    void Destroy();
    foundation::DataBlock& Get() noexcept { return *object; }
    const foundation::DataBlock& Get() const noexcept { return *object; }
    void Assign(const foundation::DataBlock&);
};
struct NativeCareerRace {
    const NativeCareerRaceMethods* methods; //+00
    std::int32_t winPlace;                  //+04
    std::int32_t mode;                      //+08
    NativeScoreString layout;              //+0c
    NativeScoreString trafficConfig;        //+1c
    NativeScoreString freeRideTrafficConfig;//+2c
    NativeScoreVector prizeMoney;           //+3c
    NativeScoreString prizeUpgrade;         //+48
    NativeScoreString prizeTextBonus;       //+58
    float minimumStake, maximumStake, cost; //+68/+6c/+70
    std::int32_t winRating;                 //+74
    ScoreNativeTable<NativeScoreString> upgrades;    //+78
    ScoreNativeTable<NativeScoreString> textBonuses; //+88
    std::uint8_t completed;                //+98
    std::uint8_t unknown99[3];
    NativeScoreString name;                //+9c
    NativeScoreString description;         //+ac
    std::uint8_t previewCompleted;          //+bc,004ebe34 clears before each result
    std::uint8_t previewWon;                //+bd
    std::uint8_t unknownbe[2];
    GameCareerParameters parameters;       //+c0, semantic bridge for inline DataBlock
    std::uint8_t luaWrapperFlag;            //+f0
    std::uint8_t unknownf1[3];
    NativeCareerRace* Initialize();         //004e661c
    void Destroy();                        //inlined in004e459c/004e9d1c/004e4d78
    void Load(const foundation::DataBlock&);//004e6bf8
    void Save(foundation::DataBlock&) const;//004e2258
    void PushLua(lua_State*);               //004e1df8
    void WriteResult(foundation::DataBlock&, std::uint8_t apply,
        std::uint8_t forceWin, const NativeCareerStage&); //004ebe34
};
struct NativeCareerStage {
    const NativeCareerStageMethods* methods; //+00
    ScoreNativeTable<NativeCareerRace> commonRaces; //+04
    ScoreNativeTable<NativeCareerRace> finalRaces;  //+14
    std::int32_t winPoints;                  //+24
    NativeScoreString playerCarModel;        //+28, player_data starts here
    ScoreNativeTable<NativeScoreString> playerUpgrades;    //+38
    ScoreNativeTable<NativeScoreString> playerTextBonuses; //+48
    std::uint8_t luaWrapperFlag;             //+58
    std::uint8_t unknown59[3];
    void Initialize();                      //inline004e367c
    void Destroy();                         //004e459c
    void Load(const foundation::DataBlock&); //004e4d78
    void LoadPlayerData(const foundation::DataBlock&); //004e8a90
    void SavePlayerData(foundation::DataBlock&) const; //004e2830
    void PushLua(lua_State*);                //004e1f44
    void MissingUpgrades(ScoreNativeTable<const char*>&) const; //004e2e14, borrowed strings
};
struct NativeGameCareer {
    const NativeGameCareerMethods* methods; //+00
    ScoreNativeTable<std::uint8_t> statistics; //+04
    float stake;                           //+14
    std::int32_t currentStage;              //+18
    NativeCareerRace* currentRace;          //+1c
    std::int32_t maximumStage;              //+20
    ScoreNativeTable<NativeCareerStage> stages; //+24
    std::uint8_t luaWrapperFlag;            //+34
    std::uint8_t unknown35[3];
    void ResetProgress() noexcept;          //004ee264
    void Clear();                          //004e9d1c, preserves statistics/stake/stage scalars
    void Load(const foundation::DataBlock&);//004e367c
    void Save(foundation::DataBlock&) const;//004e3468
    void PushLua(lua_State*);               //004e2094
    double StakeRate() const;
    void ChargeRaceEntry();                 //004ee200
    void WriteRaceResult(foundation::DataBlock&, std::uint8_t apply,
        std::uint8_t forceWin);              //004eb040
};
class GameCareerServices {
public:
    GameCareerServices(NativeGameCareer*& owner, math::MathDispatchProvider& math) noexcept
        : owner(owner), math(math) {}
    ~GameCareerServices();
    void Activate();
    void Deactivate() noexcept;
    static GameCareerServices& Required();
    NativeGameCareer*& owner;               //00931ee4
    math::MathDispatchProvider& math;        //borrowed existing Engine libm dispatch,007abde0
};
NativeGameCareer* NativeCareerOwner();
void InitializeGameCareer();                //004ee1a4
void ClearCareerCurrentRace();               //004e0114 store
void LoadSavedCareer(const foundation::DataBlock&); //004e367c
void SaveSavedCareer(foundation::DataBlock&);       //004e3468
void SaveCareerRaceResult(foundation::DataBlock&, std::uint8_t, std::uint8_t); //004eb040
void RecordCareerWin(ScoreNativeTable<std::uint8_t>&, std::uint8_t); //004ec1f0
}
static_assert(sizeof(lrc::game::GameCareerParameters) == 0x30);
static_assert(sizeof(lrc::game::NativeCareerRace) == 0xf4);
static_assert(offsetof(lrc::game::NativeCareerRace, layout) == 0x0c);
static_assert(offsetof(lrc::game::NativeCareerRace, prizeMoney) == 0x3c);
static_assert(offsetof(lrc::game::NativeCareerRace, winRating) == 0x74);
static_assert(offsetof(lrc::game::NativeCareerRace, parameters) == 0xc0);
static_assert(offsetof(lrc::game::NativeCareerRace, luaWrapperFlag) == 0xf0);
static_assert(sizeof(lrc::game::NativeCareerStage) == 0x5c);
static_assert(offsetof(lrc::game::NativeCareerStage, playerCarModel) == 0x28);
static_assert(offsetof(lrc::game::NativeCareerStage, luaWrapperFlag) == 0x58);
static_assert(sizeof(lrc::game::NativeGameCareer) == 0x38);
static_assert(offsetof(lrc::game::NativeGameCareer, currentRace) == 0x1c);
static_assert(offsetof(lrc::game::NativeGameCareer, stages) == 0x24);
static_assert(offsetof(lrc::game::NativeGameCareer, luaWrapperFlag) == 0x34);
