#pragma once

#include "../core/RecoveredDerivedEvents.h"
#include "../core/UserInputLua.h"

namespace lrc::gui {

// Canonical fresh-state Event family. All services, name IDs and allocator
// slots must outlive the Lua state and every wrapped record. The native record
// layout is the Win32 layout in RecoveredEvents/RecoveredDerivedEvents.
struct GuiEventLuaContext {
    foundation::ContainerAllocator*& records; // current native 009B6A28
    foundation::ContainerAllocator& globalDelete;
    foundation::GlobalNameMap& classes;
    events::EventLuaContext& lua; // current String allocator slot
    events::EventHandlerLuaBinding handlers; // real Event.from endpoint
    events::EventTextAllocatorFallback textFallback;
    std::int32_t& timeStepClass; // current registered TIMESTEP_EVENT ID
    // Real existing PC destructor composition, required for explicit deletion
    // of a valid PC record. PC Lua construction is explicitly unsupported:
    // 006CA318 leaves snapshot/ownership fields untouched. No fabricated
    // zero-initialization is substituted for that unsafe native boundary.
    input::InputEventRuntime* pc = nullptr;
};

void bindGuiEventLuaContext(lua_State*, GuiEventLuaContext&);
int registerEventLuaBindings(lua_State*);             // 008608EC
int registerPassUpEventLuaBindings(lua_State*);       // 008612C4
int registerEventWithTextLuaBindings(lua_State*);     // 00861CCC
int registerStdPcInputEventLuaBindings(lua_State*);   // 008626EC
int registerTimeStepEventLuaBindings(lua_State*);     // 00863150
// Register base first, then the four derived classes in native registrar order.
int registerGuiEventLuaBindings(lua_State*);
int registerGuiEventLuaBindings(lua_State*, GuiEventLuaContext&);

// Borrowed pointer-word wrapper. Supported native vtable selects the exact
// family; the corresponding native toLua clears its lifetime byte. Native
// registrars install no __gc, but explicit :delete() always deletes a live
// record irrespective of that byte. Never create independently deleting aliases
// or call :delete() on stack/external records without matching deletion service.
void pushGuiEventLua(lua_State*, events::EventRecord*);
// Validates actual registered metatable ancestry to Event before interpreting
// pointer storage; rejects foreign value/handle layouts. Nil/deleted => null.
events::EventRecord* readGuiEventLua(lua_State*, int index);

} // namespace lrc::gui
