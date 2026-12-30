#include "GameRaceGuiDialog.h"
#include "GameState.h"
#include "GameProcessGui.h"
#include "GameCurrentScene.h"
#include "GameAudioScene.h"
#include "LrcLog.h"
#include "game/GameTrackStorage.h"
#include "game/LadaGameMode.h"
#include "gui/GameMenuGuiServices.h"
#include "gui/GameMenuRegistrars.h"
#include "../lifted/Lifted_race.h"
#include <sys/stat.h>

#include "GameDeferredActions.h"
#include "GameHudState.h"
#include "GameMenuVisualLifetime.h"
#include "GameRaceReplayLifecycle.h"
#include "GameUserPreferencesLua.h"
#include "game/GameModeRoutines.h"
#include "game/GamePlayer.h"
#include "game/GamePlayerActors.h"
#include "game/PlayerTab.h"
#include "game/ScoreGameplayNative.h"
#include "game/scoreholder.h"
#include "game/scoremods.h"
#include "ScriptSys/LuaMathValues.h"
#include "ScriptSys/ScriptRuntime.h"

namespace lrc::game {
namespace {
// Menu changes run after the Lua callback has returned. Closing the dialog
// immediately would also destroy the VM that is still running the callback.
void cancelCurrentRace() {
    ClearGameRaceGuiDialog();
    auto* player = lrc_score_players::getLocalPlayer();
    player->liveCar->scorePaused = 1;
    player->cancelledRace = 1;
}
void restartCurrentRace() {
    ClearGameRaceGuiDialog();
    SelectGameHudVehicle(nullptr);
    ClearGameMenu();
    auto* mode = racePlayers.get<NativeLadaGameMode*, 0x1c0>();
    mode->methods->transition(mode, 1);
}
void registerSoundOptions(lua_State* vm) {
    RegisterUserPreferencesObject(vm, "prefs");
}
// Both paths and initializers have static lifetime. The deferred action
// needs no heap-allocated copy of either filename.
void openSoundOptions() {
    ClearGameRaceGuiDialog();
    OpenGameMenuVisual("resources/gui/scripts/race/SetupSound.gui",
        reinterpret_cast<void (*)()>(&registerSoundOptions));
}
void openControlOptions() {
    ClearGameRaceGuiDialog();
    OpenGameMenuVisual("resources/gui/scripts/race/SetupCtrl.gui", nullptr);
}
int playerGuiColor(lua_State* vm) {
    int index = -1;
    if (!lua_isnoneornil(vm, 1)) {
        index = static_cast<int>(lua_tonumber(vm, 1) - 1.0);
    } else if (const auto* local = lrc_score_players::getLocalPlayer()) {
        index = local->characterIndex;
    }
    std::uint32_t color;
    PilotGuiColor(&color, index);
    dagor::script::pushColor(vm, color);
    return 1;
}
int soundAvailable(lua_State* vm) {
    lua_pushboolean(vm, raceAudioSystem.get<NativeAudioSystem*, 0xc>() != nullptr);
    return 1;
}
void registerRaceDialog(lua_State* vm) {
    using namespace dagor::script;
    RegisterUserPreferencesObject(vm, "user_prefs");
    lua_pushliteral(vm, "gui_color");
    std::uint32_t color;
    PilotGuiColor(&color, lrc_score_players::getLocalPlayer()->characterIndex);
    pushColor(vm, color);
    lua_settable(vm, LUA_GLOBALSINDEX);
    ensureGlobalTable(vm, "GameGui", false);
    const struct { const char* name; lua_CFunction callback; } entries[] = {
        {"quitDlg", QueueLuaAction<ClearGameRaceGuiDialog>},
        {"quitRace", QueueLuaAction<cancelCurrentRace>},
        {"getPlayerGUIColor", playerGuiColor},
        // The playlist action also closes the dialog. Its second call
        // (00453994) was a plain return.
        {"showPlaylist", QueueLuaAction<ClearGameRaceGuiDialog>},
        {"setupControls", QueueLuaAction<openControlOptions>},
        {"setupSound", QueueLuaAction<openSoundOptions>},
        {"replayRace", RestartRaceFromLua},
        {"isSoundOn", soundAvailable}
    };
    for (const auto& entry : entries)
        registerTableFunction(vm, "GameGui", entry.name, entry.callback);
}
} // namespace

int RestartRaceFromLua(lua_State* vm) {
    StopGameRaceReplayRecording();
    for (int i = 0; i < lrc_score_players::getActivePlayerCount(); ++i)
        lrc_score_players::getActivePlayer(i)->score->cancelSession();
    SetGameSceneActivation(nullptr);
    return QueueLuaAction<restartCurrentRace>(vm);
}
} // namespace lrc::game

