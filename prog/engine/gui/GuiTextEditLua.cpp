#include "GuiTextEditLua.h"
#include "GuiTextEditLuaProperties.h"
#include <cstring>
#include <cstdio>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
int New(lua_State* s) {
    lua_remove(s,1);
    pushOwnedGuiNodeLua(s,new GuiTextEditNode(guiTextEditLuaContext(s)));
    return 1;
}
int ToString(lua_State* s) {
    auto* node=readGuiTextEditLua(s,1);
    if(!node){lua_pushliteral(s,"<GuiTextEdit (NULL)>");return 1;}
    char pointer[16];std::snprintf(pointer,sizeof(pointer),"%X",
        static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(&node->record())));
    const char* name=node->context().destruction.objectNames->Name(
        static_cast<std::int32_t>(node->record().opaque190));
    lua_pushfstring(s,"<GuiTextEdit (%s) '%s'>",pointer,name?name:"");return 1;
}
void Field(lua_State* s,int table,const char* key,lua_CFunction value) {
    lua_pushstring(s,key);lua_pushcfunction(s,value);lua_rawset(s,table);
}
void CopyTable(lua_State* s,int target) {
    lua_pushnil(s);
    while(lua_next(s,-2)) {
        lua_pushvalue(s,-2);lua_pushvalue(s,-2);lua_rawset(s,target);lua_pop(s,1);
    }
    lua_pop(s,1);
}
}
struct GuiTextEditNode::Storage {
    GuiTextEditLuaContext& context;
    std::unique_ptr<GuiTextEdit> editor;
    GuiTextEdit* endpoint; // borrowed; remains available during real teardown
    explicit Storage(GuiTextEditLuaContext& c):context(c),editor(std::make_unique<GuiTextEdit>(c.editor)),endpoint(editor.get()) {}
};
GuiTextEditNode::GuiTextEditNode(GuiTextEditLuaContext& c):GuiTextEditNode(c,std::make_shared<Storage>(c)) {}
GuiTextEditNode::GuiTextEditNode(GuiTextEditLuaContext& c,std::shared_ptr<Storage> storage):
    GuiNode(c.node,std::shared_ptr<WidgetEventFallbackRecord>(storage,&storage->editor->record().node),
        [](WidgetEventFallbackRecord&,void* p) {
            // Real derived String/border/base teardown and allocator release.
            // Storage survives via the base alias until this callback completes.
            auto& retainedStorage=*static_cast<Storage*>(p);
            auto* owner=retainedStorage.editor.release();delete owner;
            retainedStorage.endpoint=nullptr;
        },storage.get()),storage_(storage.get()) {}
GuiTextEditNode::~GuiTextEditNode() noexcept(false) {propertyCache().reset(nullptr,nullptr);}
GuiTextEdit& GuiTextEditNode::editor() noexcept {return *storage_->endpoint;}
GuiTextEditLuaContext& GuiTextEditNode::textEditContext() noexcept {return storage_->context;}
dagor::script::PropertyAccess& GuiTextEditNode::properties() {
    auto& cache=propertyCache();
    if(!cache.get()) {
        const auto descriptor=createGuiTextEditLuaPropertyDescriptor(*this);
        cache.reset(descriptor.access,descriptor.owner);
    }
    return *cache.get();
}
std::int32_t GuiTextEditNode::dispatch(events::EventRecord& event) {return editor().Dispatch(event);}
void GuiTextEditNode::initControlHandlers() {editor().InitializeControlHandlers();}
void GuiTextEditNode::setLuaWrapperOwned(bool owned) {editor().record().luaOwned204=owned?1:0;}
std::int32_t GuiTextEditNode::acquireHandlerClass() {
    auto& c=textEditContext();c.node.handlerNames->AddRef(c.textEditClass);return c.textEditClass;
}
bool GuiTextEditNode::isHandlerClass(std::int32_t consumed) {
    auto& c=textEditContext();auto& names=*c.node.handlerNames;
    const auto* candidate=names.Name(consumed);
    names.AddRef(c.textEditClass);const bool match=candidate==names.Name(c.textEditClass);
    bool result=match;
    if(!match){names.AddRef(consumed);result=GuiNode::isHandlerClass(consumed);}
    if(c.textEditClass!=-1)names.Release(c.textEditClass);
    if(consumed!=-1)names.Release(consumed);
    return result;
}
void bindGuiTextEditLuaContext(lua_State* s,GuiTextEditLuaContext& c) {
    if(&guiNodeLuaContext(s)!=&c.node||!c.node.handlerNames||
       std::strcmp(c.node.handlerNames->Name(c.textEditClass),"CLSID_GuiTextEdit")||
       &c.editor.events!=&c.node.events||&c.editor.destruction!=&c.node.destruction||
       &c.editor.strings!=&c.node.strings||&c.editor.names!=&c.editor.controls.names)
        throw std::invalid_argument("TextEdit Lua requires shared genuine Node/editor providers and class ID");
    lua_pushlightuserdata(s,&contextKey);lua_pushlightuserdata(s,&c);lua_rawset(s,LUA_REGISTRYINDEX);
}
GuiTextEditLuaContext& guiTextEditLuaContext(lua_State* s) {
    lua_pushlightuserdata(s,&contextKey);lua_rawget(s,LUA_REGISTRYINDEX);
    auto* c=static_cast<GuiTextEditLuaContext*>(lua_touserdata(s,-1));lua_pop(s,1);
    if(!c)throw std::logic_error("TextEdit Lua context missing");return *c;
}
GuiTextEditNode* readGuiTextEditLua(lua_State* s,int index) {
    auto* node=readGuiNodeLua(s,index);if(!node)return nullptr;
    auto* edit=dynamic_cast<GuiTextEditNode*>(node);
    if(!edit)luaL_typerror(s,index,"GuiTextEdit");return edit;
}
void pushGuiTextEditLua(lua_State* s,GuiTextEditNode* node) {pushGuiNodeLua(s,node);}
int registerGuiTextEditLuaBindings(lua_State* s) {
    (void)guiTextEditLuaContext(s);
    lua_getglobal(s,"GuiNode");
    if(!lua_istable(s,-1))return luaL_error(s,"GuiNode must precede GuiTextEdit");lua_pop(s,1);
    lua_newtable(s);const int methods=lua_gettop(s);
    lua_pushvalue(s,methods);lua_setglobal(s,"GuiTextEdit");
    lua_getglobal(s,"GuiNode");CopyTable(s,methods);
    luaL_newmetatable(s,"GuiTextEdit");const int meta=lua_gettop(s);
    luaL_getmetatable(s,"GuiNode");CopyTable(s,meta);
    lua_pushliteral(s,"__name");lua_pushliteral(s,"GuiTextEdit");lua_rawset(s,meta);
    lua_pushliteral(s,"__parent");lua_pushliteral(s,"GuiNode");lua_rawset(s,meta);
    lua_pushliteral(s,"__metatable");lua_pushvalue(s,methods);lua_rawset(s,meta);
    Field(s,meta,"__tostring",ToString);
    Field(s,methods,"new",New);
    lua_newtable(s);Field(s,lua_gettop(s),"__call",New);lua_setmetatable(s,methods);
    lua_pop(s,2);return 0;
}
int registerGuiTextEditLuaBindings(lua_State* s,GuiTextEditLuaContext& c) {
    bindGuiTextEditLuaContext(s,c);return registerGuiTextEditLuaBindings(s);
}
}
