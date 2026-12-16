#include "GuiRootInputLua.h"
#include "../ScriptSys/LuaUserdata.h"
#include <cstring>
#include <stdexcept>
#include <string>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
GuiNode* Argument(lua_State* s,GuiRootInputLuaContext& c) {
    if(lua_isnil(s,1))return nullptr;
    // Native generated outer lookup: GuiNode first, then metatable __name and
    // that registered class's __parent traversal (005DD5D4). This does not
    // construct nodes from a table, nor treat a table field as pointer storage.
    void* storage=dagor::script::objectUserdata(s,1,"GuiNode");
    if(!storage || lua_type(s,1)!=LUA_TUSERDATA) {
        luaL_typerror(s,1,"GuiNode");throw std::logic_error("Lua error returned");
    }
    // The native actual-name fallback alone does not prove pointer-word layout.
    // Shared Node bridge proves registered ancestry and live owner identity
    // before interpreting the word, rejecting foreign value/handle families.
    auto* node=readGuiNodeLua(s,1);
    if(node && &node->context()!=&c.nodes)throw std::logic_error("root helper owner bridge mismatch");
    return node; // native cleared pointer wrapper => null
}
void Push(lua_State* s,GuiRootInputLuaContext& c,ConsoleWidgetRecord* node) {
    if(&guiNodeLuaContext(s)!=&c.nodes)throw std::logic_error("root helpers require the bound Node owner bridge");
    pushGuiNodeRecordLua(s,reinterpret_cast<WidgetEventFallbackRecord*>(node));
}
void Field(lua_State* s,int table,const char* name,lua_CFunction fn){lua_pushstring(s,name);lua_pushcfunction(s,fn);lua_rawset(s,table);}
}
GuiRootInputLuaContext& guiRootInputLuaContext(lua_State* s){
    lua_pushlightuserdata(s,&contextKey);lua_rawget(s,LUA_REGISTRYINDEX);
    auto* p=static_cast<GuiRootInputLuaContext*>(lua_touserdata(s,-1));lua_pop(s,1);
    if(!p)throw std::logic_error("GuiRootInputLuaContext is not bound");return *p;
}
void bindGuiRootInputLuaContext(lua_State* s,GuiRootInputLuaContext& c){
    if(!c.capture.dispatch || !c.focus.dispatch || !c.capture.names || !c.focus.names ||
       &guiNodeLuaContext(s)!=&c.nodes)
        throw std::invalid_argument("root helpers require coherent Node and real capture/focus services");
    lua_pushlightuserdata(s,&contextKey);lua_pushlightuserdata(s,&c);lua_rawset(s,LUA_REGISTRYINDEX);
}
int guiGetMouseCaptureLua(lua_State* s){auto& c=guiRootInputLuaContext(s);Push(s,c,CapturedWidget(c.capture));return 1;}
int guiGetKeyboardFocusLua(lua_State* s){auto& c=guiRootInputLuaContext(s);Push(s,c,FocusedWidget(c.focus));return 1;}
int guiSetMouseCaptureLua(lua_State* s){auto& c=guiRootInputLuaContext(s);auto* node=Argument(s,c);SetCapturedWidget(node?reinterpret_cast<ConsoleWidgetRecord*>(&node->record()):nullptr,c.capture);return 0;}
int guiSetKeyboardFocusLua(lua_State* s){auto& c=guiRootInputLuaContext(s);auto* node=Argument(s,c);SetFocusedWidget(node?reinterpret_cast<ConsoleWidgetRecord*>(&node->record()):nullptr,c.focus);return 0;}
int registerGuiRootInputLuaBindings(lua_State* s,GuiRootInputLuaContext& c){
    bindGuiRootInputLuaContext(s,c);lua_getglobal(s,"gui");
    if(lua_isnil(s,-1)){lua_pop(s,1);lua_newtable(s);lua_pushvalue(s,-1);lua_setglobal(s,"gui");}
    if(!lua_istable(s,-1))return luaL_error(s,"gui root helpers require a table");
    const int table=lua_gettop(s);Field(s,table,"getMainWindowRoot",guiGetMainWindowRootLua);
    Field(s,table,"getMouseCapture",guiGetMouseCaptureLua);Field(s,table,"setMouseCapture",guiSetMouseCaptureLua);
    Field(s,table,"getKeyboardFocus",guiGetKeyboardFocusLua);Field(s,table,"setKeyboardFocus",guiSetKeyboardFocusLua);
    lua_pop(s,1);return 0;
}
}
