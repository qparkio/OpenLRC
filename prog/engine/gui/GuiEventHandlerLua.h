#pragma once
#include "../core/RecoveredEventHubLua.h"
#include "../core/RecoveredEventHandlerLuaCall.h"

namespace lrc::gui {
// Generic typed virtual-endpoint bridge. This bounded adapter registers it only
// for verified GuiNode 009E7B00, GuiButton 009EC4A0 and GuiVisualList 009EB5C0, each with the
// matching Widget/EventHub record prefix and a resolved live semantic owner.
// Endpoints must resolve a real live owner; no native integer-vtable calls.
// Class endpoints use the SAME actual handler map as context.hubLua.handlerClasses
// (native 009A1E28), never the Event class map (009A1E24). GuiNode's live ID
// corresponds to 00933B4C, Button's to 00933B50, List's to 00933BE8; isClass consumes its
// candidate exactly once and
// acquireClass returns one acquired reference. Keep ancestor temporaries in
// native order: derived widget -> GuiNode -> EventHub -> EventHandlerNode.
struct GuiDerivedEventHandlerLuaBindings {
    void* context;
    void (*push)(void*, lua_State*, events::EventHandlerNodeRecord&); // +18
    const char* (*className)(void*, events::EventHandlerNodeRecord&); // +14
    std::int32_t (*acquireClass)(void*, events::EventHandlerNodeRecord&); // +10; acquired reference
    bool (*isClass)(void*, events::EventHandlerNodeRecord&, std::int32_t consumedClass); // +0C
    // These widgets' +04 (00701304) intentionally ignores incoming sender;
    // listeners receive the current receiver hub. Keep this typed argument
    // at the virtual boundary; do not forward it into Event.handler/from.
    std::int32_t (*dispatch)(void*, events::EventHandlerNodeRecord&, events::EventRecord*,
                             events::EventHandlerNodeRecord* sender); // +04
};
// All referenced services/IDs and the bound Event family outlive Lua/records.
// hubLua is composed in place with the real script-call/query endpoints.
struct GuiEventHandlerLuaContext {
    events::EventHubLuaRuntime& hubLua;
    events::EventLuaContext& lua;
    const std::int32_t& nodeClass;
    const std::int32_t& hubClass;
    void* exceptionContext = nullptr;
    void (*reportException)(void*, lua_State*) = nullptr;
    const GuiDerivedEventHandlerLuaBindings* guiNode = nullptr;
};
void bindGuiEventHandlerLuaContext(lua_State*, GuiEventHandlerLuaContext&);
// Install after the handler context is bound. The bridge and its actual owner
// context outlive all records/callbacks. All five endpoints are required.
void bindGuiNodeEventHandlerLuaBridge(lua_State*, const GuiDerivedEventHandlerLuaBindings&);
int registerEventHandlerNodeLuaBindings(lua_State*); // 008645BC
int registerEventHandlerHubLuaBindings(lua_State*);  // 00864F7C
int registerGuiEventHandlerLuaBindings(lua_State*, GuiEventHandlerLuaContext&);

// Actual registrars have NO Lua new/delete/__call/__gc. Native record
// construction/destruction are explicit host operations, not invented exports.
void constructGuiEventHandlerNode(events::EventHandlerNodeRecord&);
void constructGuiEventHandlerHub(events::EventHubRecord&, GuiEventHandlerLuaContext&);
void destroyGuiEventHandlerNode(events::EventHandlerNodeRecord&, std::uint32_t flags,
                                GuiEventHandlerLuaContext&);
void destroyGuiEventHandlerHub(events::EventHubRecord&, std::uint32_t flags,
                               GuiEventHandlerLuaContext&);
void pushGuiEventHandlerLua(lua_State*, events::EventHandlerNodeRecord*);
void pushGuiEventHandlerHubLua(lua_State*, events::EventHubRecord*);
events::EventHandlerNodeRecord* readGuiEventHandlerLua(lua_State*, int index);
events::EventHubRecord* readGuiEventHandlerHubLua(lua_State*, int index);
// Derived listener receivers use only this exact 56-byte prefix. Never read
// EventHubRecord::script at +56: Node flag is +1A0, Button +1D0, List +1B0.
events::EventHubStorage* readGuiEventHandlerHubStorageLua(lua_State*, int index);
// Dynamic class virtual +10 returns an acquired reference for the caller to
// release; +0C tests consume their supplied candidate reference.
std::int32_t acquireGuiEventHandlerClass(lua_State*, events::EventHandlerNodeRecord&);
bool isGuiEventHandlerClass(lua_State*, events::EventHandlerNodeRecord&, std::int32_t consumedClass);
const char* guiEventHandlerClassName(lua_State*, events::EventHandlerNodeRecord&);
events::EventHandlerLuaBinding guiEventHandlerFromBinding();
} // namespace lrc::gui
