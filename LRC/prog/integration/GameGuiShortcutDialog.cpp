#include "GameGuiShortcutDialog.h"
#include "GameGuiSimpleFontInput.h"
#include "GameProcessGui.h"
#include "GameState.h"
#include "GameCurrentScene.h"
#include "GameDeferredActions.h"
#include "gui/GameMenuGuiServices.h"
#include "game/GameTrackStorage.h"
#include "game/LadaGameMode.h"
#include "gui/WidgetHierarchy.h"
#include "ScriptSys/ScriptRuntime.h"
#include <sys/stat.h>
#include <stdexcept>
#include <new>
#include <string>

namespace dagor::script {
void raiseGameLuaError(GameLuaRuntime&,lua_State*,const char*,const char*);
}
namespace lrc::game {
namespace {
GameGuiShortcutDialogServices* activeDialog;
const char empty[]=""; //009bc520
const char guiScript[]="scripts/luasys/gui.lua"; //0092aec8
const char dialogScript[]="gui\\shortcutdlg.gui"; //009e4e84,20bytes includingNUL
const char* text(const NativeScoreString& value) noexcept {
    return value.characters&&value.count>0?value.characters:empty;
}
std::int32_t modified(const char* file) { //native signed32 _stat time domain
    struct _stat32 info;
    return _stat32(file,&info)==0?static_cast<std::int32_t>(info.st_mtime):0;
}
std::int32_t appendFile(ScoreNativeTable<NativeGameGuiShortcutFile>& table) {
    auto at=table.count;
    const auto required=at+1;
    if(table.capacity>=required)table.count=required;
    else {
        const auto requested=required>table.capacity+8?required:table.capacity+8;
        auto* memory=table.allocator;
        auto* previous=table.entries;
        const auto fits=memory->methods->hasCapacity(memory,previous,requested*0x14);
        const auto bytes=memory->methods->blockSize(memory,previous); //even false
        if(fits) {
            at=table.count;
            table.capacity=bytes/0x14;
            //005c8793..87b8 publishes zero-extended AL, not the old pointer.
            table.entries=reinterpret_cast<NativeGameGuiShortcutFile*>(std::uintptr_t(fits));
            table.count=at+1;
        } else at=lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity,&table.count,table.allocator,table.count,1,0x14,nullptr,8);
    }
    if(at>=0) {
        auto* entry=table.entries+at;
        if(entry) {
            track_storage::Initialize(entry->filename,true);
            try {
                lrc_score_host::assignString(&entry->filename,nullptr);
                entry->modified=modified(text(entry->filename)); //stat empty before assignment
            } catch(...) {track_storage::Release(entry->filename);throw;}
        }
    }
    return at;
}
void __fastcall executeQuit(NativeDeferredAction*,void*) {ClearGameGuiShortcutDialog();} //005c940c
const NativeDeferredActionMethods& quitMethods() {
    static const NativeDeferredActionMethods methods{GameDeferredActionBaseMethods().destroy,
        reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&executeQuit)}; //009e4e60
    return methods;
}
void releaseHotkeyExit(void* value) {static_cast<GameGuiShortcutDialogServices*>(value)->ReleaseHotkeyFilename();}
void releaseScriptExit(void* value) {static_cast<GameGuiShortcutDialogServices*>(value)->ReleaseScript();}
void releaseFilesExit(void* value) {static_cast<GameGuiShortcutDialogServices*>(value)->ReleaseFiles();}
}
GameGuiShortcutDialogServices::GameGuiShortcutDialogServices(GameGuiShortcutDialogState state,
    GameGuiHotkeyServices& hotkeys,GameFoundationBridge& foundation,
    foundation::LifecycleExitRegistration exits):state(state),hotkeys(hotkeys),foundation(foundation),exits_(exits) {}
