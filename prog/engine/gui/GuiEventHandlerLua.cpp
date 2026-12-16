#include "GuiEventHandlerLua.h"
#include "GuiEventLua.h"
#include "../ScriptSys/LuaObjectBinding.h"
#include "../recovery/foundation_string_format.h"
#include <stdexcept>
#include <string>
#include <vector>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
using namespace events;
constexpr std::uint32_t nodeVtable=0x009D6228, hubVtable=0x00A02DDC, scriptVtable=0x00A1F080;
constexpr std::uint32_t guiNodeVtable=0x009E7B00, guiButtonVtable=0x009EC4A0, guiListVtable=0x009EB5C0;
// These proven Widget/Hub-prefix families use the SAME live typed bridge.
// A table value only selects the endpoint; bridge resolution still validates
// the actual registered semantic object before dispatch or derived access.
bool IsGuiDerivedHandler(std::uint32_t table) noexcept {
    return table==guiNodeVtable || table==guiButtonVtable || table==guiListVtable || table==0x009ecac0;
}
char contextKey;
GuiEventHandlerLuaContext& Context(lua_State* s) {
    lua_pushlightuserdata(s,&contextKey); lua_rawget(s,LUA_REGISTRYINDEX);
    auto* p=static_cast<GuiEventHandlerLuaContext*>(lua_touserdata(s,-1)); lua_pop(s,1);
    if (!p) throw std::logic_error("GuiEventHandlerLuaContext is not bound");
    return *p;
}
// Validate registered ancestry before ANY incompatible payload access.
void** Storage(lua_State* s,int index,const char* expected) {
    if (lua_isnil(s,index)) return nullptr;
    void* result=nullptr;
    if (lua_type(s,index)==LUA_TUSERDATA && lua_getmetatable(s,index)) {
        lua_pushliteral(s,"__name"); lua_rawget(s,-2);
        std::string actual=lua_type(s,-1)==LUA_TSTRING?lua_tostring(s,-1):""; lua_pop(s,1);
        luaL_getmetatable(s,actual.c_str()); bool registered=lua_rawequal(s,-1,-2)!=0; lua_pop(s,2);
        std::string current=actual; std::vector<std::string> visited;
        while (registered && !current.empty()) {
            bool repeated=false; for (const auto& name:visited) if(name==current) repeated=true;
            if(repeated) break; visited.push_back(current);
            luaL_getmetatable(s,current.c_str());
            if(!lua_istable(s,-1)) {lua_pop(s,1);break;}
            if(current==expected) {lua_pop(s,1);result=luaL_checkudata(s,index,actual.c_str());break;}
            lua_pushliteral(s,"__parent");lua_rawget(s,-2);
            current=lua_type(s,-1)==LUA_TSTRING?lua_tostring(s,-1):"";lua_pop(s,2);
        }
    }
    if(!result) luaL_typerror(s,index,expected);
    return static_cast<void**>(result);
}
void RequireKind(lua_State* s, EventHandlerNodeRecord& object) {
    if(IsGuiDerivedHandler(object.virtualTable) && Context(s).guiNode) return;
    if(object.virtualTable!=nodeVtable && object.virtualTable!=hubVtable && object.virtualTable!=scriptVtable)
        luaL_error(s,"handler virtual dispatch is outside the recovered Node/Hub/Script/GuiNode/GuiButton/GuiVisualList families");
}
EventHandlerNodeRecord& Self(lua_State* s) {
    auto* p=readGuiEventHandlerLua(s,1);
    if(!p) {luaL_error(s,"null EventHandlerNode receiver");throw std::logic_error("Lua error returned");}
    return *p;
}
EventHubStorage& HubSelf(lua_State* s) {
    auto* p=readGuiEventHandlerHubStorageLua(s,1);
    if(!p) {luaL_error(s,"null EventHandlerHub receiver");throw std::logic_error("Lua error returned");}
    return *p;
}
class NoProperties final:public dagor::script::PropertyAccess {
public:
    int count()const override{return 0;}
    dagor::script::PropertyType type(int)const override{return dagor::script::PropertyType::Missing;}
    const char* name(int)const override{return nullptr;}
    bool readLua(lua_State*,dagor::script::LuaPropertyCodec*)override{return false;}
    bool writeLua(lua_State*,dagor::script::LuaPropertyCodec*)override{return false;}
};
template<bool hub,bool writing> int Access(lua_State* s) {
    if constexpr(hub) (void)HubSelf(s); else (void)Self(s);
    lua_remove(s,1);NoProperties properties;
    return dagor::script::LuaObjectBinding(hub?"EventHandlerHub":"EventHandlerNode",false)
        .dispatch(s,properties,nullptr,writing);
}
int Equal(lua_State* s) {
    auto** a=Storage(s,1,"EventHandlerNode"); auto** b=Storage(s,2,"EventHandlerNode");
    lua_pushboolean(s,a==b||(a&&b&&*a==*b));return 1;
}
template<bool hub> int ToString(lua_State* s) {
    auto** p=Storage(s,1,hub?"EventHandlerHub":"EventHandlerNode");
    foundation::StringBuffer text(*Context(s).lua.strings);foundation::FormatWorkspace scratch;
    const char* name=hub?"EventHandlerHub":"EventHandlerNode";
    if(p&&*p) foundation::StringPrintf(text,scratch,512,"<%s (%X)>",name,
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(*p)));
    else foundation::StringPrintf(text,scratch,256,"<%s (NULL)>",name);
    lua_pushstring(s,text.CStr());return 1;
}
void PushEvent(void*,lua_State* s,EventRecord& event){pushGuiEventLua(s,&event);}
void PushSender(void*,lua_State* s,EventHandlerNodeRecord& sender){pushGuiEventHandlerLua(s,&sender);}
void Report(void*,lua_State* s){auto& h=Context(s);if(h.reportException)h.reportException(h.exceptionContext,s);}
std::int32_t Forward(void* object,EventRecord& event,EventHubStorage& sender) {
    auto& script=*static_cast<ScriptEventHandlerRecord*>(object);
    if(script.virtualTable!=scriptVtable) throw std::logic_error("forward endpoint requires ScriptEventHandler");
    // Native hub sender has the verified Node prefix at +0; no host-vtable cast.
    return CallScriptEventHandler(script,event,*reinterpret_cast<EventHandlerNodeRecord*>(&sender),
                                  {nullptr,PushEvent,PushSender,Report});
}
bool QueryClass(void* p,EventHandlerNodeRecord& object,std::int32_t consumed) {
    auto& h=*static_cast<GuiEventHandlerLuaContext*>(p);auto& names=h.hubLua.handlerClasses;
    switch(object.virtualTable) {
    case nodeVtable:return IsHandlerNodeClass(consumed,h.nodeClass,names);
    case hubVtable:return IsEventHubClass(consumed,h.hubClass,h.nodeClass,names);
    case scriptVtable:return IsScriptHandlerClass(consumed,h.hubLua.scriptClass,h.nodeClass,names);
    case guiNodeVtable:
    case guiButtonVtable:
        if(h.guiNode)return h.guiNode->isClass(h.guiNode->context,object,consumed);
        if(consumed!=-1)names.Release(consumed);
        throw std::logic_error("GuiNode handler class endpoint is not bound");
    default: if(consumed!=-1)names.Release(consumed);throw std::logic_error("unknown handler class endpoint");
    }
}
bool QueryMatches(void* p,EventHandlerNodeRecord& object,const ScriptHandlerKey& key) {
    if(object.virtualTable==scriptVtable)return ScriptHandlerMatches(static_cast<ScriptEventHandlerRecord&>(object),key);
    if(object.virtualTable==nodeVtable||object.virtualTable==hubVtable)return false; // 0048FDA8
    // Verified Node/Button +08 is 0048FDA8. Accept only the opted-in families.
    if(IsGuiDerivedHandler(object.virtualTable) && static_cast<GuiEventHandlerLuaContext*>(p)->guiNode)return false;
    throw std::logic_error("unknown handler match endpoint");
}
std::int32_t Handle(void* p,EventHandlerNodeRecord& receiver,EventRecord* event,EventHandlerNodeRecord* sender) {
    auto* s=static_cast<lua_State*>(p);
    if(IsGuiDerivedHandler(receiver.virtualTable)) {
        auto* bridge=Context(s).guiNode;
        if(!bridge) {luaL_error(s,"GuiNode handler dispatch endpoint is not bound");return 0;}
        if(!event) {luaL_error(s,"GuiNode handleEvent requires a live Event");return 0;}
        return bridge->dispatch(bridge->context,receiver,event,sender);
    }
    if(receiver.virtualTable!=hubVtable) {luaL_error(s,"bare EventHandlerNode handleEvent is a native pure-virtual boundary");return 0;}
    if(!event) {luaL_error(s,"EventHandlerHub handleEvent requires a live Event");return 0;}
    return DispatchEvent(*reinterpret_cast<EventHubStorage*>(&receiver),*event,Context(s).hubLua.hub);
}
int HandleLua(lua_State* s) {
    auto& receiver=Self(s);lua_remove(s,1);
    // Existing core conversion has a generic actual-name fallback. Prove Event
    // layout first, then reuse core Lua call/return conversion unchanged.
    (void)readGuiEventLua(s,1);
    return HandleEventFromLua(s,receiver,Context(s).lua,{s,Handle});
}
template<int action> int Listen(lua_State* s) {
    auto& hub=HubSelf(s);lua_remove(s,1);auto& runtime=Context(s).hubLua;
    if constexpr(action==0)return AppendEventHandlerLua(hub,s,runtime);
    else if constexpr(action==1)return PrependEventHandlerLua(hub,s,runtime);
    else return RemoveEventHandlerLua(hub,s,runtime);
}
void Field(lua_State* s,int table,const char* name,lua_CFunction fn) {
    lua_pushstring(s,name);lua_pushcfunction(s,fn);lua_rawset(s,table);
}
template<bool hub> int Register(lua_State* s) {
    (void)Context(s);const char* name=hub?"EventHandlerHub":"EventHandlerNode";
    lua_getglobal(s,name);bool exists=!lua_isnil(s,-1);lua_pop(s,1);
    luaL_getmetatable(s,name);exists=exists||!lua_isnil(s,-1);lua_pop(s,1);
    if(exists)return luaL_error(s,"handler registrar requires fresh class '%s'",name);
    if constexpr(hub) {lua_getglobal(s,"EventHandlerNode");bool parent=lua_istable(s,-1);lua_pop(s,1);
        if(!parent)return luaL_error(s,"EventHandlerNode must be registered first");}
    lua_newtable(s);int methods=lua_gettop(s);lua_pushvalue(s,methods);lua_setglobal(s,name);
    luaL_newmetatable(s,name);int meta=lua_gettop(s);
    if constexpr(hub) {lua_getglobal(s,"EventHandlerNode");lua_pushnil(s);
        while(lua_next(s,-2)) {lua_pushvalue(s,-2);lua_pushvalue(s,-2);lua_rawset(s,methods);lua_pop(s,1);}lua_pop(s,1);}
    lua_pushliteral(s,"__metatable");lua_pushvalue(s,methods);lua_rawset(s,meta);
    lua_pushliteral(s,"__name");lua_pushstring(s,name);lua_rawset(s,meta);
    lua_pushliteral(s,"__parent");lua_pushstring(s,hub?"EventHandlerNode":"");lua_rawset(s,meta);
    Field(s,meta,"__eq",Equal);Field(s,meta,"__index",Access<hub,false>);
    Field(s,meta,"__newindex",Access<hub,true>);Field(s,meta,"__tostring",ToString<hub>);
    Field(s,methods,"handleEvent",HandleLua);
    if constexpr(hub) {Field(s,methods,"addHandler",Listen<0>);Field(s,methods,"addHandlerFirst",Listen<0>);
        Field(s,methods,"addHandlerLast",Listen<1>);Field(s,methods,"removeHandler",Listen<2>);}
    lua_pop(s,2);return 0;
}
void PushFrom(void*,lua_State* s,void* object){pushGuiEventHandlerLua(s,static_cast<EventHandlerNodeRecord*>(object));}
}
void bindGuiEventHandlerLuaContext(lua_State* s,GuiEventHandlerLuaContext& h) {
    if(!h.lua.strings||!h.hubLua.hub.defaultRecords||!h.hubLua.scriptObjects||!h.hubLua.hub.globalDelete.release)
        throw std::invalid_argument("handler family requires live allocators");
    if(h.guiNode && (!h.guiNode->push||!h.guiNode->className||!h.guiNode->acquireClass||!h.guiNode->isClass||!h.guiNode->dispatch))
        throw std::invalid_argument("GuiNode handler bridge requires all five typed endpoints");
    h.hubLua.forwardHandlerEvent=Forward;h.hubLua.queries={&h,QueryClass,QueryMatches};
    lua_pushlightuserdata(s,&contextKey);lua_pushlightuserdata(s,&h);lua_rawset(s,LUA_REGISTRYINDEX);
}
void bindGuiNodeEventHandlerLuaBridge(lua_State* s,const GuiDerivedEventHandlerLuaBindings& bridge) {
    if(!bridge.push||!bridge.className||!bridge.acquireClass||!bridge.isClass||!bridge.dispatch)
        throw std::invalid_argument("GuiNode handler bridge requires all five typed endpoints");
    Context(s).guiNode=&bridge;
}
void constructGuiEventHandlerNode(EventHandlerNodeRecord& object){ResetHandlerNodeVtable(object);}
void constructGuiEventHandlerHub(EventHubRecord& object,GuiEventHandlerLuaContext& h){ConstructEventHub(object,h.hubLua.hub);}
void destroyGuiEventHandlerNode(EventHandlerNodeRecord& object,std::uint32_t flags,GuiEventHandlerLuaContext& h){DestroyHandlerNode(object,flags,h.hubLua.hub.globalDelete);}
void destroyGuiEventHandlerHub(EventHubRecord& object,std::uint32_t flags,GuiEventHandlerLuaContext& h){DestroyEventHub(object,flags,h.hubLua.hub);}
void pushGuiEventHandlerHubLua(lua_State* s,EventHubRecord* object){PushEventHubLua(s,object,Context(s).lua);}
void pushGuiEventHandlerLua(lua_State* s,EventHandlerNodeRecord* object) {
    if(!object){lua_pushnil(s);return;}RequireKind(s,*object);
    if(object->virtualTable==hubVtable)pushGuiEventHandlerHubLua(s,reinterpret_cast<EventHubRecord*>(object));
    else if(object->virtualTable==nodeVtable)PushHandlerNodeLua(s,object,Context(s).lua);
    else if(IsGuiDerivedHandler(object->virtualTable)) {
        auto& bridge=*Context(s).guiNode;bridge.push(bridge.context,s,*object);
    }
    else luaL_error(s,"ScriptEventHandler has no recovered public Lua registrar");
}
EventHandlerNodeRecord* readGuiEventHandlerLua(lua_State* s,int index) {
    auto** p=Storage(s,index,"EventHandlerNode");auto* object=p?static_cast<EventHandlerNodeRecord*>(*p):nullptr;
    if(object)RequireKind(s,*object);return object;
}
EventHubRecord* readGuiEventHandlerHubLua(lua_State* s,int index) {
    auto** p=Storage(s,index,"EventHandlerHub");auto* object=p?static_cast<EventHubRecord*>(*p):nullptr;
    if(object&&object->virtualTable!=hubVtable)luaL_error(s,"unsupported EventHandlerHub virtual table");return object;
}
EventHubStorage* readGuiEventHandlerHubStorageLua(lua_State* s,int index) {
    auto** p=Storage(s,index,"EventHandlerHub");auto* object=p?static_cast<EventHubStorage*>(*p):nullptr;
    if(object && object->virtualTable!=hubVtable &&
       !(IsGuiDerivedHandler(object->virtualTable) && Context(s).guiNode))
        luaL_error(s,"unsupported EventHandlerHub prefix virtual table");
    return object;
}
std::int32_t acquireGuiEventHandlerClass(lua_State* s,EventHandlerNodeRecord& object) {
    auto& h=Context(s);RequireKind(s,object);
    if(object.virtualTable==hubVtable)return AcquireEventHubClass(h.hubClass,h.hubLua.handlerClasses);
    if(object.virtualTable==scriptVtable)return AcquireScriptHandlerClass(h.hubLua.scriptClass,h.hubLua.handlerClasses);
    if(IsGuiDerivedHandler(object.virtualTable))return h.guiNode->acquireClass(h.guiNode->context,object);
    return AcquireHandlerNodeClass(h.nodeClass,h.hubLua.handlerClasses);
}
bool isGuiEventHandlerClass(lua_State* s,EventHandlerNodeRecord& object,std::int32_t consumed){return QueryClass(&Context(s),object,consumed);}
const char* guiEventHandlerClassName(lua_State* s,EventHandlerNodeRecord& object) {
    RequireKind(s,object);if(object.virtualTable==hubVtable)return EventHubClassName();
    if(IsGuiDerivedHandler(object.virtualTable)) {auto& bridge=*Context(s).guiNode;return bridge.className(bridge.context,object);}
    if(object.virtualTable==scriptVtable)return ScriptHandlerClassName();return HandlerNodeClassName();
}
EventHandlerLuaBinding guiEventHandlerFromBinding(){return {nullptr,PushFrom};}
int registerEventHandlerNodeLuaBindings(lua_State* s){return Register<false>(s);}
int registerEventHandlerHubLuaBindings(lua_State* s){return Register<true>(s);}
int registerGuiEventHandlerLuaBindings(lua_State* s,GuiEventHandlerLuaContext& h){bindGuiEventHandlerLuaContext(s,h);registerEventHandlerNodeLuaBindings(s);return registerEventHandlerHubLuaBindings(s);}
} // namespace lrc::gui
