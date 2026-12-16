#include "GuiButtonLua.h"
#include "GuiButtonProperties.h"
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
GuiButton& Self(lua_State* s) {
    auto* b=readGuiButtonLua(s,1);
    if(!b){luaL_error(s,"null GuiButton");throw std::logic_error("Lua error returned");}
    lua_remove(s,1);return *b;
}
int New(lua_State* s) {lua_remove(s,1);pushOwnedGuiNodeLua(s,new GuiButton(guiButtonLuaContext(s)));return 1;}
template<std::size_t Slot> int GetVisual(lua_State* s) {pushGuiVisualLua(s,Self(s).visual(Slot));return 1;}
template<std::size_t Slot> int SetVisual(lua_State* s) {auto& b=Self(s);b.setVisual(Slot,readGuiVisualLua(s,1));return 0;}
int SetSound(lua_State* s) {auto& b=Self(s);b.setClickSound(luaL_checkstring(s,1));return 0;}
void Field(lua_State* s,int table,const char* name,lua_CFunction f) {lua_pushstring(s,name);lua_pushcfunction(s,f);lua_rawset(s,table);}
void CopyTable(lua_State* s,int target) {
    lua_pushnil(s);while(lua_next(s,-2)){lua_pushvalue(s,-2);lua_pushvalue(s,-2);lua_rawset(s,target);lua_pop(s,1);}lua_pop(s,1);
}
}
struct GuiButton::Storage {
    GuiButtonControlRecord record{};
    GuiButtonLuaContext& context;
    std::unique_ptr<GuiButtonControl> control;
    explicit Storage(GuiButtonLuaContext& c):context(c) {
        ConstructGuiButtonRecord(record,c.lifecycle);
        try {control=std::make_unique<GuiButtonControl>(record,c.control);}
        catch(...) {DestroyGuiButtonRecord(record,c.lifecycle);throw;}
    }
};
GuiButton::GuiButton(GuiButtonLuaContext& c):GuiButton(c,std::make_shared<Storage>(c)) {}
GuiButton::GuiButton(GuiButtonLuaContext& c,std::shared_ptr<Storage> storage):
    GuiNode(c.node,std::shared_ptr<WidgetEventFallbackRecord>(storage,&storage->record.node),
        [](WidgetEventFallbackRecord& r,void* p) {
            // node is the real first member of one complete 0x1D4 allocation.
            DestroyGuiButtonRecord(reinterpret_cast<GuiButtonControlRecord&>(r),
                                   static_cast<GuiButtonLuaContext*>(p)->lifecycle);
        },&c),storage_(storage.get()) {}
