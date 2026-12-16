#include "GuiButtonRendererLua.h"
#include "StdGuiBoxVisualLua.h"
#include <cstring>
#include <cstdio>
#include <memory>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::gui {
namespace {
char contextKey;
GuiButtonRendererLuaContext& Context(lua_State* s) {
    lua_pushlightuserdata(s,&contextKey);lua_rawget(s,LUA_REGISTRYINDEX);
    auto* c=static_cast<GuiButtonRendererLuaContext*>(lua_touserdata(s,-1));lua_pop(s,1);
    if(!c)throw std::logic_error("GuiButtonRendererLuaContext is not bound");
    return *c;
}
void Assign(GuiVisual*& slot,GuiVisual* value) {
    if(value&&!value->alive())throw std::logic_error("deleted GuiVisual attachment");
    slot=value; // raw overwrite, no displaced deletion/ref or ownership-byte write
}
void Destroy(GuiVisual*& slot) {
    if(slot)delete slot;slot=nullptr;
}
StdGuiButtonRenderer& Self(lua_State* s) {
    auto* value=readGuiButtonRendererLua(s,1);
    if(!value){luaL_error(s,"deleted StdGuiButtonRenderer");throw std::logic_error("Lua error returned");}
    return *value;
}
int New(lua_State* s) {
    lua_remove(s,1); // generated 00821E04 removes implicit class, ignores args
    pushGuiRendererFactoryLua(s,new StdGuiButtonRenderer(Context(s)));return 1;
}
template<int slot> int Get(lua_State* s) {
    auto& r=Self(s);
    GuiVisual* v=slot==0?r.UpVisual():slot==1?r.DownVisual():slot==2?r.HiliteVisual():r.GrayedVisual();
    if(v)Context(s).visuals.push(s,v);else lua_pushnil(s);return 1;
}
template<int slot> int Set(lua_State* s) {
    auto& r=Self(s);auto* v=lua_isnil(s,2)?nullptr:Context(s).visuals.read(s,2);
    if constexpr(slot==0)r.SetUpVisual(v);
    else if constexpr(slot==1)r.SetDownVisual(v);
    else if constexpr(slot==2)r.SetHiliteVisual(v);
    else r.SetGrayedVisual(v);
    return 0;
}
int ToString(lua_State* s) {
    auto* r=readGuiButtonRendererLua(s,1);
    char text[96];
    if(r)std::snprintf(text,sizeof(text),"<StdGuiButtonRenderer (%X)>",static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(r)));
    else std::snprintf(text,sizeof(text),"<StdGuiButtonRenderer (NULL)>");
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

StdGuiButtonRenderer::StdGuiButtonRenderer(GuiButtonRendererLuaContext& c)
    :GuiRendererFactory(c.objects,0x9ec520),context_(c) {}
StdGuiButtonRenderer::~StdGuiButtonRenderer() noexcept(false) {
    Destroy(up_);Destroy(down_);Destroy(hilite_);Destroy(grayed_);
}
const char* StdGuiButtonRenderer::ClassName() const {return "StdGuiButtonRenderer";}
void StdGuiButtonRenderer::SetUpVisual(GuiVisual* v){Assign(up_,v);}
void StdGuiButtonRenderer::SetDownVisual(GuiVisual* v){Assign(down_,v);}
void StdGuiButtonRenderer::SetHiliteVisual(GuiVisual* v){Assign(hilite_,v);}
void StdGuiButtonRenderer::SetGrayedVisual(GuiVisual* v){Assign(grayed_,v);}

void StdGuiButtonRenderer::Draw(WidgetEventFallbackRecord& widget,
    events::EventRecord& event,WidgetEventFallbackContext& services) {
    auto& bridge=context_.button;
    if(!bridge.handlerNames||!bridge.isClass||!bridge.record)
        throw std::logic_error("StdGuiButtonRenderer typed Button family bridge is not bound");
    if(!services.updateVisual||!services.drawVisual||!services.dispatchWidget)
        throw std::logic_error("StdGuiButtonRenderer draw services are not bound");
    const auto classId=bridge.buttonClass;
    bridge.handlerNames->AddRef(classId);
    const bool buttonFamily=bridge.isClass(bridge.context,widget,classId);
    GuiButtonControlRecord* button=nullptr;
    if(buttonFamily) {
        button=bridge.record(bridge.context,widget);
        if(!button||&button->node!=&widget)
            throw std::logic_error("Button family bridge returned an incompatible live record");
    }
    const bool grayed=button&&(widget.flagsF8&8)!=0;
    auto updateDraw=[&](GuiVisual* v) {
        if(v) {
            services.updateVisual(services.context,v,widget.metrics,widget.geometry);
            services.drawVisual(services.context,v,event);
        }
    };
    // Native reloads owning renderer slots after their update callback.
    if(BackVisual()&&!grayed) {
        services.updateVisual(services.context,BackVisual(),widget.metrics,widget.geometry);
        services.drawVisual(services.context,BackVisual(),event);
    }
    if(grayed_) { // actual renderer +24 presence does not imply disabled state
        if(grayed) {
            services.updateVisual(services.context,grayed_,widget.metrics,widget.geometry);
            services.drawVisual(services.context,grayed_,event);
        }
    }
    if(button&&!grayed) {
        auto* v=(widget.flagsF8&2)||button->properties.checked?down_:
            (widget.flagsF8&4)?hilite_:up_;
        updateDraw(v);
    }
    if(widget.firstVisual&&!grayed)services.drawVisual(services.context,widget.firstVisual,event);
    if(button) {
        void* v=(widget.flagsF8&2)||button->properties.checked?button->downVisual:
            (widget.flagsF8&4)?button->hiliteVisual:button->upVisual;
        // 00602FDC..00602FEC: BOTH disabled and renderer grayed slot required.
        if(grayed&&grayed_)v=button->grayedVisual;
        updateDraw(static_cast<GuiVisual*>(v));
    }
    auto count=widget.children.count;
    for(std::int32_t index=0;index<count;++index) {
        auto** children=reinterpret_cast<WidgetEventFallbackRecord**>(widget.children.data);
        if(children[index]) {
            services.dispatchWidget(services.context,*children[index],event,nullptr);
            count=widget.children.count;
        }
    }
    if(FrontVisual()&&!grayed) {
        services.updateVisual(services.context,FrontVisual(),widget.metrics,widget.geometry);
        services.drawVisual(services.context,FrontVisual(),event);
    }
    if(widget.secondVisual&&!grayed)services.drawVisual(services.context,widget.secondVisual,event);
}

void bindGuiButtonRendererLuaContext(lua_State* s,GuiButtonRendererLuaContext& c) {
    if(!c.visuals.read||!c.visuals.push)throw std::invalid_argument("live GuiVisual bridge required");
    lua_pushlightuserdata(s,&contextKey);lua_pushlightuserdata(s,&c);lua_rawset(s,LUA_REGISTRYINDEX);
}
StdGuiButtonRenderer* readGuiButtonRendererLua(lua_State* s,int index) {
    auto* base=readGuiRendererFactoryLua(s,index);
    if(!base)return nullptr;
    auto* r=dynamic_cast<StdGuiButtonRenderer*>(base);
    if(!r)luaL_typerror(s,index,"StdGuiButtonRenderer");
    return r;
}
int registerGuiButtonRendererLuaBindings(lua_State* s) {
    (void)Context(s);
    lua_getglobal(s,"StdGuiButtonRenderer");const bool exists=!lua_isnil(s,-1);lua_pop(s,1);
    if(exists)return luaL_error(s,"StdGuiButtonRenderer is already registered");
    lua_getglobal(s,"GuiRenderer");
    if(!lua_istable(s,-1))return luaL_error(s,"GuiRenderer must be registered before StdGuiButtonRenderer");
    const int base=lua_gettop(s);
    lua_newtable(s);const int methods=lua_gettop(s);
    lua_pushnil(s);while(lua_next(s,base)) {
        lua_pushvalue(s,-2);lua_pushvalue(s,-2);lua_rawset(s,methods);lua_pop(s,1);
    }
    Field(s,methods,"new",New);
    Field(s,methods,"getUpVisual",Get<0>);Field(s,methods,"setUpVisual",Set<0>);
    Field(s,methods,"getDownVisual",Get<1>);Field(s,methods,"setDownVisual",Set<1>);
    Field(s,methods,"getHiliteVisual",Get<2>);Field(s,methods,"setHiliteVisual",Set<2>);
    Field(s,methods,"getGrayedVisual",Get<3>);Field(s,methods,"setGrayedVisual",Set<3>);
    luaL_newmetatable(s,"StdGuiButtonRenderer");const int meta=lua_gettop(s);
    luaL_getmetatable(s,"GuiRenderer");const int baseMeta=lua_gettop(s);
    for(const char* key:{"__eq","__index","__newindex","__gc"})CopyField(s,meta,baseMeta,key);
    lua_pop(s,1);
    Field(s,meta,"__tostring",ToString);
    lua_pushliteral(s,"__name");lua_pushliteral(s,"StdGuiButtonRenderer");lua_rawset(s,meta);
    lua_pushliteral(s,"__parent");lua_pushliteral(s,"GuiRenderer");lua_rawset(s,meta);
    lua_pushliteral(s,"__metatable");lua_pushvalue(s,methods);lua_rawset(s,meta);
    lua_newtable(s);Field(s,lua_gettop(s),"__call",New);lua_setmetatable(s,methods);
    lua_pushvalue(s,methods);lua_setglobal(s,"StdGuiButtonRenderer");
    lua_pop(s,3);return 0;
}
int registerGuiButtonRendererLuaBindings(lua_State* s,GuiButtonRendererLuaContext& c) {
    bindGuiButtonRendererLuaContext(s,c);return registerGuiButtonRendererLuaBindings(s);
}
StdGuiButtonRenderer* registerDefaultGuiButtonRenderer(GuiButtonRendererLuaContext& c,
    GuiRendererLuaRegistry& registry,GuiVisualLuaContext& visual) {
    auto r=std::make_unique<StdGuiButtonRenderer>(c);
    auto box=[&](std::uint32_t color,float border) {
        auto v=std::make_unique<StdGuiBoxVisual>(visual);
        v->backColor=color;v->borderColor=0xff000000;v->borderThickness=border;
        v->layout().properties.geometry.width.parentWidthPercent=100;
        v->layout().properties.geometry.height.parentHeightPercent=100;
        return v;
    };
    r->SetUpVisual(box(0xffb4b4b4,1).release());
    r->SetDownVisual(box(0xffaaaaaa,2).release());
    r->SetHiliteVisual(box(0xffc8c8c8,1).release());
    registry.Add("StdButton",r.get());
    return r.release(); // borrowed registry owner; unique_ptr is not a ref owner
}
} // namespace lrc::gui
