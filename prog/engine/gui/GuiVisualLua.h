#pragma once
#include "WidgetVisualState.h"
#include "../ScriptSys/LuaObjectBinding.h"
#include <memory>

namespace lrc::gui {
class GuiVisual;
struct GuiGraph;
struct GuiVisualLuaContext {
    WidgetVisualRuntime& visual;
    dagor::script::LuaPropertyCodec& codec;
    void* services;
    // Genuine host endpoints; callbacks must perform the requested service or throw.
    void (*overrideResolution)(void*, GuiVisual&, int, int);
    void (*drawBox)(void*, const WidgetGeometryRectangle&, std::uint32_t,
                    std::uint32_t, float);
    GuiVisual* (*visualForLayout)(void*, WidgetLayoutNode*) = nullptr;
    dagor::script::PropertyAccess* (*childProperties)(void*, GuiVisual&) = nullptr;
    void (*drawGraph)(void*, const WidgetGeometryRectangle&, const GuiGraph&) = nullptr;
};

// Semantic facade, NOT a native vtable overlay or DObject. Native visuals use
// ownership transfer and deleting destructors; only property caches are DObjects.
class GuiVisual {
public:
    explicit GuiVisual(GuiVisualLuaContext&);
    virtual ~GuiVisual() noexcept(false);
    virtual const char* ClassName() const;
    WidgetLayoutNode& layout() noexcept { return layout_; }
    GuiVisualLuaContext& context() noexcept { return context_; }
    virtual dagor::script::PropertyAccess& properties();
    virtual void draw(void* drawingContext);
    virtual void update(const WidgetGeometryMetrics*, const WidgetGeometryRectangle*);
    virtual WidgetLayoutNode* find(std::int32_t&);
    virtual WidgetLayoutNode* require(std::int32_t&);
    // Native vtable slot +20 (004010C4 RET 4 in the base; 005E42F0 stores [+14C] in StdGuiPictureVisual, 005E3A00 in
    // StdGuiSimpleTextVisual, 0088DFB0 [+EC] in GuiMorphingVisual). GuiMorphingVisual's crossfade drives it per subtree.
    virtual void setColorMultiplier(float) {}
    void adopt(); // explicit byte-clearing adapter; native renderer setters do not call it
    void dispose(); // explicit delete; invalidates shared Lua handles
    bool alive() const noexcept { return alive_; }
    struct LuaHandle { GuiVisual* visual; };
    std::shared_ptr<LuaHandle> handle() const noexcept { return handle_; }
protected:
    GuiVisualLuaContext& context_;
    WidgetLayoutNode layout_{};
private:
    bool alive_ = true;
    std::shared_ptr<LuaHandle> handle_;
    dagor::script::PropertyCache properties_;
};
void bindGuiVisualLuaContext(lua_State*, GuiVisualLuaContext&);
GuiVisualLuaContext& guiVisualLuaContext(lua_State*);
int registerGuiVisualLuaBindings(lua_State*); // 0087096C
int registerGuiVisualLuaBindings(lua_State*, GuiVisualLuaContext&);
GuiVisual* readGuiVisualLua(lua_State*, int);
// Borrows object; clears ownership byte (native toLua). Caller keeps it alive.
void pushGuiVisualLua(lua_State*, GuiVisual*);
// Constructor-only wrapper: records native constructor ownership byte = 1.
// Raw native registrars install no __gc. Host GC only tears down handle storage.
void pushOwnedGuiVisualLua(lua_State*, GuiVisual*);
// Shared class protocol used by the derived registrar, not a startup registrar.
void registerGuiVisualLuaClass(lua_State*, const char*, const char*, int (*)(lua_State*));
}