GuiButton::~GuiButton() noexcept(false) {propertyCache().reset(nullptr,nullptr);}
GuiButtonControlRecord& GuiButton::buttonRecord() noexcept {return storage_->record;}
GuiButtonLuaContext& GuiButton::buttonContext() noexcept {return storage_->context;}
dagor::script::PropertyAccess& GuiButton::properties() {
    auto& cache=propertyCache();
    if(!cache.get()) {
        auto descriptor=createGuiButtonPropertyDescriptor(*this);
        if(!descriptor.access||!descriptor.owner)throw std::logic_error("GuiButton property factory returned no descriptor");
        cache.reset(descriptor.access,descriptor.owner);
    }
    return *cache.get();
}
void GuiButton::initControlHandlers() {storage_->control->InitializeHandlers();}
void GuiButton::setLuaWrapperOwned(bool owned) {SetGuiButtonLuaWrapperFlag(buttonRecord(),owned);}
std::int32_t GuiButton::acquireHandlerClass() {
    auto& c=buttonContext();c.node.handlerNames->AddRef(c.buttonClass);return c.buttonClass;
}
bool GuiButton::isHandlerClass(std::int32_t consumed) {
    auto& c=buttonContext();auto& names=*c.node.handlerNames;
    const auto* candidate=names.Name(consumed);
    names.AddRef(c.buttonClass);const bool match=candidate==names.Name(c.buttonClass);
    if(c.buttonClass!=-1)names.Release(c.buttonClass);
    if(match){if(consumed!=-1)names.Release(consumed);return true;}
    return GuiNode::isHandlerClass(consumed);
}
GuiVisual* GuiButton::visual(std::size_t slot) {
    auto& r=buttonRecord();
    switch(slot){case 0:return static_cast<GuiVisual*>(r.upVisual);case 1:return static_cast<GuiVisual*>(r.downVisual);
        case 2:return static_cast<GuiVisual*>(r.hiliteVisual);case 3:return static_cast<GuiVisual*>(r.grayedVisual);
        default:throw std::out_of_range("GuiButton visual slot");}
}
void GuiButton::setVisual(std::size_t slot,GuiVisual* v) {
    auto& r=buttonRecord();
    switch(slot){case 0:r.upVisual=v;break;case 1:r.downVisual=v;break;case 2:r.hiliteVisual=v;break;
        case 3:r.grayedVisual=v;break;default:throw std::out_of_range("GuiButton visual slot");}
}
void GuiButton::setClickSound(const char* name) {
    auto& provider=buttonContext().lifecycle.soundNames;
    const auto old=buttonRecord().clickSound;const auto acquired=provider->Acquire(name);
    buttonRecord().clickSound=acquired;if(old!=-1)provider->Release(old);
}
GuiVisual* GuiButton::findVisual(std::int32_t& requested,bool required) {
    auto& lookup=context().lookup;
    if(required)return static_cast<GuiVisual*>(RequireWidgetVisual(record(),requested,lookup));
    if(auto* found=FindWidgetVisual(record(),requested,lookup))return static_cast<GuiVisual*>(found);
    for(std::size_t slot=0;slot<4;++slot)if(auto* v=visual(slot))
        if(auto* found=lookup.findVisual(lookup.context,v,requested))return static_cast<GuiVisual*>(found);
    return nullptr;
}
void bindGuiButtonLuaContext(lua_State* s,GuiButtonLuaContext& c) {
    if(&guiNodeLuaContext(s)!=&c.node||!c.node.handlerNames||
       std::strcmp(c.node.handlerNames->Name(c.buttonClass),"CLSID_GuiButton")||
       &c.lifecycle.hubs!=&c.node.events||&c.control.handlers!=&c.node.events||
       &c.lifecycle.destruction!=&c.node.destruction||
       &c.lifecycle.eventNames!=&c.control.eventNames||&c.lifecycle.soundNames!=&c.control.soundNames)
        throw std::invalid_argument("GuiButton requires shared Node/control/lifecycle providers and actual class ID");
    lua_pushlightuserdata(s,&contextKey);lua_pushlightuserdata(s,&c);lua_rawset(s,LUA_REGISTRYINDEX);
}
GuiButtonLuaContext& guiButtonLuaContext(lua_State* s) {
    lua_pushlightuserdata(s,&contextKey);lua_rawget(s,LUA_REGISTRYINDEX);
    auto* c=static_cast<GuiButtonLuaContext*>(lua_touserdata(s,-1));lua_pop(s,1);
    if(!c)throw std::logic_error("GuiButton context missing");return *c;
}
GuiButton* readGuiButtonLua(lua_State* s,int index) {
    auto* node=readGuiNodeLua(s,index);if(!node)return nullptr;
    auto* button=dynamic_cast<GuiButton*>(node);
    if(!button)luaL_typerror(s,index,"GuiButton");return button;
}
void pushGuiButtonLua(lua_State* s,GuiButton* b) {pushGuiNodeLua(s,b);}
int registerGuiButtonLuaBindings(lua_State* s) {
    (void)guiButtonLuaContext(s);
    lua_getglobal(s,"GuiNode");if(!lua_istable(s,-1))return luaL_error(s,"GuiNode must be registered before GuiButton");lua_pop(s,1);
    lua_newtable(s);const int methods=lua_gettop(s);lua_pushvalue(s,methods);lua_setglobal(s,"GuiButton");
    lua_getglobal(s,"GuiNode");CopyTable(s,methods);
    luaL_newmetatable(s,"GuiButton");const int meta=lua_gettop(s);
    luaL_getmetatable(s,"GuiNode");CopyTable(s,meta);
    lua_pushliteral(s,"__name");lua_pushliteral(s,"GuiButton");lua_rawset(s,meta);
    lua_pushliteral(s,"__parent");lua_pushliteral(s,"GuiNode");lua_rawset(s,meta);
    lua_pushliteral(s,"__metatable");lua_pushvalue(s,methods);lua_rawset(s,meta);
    Field(s,methods,"new",New);
    const luaL_reg entries[]{
        {"getUpVisual",GetVisual<0>},{"getDownVisual",GetVisual<1>},{"getHiliteVisual",GetVisual<2>},{"getGrayedVisual",GetVisual<3>},
        {"setUpVisual",SetVisual<0>},{"setDownVisual",SetVisual<1>},{"setHiliteVisual",SetVisual<2>},{"setGrayedVisual",SetVisual<3>},
        {"setClickSound",SetSound},{nullptr,nullptr}};
    for(auto* e=entries;e->name;++e)Field(s,methods,e->name,e->func);
    lua_newtable(s);Field(s,lua_gettop(s),"__call",New);lua_setmetatable(s,methods);lua_pop(s,2);return 0;
}
int registerGuiButtonLuaBindings(lua_State* s,GuiButtonLuaContext& c) {bindGuiButtonLuaContext(s,c);return registerGuiButtonLuaBindings(s);}
}
