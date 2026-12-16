#pragma once
#include "GuiVisualListCore.h"
#include "GuiEventLua.h"

namespace lrc::gui {
// One producer type: core and Lua must share the complete native 0x24 extent.
using GuiVisualListEventRecord = GuiVisualListItemEventRecord;
struct GuiVisualListEventLuaContext {
    GuiEventLuaContext& base;
    foundation::GlobalNameMap*& eventNames; // current 009A1E24, not captured
};
// Explicit producer initialization; index is REQUIRED, never defaulted.
void InitializeGuiVisualListEvent(GuiVisualListEventRecord&, std::int32_t,
    void* sender, GuiVisual*, std::int32_t index, foundation::GlobalNameMap&);
void DestroyGuiVisualListEvent(GuiVisualListEventRecord&, std::uint32_t flags,
    GuiVisualListEventLuaContext&);
GuiVisualListEventRecord* CloneGuiVisualListEvent(const GuiVisualListEventRecord&,
    GuiVisualListEventLuaContext&); // 005EBEDC: resets canSelect/propagation to 1
void bindGuiVisualListEventLuaContext(lua_State*, GuiVisualListEventLuaContext&);
GuiVisualListEventLuaContext& guiVisualListEventLuaContext(lua_State*);
int registerGuiVisualListEventLuaBindings(lua_State*, GuiVisualListEventLuaContext&);
void pushGuiVisualListEventLua(lua_State*, GuiVisualListEventRecord*);
GuiVisualListEventRecord* readGuiVisualListEventLua(lua_State*, int);
// Shared EventLua dispatch hooks: self already removed, key/value at 1/2.
// Return 1 when handled, 0 for normal method/read-only fallback. Context bound
// above supplies real Event.from, current name map and GuiVisual push protocol.
int IndexGuiVisualListEventLua(lua_State*, GuiVisualListEventRecord&);
int NewIndexGuiVisualListEventLua(lua_State*, GuiVisualListEventRecord&);
// Native Lua constructor leaves index untouched. This bounded registrar rejects
// construction; initialized producer events and native clone are supported.
}
