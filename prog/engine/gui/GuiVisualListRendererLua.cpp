#include "GuiVisualListRendererLua.h"
#include "WidgetGeometry.h"
#include "GuiTextArithmetic.h"
#include "StdGuiBoxVisualLua.h"
#include <cstring>
#include <cstdio>
#include <memory>
#include <utility>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::gui {
namespace {
char contextKey;
GuiVisualListRendererLuaContext& Context(lua_State* s) {
    lua_pushlightuserdata(s,&contextKey);lua_rawget(s,LUA_REGISTRYINDEX);
    auto* c=static_cast<GuiVisualListRendererLuaContext*>(lua_touserdata(s,-1));lua_pop(s,1);
    if(!c)throw std::logic_error("GuiVisualListRendererLuaContext is not bound");
    return *c;
}
void Assign(GuiVisual*& slot,GuiVisual* value) {
    if(value&&!value->alive())throw std::logic_error("deleted GuiVisual attachment");
    slot=value; // raw overwrite, no displaced deletion/ref or ownership-byte write
}
void Destroy(GuiVisual*& slot) {
    if(slot)delete slot;slot=nullptr;
}
StdGuiVisualListRenderer& Self(lua_State* s) {
    auto* value=readGuiVisualListRendererLua(s,1);
    if(!value){luaL_error(s,"deleted StdGuiVisualListRenderer");throw std::logic_error("Lua error returned");}
    return *value;
}
int New(lua_State* s) {
    lua_remove(s,1); // generated 0082E8C4 removes implicit class, ignores args
    pushGuiRendererFactoryLua(s,new StdGuiVisualListRenderer(Context(s)));return 1;
}
template<bool mouse> int Get(lua_State* s) {
    auto& r=Self(s);auto* v=mouse?r.MouseHilight():r.SelectedHilight();
    if(v)Context(s).visuals.push(s,v);else lua_pushnil(s);return 1;
}
template<bool mouse> int Set(lua_State* s) {
    auto& r=Self(s);auto* v=lua_isnil(s,2)?nullptr:Context(s).visuals.read(s,2);
    if constexpr(mouse)r.SetMouseHilight(v);else r.SetSelectedHilight(v);return 0;
}
int ToString(lua_State* s) {
    auto* r=readGuiVisualListRendererLua(s,1);
    char text[96];
    if(r)std::snprintf(text,sizeof(text),"<StdGuiVisualListRenderer (%X)>",static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(r)));
    else std::snprintf(text,sizeof(text),"<StdGuiVisualListRenderer (NULL)>");
    lua_pushstring(s,text);
    return 1;
}
void CopyField(lua_State* s,int destination,int source,const char* name) {
    lua_pushstring(s,name);lua_pushstring(s,name);lua_rawget(s,source);lua_rawset(s,destination);
}
void Field(lua_State* s,int table,const char* name,lua_CFunction f) {
    lua_pushstring(s,name);lua_pushcfunction(s,f);lua_rawset(s,table);
}
}

GuiVisualListCoreRendererView::GuiVisualListCoreRendererView(GuiVisualListCore& core,
    void* services,void (*layout)(void*,GuiVisualListRecord&))
    :core_(core),services_(services),layout_(layout) {
    if(!layout_)throw std::invalid_argument("actual VisualList +C4 layout endpoint required");
}
WidgetEventFallbackRecord& GuiVisualListCoreRendererView::node(){return core_.record().node;}
void GuiVisualListCoreRendererView::updateLayout(){layout_(services_,core_.record());}
text_arithmetic::Extended GuiVisualListCoreRendererView::borderInset(){
    auto& r=core_.record();return EvaluateWidgetVertical(r.borderSize,r.node.metrics,&r.node.geometry.rectangle);
}
std::uint32_t GuiVisualListCoreRendererView::itemCount() const{return static_cast<std::uint32_t>(core_.record().items.storage.count);}
std::int32_t GuiVisualListCoreRendererView::mouseIndex() const{return core_.record().mouseIndex;}
GuiVisual* GuiVisualListCoreRendererView::item(std::int32_t index){return core_.Item(index);}
std::int32_t GuiVisualListCoreRendererView::selectedRecordCount() const{return core_.record().selection.storage.count;}
GuiVisualListSelectedDrawRecord GuiVisualListCoreRendererView::selectedRecord(std::int32_t index){
    auto& r=core_.record();auto& storage=r.selectionGeometry.storage;
    if(index<0||index>=r.selection.storage.count||index>=storage.count||!storage.data)
        throw std::logic_error("incompatible live VisualList selection geometry extent");
    const auto& record=reinterpret_cast<const GuiVisualListSelectionGeometry*>(storage.data)[index];
    return {record.visible,record.geometry.rectangle};
}
std::int32_t GuiVisualListCoreRendererView::firstVisible() const{return core_.record().firstVisible;}
std::int32_t GuiVisualListCoreRendererView::lastVisible() const{return core_.record().lastVisible;}