GameGuiShortcutDialogServices::~GameGuiShortcutDialogServices(){Deactivate();}
void GameGuiShortcutDialogServices::Activate() {
    if(activeDialog&&activeDialog!=this)throw std::logic_error("GUI shortcut dialog is already composed");
    if(!exits_.add||&hotkeys!=&GameGuiHotkeyServices::Required())
        throw std::logic_error("GUI shortcut dialog requires the canonical hotkey filename and CRT exits");
    activeDialog=this;
}
void GameGuiShortcutDialogServices::Deactivate() noexcept {if(activeDialog==this)activeDialog=nullptr;}
GameGuiShortcutDialogServices& GameGuiShortcutDialogServices::Required() {
    if(!activeDialog)throw std::logic_error("GUI shortcut dialog is not composed");return *activeDialog;
}
void GameGuiShortcutDialogServices::InitializeGlobals() { //005c8f08
    state.metadata[0]=0;state.metadata[1]=1;
    for(std::uint32_t i=0;i<25;++i)state.metadata[i+2]=100+i;
    hotkeys.filename={0,0,nullptr,foundation.StringAllocator()}; //direct009b6a34
    try {lrc_score_host::assignString(&hotkeys.filename,"hotkey.blk");}
    catch(...) {track_storage::Release(hotkeys.filename);throw;}
    exits_.add(exits_.context,releaseHotkeyExit,this); //005c9200
    state.script={0,0,nullptr,foundation.RequiredStringAllocator()};
    if(!state.script.allocator)state.script.allocator=foundation.RequiredStringAllocator();
    exits_.add(exits_.context,releaseScriptExit,this); //005c9260
    state.files.initialize(foundation.RequiredDefaultAllocator());
    exits_.add(exits_.context,releaseFilesExit,this); //005c92c0
    //Neither the VM/root/saved scene nor stopped byte is initialized here.
}
void GameGuiShortcutDialogServices::ReleaseHotkeyFilename(){track_storage::Release(hotkeys.filename);}
void GameGuiShortcutDialogServices::ReleaseScript(){track_storage::Release(state.script);}
void GameGuiShortcutDialogServices::ReleaseFiles() {
    for(std::int32_t i=0;i<state.files.count;++i)track_storage::Release(state.files.entries[i].filename);
    if(state.files.entries)state.files.allocator->methods->release(state.files.allocator,state.files.entries);
}
void GameGuiShortcutDialogServices::ClearScriptError() {
    auto* previous=errorRoot_;errorRoot_=nullptr;
    if(previous)GameMenuGuiServices::Required().DeleteRoot(*previous);
}
void GameGuiShortcutDialogServices::ShowScriptError(const char* message) {
    if(!state.lua||!state.root)throw std::logic_error("Shortcut error has no live modal owner");
    const std::string ownedMessage=message?message:"";
    ClearScriptError();
    errorRoot_=GameMenuGuiServices::Required().CreateScriptErrorRoot(ownedMessage.c_str(),state.root);
    //Loading may throw before Install reaches its final GUI-only selection.
    //The actual modal remains live so CloseButton/the normal toggle can close it.
    SetGameSceneActivation(nullptr);
    raceProjection.get<std::uint8_t, 0x328>()=1;
}
bool ReportGameGuiShortcutDialogError(lua_State* vm,const char* message) {
    if(!activeDialog||!vm||activeDialog->state.lua!=vm||!activeDialog->state.root)return false;
    activeDialog->ShowScriptError(message);return true;
}
void __fastcall AddGameGuiShortcutFile(ScoreNativeTable<NativeGameGuiShortcutFile>* table,
    void*,const char* filename) { //005c8720,append failure still reaches selected record
    const auto at=appendFile(*table);
    auto& entry=table->entries[at];
    lrc_score_host::assignString(&entry.filename,filename);
    entry.modified=modified(text(entry.filename));
}
void ClearGameGuiShortcutDialog() { //005c86d8
    auto& owner=GameGuiShortcutDialogServices::Required();auto& state=owner.state;
    SetGameSceneActivation(state.previousScene);
    owner.ClearScriptError();
    if(state.root) {
        GameMenuGuiServices::Required().DeleteRoot(*state.root);
        state.root=nullptr;
    }
    if(state.lua) {
        GameProcessGui::Required().CloseScriptState(state.lua);
        state.lua=nullptr;
    }
    state.stopped=1;
    //The process receiver also closes this dialog through its UI/deferred action.
    //Keep its canonical shortcut toggle synchronized for the next open.
    raceProjection.get<std::uint8_t, 0x328>()=0;
}
void ReloadGameGuiShortcutDialog() { //005c8aac
    auto& owner=GameGuiShortcutDialogServices::Required();
    auto& state=owner.state;
    ClearGameGuiShortcutDialog();
    try {
    auto& guiOwner=GameMenuGuiServices::Required();
    state.root=guiOwner.CreateRoot(); //current default allocator,005da4d0(0,0,5)
    if(!state.root)throw std::bad_alloc();
    state.root->geometry.width.parentWidthPercent=100.f; //+c0,also after OOM
    state.root->geometry.height.parentHeightPercent=100.f; //+ec
    //006fa724 returns009a21c8; use the same raw window publication as SimpleFont.
    auto* window=raceProjection.get<gui::GuiWindowContainerRecord*, 0x248>();
    if(!window||!window->root)throw std::logic_error("Shortcut dialog requires the canonical GUI window");
    gui::AppendWidgetChild(*reinterpret_cast<gui::WidgetHierarchyRecord*>(window->root),
        reinterpret_cast<gui::WidgetHierarchyRecord*>(state.root),guiOwner.nodes.hierarchy);
    for(std::int32_t i=0;i<state.files.count;++i) {
        auto* entry=state.files.entries+i; //capture before stat,then write captured record
        entry->modified=modified(text(entry->filename));
    }
    auto& script=GameMenuServices::Required();
    //The process attachment binds the same widget/property/event contexts before registrars run.
    state.lua=GameProcessGui::Required().CreateScriptState();
    if(!dagor::script::loadGameLuaFile(script.lua,state.lua,guiScript))
        dagor::script::raiseGameLuaError(script.lua,state.lua,"can't load %s",guiScript);
    guiOwner.PushRoot(state.lua,state.root); //explicit existing GuiNode userdata owner
    RegisterGameGuiShortcutDialogLua(state.lua);
    if(!dagor::script::loadGameLuaFile(script.lua,state.lua,text(state.script)))
        dagor::script::raiseGameLuaError(script.lua,state.lua,"can't load %s",text(state.script));
    } catch(const LuaException& exception) {
        //A load/parse error still owns its live VM and stack diagnostic. The
        //loop reporter must see that owner before Close/reopen releases it.
        if(state.lua&&state.lua==exception.state)throw;
        ClearGameGuiShortcutDialog();throw;
    } catch(...) {ClearGameGuiShortcutDialog();throw;}
}
void __fastcall InstallGameGuiShortcutDialog(const char* filename) { //005c7da0
    auto& owner=GameGuiShortcutDialogServices::Required();auto& state=owner.state;
    if(state.lua)ClearGameGuiShortcutDialog();
    state.previousScene=GameCurrentScene();
    owner.ReleaseFiles();
    state.files.entries=nullptr;state.files.count=state.files.capacity=0;
    lrc_score_host::assignString(&state.script,filename);
    AddGameGuiShortcutFile(&state.files,nullptr,guiScript);
    AddGameGuiShortcutFile(&state.files,nullptr,dialogScript);
    AddGameGuiShortcutFile(&state.files,nullptr,text(state.script));
    ReloadGameGuiShortcutDialog();
    SetGameSceneActivation(nullptr); //005c83f6 XOR ECX,ECX; native GUI-only scene
}
void RegisterGameGuiShortcutDialogLua(lua_State* state) { //005c8dc4
    dagor::script::ensureGlobalTable(state,"ShortcutDlg",false);
    dagor::script::registerTableFunction(state,"ShortcutDlg","quitDlg",GameGuiShortcutDialogQuit);
    dagor::script::registerTableFunction(state,"ShortcutDlg","hotkeyBlkName",GameGuiShortcutDialogHotkeyFilename);
}
int GameGuiShortcutDialogHotkeyFilename(lua_State* state) { //005c7d68
    const auto& filename=GameGuiShortcutDialogServices::Required().hotkeys.filename;
    //The null-pointer path still uses count-1 if count is positive.
    lua_pushlstring(state,filename.characters&&filename.count>0?filename.characters:empty,
        filename.count>0?filename.count-1:0);
    return 1;
}
int GameGuiShortcutDialogQuit(lua_State*) { //005c938c
    auto* action=CreateSimpleDeferredAction(quitMethods());
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
void StopGameGuiShortcutDialog() { //005c8e04,ECX is current VM but callback ignores it
    (void)GameGuiShortcutDialogQuit(GameGuiShortcutDialogServices::Required().state.lua);
}
}
