#pragma once

#include "GameReplayLua.h"

namespace lrc::game {

//Actual event callbacks receive a payload in ECX and one auxiliary stack
//word, then RET4. The payload is not a C++ object or an IGenLoad interface.
using NativeRaceReplayHandler = void (__thiscall*)(const void*, std::uint32_t);
struct NativeRaceReplayHandlerRecord {
    NativeRaceReplayHandler handler; //+00
    std::uint32_t tag;               //+04
    std::uint32_t auxiliary;         //+08
};

//References to the original configuration globals. The host must borrow
//historyCapacity from ScoreReplay.NativeState(), not allocate another copy.
//No native32 DataBlock overlay or full ReplayScene is represented here.
struct NativeRaceReplayConfiguration {
    float& minimumCameraInterval;          //0092AB24,PE0.5
    std::int32_t& maximumIntervalsPerPlayer;//0092AB28,PE4
    float& maximumSmartReplayDuration;     //0092AB2C,PE40
    float& maximumIntervalOverlap;         //0092AB30,PE2
    float& eventLookupTime;                //0092AB34,PE1
    float& zoomToSize;                     //0092AB38,PE10
    float& debugLog;                       //0092AB3C,PE0; bool stored asfloat
    NativeScoreString& preStartCameraPrefix;//0092AB40..4F,capturedSTRING Tab
    std::uint8_t& preStartShowAllPlayers;   //0092AB50,PE1
    float& capsuleRadiusAdd;               //0092AB54,PE0.05
    float& capsuleRaiseHeight;             //0092AB58,PE0.01
    std::uint8_t& showPlayerNames;          //0092AB5C,PE0
    std::uint8_t& showEventInformation;     //0092AB5D,PE0
    float& animatedDriverRenderDistance;   //0092AB60,PE200
};

struct NativeRaceReplayLifecycleState {
    NativeRaceReplayConfiguration configuration;
    ScoreNativeTable<NativeRaceReplayHandlerRecord>& ordinaryHandlers; //00932144
    ScoreNativeTable<NativeRaceReplayHandlerRecord>& smartHandlers;    //00932154
};

//These eleven real effect/player bodies are mandatory for0050DB14. They are
//not supplied by this lifecycle family and have no default implementation.
//The three sounds deliberately share the proven nativeRET4 leaf; time and
//lap are implemented below against the same canonical replay owners.
struct NativeDefaultRaceReplayHandlers {
    NativeRaceReplayHandler damage;    //004C80FC
    NativeRaceReplayHandler window;    //004C7468
    NativeRaceReplayHandler particles; //0046125C
    NativeRaceReplayHandler flare;     //00461540
    NativeRaceReplayHandler reset;     //0050D1BC
    NativeRaceReplayHandler zeroDamage;//0050D388
    NativeRaceReplayHandler driver;    //0049DA88
    NativeRaceReplayHandler trash;     //00461584
    NativeRaceReplayHandler explosion; //0050D210
    NativeRaceReplayHandler trick;     //0050D9E8
    NativeRaceReplayHandler adrenalin; //0050D3A4
};

//Genuine lifecycle bodies, independent of the incomplete ReplayScene0x84.
//All storage/scalars/Tabs are borrowed from their sole process owners. This
//service does not create or publish a replay/physical activation table.
class GameRaceReplayLifecycleServices final {
public:
    GameRaceReplayLifecycleServices(NativeRaceReplayLifecycleState,
        ScoreReplayServices&, GameReplayLuaServices&) noexcept;
    ~GameRaceReplayLifecycleServices();
    void ActivateBindings();
    void DeactivateBindings() noexcept;
    static GameRaceReplayLifecycleServices& Required();

    void Initialize();          //complete00510E04,storage+8tagrows+settings
    void PreparePlayback(const NativeDefaultRaceReplayHandlers&);
    void StartRecording();      //complete0050AFE0
    void StopRecording();       //complete00510D50,including00511FF0
    void ClearStorage();        //complete0050AF98; clears ONLY ordinaryTab
    void RegisterHandler(std::uint32_t, NativeRaceReplayHandler,
        std::uint32_t auxiliary, std::uint8_t smart); //complete0050DC74
    void RegisterDefaultHandlers(const NativeDefaultRaceReplayHandlers&); //0050DB14
    void UnregisterDefaultHandlers(const NativeDefaultRaceReplayHandlers&); //0050DDE4
    static void ValidateDefaultHandlers(const NativeDefaultRaceReplayHandlers&);

    NativeRaceReplayLifecycleState state;
    ScoreReplayServices& replay;
    GameReplayLuaServices& lua;
private:
    void InitializeTagStatistics();
    void ReadConfiguration();
};

void InitializeGameRaceReplay(); //00510E04,cdecl
void StartGameRaceReplayRecording(); //0050AFE0,cdecl
void StopGameRaceReplayRecording(); //00510D50,cdecl
void ClearGameRaceReplayStorage(); //0050AF98,cdecl
void __fastcall RegisterGameRaceReplayHandler(std::uint32_t tag,
    NativeRaceReplayHandler handler, std::uint32_t auxiliary,
    std::uint8_t smart); //0050DC74,ECX/EDX/stack4/stack8,RET8
void __fastcall FinalizeGameRaceReplayWriters(NativeReplayStorage*); //00511FF0,ECX,RET0

static_assert(sizeof(NativeRaceReplayHandlerRecord) == 0x0c);
static_assert(offsetof(NativeRaceReplayHandlerRecord, tag) == 0x04);
static_assert(offsetof(NativeRaceReplayHandlerRecord, auxiliary) == 0x08);

} //namespace lrc::game