StdGuiVisualListRenderer::StdGuiVisualListRenderer(GuiVisualListRendererLuaContext& c)
    :GuiRendererFactory(c.objects,0x009e5544),context_(c) {}
StdGuiVisualListRenderer::~StdGuiVisualListRenderer() noexcept(false){Destroy(selected_);Destroy(mouse_);}
const char* StdGuiVisualListRenderer::ClassName() const{return "StdGuiVisualListRenderer";}
void StdGuiVisualListRenderer::SetSelectedHilight(GuiVisual* v){Assign(selected_,v);}
void StdGuiVisualListRenderer::SetMouseHilight(GuiVisual* v){Assign(mouse_,v);}
void StdGuiVisualListRenderer::Draw(WidgetEventFallbackRecord& widget,events::EventRecord& event,
    WidgetEventFallbackContext& services) {
    auto* bridge=context_.list;
    if(!bridge||!bridge->handlerNames||!bridge->isClass||!bridge->view)
        throw std::logic_error("VisualList renderer requires agreed live typed list services");
    const auto id=bridge->visualListClass;bridge->handlerNames->AddRef(id);
    if(!bridge->isClass(bridge->context,widget,id))
        throw std::logic_error("StdGuiVisualListRenderer requires an actual VisualList family");
    auto* view=bridge->view(bridge->context,widget);
    if(!view||&view->node()!=&widget)throw std::logic_error("incompatible live VisualList view");
    if(!context_.clips||!context_.clipBindings||!context_.clipBindings->flush||!context_.clipBindings->setViewport)
        throw std::logic_error("VisualList renderer requires real clipping services");
    if(!services.updateVisual||!services.drawVisual)
        throw std::logic_error("VisualList renderer requires real visual update/draw services");
    auto update=[&](GuiVisual* visual,const WidgetGeometryRectangle& rectangle) {
        WidgetGeometryRecord geometry{};geometry.rectangle=rectangle;
        services.updateVisual(services.context,visual,widget.metrics,geometry);
    };
    auto draw=[&](void* visual){services.drawVisual(services.context,visual,event);};
    if(BackVisual()) {update(BackVisual(),widget.geometry.rectangle);draw(BackVisual());}
    if(widget.firstVisual)draw(widget.firstVisual);
    view->updateLayout();
    using namespace text_arithmetic;
    const auto border=view->borderInset();const auto& rectangle=widget.geometry.rectangle;
    GuiTextRectangle clip{
        Store(AddMemory(border,rectangle.x)),Store(AddMemory(border,rectangle.y)),
        Store(Subtract(AddMemory(Load(rectangle.x),rectangle.width),border)),
        Store(Subtract(AddMemory(Load(rectangle.y),rectangle.height),border))};
    // 005CD8E4: only ordered greater swaps; NaN leaves endpoints unchanged.
    if(Greater(Load(clip.left),Load(clip.right)))std::swap(clip.left,clip.right);
    if(Greater(Load(clip.top),Load(clip.bottom)))std::swap(clip.top,clip.bottom);
    PushGuiClipRectangle(*context_.clips,*context_.clipBindings,&clip);
    if(mouse_) {
        const auto index=view->mouseIndex();
        if(index>=0) {
            auto* item=view->item(index);
            if(!item)throw std::logic_error("invalid live VisualList mouse item");
            update(mouse_,item->layout().properties.geometry.rectangle);draw(mouse_);
        }
    }
    if(selected_ && view->itemCount()!=0) {
        auto count=view->selectedRecordCount();
        for(std::int32_t index=0;index<count;++index) {
            const auto record=view->selectedRecord(index);
            if(record.selected) {
                update(selected_,record.rectangle);draw(selected_);
                count=view->selectedRecordCount();
            }
        }
    }
    if(view->itemCount()!=0) {
        const auto first=view->firstVisible(),last=view->lastVisible();
        for(auto index=first;index<=last;) {
            auto* item=view->item(index);
            if(!item)throw std::logic_error("invalid live VisualList visible item");
            draw(item);
            if(index==last)break; // avoid host signed overflow after final draw
            ++index;
        }
    }
    PopGuiClipRectangle(*context_.clips,*context_.clipBindings);
    if(FrontVisual()) {update(FrontVisual(),widget.geometry.rectangle);draw(FrontVisual());}
    if(widget.secondVisual)draw(widget.secondVisual);
}

