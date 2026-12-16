#include "ConsoleStartup.h"

namespace lrc::gui {
namespace {
constexpr const char* Source="../..\\prog/engine/gui\\GuiConsole.cpp";
// ClassIds use the current global provider at release, including unwinding.
class TemporaryName {
public:
    TemporaryName(foundation::GlobalNameMap*& names,const char* text):names_(names),id_(names->Acquire(text)){}
    ~TemporaryName(){if(id_!=-1)names_->Release(id_);}
    std::int32_t value()const{return id_;}
private: foundation::GlobalNameMap*& names_;std::int32_t id_;
};
ConsoleWidgetRecord* Find(ConsoleStartupContext& context,ConsoleWidgetRecord* root,const char* name){
    TemporaryName id(context.widgetNames,name);
    return context.bindings.findWidget(context.bindings.context,root,id.value());
}
void Register(ConsoleRendererRecord& state,ConsoleWidgetRecord* widget,std::int32_t id,
              events::EventCallback callback,ConsoleStartupContext& context){
    context.eventNames->AddRef(id);
    auto& hub=context.bindings.eventHub(context.bindings.context,widget);
    auto& list=events::EnsureEventHandlers(hub,id,context.hubRuntime);
    events::AppendEventHandler(list,&state,callback,8,context.hubRuntime.bindings);
}
void Coordinates(ConsoleWidgetRecord* widget,ConsoleStartupContext& context){
    events::EventRecord event;
    event.virtualTable=0x009d6218;event.handler=widget;event.propagation=0;
    event.eventClass=context.coordinateClass;
    context.eventNames->AddRef(event.eventClass);
    try{context.bindings.dispatchWidgetEvent(context.bindings.context,widget,event,widget);}
    catch(...){if(event.eventClass!=-1)context.eventNames->Release(event.eventClass);throw;}
    event.virtualTable=0x009d6218;
    if(event.eventClass!=-1)context.eventNames->Release(event.eventClass);
}
void Diagnose(ConsoleStartupContext& context,int line,const char* format,const char* filename=nullptr){
    auto& api=context.bindings;api.setDiagnosticContext(api.context,Source,line);
    api.diagnostic(api.context,format,filename);
}
}
std::int32_t ConsumeConsoleEvent(void*,events::EventRecord&,events::EventHubStorage&){return 1;}
void InitializeConsoleRenderer(ConsoleRendererRecord& state,const char* configurationFile,ConsoleStartupContext& context){
    auto& api=context.bindings;
    auto* lua=dagor::script::createGameLuaState(context.lua,context.registrars);
    state.luaState=lua;
    // Native diagnostics may return; do not turn them into early success exits.
    if(!lua){Diagnose(context,0x71,"cannot create LUA state for console!");lua=static_cast<lua_State*>(state.luaState);}
    if(!dagor::script::loadGameLuaFile(context.lua,lua,"gui.lua"))
        Diagnose(context,0x76,"Console::init: can't load 'gui.lua'!");
    auto* root=api.guiRoot(api.context);
    lua=static_cast<lua_State*>(state.luaState);
    if(root){
        *static_cast<ConsoleWidgetRecord**>(lua_newuserdata(lua,4))=root;
        {
            foundation::StringBuffer metatable(*context.strings);
            metatable.Assign("GuiNode");
            lua_pushstring(lua,metatable.CStr());lua_rawget(lua,LUA_REGISTRYINDEX);
        }
        lua_setmetatable(lua,-2);
        api.clearRootLuaLifetime(api.context,root);
    }else lua_pushnil(lua);
    lua_pushstring(lua,"root_node");lua_insert(lua,-2);lua_settable(lua,LUA_GLOBALSINDEX);
    api.registerConsoleLua(api.context,static_cast<lua_State*>(state.luaState));
    if(!dagor::script::loadGameLuaFile(context.lua,static_cast<lua_State*>(state.luaState),configurationFile))
        Diagnose(context,0x83,"Console::init: can't load '%s'!",configurationFile);
    state.root=Find(context,root,"consoleRoot");
    state.handler=Find(context,root,"consoleHandler");
    Register(state,state.handler,context.timeStepClass,api.slideHandler,context);
    Register(state,state.handler,context.handlerInputClass,api.forwardHandler,context);
    state.editor=Find(context,root,"edConsole");
    Register(state,state.editor,context.editorInputClass,api.forwardHandler,context);
    Register(state,state.root,context.rootInputClass,ConsumeConsoleEvent,context);
    {
        TemporaryName id(context.widgetNames,"lstConsole");
        auto* node=api.findNode(api.context,root,id.value());
        if(node){const auto type=context.listClass;context.nodeTypes->AddRef(type);
            if(!api.isListClass(api.context,node,type))node=nullptr;}
        state.list=node;
    }
    state.slideDirection=0;
    state.previousFocus=api.focusedWidget(api.context);
    Coordinates(state.root,context);
    state.root->field84=-state.root->field50;
    Coordinates(state.root,context);
    api.hideRenderer(api.context,state);
    const auto old=state.toggleEventClass;
    state.toggleEventClass=context.eventNames->Acquire("system/toggleConsole");
    if(old!=-1)context.eventNames->Release(old);
    state.shortcut=api.createShortcut(api.context,"system",&state.toggleEventClass,1);
    api.enableShortcut(api.context,state.shortcut);
}
}
