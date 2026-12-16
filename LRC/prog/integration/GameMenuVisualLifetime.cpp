#include "GameMenuVisualLifetime.h"
#include "GameDeferredActions.h"
#include "GameAudioScene.h"
#include "GameState.h"
#include "GameProcessGui.h"
#include "GameCurrentScene.h"
#include "game/LadaGameMode.h"
#include "game/PlayerTab.h"
#include "game/GamePlayer.h"
#include "game/GameTrackStorage.h"
#include "gui/GameMenuGuiServices.h"
#include "ScriptSys/LuaMathValues.h"
#include "../lifted/Lifted_race.h"
#include "ScriptSys/ScriptRuntime.h"
#include "LrcLog.h"
#include <sys/stat.h>
#include <stdexcept>

namespace lrc::game {
namespace {
GameMenuVisualLifetimeServices* activeVisualLifetime = nullptr;
ScoreNativeTable<NativeMenuFile>& files() {
    return raceInput.get<ScoreNativeTable<NativeMenuFile>, 0x64>();
}
void releaseVisual() {
    auto& state=GameMenuVisualLifetimeServices::Required().state;
    if(state.object) {
        auto* root=reinterpret_cast<gui::WidgetEventFallbackRecord*>(state.object);
        GameMenuGuiServices::Required().DeleteRoot(*root);
        state.object=nullptr;
    }
    if(state.lua) {
        GameProcessGui::Required().CloseScriptState(state.lua);
        state.lua=nullptr;
    }
}
void closeVisual() { //00518018 and immediate portion of005180fc
    auto& state = GameMenuVisualLifetimeServices::Required().state;
    if (!state.lua) return;
    if (state.returnScene) SetGameSceneActivation(state.returnScene); //006d237c
    releaseVisual();
    if (state.audioEnabled) StopGameAudio(1); //00414c90
}
void __fastcall executeClose(NativeDeferredAction*, void*) { closeVisual(); } //00518018
const NativeDeferredActionMethods& closeMethods() {
    static const NativeDeferredActionMethods methods{
        GameDeferredActionBaseMethods().destroy, //00521c6c
        reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&executeClose)}; //009d3aa8
    return methods;
}
int closeScript(lua_State*) {StopGameMenuVisual(0);return 0;} //0051807c
void appendFile(const char* name) {
    auto& table=files();
    NativeMenuFile entry{};
    track_storage::Initialize(entry.filename,true);
    lrc_score_host::assignString(&entry.filename,name);
    struct _stat32 info;
    entry.modified=_stat32(track_storage::Text(entry.filename),&info)==0?
        static_cast<std::int32_t>(info.st_mtime):0;
    if(lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
        &table.capacity,&table.count,table.allocator,table.count,1,sizeof(entry),&entry,8)<0)
        track_storage::Release(entry.filename);
}
}
GameMenuVisualLifetimeServices::~GameMenuVisualLifetimeServices() { Deactivate(); }
void GameMenuVisualLifetimeServices::Activate() {
    if (activeVisualLifetime && activeVisualLifetime != this)
        throw std::logic_error("Visual-menu lifetime is already composed");
    activeVisualLifetime = this;
}
void GameMenuVisualLifetimeServices::Deactivate() noexcept {
    if (activeVisualLifetime == this) activeVisualLifetime = nullptr;
}
GameMenuVisualLifetimeServices& GameMenuVisualLifetimeServices::Required() {
    if (!activeVisualLifetime) throw std::logic_error("Visual-menu lifetime is not composed");
    return *activeVisualLifetime;
}
void StopGameMenuVisual(std::uint8_t immediate) { //005180fc; native argument is CL
    if (immediate) { closeVisual(); return; }
    //The original requests four temporary bytes, installs two method pointers
    //through the table, and enqueues even a null allocation result.
    auto* action = CreateSimpleDeferredAction(closeMethods());
    GameDeferredActionServices::Required().Enqueue(action); //0068ea70
}
void InitializeGameMenuVisualFiles() {
    files().initialize(GameFoundationBridge::Required().RequiredDefaultAllocator());
    raceInput.get<std::uint32_t, 0x74>()=0;
    raceInput.get<std::uint32_t, 0x78>()=1;
}
void ReleaseGameMenuVisualResources() {
    releaseVisual();
    auto& table=files();
    for(std::int32_t i=0;i<table.count;++i)track_storage::Release(table.entries[i].filename);
    table.release();
}
void OpenGameMenuVisual(const char* filename,void (*initializer)()) { //005181e8, ECX/EDX
    auto& state=GameMenuVisualLifetimeServices::Required().state;
    state.audioEnabled=raceGameAudio.get<std::uint32_t>()==0;
    if(state.audioEnabled) {__asm call lrcFn_004146d4}
    appendFile("scripts/luasys/gui.lua");
    appendFile(filename);
    state.returnScene=GameCurrentScene();
    SetGameSceneActivation(nullptr);
    auto& gui=GameMenuGuiServices::Required();
    auto* root=gui.CreateRoot();
    state.object=reinterpret_cast<NativeMenuVisualObject*>(root);
    root->geometry.width.parentWidthPercent=100.f;
    root->geometry.height.parentHeightPercent=100.f;
    gui.AttachRoot(*root);
    auto& process=GameProcessGui::Required();
    state.lua=process.CreateScriptState();
    auto* vm=state.lua;
    if(initializer) {
        //Original registrars use ECX. A restored cdecl registrar instead
        //reads the same VM from the stack; both have plain RET here.
        __asm push vm
        __asm mov ecx, vm
        __asm call initializer
        __asm add esp, 4
    }
    lua_pushliteral(vm,"gui_color");
    std::uint32_t color;
    PilotGuiColor(&color,lrc_score_players::getLocalPlayer()->characterIndex);
    dagor::script::pushColor(vm,color);
    lua_settable(vm,LUA_GLOBALSINDEX);
    dagor::script::registerGlobal(vm,"closeScript",closeScript);
    constexpr const char* guiFile="scripts/luasys/gui.lua";
    if(!dagor::script::loadGameLuaFile(process.Lua(),vm,guiFile))
        dagor::script::raiseGameLuaError(process.Lua(),vm,"can't load %s",guiFile);
    gui.PushRoot(vm,root);
    root->opaque19C[4]=0;
    if(!dagor::script::loadGameLuaFile(process.Lua(),vm,filename))
        dagor::script::raiseGameLuaError(process.Lua(),vm,"can't load %s",filename);
    LrcLog("[SCRIPT_DIALOG] Opened %s root=%p Lua=%p\n",filename,root,vm);
}
}
extern "C" void __fastcall lrcHost_005181e8(const char* filename,void (*initializer)()) {
    lrc::game::OpenGameMenuVisual(filename,initializer);
}
