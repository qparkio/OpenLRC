#include "GameGuiConsoleComposition.h"
#include "GameProcessGui.h"
#include "GameState.h"
#include "GameFlyScene.h"
#include "gui/WidgetFocus.h"
#include <stdexcept>

namespace lrc::game {
namespace {
gui::WidgetEventFallbackRecord& widget(gui::ConsoleWidgetRecord* value) {
    if(!value)throw std::logic_error("Console widget is not initialized");
    return *reinterpret_cast<gui::WidgetEventFallbackRecord*>(value);
}
gui::ConsoleRendererRecord& nativeRenderer(){return raceDialogs.get<gui::ConsoleRendererRecord, 0x3e8>();}
}
GameGuiConsoleComposition::GameGuiConsoleComposition(GameProcessGui& gui,GameProcessFoundation& foundation,
    GameGuiControlNodeServices& controls,GameProcessGuiDrawing& drawing,gui::GuiRendererLuaRegistry& renderers,
    gui::GuiVisualLuaContext& visuals,std::int32_t& listClass,std::int32_t& timeStep,
    std::int32_t& handlerInput,std::int32_t& editorInput,std::int32_t& rootInput,
    console::ConsoleDisplayState& display,console::ConsoleControlsContext& consoleControls)
    :gui_(gui),foundation_(foundation),controls_(controls),consoleControls_(consoleControls),
     listServices_{controls,drawing,renderers,visuals,listClass},runtime_(controls.Runtime()),
     visibility_{controls.host.names,*controls.nodes.shownClass,controls.host.classes.hidden,
         runtime_.bindings,Hidden,this,VisibilityDispatch},
     startup_{gui.Lua(),gui.Registrars(),controls.nodes.strings,controls.nodes.destruction.objectNames,
         controls.host.names,controls.nodes.handlerNames,listClass,timeStep,handlerInput,editorInput,rootInput,
         controls.host.classes.coordinate,runtime_,{this,Root,ClearRootLifetime,RegisterLua,Find,FindList,IsList,Hub,
             Focus,Dispatch,HideRenderer,CreateShortcut,EnableShortcut,DiagnosticContext,Diagnostic,nullptr,nullptr}},
     events_{controls.host.names,controls.host.classes.coordinate,
         {this,Shortcut,ShowConsole,HideConsole,ConsoleVisible,SlideSpeed,RendererVisible,WidgetVisible,Dispatch}},
     renderer_{this,RemoveShortcut,CloseLua,Append,RemoveFirst,Replace,RendererVisible,ActivateChild,WidgetVisible,
         Focus,SetFocus,Capacity},
     lifecycle_{display,raceConsoleOpacityBits,{},this,TemporaryAllocator},
     owner_({raceDialogs.get<std::uint8_t, 0x3e4>(),nativeRenderer()},startup_,renderer_,events_,visibility_,
         this,SetFocusResult,lifecycle_,foundation.Exits()),previousControls_(consoleControls.renderer) {
    if(&consoleControls.display!=&display)throw std::invalid_argument("Console controls must share the active display");
    listServices_.Activate();
    try {owner_.Activate();consoleControls_.renderer={this,ShowDisplay,HideDisplay,VisibleDisplay};}
    catch(...){listServices_.Deactivate();throw;}
}
GameGuiConsoleComposition::~GameGuiConsoleComposition() {
    consoleControls_.renderer=previousControls_;listServices_.Deactivate();
}
void GameGuiConsoleComposition::Shutdown() {
    if(lifecycle_.display.active==&owner_.target)owner_.Install(nullptr,nullptr);
    else if(nativeRenderer().luaState)gui::ShutdownConsoleRenderer(nativeRenderer(),renderer_);
}
std::int32_t GameGuiConsoleComposition::Hidden(void*,events::EventRecord& e,events::EventHubStorage&) {
    //SetWidgetVisible registers the widget itself as callback object, not this
    //composition. The original005da634 reads the current global GUI providers.
    auto& controls=GameGuiControlNodeServices::Required();
    return gui::FilterHiddenWidgetEvent(e,controls.host.names,controls.host.classes.coordinate);
}
void GameGuiConsoleComposition::VisibilityDispatch(void* p,gui::WidgetVisibilityRecord& r,events::EventRecord& e,void*) {
    static_cast<GameGuiConsoleComposition*>(p)->controls_.Dispatch(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r),e);
}
gui::ConsoleWidgetRecord* GameGuiConsoleComposition::Root(void*) {
    return raceProjection.get<gui::ConsoleWidgetRecord*, 0x24c>();
}
void GameGuiConsoleComposition::ClearRootLifetime(void* p,gui::ConsoleWidgetRecord* root) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);s.controls_.Node(widget(root)).setLuaWrapperOwned(false);
}
void GameGuiConsoleComposition::RegisterLua(void*,lua_State* lua){RegisterGameGuiConsoleListLua(lua);}
gui::ConsoleWidgetRecord* GameGuiConsoleComposition::Find(void* p,gui::ConsoleWidgetRecord* root,std::int32_t id) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);auto* found=s.controls_.Node(widget(root)).findNode(id,true);
    return found?reinterpret_cast<gui::ConsoleWidgetRecord*>(&found->record()):nullptr;
}
gui::ConsoleListRecord* GameGuiConsoleComposition::FindList(void* p,gui::ConsoleWidgetRecord* root,std::int32_t id) {
    return reinterpret_cast<gui::ConsoleListRecord*>(Find(p,root,id));
}
bool GameGuiConsoleComposition::IsList(void* p,gui::ConsoleListRecord* list,std::int32_t type) {
    return static_cast<GameGuiConsoleComposition*>(p)->controls_.Node(
        reinterpret_cast<gui::WidgetEventFallbackRecord&>(*list)).isHandlerClass(type);
}
events::EventHubStorage& GameGuiConsoleComposition::Hub(void*,gui::ConsoleWidgetRecord* w) {
    return reinterpret_cast<events::EventHubStorage&>(widget(w));
}
gui::ConsoleWidgetRecord* GameGuiConsoleComposition::Focus(void* p) {
    return gui::FocusedWidget(static_cast<GameGuiConsoleComposition*>(p)->controls_.host.focus);
}
std::uint32_t GameGuiConsoleComposition::SetFocusResult(void* p,gui::ConsoleWidgetRecord* w) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);gui::SetFocusedWidget(w,s.controls_.host.focus);
    //The host WidgetFocus endpoint has no native incidental EAX result. Expose
    //the resulting real focus identity as an explicit low-byte success value.
    return gui::FocusedWidget(s.controls_.host.focus)==w?1u:0u;
}
void GameGuiConsoleComposition::SetFocus(void* p,gui::ConsoleWidgetRecord* w){SetFocusResult(p,w);}
void GameGuiConsoleComposition::Dispatch(void* p,gui::ConsoleWidgetRecord* w,events::EventRecord& e,gui::ConsoleWidgetRecord* sender) {
    static_cast<GameGuiConsoleComposition*>(p)->controls_.Dispatch(widget(w),e,
        reinterpret_cast<events::EventHandlerNodeRecord*>(sender));
}
void GameGuiConsoleComposition::HideRenderer(void* p,gui::ConsoleRendererRecord&) {
    static_cast<GameGuiConsoleComposition*>(p)->owner_.target.Hide();
}
void* GameGuiConsoleComposition::CreateShortcut(void*,const char* group,const std::int32_t* classes,std::int32_t count) {
    return input::CreateGuiShortcutSet(group,classes,count,GameFlySceneServices::Required().shortcuts);
}
void GameGuiConsoleComposition::EnableShortcut(void*,void* set) {
    input::EnableGuiShortcutSet(static_cast<input::GuiShortcutSet*>(set),GameInputShortcutServices::Required().runtime);
}
void GameGuiConsoleComposition::RemoveShortcut(void*,void* set) {
    if(set)input::RemoveGuiShortcutSet(static_cast<input::GuiShortcutSet*>(set),GameInputShortcutServices::Required().runtime);
}
std::int32_t GameGuiConsoleComposition::Shortcut(void*,const input::InputEvent& e) {
    return input::FindGuiShortcut(e,GameInputShortcutServices::Required().runtime);
}
void GameGuiConsoleComposition::DiagnosticContext(void* p,const char* file,std::int32_t line) {
    static_cast<GameGuiConsoleComposition*>(p)->foundation_.Diagnostics().SetContext(file,line);
}
void GameGuiConsoleComposition::Diagnostic(void* p,const char* format,const char* filename) {
    static_cast<GameGuiConsoleComposition*>(p)->foundation_.Diagnostics().FatalWithShutdown(format,filename);
}
std::uint32_t GameGuiConsoleComposition::ShowConsole(void* p){return console::ShowConsole(static_cast<GameGuiConsoleComposition*>(p)->consoleControls_);}
std::uint32_t GameGuiConsoleComposition::HideConsole(void* p){return console::SaveHistoryAndHideConsole(static_cast<GameGuiConsoleComposition*>(p)->consoleControls_);}
std::uint32_t GameGuiConsoleComposition::ConsoleVisible(void* p){return console::IsConsoleVisible(static_cast<GameGuiConsoleComposition*>(p)->consoleControls_);}
float GameGuiConsoleComposition::SlideSpeed(void* p){return console::ConsoleSlideSpeed(static_cast<GameGuiConsoleComposition*>(p)->consoleControls_);}
std::uint32_t GameGuiConsoleComposition::RendererVisible(void*,gui::ConsoleRendererRecord& r){return gui::IsConsoleRendererVisible(r)?1u:0u;}
void GameGuiConsoleComposition::WidgetVisible(void* p,gui::ConsoleWidgetRecord* w,std::uint32_t value) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);
    //Show uses owner_.target's visibility_ context. Sliding closed must register
    //the same object/callback pair so the next Show actually removes the filter.
    gui::SetWidgetVisible(*reinterpret_cast<gui::WidgetVisibilityRecord*>(w),value,s.visibility_);
}
void GameGuiConsoleComposition::ActivateChild(void* p,gui::ConsoleWidgetRecord* parent,gui::ConsoleWidgetRecord* child) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);s.controls_.Node(widget(parent)).addChild(&s.controls_.Node(widget(child)));
}
void GameGuiConsoleComposition::CloseLua(void* p,void* vm) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);auto& r=nativeRenderer();
    //Native GC owns these derived widgets. The host wrapper intentionally owns
    //only its pointer slot, so delete the actual console subtree explicitly.
    auto* handler=r.handler;
    if(!handler&&Root(p)) {
        //A configuration error may occur after addChild and before the native
        //initializer has looked up its widgets. Recover that same named subtree
        //so a failed install cannot leave a second console in the live window.
        auto*& names=s.controls_.nodes.destruction.objectNames;
        const auto id=names->Acquire("consoleHandler");
        struct Name {foundation::GlobalNameMap*& names;std::int32_t id;
            ~Name(){if(id!=-1)names->Release(id);}} release{names,id};
        auto borrowed=id;
        if(auto* found=s.controls_.Node(widget(Root(p))).findNode(borrowed))
            handler=reinterpret_cast<gui::ConsoleWidgetRecord*>(&found->record());
    }
    if(handler) {
        auto* record=&widget(handler);auto at=s.controls_.nodes.nodes.find(record);
        if(at!=s.controls_.nodes.nodes.end())delete at->second;
    }
    r.root=nullptr;r.handler=nullptr;r.editor=nullptr;r.list=nullptr;r.previousFocus=nullptr;r.shortcut=nullptr;
    s.gui_.CloseScriptState(static_cast<lua_State*>(vm));
}
void GameGuiConsoleComposition::Append(void*,gui::ConsoleListRecord* list,const char* text){ResolveGameGuiConsoleList(list).Append(text);}
void GameGuiConsoleComposition::RemoveFirst(void*,gui::ConsoleListRecord* list){ResolveGameGuiConsoleList(list).RemoveFirst();}
void GameGuiConsoleComposition::Replace(void*,gui::ConsoleListRecord* list,console::ConsoleStringArray& lines){ResolveGameGuiConsoleList(list).Replace(lines);}
std::uint32_t GameGuiConsoleComposition::Capacity(void* p,foundation::ContainerAllocator& allocator,void* block,std::uint32_t bytes) {
    auto* native=static_cast<GameGuiConsoleComposition*>(p)->foundation_.Bridge().NativeAllocatorForBackend(allocator);
    return native->methods->hasCapacity(native,block,bytes);
}
foundation::ContainerAllocator& GameGuiConsoleComposition::TemporaryAllocator(void* p) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);auto& f=s.foundation_.Bridge();
    return f.CapturedAllocator(f.RequiredDefaultAllocator());
}
void GameGuiConsoleComposition::RequireDisplay(console::ConsoleDisplayTarget* display) {
    if(display!=&owner_.target)throw std::logic_error("Foreign console display has no visibility owner");
}
std::uint32_t GameGuiConsoleComposition::ShowDisplay(void* p,console::ConsoleDisplayTarget* d) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);s.RequireDisplay(d);return s.owner_.target.Show();
}
std::uint32_t GameGuiConsoleComposition::HideDisplay(void* p,console::ConsoleDisplayTarget* d) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);s.RequireDisplay(d);return s.owner_.target.Hide();
}
std::uint32_t GameGuiConsoleComposition::VisibleDisplay(void* p,console::ConsoleDisplayTarget* d) {
    auto& s=*static_cast<GameGuiConsoleComposition*>(p);s.RequireDisplay(d);return s.owner_.target.IsVisible();
}
}
