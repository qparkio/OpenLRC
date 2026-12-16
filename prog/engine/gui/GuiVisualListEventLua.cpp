#include "GuiVisualListEventLua.h"
#include "GuiVisualLua.h"
#include "../ScriptSys/LuaObjectBinding.h"
#include <cstring>
#include <new>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
static_assert(offsetof(GuiVisualListEventRecord, canSelect)==0x14);
static_assert(offsetof(GuiVisualListEventRecord, item)==0x18);
static_assert(offsetof(GuiVisualListEventRecord, index)==0x1c);
static_assert(offsetof(GuiVisualListEventRecord, untouchedScriptWord)==0x20);
namespace {
char contextKey;
GuiVisualListEventLuaContext& Context(lua_State* s) {
    lua_pushlightuserdata(s,&contextKey); lua_rawget(s,LUA_REGISTRYINDEX);
    auto* p=static_cast<GuiVisualListEventLuaContext*>(lua_touserdata(s,-1)); lua_pop(s,1);
    if (!p) throw std::logic_error("ListEvent context missing"); return *p;
}
GuiVisualListEventRecord** Storage(lua_State* s,int i) {
    return static_cast<GuiVisualListEventRecord**>(luaL_checkudata(s,i,"GuiVisualListEvent"));
}
GuiVisualListEventRecord& Self(lua_State* s) {
    auto* p=*Storage(s,1);
    if (!p || p->virtualTable!=0x009EB590u) luaL_error(s,"ListEvent requires live typed record");
    return *p;
}
class Operations final:public dagor::script::PropertyAccess {
    GuiVisualListEventRecord& e_;
public:
    explicit Operations(GuiVisualListEventRecord& e):e_(e){}
    int count() const override{return 0;}
    dagor::script::PropertyType type(int) const override{return dagor::script::PropertyType::Missing;}
    const char* name(int) const override{return nullptr;}
    bool readLua(lua_State* s,dagor::script::LuaPropertyCodec*) override {
        const char* k=lua_tostring(s,1);
        if(k && !std::strcmp(k,"item")){pushGuiVisualLua(s,e_.item);return true;}
        if(k && !std::strcmp(k,"itemIndex")){
            lua_pushnumber(s,static_cast<std::int32_t>(static_cast<std::uint32_t>(e_.index)+1u));return true;}
        if(k && !std::strcmp(k,"canSelect")){lua_pushboolean(s,e_.canSelect);return true;}
        auto& c=Context(s);return events::IndexEventLua(s,e_,*c.eventNames,c.base.handlers)!=0;
    }
    bool writeLua(lua_State* s,dagor::script::LuaPropertyCodec*) override {
        const char* k=lua_tostring(s,1);
        if(!k || std::strcmp(k,"canSelect"))return false;
        e_.canSelect=lua_toboolean(s,2)!=0;return true;
    }
};
int Index(lua_State* s){auto& e=Self(s);lua_remove(s,1);Operations o(e);return dagor::script::LuaObjectBinding("GuiVisualListEvent",false).dispatch(s,o,nullptr,false);}
int Assign(lua_State* s){auto& e=Self(s);lua_remove(s,1);Operations o(e);return dagor::script::LuaObjectBinding("GuiVisualListEvent",false).dispatch(s,o,nullptr,true);}
int UnsupportedNew(lua_State* s){return luaL_error(s,"GuiVisualListEvent Lua construction leaves itemIndex uninitialized; use an initialized producer event");}
int Delete(lua_State* s){auto** p=Storage(s,1);if(*p){auto* e=*p;*p=nullptr;DestroyGuiVisualListEvent(*e,1,Context(s));}return 0;}
int Equal(lua_State* s){lua_pushboolean(s,*Storage(s,1)==*Storage(s,2));return 1;}
int ToString(lua_State* s){ // 0082A010, formats 009BD374 / 009BD358
    auto* event=*Storage(s,1);auto& c=Context(s);
    foundation::StringBuffer name(*c.base.lua.strings);name.Assign("GuiVisualListEvent");
    foundation::StringBuffer text(*c.base.lua.strings);foundation::FormatWorkspace workspace;
    if(event)foundation::StringPrintf(text,workspace,512,"<%s (%X)>",name.CStr(),
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(event)));
    else foundation::StringPrintf(text,workspace,256,"<%s (NULL)>",name.CStr());
    lua_pushstring(s,text.CStr());return 1;
}
void Field(lua_State* s,int t,const char* k,lua_CFunction f){lua_pushstring(s,k);lua_pushcfunction(s,f);lua_rawset(s,t);}
}
void InitializeGuiVisualListEvent(GuiVisualListEventRecord& e,std::int32_t id,void* sender,GuiVisual* item,std::int32_t index,foundation::GlobalNameMap& names){
    events::InitializeEvent(e,id,names);e.virtualTable=0x009EB590u;e.handler=sender;e.propagation=1;e.canSelect=1;e.item=item;e.index=index;
}
void DestroyGuiVisualListEvent(GuiVisualListEventRecord& e,std::uint32_t flags,GuiVisualListEventLuaContext& c){
    events::DestroyEvent(e,flags,*c.eventNames,c.base.globalDelete);
}
GuiVisualListEventRecord* CloneGuiVisualListEvent(const GuiVisualListEventRecord& e,GuiVisualListEventLuaContext& c){
    auto* a=c.base.records;auto* memory=a->allocate(a->context,sizeof(GuiVisualListEventRecord));if(!memory)return nullptr;
    auto* result=new(memory) GuiVisualListEventRecord;
    c.eventNames->AddRef(e.eventClass); // native temporary name owner
    InitializeGuiVisualListEvent(*result,e.eventClass,e.handler,e.item,e.index,*c.eventNames);
    if(e.eventClass!=-1)c.eventNames->Release(e.eventClass);return result;
}
void bindGuiVisualListEventLuaContext(lua_State* s,GuiVisualListEventLuaContext& c){
    if(!c.eventNames || !c.base.records || !c.base.records->allocate || !c.base.globalDelete.release)throw std::invalid_argument("ListEvent requires current names and allocator endpoints");
    lua_pushlightuserdata(s,&contextKey);lua_pushlightuserdata(s,&c);lua_rawset(s,LUA_REGISTRYINDEX);
}
GuiVisualListEventLuaContext& guiVisualListEventLuaContext(lua_State* s){return Context(s);}
void pushGuiVisualListEventLua(lua_State* s,GuiVisualListEventRecord* e){
    if(!e){lua_pushnil(s);return;}if(e->virtualTable!=0x009EB590u)throw std::invalid_argument("not ListEvent");
    luaL_getmetatable(s,"GuiVisualListEvent");if(!lua_istable(s,-1)){lua_pop(s,1);throw std::logic_error("ListEvent registrar missing");}
    *static_cast<GuiVisualListEventRecord**>(lua_newuserdata(s,sizeof(void*)))=e;lua_pushvalue(s,-2);lua_setmetatable(s,-2);lua_remove(s,-2);
    *reinterpret_cast<unsigned char*>(&e->untouchedScriptWord)=0;
}
GuiVisualListEventRecord* readGuiVisualListEventLua(lua_State* s,int i){if(lua_isnil(s,i))return nullptr;auto* e=*Storage(s,i);if(e && e->virtualTable!=0x009EB590u)luaL_error(s,"wrong ListEvent vtable");return e;}
int IndexGuiVisualListEventLua(lua_State* s,GuiVisualListEventRecord& e){Operations o(e);return o.readLua(s,nullptr)?1:0;}
int NewIndexGuiVisualListEventLua(lua_State* s,GuiVisualListEventRecord& e){Operations o(e);return o.writeLua(s,nullptr)?1:0;}
int registerGuiVisualListEventLuaBindings(lua_State* s,GuiVisualListEventLuaContext& c){
    bindGuiVisualListEventLuaContext(s,c);lua_getglobal(s,"Event");if(!lua_istable(s,-1))return luaL_error(s,"Event must precede ListEvent");lua_pop(s,1);
    luaL_getmetatable(s,"GuiVisualListEvent");bool exists=!lua_isnil(s,-1);lua_pop(s,1);if(exists)return luaL_error(s,"ListEvent requires fresh registration");
    lua_newtable(s);int methods=lua_gettop(s);lua_pushvalue(s,methods);lua_setglobal(s,"GuiVisualListEvent");
    // Native derived registrar copies Event methods before class overrides.
    lua_getglobal(s,"Event");lua_pushnil(s);
    while(lua_next(s,-2)){
        lua_pushvalue(s,-2);lua_pushvalue(s,-2);lua_rawset(s,methods);lua_pop(s,1);
    }
    lua_pop(s,1);
    luaL_newmetatable(s,"GuiVisualListEvent");int meta=lua_gettop(s);
    lua_pushliteral(s,"__name");lua_pushliteral(s,"GuiVisualListEvent");lua_rawset(s,meta);
    lua_pushliteral(s,"__parent");lua_pushliteral(s,"Event");lua_rawset(s,meta);
    lua_pushliteral(s,"__metatable");lua_pushvalue(s,methods);lua_rawset(s,meta);
    Field(s,meta,"__index",Index);Field(s,meta,"__newindex",Assign);Field(s,meta,"__eq",Equal);Field(s,meta,"__tostring",ToString);
    Field(s,methods,"delete",Delete);Field(s,methods,"new",UnsupportedNew);
    lua_newtable(s);Field(s,lua_gettop(s),"__call",UnsupportedNew);lua_setmetatable(s,methods);lua_pop(s,2);return 0;
}
}
