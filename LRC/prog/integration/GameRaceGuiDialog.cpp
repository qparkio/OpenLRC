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

namespace lrc::game {
namespace {
struct RaceDialogFile {
    std::int32_t modified;
    NativeScoreString filename;
};
static_assert(sizeof(RaceDialogFile)==0x14);
gui::WidgetEventFallbackRecord*& root() {
    return raceWidgets.get<gui::WidgetEventFallbackRecord*, 0xc>();
}
lua_State*& script() {return raceWidgets.get<lua_State*, 0x10>();}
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
void ClearGameRaceGuiDialog() { //005376c8, plain RET
    SetGameSceneActivation(raceShop.get<NativeReplaySceneActivation*, 0x2d8>());
    ReleaseGameRaceGuiDialog();
    StopGameAudio(1);
    __asm call lrcFn_00414eac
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
    for(std::int32_t i=0;i<files.count;++i) {
        struct _stat32 info;
        auto& file=files.entries[i];
        file.modified=_stat32(track_storage::Text(file.filename),&info)==0?
            static_cast<std::int32_t>(info.st_mtime):0;
    }
    auto& process=GameProcessGui::Required();
    script()=process.CreateScriptState();
    constexpr const char* guiFile="scripts/luasys/gui.lua"; //0092ad4c
    if(!dagor::script::loadGameLuaFile(process.Lua(),script(),guiFile))
        dagor::script::raiseGameLuaError(process.Lua(),script(),"can't load %s",guiFile);
    gui.PushRoot(script(),root());
    root()->opaque19C[4]=0; //0053894f writes the byte at native+1a0

    //The game-owned registrar and pause/module sequence retain their native
    //bodies. Only raw GUI construction/lifetime crosses this ownership bridge.
    auto* vm=script();
    __asm mov ecx, vm
    __asm call lrcFn_00538a48
    RegisterMultiplayerLua(vm);
    const auto* file=track_storage::Text(raceWidgets.get<NativeScoreString, 0x24>());
    if(!dagor::script::loadGameLuaFile(process.Lua(),vm,file))
        dagor::script::raiseGameLuaError(process.Lua(),vm,"can't load %s",file);
    __asm call lrcFn_004146d4
    raceGameAudio.get<std::uint32_t>()=1;
    LrcLog("[RACE_DIALOG] Opened %s root=%p Lua=%p\n",file,root(),vm);
}
}

extern "C" void __cdecl lrcHost_005376c8() {lrc::game::ClearGameRaceGuiDialog();}
extern "C" void __cdecl lrcHost_00538720() {lrc::game::ReloadGameRaceGuiDialog();}
