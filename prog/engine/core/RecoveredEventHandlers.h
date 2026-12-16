#pragma once
#include "RecoveredEvents.h"
#include "UserInputRegistration.h"

namespace lrc::events {
enum class HandlerClass : std::uint32_t {Node, Script, Hub, Count};
// Native 009A1E28 owns an actual 36-byte record. The typed wrapper is a host
// owner around it; its destructor is not attributed to an invented entry.
struct HandlerClassState {
    std::uint32_t initializationWords[2]{}; // 009A2248 / 009A224C
    std::array<std::int32_t, 3> ids{{-1, -1, -1}}; // 009A2250..009A2258
    input::InputNameAllocators allocators;
    foundation::GlobalNameCallbacks diagnostics;
    input::DriverExitRegistration exitRegistration;
    foundation::GlobalNameStorage* storage = nullptr;
    foundation::ContainerAllocator* recordOwner = nullptr;
    std::unique_ptr<foundation::GlobalNameMap> names;
    struct ExitBinding {HandlerClassState* state; HandlerClass type;};
    std::array<ExitBinding, 3> exits{};
    ~HandlerClassState();
};
foundation::GlobalNameMap& RequireHandlerClasses(HandlerClassState&); // inlined lazy record construction
void InitializeHandlerClasses(HandlerClassState&); // 007026A8
void ReleaseHandlerClass(HandlerClassState&, HandlerClass); // 007028B8 / 007028D0 / 007028E8

struct ScriptEventHandlerRecord : EventHandlerNodeRecord {
    lua_State* state;
    const void* functionIdentity;
};
static_assert(sizeof(ScriptEventHandlerRecord) == 16);
struct EventHubRecord : EventHubStorage {
    union {std::uint32_t untouchedScriptWord; struct {std::uint8_t lifetimeFlag, padding[3];} script;};
};
static_assert(sizeof(EventHubRecord) == 60);
void ResetHandlerNodeVtable(EventHandlerNodeRecord&); // 00534160
void ConstructScriptEventHandler(ScriptEventHandlerRecord&, lua_State*, int functionIndex); // 00859F1C
void DestroyScriptEventHandler(ScriptEventHandlerRecord&, std::uint32_t flags, foundation::ContainerAllocator& globalDelete); // 0080D408
// Native comparison reads only key+4; it does not inspect the key's class ID.
struct ScriptHandlerKey {std::int32_t handlerClass; const void* functionIdentity;};
bool ScriptHandlerMatches(const ScriptEventHandlerRecord&, const ScriptHandlerKey&); // 008238FC
bool IsScriptHandlerClass(std::int32_t consumedClass, std::int32_t ownClass, std::int32_t nodeClass, foundation::GlobalNameMap&); // 00823914
std::int32_t AcquireScriptHandlerClass(std::int32_t ownClass, foundation::GlobalNameMap&); // 00823A78
const char* ScriptHandlerClassName(); // 00823A98
bool IsEventHubClass(std::int32_t consumedClass, std::int32_t ownClass, std::int32_t nodeClass, foundation::GlobalNameMap&); // 005C9C98
std::int32_t AcquireEventHubClass(std::int32_t ownClass, foundation::GlobalNameMap&); // 005C9DFC
const char* EventHubClassName(); // 005C9E1C
void PushEventHubLua(lua_State*, EventHubRecord*, EventLuaContext&); // 005C9E24

// These two virtual endpoints belong to the supplied event/sender dynamic
// types. Lua registry storage, the call and numeric return conversion are real.
struct ScriptEventCallBindings {
    void* context;
    void (*pushEvent)(void*, lua_State*, EventRecord&); // event virtual +04
    void (*pushSender)(void*, lua_State*, EventHandlerNodeRecord&); // sender virtual +18
    void (*reportException)(void*, lua_State*); // 00619B54, original catch landing pad
};
std::int32_t CallScriptEventHandler(ScriptEventHandlerRecord&, EventRecord&, EventHandlerNodeRecord&, ScriptEventCallBindings); // 00859FB4
} // namespace lrc::events
