#include "GameGuiConsole.h"
#include "GameProcessGui.h"
#include "GameGuiControlNodes.h"
#include <cstring>
#include <stdexcept>

namespace {
lrc::game::GameGuiConsoleServices* activeConsole = nullptr;
}
namespace lrc::game {
// Every original secondary-display slot009e58ec..009e5918 has a typed
// endpoint. Only slot+24 is an authentic native no-op. The actual record's
// rendererVirtualTable remains009e58ec; no PE token is executed as host code.
struct NativeGameConsoleViewBindings {
    static GameGuiConsoleServices& Self(NativeGameConsoleView* view) {
        if(!view||!view->owner||&view->owner->runtimeView_!=view)
            throw std::invalid_argument("Foreign native console view");
        return *view->owner;
    }
    static NativeGameConsoleView* __fastcall Destroy(NativeGameConsoleView* view,void*,std::uint32_t flags) {
        auto& owner=Self(view);
        //The original singleton's storage is static. Deleting it with bit0 is
        //outside its valid lifetime contract; never free a host adapter prefix.
        if(flags&1u)throw std::logic_error("Cannot delete process console singleton storage");
        owner.DestroyClassReference();return view;
    }
    static void __fastcall Initialize(NativeGameConsoleView* view,void*,const char* file){Self(view).InitializeAttached(file);}
    static void __fastcall Shutdown(NativeGameConsoleView* view,void*) {
        auto& s=Self(view);gui::ShutdownConsoleRenderer(s.state.renderer,s.renderer);
    }
    static void __fastcall Append(NativeGameConsoleView* view,void*,const char* text){Self(view).target.AppendText(text);}
    static std::uint32_t __fastcall Show(NativeGameConsoleView* view,void*){return Self(view).target.Show();}
    static std::uint32_t __fastcall Hide(NativeGameConsoleView* view,void*){return Self(view).target.Hide();}
    static std::uint32_t __fastcall Visible(NativeGameConsoleView* view,void*){return Self(view).target.IsVisible();}
    static float __fastcall Height(NativeGameConsoleView* view,void*){return gui::ConsoleRendererHeight(Self(view).state.renderer);}
    static void __fastcall SetHeight(NativeGameConsoleView* view,void*,float value) {
        auto& s=Self(view);gui::SetConsoleRendererHeight(s.state.renderer,value,s.eventContext);
    }
    static void __fastcall Unused24(NativeGameConsoleView*,void*,std::uint32_t) {} //004010c4
    static void __fastcall Export(NativeGameConsoleView* view,void*,console::ConsoleStringArray* out) {
        auto& s=Self(view);gui::ExportConsoleRendererLines(s.state.renderer,*out,s.renderer);
    }
    static void __fastcall Import(NativeGameConsoleView* view,void*,console::ConsoleStringArray* in) {
        auto& s=Self(view);gui::ImportConsoleRendererLines(s.state.renderer,*in,s.renderer);
    }
    static const NativeGameConsoleViewMethods& Methods() {
        static const NativeGameConsoleViewMethods methods{
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::destroy)>(Destroy),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::initialize)>(Initialize),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::shutdown)>(Shutdown),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::append)>(Append),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::show)>(Show),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::hide)>(Hide),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::visible)>(Visible),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::height)>(Height),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::setHeight)>(SetHeight),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::unused24)>(Unused24),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::exportLines)>(Export),
            reinterpret_cast<decltype(NativeGameConsoleViewMethods::importLines)>(Import)};
        return methods;
    }
};
GameGuiConsoleServices::GameGuiConsoleServices(NativeGameGuiConsoleState value,
    gui::ConsoleStartupContext& startup,gui::ConsoleRendererBindings renderer,
    gui::ConsoleEventContext& eventContext,gui::WidgetVisibilityContext& visibility,
    void* focusContext,std::uint32_t (*focusResult)(void*,gui::ConsoleWidgetRecord*),
    console::ConsoleLifecycleContext& lifecycle,foundation::LifecycleExitRegistration exits)
    : state(value),startup(startup),renderer(renderer),eventContext(eventContext),lifecycle(lifecycle),
      target(state.renderer,renderer,visibility,focusContext,focusResult),exits_(exits),
      previousRenderer_(lifecycle.renderer),previousSlide_(startup.bindings.slideHandler),
      previousInput_(startup.bindings.forwardHandler) {
    if (!exits_.add || !focusResult)
        throw std::invalid_argument("Game console lifetime/focus owner is not supplied");
    runtimeView_={&NativeGameConsoleViewBindings::Methods(),this};
}
GameGuiConsoleServices::~GameGuiConsoleServices() { Deactivate(); }
void GameGuiConsoleServices::Activate() {
    if (activeConsole && activeConsole != this)
        throw std::logic_error("Game GUI console owner already active");
    activeConsole = this;
    if (routes_) return;
    previousRenderer_ = lifecycle.renderer;
    previousSlide_ = startup.bindings.slideHandler;
    previousInput_ = startup.bindings.forwardHandler;
    lifecycle.renderer = {this,InitializeDisplay,ShutdownDisplay,ApplyHeight,ExportLines,ImportLines};
    startup.bindings.slideHandler = Slide; //005cc580
    startup.bindings.forwardHandler = Input; //005cc094→primary+04(005cc498)
    routes_ = true;
}
void GameGuiConsoleServices::Deactivate() noexcept {
    if (activeConsole != this) return;
    if (routes_) {
        lifecycle.renderer = previousRenderer_;
        startup.bindings.slideHandler = previousSlide_;
        startup.bindings.forwardHandler = previousInput_;
        routes_ = false;
    }
    activeConsole = nullptr;
}
GameGuiConsoleServices& GameGuiConsoleServices::Required() {
    if (!activeConsole) throw std::logic_error("Game GUI console owner is not active");
    return *activeConsole;
}
NativeGameConsoleDisplay* GameGuiConsoleServices::Get() {
    if (!(state.initialization & 1u)) {
        state.initialization = static_cast<std::uint8_t>(state.initialization | 1u);
        gui::ConstructConsoleRenderer(state.renderer); //005cc70c, leaves+04/+28/+30 untouched
        exits_.add(exits_.context,Exit,this); //native registers005cc080 after the ctor
    }
    return reinterpret_cast<NativeGameConsoleDisplay*>(
        reinterpret_cast<std::uint8_t*>(&state.renderer) + 8);
}
NativeGameConsoleView* GameGuiConsoleServices::RuntimeDisplay(console::ConsoleDisplayTarget* active) {
    if(!active)return nullptr;
    if(active!=&target)throw std::invalid_argument("Foreign console display has no native ABI view");
    return &runtimeView_;
}
void GameGuiConsoleServices::Install(NativeGameConsoleDisplay* display,const char* filename) {
    //The native-facing handle is a prefix within the actual observed record;
    //the Engine lifecycle receives the distinct semantic target of that owner.
    auto* own = reinterpret_cast<NativeGameConsoleDisplay*>(
        reinterpret_cast<std::uint8_t*>(&state.renderer) + 8);
    if (display && display != own)
        throw std::invalid_argument("Foreign native GUI console display needs its own typed adapter");
    console::SwitchConsoleDisplay(lifecycle,display ? &target : nullptr,filename);
}
void GameGuiConsoleServices::DestroyClassReference() { //005cbfd8
    auto& record = state.renderer;
    record.handlerVirtualTable = 0x009e58d0;
    record.rendererVirtualTable = 0x009e58ec;
    const auto id = record.toggleEventClass;
    if (id != -1) startup.eventNames->Release(id); //00490f38, current event-name owner
    record.rendererVirtualTable = 0x009e58a0;
    record.handlerVirtualTable = 0x009d6228;
    //No clearing of the ID, initialization byte, shortcut, Lua or widget slots.
}
void GameGuiConsoleServices::Exit(void* value) {
    static_cast<GameGuiConsoleServices*>(value)->DestroyClassReference();
}
void GameGuiConsoleServices::InitializeDisplay(void* value,console::ConsoleDisplayTarget* display,
    const char* filename) {
    auto& self = *static_cast<GameGuiConsoleServices*>(value);
    if (display == &self.target) self.InitializeAttached(filename);
    else self.previousRenderer_.initialize(self.previousRenderer_.context,display,filename);
}
void GameGuiConsoleServices::InitializeAttached(const char* filename) {
    auto& record=state.renderer;auto& context=startup;auto& api=context.bindings;
    auto find=[&](gui::ConsoleWidgetRecord* root,const char* name) {
        const auto id=context.widgetNames->Acquire(name);
        struct Ref {foundation::GlobalNameMap*& names;std::int32_t id;
            ~Ref(){if(id!=-1)names->Release(id);}} cleanup{context.widgetNames,id};
        return api.findWidget(api.context,root,id);
    };
    auto coordinates=[&](gui::ConsoleWidgetRecord* widget) {
        events::EventRecord event;event.virtualTable=0x009d6218;event.handler=widget;
        event.propagation=0;event.eventClass=context.coordinateClass;context.eventNames->AddRef(event.eventClass);
        struct Ref {foundation::GlobalNameMap*& names;events::EventRecord& event;
            ~Ref(){if(event.eventClass!=-1)names->Release(event.eventClass);}} cleanup{context.eventNames,event};
        api.dispatchWidgetEvent(api.context,widget,event,widget);
    };
    auto add=[&](gui::ConsoleWidgetRecord* widget,std::int32_t id,events::EventCallback callback) {
        context.eventNames->AddRef(id);
        auto& handlers=events::EnsureEventHandlers(api.eventHub(api.context,widget),id,context.hubRuntime);
        events::AppendEventHandler(handlers,&record,callback,8,context.hubRuntime.bindings);
    };
    auto& process=GameProcessGui::Required();record.shortcut=nullptr;
    try {
        record.luaState=process.CreateScriptState();auto* lua=static_cast<lua_State*>(record.luaState);
        if(!lua)throw std::bad_alloc();
        if(!dagor::script::loadGameLuaFile(context.lua,lua,"gui.lua"))
            dagor::script::raiseGameLuaError(context.lua,lua,"Console::init: can't load '%s'!","gui.lua");
        auto* root=api.guiRoot(api.context);
        if(!root)throw std::logic_error("Console requires the canonical main window root");
        auto& node=GameGuiControlNodeServices::Required().Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(*root));
        PushGameGuiNodeLua(lua,&node);api.clearRootLuaLifetime(api.context,root);lua_setglobal(lua,"root_node");
        api.registerConsoleLua(api.context,lua);
        if(!dagor::script::loadGameLuaFile(context.lua,lua,filename))
            dagor::script::raiseGameLuaError(context.lua,lua,"Console::init: can't load '%s'!",filename);
        record.handler=find(root,"consoleHandler");record.root=find(root,"consoleRoot");record.editor=find(root,"edConsole");
        if(!record.handler||!record.root||!record.editor)throw std::logic_error("Original console GUI graph is incomplete");
        add(record.handler,context.timeStepClass,api.slideHandler);
        add(record.handler,context.handlerInputClass,api.forwardHandler);
        add(record.editor,context.editorInputClass,api.forwardHandler);
        add(record.root,context.rootInputClass,gui::ConsumeConsoleEvent);
        const auto id=context.widgetNames->Acquire("lstConsole");
        try {record.list=api.findNode(api.context,root,id);}
        catch(...){if(id!=-1)context.widgetNames->Release(id);throw;}
        if(id!=-1)context.widgetNames->Release(id);
        if(!record.list)throw std::logic_error("Original console list is absent");
        context.nodeTypes->AddRef(context.listClass);
        if(!api.isListClass(api.context,record.list,context.listClass))throw std::logic_error("Console list has the wrong native class");
        record.slideDirection=0;record.previousFocus=api.focusedWidget(api.context);
        coordinates(record.root);record.root->field84=-record.root->field50;coordinates(record.root);
        api.hideRenderer(api.context,record);
        const auto old=record.toggleEventClass;record.toggleEventClass=context.eventNames->Acquire("system/toggleConsole");
        if(old!=-1)context.eventNames->Release(old);
        record.shortcut=api.createShortcut(api.context,"system",&record.toggleEventClass,1);
        if(!record.shortcut)throw std::bad_alloc();api.enableShortcut(api.context,record.shortcut);
    }catch(...) {
        if(record.shortcut){renderer.removeShortcut(renderer.context,record.shortcut);record.shortcut=nullptr;}
        if(record.luaState){renderer.closeLua(renderer.context,record.luaState);record.luaState=nullptr;}
        throw;
    }
}
void GameGuiConsoleServices::ShutdownDisplay(void* value,console::ConsoleDisplayTarget* display) {
    auto& self = *static_cast<GameGuiConsoleServices*>(value);
    if (display == &self.target) gui::ShutdownConsoleRenderer(self.state.renderer,self.renderer);
    else self.previousRenderer_.shutdown(self.previousRenderer_.context,display);
}
void GameGuiConsoleServices::ApplyHeight(void* value,console::ConsoleDisplayTarget* display,
    std::uint32_t bits) {
    auto& self = *static_cast<GameGuiConsoleServices*>(value);
    if (display == &self.target) {
        float height; std::memcpy(&height,&bits,4);
        gui::SetConsoleRendererHeight(self.state.renderer,height,self.eventContext);
    } else self.previousRenderer_.applyParameter(self.previousRenderer_.context,display,bits);
}
void GameGuiConsoleServices::ExportLines(void* value,console::ConsoleDisplayTarget* display,
    console::ConsoleStringArray& lines) {
    auto& self = *static_cast<GameGuiConsoleServices*>(value);
    if (display == &self.target) gui::ExportConsoleRendererLines(self.state.renderer,lines,self.renderer);
    else self.previousRenderer_.exportStrings(self.previousRenderer_.context,display,lines);
}
void GameGuiConsoleServices::ImportLines(void* value,console::ConsoleDisplayTarget* display,
    console::ConsoleStringArray& lines) {
    auto& self = *static_cast<GameGuiConsoleServices*>(value);
    if (display == &self.target) gui::ImportConsoleRendererLines(self.state.renderer,lines,self.renderer);
    else self.previousRenderer_.importStrings(self.previousRenderer_.context,display,lines);
}
std::int32_t GameGuiConsoleServices::Slide(void* record,events::EventRecord& event,
    events::EventHubStorage&) {
    //Registration is specifically TIMESTEP_EVENT; its +14 is the documented dt.
    return gui::AdvanceConsoleSlide(*static_cast<gui::ConsoleRendererRecord*>(record),
        static_cast<const events::TimeStepEventRecord&>(event),Required().eventContext);
}
std::int32_t GameGuiConsoleServices::Input(void* record,events::EventRecord& event,
    events::EventHubStorage&) {
    //005cc094 forwards the original handler pointer to its primary input slot.
    return gui::HandleConsoleInput(*static_cast<gui::ConsoleRendererRecord*>(record),
        static_cast<const input::InputEvent&>(event),Required().eventContext);
}
NativeGameConsoleDisplay* GameGuiConsoleOwner() { return GameGuiConsoleServices::Required().Get(); }
void __fastcall InstallGameGuiConsole(NativeGameConsoleDisplay* display,const char* filename) {
    GameGuiConsoleServices::Required().Install(display,filename);
}
}