namespace lrc::game {
namespace {
struct RaceDialogFile {
    std::int32_t modified;
    NativeScoreString filename;
};
static_assert(sizeof(RaceDialogFile)==0x14);
void updateDialogTimestamp(RaceDialogFile& file) {
    struct _stat32 info;
    file.modified = _stat32(track_storage::Text(file.filename), &info) == 0 ?
        static_cast<std::int32_t>(info.st_mtime) : 0;
}
gui::WidgetEventFallbackRecord*& root() {
    return raceWidgets.get<gui::WidgetEventFallbackRecord*, 0xc>();
}
lua_State*& script() {return raceWidgets.get<lua_State*, 0x10>();}
}

void InitializeGameRaceDialogFiles() {
    auto& files = raceWidgets.get<ScoreNativeTable<RaceDialogFile>, 0x14>();
    files.initialize(lrc_score_host::defaultAllocator);
    track_storage::Initialize(raceWidgets.get<NativeScoreString, 0x24>(), true);
}

static void clearDialogFiles() {
    auto& files = raceWidgets.get<ScoreNativeTable<RaceDialogFile>, 0x14>();
    for (int i = 0; i < files.count; ++i) track_storage::Release(files.entries[i].filename);
    files.release();
}

void ReleaseGameRaceGuiDialog() {
    if(root()) {
        GameMenuGuiServices::Required().DeleteRoot(*root());
        root()=nullptr;
    }
    if(script()) {
        GameProcessGui::Required().CloseScriptState(script());
        script()=nullptr;
    }
}
void ShutdownGameRaceGuiDialog() {
    ReleaseGameRaceGuiDialog();
    clearDialogFiles();
    auto& name = raceWidgets.get<NativeScoreString, 0x24>();
    track_storage::Release(name);
    name = {};
}
void ClearGameRaceGuiDialog() { //005376c8, plain RET
    SetGameSceneActivation(raceShop.get<NativeReplaySceneActivation*, 0x2d8>());
    ReleaseGameRaceGuiDialog();
    StopGameAudio(1);
    RefreshGamePauseFrame();
    raceGameAudio.get<std::uint32_t>()=0;
    LrcLog("[RACE_DIALOG] Previous scene restored; dialog released; unpaused\n");
}
void ReloadGameRaceGuiDialog() { //00538720, plain RET
    ClearGameRaceGuiDialog();
    auto& gui=GameMenuGuiServices::Required();
    root()=gui.CreateRoot(); //005da4d0(0,0,5), full1ac native record + semantic owner
    root()->geometry.width.parentWidthPercent=100.f;
    root()->geometry.height.parentHeightPercent=100.f;
    gui.AttachRoot(*root()); //main root's native+28 operation, canonical hierarchy

    auto& files=raceWidgets.get<ScoreNativeTable<RaceDialogFile>, 0x14>();
    for (int i = 0; i < files.count; ++i) updateDialogTimestamp(files.entries[i]);
    auto& process=GameProcessGui::Required();
    script()=process.CreateScriptState();
    const char* guiFile = raceGuiScript;
    if(!dagor::script::loadGameLuaFile(process.Lua(),script(),guiFile))
        dagor::script::raiseGameLuaError(process.Lua(),script(),"can't load %s",guiFile);
    gui.PushRoot(script(),root());
    root()->opaque19C[4]=0; //0053894f writes the byte at native+1a0

    auto* vm=script();
    registerRaceDialog(vm);
    RegisterMultiplayerLua(vm);
    const auto* file=track_storage::Text(raceWidgets.get<NativeScoreString, 0x24>());
    if(!dagor::script::loadGameLuaFile(process.Lua(),vm,file))
        dagor::script::raiseGameLuaError(process.Lua(),vm,"can't load %s",file);
    PauseGameScene();
    raceGameAudio.get<std::uint32_t>()=1;
    LrcLog("[RACE_DIALOG] Opened %s root=%p Lua=%p\n",file,root(),vm);
}

void OpenGameRaceGuiDialog(const char* filename) {
    raceShop.get<NativeReplaySceneActivation*, 0x2d8>() = GameCurrentScene();
    clearDialogFiles();
    auto& files = raceWidgets.get<ScoreNativeTable<RaceDialogFile>, 0x14>();
    auto& dialog = raceWidgets.get<NativeScoreString, 0x24>();
    lrc_score_host::assignString(&dialog, filename);
    auto watch = [&](const char* path) {
        const int index = files.append({});
        if (index < 0) throw std::bad_alloc();
        auto& file = files.entries[index];
        track_storage::Initialize(file.filename, true);
        lrc_score_host::assignString(&file.filename, path);
        updateDialogTimestamp(file);
    };
    watch(raceGuiScript);
    watch(track_storage::Text(dialog));
    ReloadGameRaceGuiDialog();
    SetGameSceneActivation(nullptr);
}
}

extern "C" void __cdecl lrcHost_005376c8() {lrc::game::ClearGameRaceGuiDialog();}
extern "C" void __cdecl lrcHost_00538720() {lrc::game::ReloadGameRaceGuiDialog();}
