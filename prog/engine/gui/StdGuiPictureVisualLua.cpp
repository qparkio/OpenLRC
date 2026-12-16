#include "StdGuiPictureVisualLua.h"
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
GuiPictureLuaContext& Context(lua_State* state) {
    lua_pushlightuserdata(state,&contextKey);lua_rawget(state,LUA_REGISTRYINDEX);
    auto* result=static_cast<GuiPictureLuaContext*>(lua_touserdata(state,-1));lua_pop(state,1);
    if(!result)throw std::logic_error("GuiPictureLuaContext is not bound");return *result;
}
class LuaScale final : public GuiPictureScale {
public:
    LuaScale(lua_State* state,StdGuiPictureVisual& owner,dagor::script::GameLuaRuntime& runtime)
        :state_(state),key_(&owner),runtime_(runtime) {}
    GuiPicturePoint apply(GuiPicturePoint value) override {
        // 005E8E5C: ordinary registry gettable, two arguments, exactly two
        // results, lua_tonumber coercion, and pop both. Not luaL_ref/pcall.
        try {
            lua_pushlightuserdata(state_,key_);lua_gettable(state_,LUA_REGISTRYINDEX);
            lua_pushnumber(state_,value.x);lua_pushnumber(state_,value.y);
            lua_call(state_,2,2);
            value.x=static_cast<float>(lua_tonumber(state_,-2));
            value.y=static_cast<float>(lua_tonumber(state_,-1));lua_pop(state_,2);
            return value;
        }catch(...) {dagor::script::inspectGameLuaStack(runtime_,state_);throw;}
    }
private:
    lua_State* state_;void* key_;dagor::script::GameLuaRuntime& runtime_;
};
StdGuiPictureVisual& Self(lua_State* state) {
    auto* result=readStdGuiPictureVisualLua(state,1);
    if(!result) {luaL_error(state,"null or deleted StdGuiPictureVisual");throw std::logic_error("Lua error returned");}
    lua_remove(state,1);return *result;
}
int New(lua_State* state) {
    lua_remove(state,1);auto& host=Context(state);
    auto* result=new StdGuiPictureVisual(guiVisualLuaContext(state),host.resources,host.drawing);
    try {pushOwnedGuiVisualLua(state,result);}catch(...){delete result;throw;}return 1;
}
int Scale(lua_State* state) {
    auto& owner=Self(state);auto& host=Context(state);
    auto adapter=std::make_unique<LuaScale>(state,owner,host.runtime);
    // 005E92DC: this pointer -> original supplied value. No function type
    // guard; assigning nil removes the entry but does NOT clear the state slot.
    lua_pushlightuserdata(state,&owner);lua_pushvalue(state,-2);lua_settable(state,LUA_REGISTRYINDEX);
    owner.ownScaleFunc(std::move(adapter));return 0;
}
int Size(lua_State* state) {
    auto& owner=Self(state);GuiPicturePoint size{};owner.getPicSize(size);
    lua_pushnumber(state,size.x);lua_pushnumber(state,size.y);return 2;
}
}
void bindGuiPictureLuaContext(lua_State* state,GuiPictureLuaContext& host) {
    lua_pushlightuserdata(state,&contextKey);lua_pushlightuserdata(state,&host);lua_rawset(state,LUA_REGISTRYINDEX);
}
GuiPictureLuaContext& guiPictureLuaContext(lua_State* state) {return Context(state);}
StdGuiPictureVisual* readStdGuiPictureVisualLua(lua_State* state,int index) {
    auto* visual=readGuiVisualLua(state,index);if(!visual)return nullptr;
    auto* picture=dynamic_cast<StdGuiPictureVisual*>(visual);
    if(!picture)luaL_typerror(state,index,"StdGuiPictureVisual");return picture;
}
int registerStdGuiPictureVisualLuaBindings(lua_State* state) {
    (void)Context(state);registerGuiVisualLuaClass(state,"StdGuiPictureVisual","GuiVisual",New);
    lua_getglobal(state,"StdGuiPictureVisual");
    lua_pushliteral(state,"setScaleFunc");lua_pushcfunction(state,Scale);lua_settable(state,-3);
    lua_pushliteral(state,"getPicSize");lua_pushcfunction(state,Size);lua_settable(state,-3);
    lua_pop(state,1);return 0;
}
}