void bindGuiVisualListRendererLuaContext(lua_State* s,GuiVisualListRendererLuaContext& c) {
    if(!c.visuals.read||!c.visuals.push)throw std::invalid_argument("live GuiVisual bridge required");
    lua_pushlightuserdata(s,&contextKey);lua_pushlightuserdata(s,&c);lua_rawset(s,LUA_REGISTRYINDEX);
}
StdGuiVisualListRenderer* readGuiVisualListRendererLua(lua_State* s,int index) {
    auto* base=readGuiRendererFactoryLua(s,index);
    if(!base)return nullptr;
    auto* r=dynamic_cast<StdGuiVisualListRenderer*>(base);
    if(!r)luaL_typerror(s,index,"StdGuiVisualListRenderer");
    return r;
}
int registerGuiVisualListRendererLuaBindings(lua_State* s) {
    (void)Context(s);
    lua_getglobal(s,"StdGuiVisualListRenderer");const bool exists=!lua_isnil(s,-1);lua_pop(s,1);
    if(exists)return luaL_error(s,"StdGuiVisualListRenderer is already registered");
    lua_getglobal(s,"GuiRenderer");
    if(!lua_istable(s,-1))return luaL_error(s,"GuiRenderer must be registered before StdGuiVisualListRenderer");
    const int base=lua_gettop(s);
    lua_newtable(s);const int methods=lua_gettop(s);
    lua_pushnil(s);while(lua_next(s,base)) {
        lua_pushvalue(s,-2);lua_pushvalue(s,-2);lua_rawset(s,methods);lua_pop(s,1);
    }
    Field(s,methods,"new",New);
    Field(s,methods,"getSelectedHilight",Get<false>);Field(s,methods,"setSelectedHilight",Set<false>);
    Field(s,methods,"getMouseHilight",Get<true>);Field(s,methods,"setMouseHilight",Set<true>);
    luaL_newmetatable(s,"StdGuiVisualListRenderer");const int meta=lua_gettop(s);
    luaL_getmetatable(s,"GuiRenderer");const int baseMeta=lua_gettop(s);
    for(const char* key:{"__eq","__index","__newindex","__gc"})CopyField(s,meta,baseMeta,key);
    lua_pop(s,1);
    Field(s,meta,"__tostring",ToString);
    lua_pushliteral(s,"__name");lua_pushliteral(s,"StdGuiVisualListRenderer");lua_rawset(s,meta);
    lua_pushliteral(s,"__parent");lua_pushliteral(s,"GuiRenderer");lua_rawset(s,meta);
    lua_pushliteral(s,"__metatable");lua_pushvalue(s,methods);lua_rawset(s,meta);
    lua_newtable(s);Field(s,lua_gettop(s),"__call",New);lua_setmetatable(s,methods);
    lua_pushvalue(s,methods);lua_setglobal(s,"StdGuiVisualListRenderer");
    lua_pop(s,3);return 0;
}
int registerGuiVisualListRendererLuaBindings(lua_State* s,GuiVisualListRendererLuaContext& c) {
    bindGuiVisualListRendererLuaContext(s,c);return registerGuiVisualListRendererLuaBindings(s);
}
StdGuiVisualListRenderer* registerDefaultGuiVisualListRenderer(GuiVisualListRendererLuaContext& c,
    GuiRendererLuaRegistry& registry,GuiVisualLuaContext& visual) {
    auto r=std::make_unique<StdGuiVisualListRenderer>(c);
    auto box=[&](std::uint32_t color,float border) {
        auto v=std::make_unique<StdGuiBoxVisual>(visual);
        v->backColor=color;v->borderColor=0xff000000;v->borderThickness=border;
        v->layout().properties.geometry.width.parentWidthPercent=100;
        v->layout().properties.geometry.height.parentHeightPercent=100;
        return v;
    };
    r->SetBackVisual(box(0xff787878,1).release());
    static_cast<StdGuiBoxVisual*>(r->BackVisual())->borderColor=0xff101010;
    r->SetSelectedHilight(box(0xff646464,0).release());
    registry.Add("StdVisualList",r.get());
    return r.release(); // borrowed registry owner; unique_ptr is not a ref owner
}
} // namespace lrc::gui
