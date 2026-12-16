#include "GuiEventLua.h"
#include "GuiVisualListEventLua.h"
#include "../ScriptSys/LuaObjectBinding.h"
#include "../recovery/foundation_string_format.h"
#include <cstring>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>

extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::gui {
namespace {
using events::EventRecord;
enum class Family { Event, PassUp, Text, Pc, Time, List };
struct FamilyInfo { const char* name; std::uint32_t vtable; std::uint32_t bytes; };
constexpr FamilyInfo families[]{
    {"Event", 0x009D6218u, 20},
    {"PassUpEvent", 0x009E7A20u, 24},
    {"EventWithText", 0x00A02DC8u, 40},
    {"StdPcInputEvent", 0x009E5500u, 44},
    {"TimeStepEvent", 0x00A02DB8u, 28},
    {"GuiVisualListEvent", 0x009EB590u, 36}
};
// Core owns both behavior and the complete native PassUp wrapper extent.
using PassUpRecord = events::PassUpEventRecord;
static_assert(sizeof(PassUpRecord) == 24, "native PassUpEvent extent");
static_assert(sizeof(void*) == 4, "GuiEventLua requires the recovered Win32 ABI");
char contextKey;
const FamilyInfo& Info(Family family) { return families[static_cast<unsigned>(family)]; }
GuiEventLuaContext& Context(lua_State* state) {
    lua_pushlightuserdata(state, &contextKey); lua_rawget(state, LUA_REGISTRYINDEX);
    auto* value = static_cast<GuiEventLuaContext*>(lua_touserdata(state, -1)); lua_pop(state, 1);
    if (!value) throw std::logic_error("GuiEventLuaContext must be bound before callbacks");
    return *value;
}
Family Kind(lua_State* state, const EventRecord& event) {
    for (unsigned i = 0; i != sizeof(families) / sizeof(families[0]); ++i)
        if (event.virtualTable == families[i].vtable) return static_cast<Family>(i);
    luaL_error(state, "Event virtual dispatch is outside the recovered class family");
    throw std::logic_error("Lua error unexpectedly returned");
}
EventRecord** Storage(lua_State* state, int index, const char* expected) {
    if (lua_isnil(state, index)) return nullptr;
    // Prove registered actual-metatable ancestry before reading ANY payload.
    // Generic objectUserdata's actual-name fallback cannot prove host layout.
    void* payload = nullptr;
    if (lua_type(state, index) == LUA_TUSERDATA && lua_getmetatable(state, index)) {
        lua_pushliteral(state, "__name"); lua_rawget(state, -2);
        std::string actual = lua_type(state, -1) == LUA_TSTRING ? lua_tostring(state, -1) : "";
        lua_pop(state, 1);
        luaL_getmetatable(state, actual.c_str());
        bool registered = lua_rawequal(state, -1, -2) != 0;
        lua_pop(state, 2);
        std::vector<std::string> visited;
        std::string current = actual;
        while (registered && !current.empty()) {
            bool repeated = false;
            for (const auto& name : visited) if (name == current) repeated = true;
            if (repeated) break;
            visited.push_back(current);
            luaL_getmetatable(state, current.c_str());
            if (!lua_istable(state, -1)) { lua_pop(state, 1); break; }
            if (current == "Event") {
                lua_pop(state, 1);
                payload = luaL_checkudata(state, index, actual.c_str());
                break;
            }
            lua_pushliteral(state, "__parent"); lua_rawget(state, -2);
            current = lua_type(state, -1) == LUA_TSTRING ? lua_tostring(state, -1) : "";
            lua_pop(state, 2);
        }
    }
    if (!payload) luaL_typerror(state, index, expected);
    return static_cast<EventRecord**>(payload);
}
EventRecord& Self(lua_State* state, const char* expected) {
    auto** storage = Storage(state, 1, expected);
    if (!storage || !*storage) {
        luaL_error(state, "null %s receiver is outside the native live-object contract", expected);
        throw std::logic_error("Lua error unexpectedly returned");
    }
    (void)Kind(state, **storage);
    return **storage;
}
void SetLifetime(EventRecord& event, Family family, std::uint8_t value) {
    switch (family) {
    case Family::Event: event.lua.lifetimeFlag = value; break;
    case Family::PassUp: static_cast<PassUpRecord&>(event).script.lifetimeFlag = value; break;
    case Family::Text: static_cast<events::EventWithTextRecord&>(event).script.lifetimeFlag = value; break;
    case Family::Pc: static_cast<input::InputEvent&>(event).scriptLifetimeFlag = value; break;
    case Family::Time: static_cast<events::TimeStepEventRecord&>(event).script.lifetimeFlag = value; break;
    case Family::List:
        *reinterpret_cast<unsigned char*>(&static_cast<GuiVisualListEventRecord&>(event).untouchedScriptWord) = value;
        break;
    }
}
void PushPassUp(lua_State* state, PassUpRecord* event) { // missing 005D3448 adapter only
    if (!event) { lua_pushnil(state); return; }
    *static_cast<EventRecord**>(lua_newuserdata(state, sizeof(void*))) = event;
    { foundation::StringBuffer name(*Context(state).lua.strings);
      name.Assign("PassUpEvent"); luaL_getmetatable(state, name.CStr()); }
    lua_setmetatable(state, -2); event->script.lifetimeFlag = 0;
}
void Destroy(lua_State* state, EventRecord& event, Family family) {
    auto& host = Context(state);
    switch (family) {
    case Family::Event: case Family::PassUp:
        events::DestroyEvent(event, 1, host.classes, host.globalDelete); break;
    case Family::Text:
        events::DestroyEventWithText(static_cast<events::EventWithTextRecord&>(event), 1,
                                    host.classes, host.globalDelete); break;
    case Family::Time:
        events::DestroyTimeStepEvent(static_cast<events::TimeStepEventRecord&>(event), 1,
                                    host.classes, host.globalDelete); break;
    case Family::Pc:
        if (!host.pc) throw std::logic_error("PC Event deletion requires a real InputEventRuntime");
        input::DeletePcInputEvent(static_cast<input::InputEvent*>(&event), 1, *host.pc); break;
    case Family::List:
        DestroyGuiVisualListEvent(static_cast<GuiVisualListEventRecord&>(event), 1,
                                 guiVisualListEventLuaContext(state)); break;
    }
}
// Events expose virtual Lua read/write operations, not PropertiesAccess
// metadata. This adapter overrides those operations and supplies NO invented
// fields/count/descriptor. LuaObjectBinding owns method fallback and errors.
class EventOperations final : public dagor::script::PropertyAccess {
public:
    EventOperations(lua_State* state, EventRecord& event)
        : state_(state), event_(event), family_(Kind(state, event)) {}
    int count() const override { return 0; }
    dagor::script::PropertyType type(int) const override { return dagor::script::PropertyType::Missing; }
    const char* name(int) const override { return nullptr; }
    bool readLua(lua_State* state, dagor::script::LuaPropertyCodec*) override {
        auto& host = Context(state_);
        switch (family_) {
        case Family::Event: case Family::PassUp:
            return events::IndexEventLua(state, event_, host.classes, host.handlers) != 0;
        case Family::Text:
            return events::IndexEventWithTextLua(state, static_cast<events::EventWithTextRecord&>(event_),
                                                host.classes, host.handlers) != 0;
        case Family::Time:
            return events::IndexTimeStepEventLua(state, static_cast<events::TimeStepEventRecord&>(event_),
                                               host.classes, host.handlers) != 0;
        case Family::List:
            return IndexGuiVisualListEventLua(state, static_cast<GuiVisualListEventRecord&>(event_)) != 0;
        case Family::Pc: {
            auto& pc = static_cast<input::InputEvent&>(event_);
            const char* key = lua_tostring(state, 1);
            if (key && (!std::strcmp(key, "x") || !std::strcmp(key, "y") ||
                        !std::strcmp(key, "leftMB") || !std::strcmp(key, "rightMB") ||
                        !std::strcmp(key, "middleMB")) && !pc.data.pc.mouse)
                return luaL_error(state, "PC mouse property requires a valid borrowed snapshot") != 0;
            return input::IndexPcInputEventLua(state, pc, host.classes, host.handlers) != 0;
        }
        }
        return false;
    }
    bool writeLua(lua_State* state, dagor::script::LuaPropertyCodec*) override {
        switch (family_) {
        case Family::Text:
            return events::NewIndexEventWithTextLua(state, static_cast<events::EventWithTextRecord&>(event_)) != 0;
        case Family::Time:
            return events::NewIndexTimeStepEventLua(state, static_cast<events::TimeStepEventRecord&>(event_)) != 0;
        case Family::Pc:
            return input::AssignInputEventLua(state, static_cast<input::InputEvent&>(event_)) != 0;
        case Family::List:
            return NewIndexGuiVisualListEventLua(state, static_cast<GuiVisualListEventRecord&>(event_)) != 0;
        case Family::Event: case Family::PassUp: return false; // native 0048FDA8
        }
        return false;
    }
private:
    lua_State* state_;
    EventRecord& event_;
    Family family_;
};
template<Family family> int Index(lua_State* state) {
    auto& event = Self(state, Info(family).name); lua_remove(state, 1);
    EventOperations operations(state, event);
    return dagor::script::LuaObjectBinding(Info(family).name, false).dispatch(state, operations, nullptr, false);
}
template<Family family> int Assign(lua_State* state) {
    auto& event = Self(state, Info(family).name); lua_remove(state, 1);
    EventOperations operations(state, event);
    return dagor::script::LuaObjectBinding(Info(family).name, false).dispatch(state, operations, nullptr, true);
}
int Delete(lua_State* state) { // shared 0080F3F4: flag is deliberately NOT checked
    auto** storage = Storage(state, 1, "Event");
    if (!storage) return luaL_error(state, "Event delete requires pointer-word userdata");
    auto* event = *storage;
    if (!event) { lua_remove(state, 1); return 0; }
    const auto family = Kind(state, *event);
    if (family == Family::Pc && !Context(state).pc)
        return luaL_error(state, "PC Event deletion requires a real InputEventRuntime");
    *storage = nullptr; lua_remove(state, 1);
    Destroy(state, *event, family); return 0;
}
int Equal(lua_State* state) { // 00615ABC, including equal cleared pointers
    auto** a = Storage(state, 1, "Event");
    auto** b = Storage(state, 2, "Event");
    lua_pushboolean(state, a == b || (a && b && *a == *b)); return 1;
}
template<Family family> int ToString(lua_State* state) {
    auto** storage = Storage(state, 1, Info(family).name);
    auto* event = storage ? *storage : nullptr;
    foundation::StringBuffer name(*Context(state).lua.strings); name.Assign(Info(family).name);
    foundation::StringBuffer text(*Context(state).lua.strings);
    foundation::FormatWorkspace workspace; // explicit host scratch, not native global overlay
    if (event) foundation::StringPrintf(text, workspace, 512, "<%s (%X)>", name.CStr(),
                                      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(event)));
    else foundation::StringPrintf(text, workspace, 256, "<%s (NULL)>", name.CStr());
    lua_pushstring(state, text.CStr()); return 1;
}
template<Family family> int New(lua_State* state) {
    if constexpr (family == Family::Pc)
        return luaL_error(state, "StdPcInputEvent construction is outside the initialized-snapshot contract");
    lua_remove(state, 1); // callable class/new receiver, before core argument conversion
    auto& host = Context(state);
    if (!host.lua.strings) return luaL_error(state, "Event construction requires a live String allocator");
    auto* memory = host.records->allocate(host.records->context, Info(family).bytes);
    if (!memory) { lua_pushnil(state); return 1; }
    EventRecord* event = nullptr;
    if constexpr (family == Family::Event) event = new (memory) EventRecord;
    if constexpr (family == Family::PassUp) event = new (memory) PassUpRecord;
    if constexpr (family == Family::Text) event = new (memory) events::EventWithTextRecord;
    if constexpr (family == Family::Time) event = new (memory) events::TimeStepEventRecord;
    // Each core constructor establishes the base name reference before Lua
    // handler conversion can throw. Text initializes its String before that
    // conversion. Bound non-null strings exclude the unconstructed fallback.
    try {
        if constexpr (family == Family::Event)
            events::ConstructEventFromLua(*event, state, host.classes, host.lua);
        if constexpr (family == Family::PassUp)
            events::ConstructDefaultPropagatingEventFromLua(*event, state, host.classes, host.lua);
        if constexpr (family == Family::Text)
            events::ConstructEventWithTextLua(static_cast<events::EventWithTextRecord&>(*event), state,
                                             host.classes, host.lua, host.textFallback);
        if constexpr (family == Family::Time)
            events::ConstructTimeStepEventLua(static_cast<events::TimeStepEventRecord&>(*event), state,
                                             host.timeStepClass, host.classes, host.lua);
        pushGuiEventLua(state, event); SetLifetime(*event, family, 1);
        return 1;
    } catch (...) {
        Destroy(state, *event, family);
        throw;
    }
}
int IsKeyPressed(lua_State* state) { // 0092D2C0 -> 006CA434 via 00814884
    auto& event = Self(state, "StdPcInputEvent");
    if (Kind(state, event) != Family::Pc)
        return luaL_error(state, "isKeyPressed requires a valid StdPcInputEvent");
    lua_remove(state, 1);
    return input::ReadPcKeyboardButtonLua(state, static_cast<input::InputEvent&>(event));
}
void Field(lua_State* state, int table, const char* key, lua_CFunction function) {
    lua_pushstring(state, key); lua_pushcfunction(state, function); lua_settable(state, table);
}
template<Family family> int Register(lua_State* state) {
    (void)Context(state);
    const auto* name = Info(family).name;
    // Unsupported old class/parent merge is explicit instead of replacing
    // unrelated/preexisting state and calling that native registrar parity.
    lua_getglobal(state, name); const bool globalExists = !lua_isnil(state, -1); lua_pop(state, 1);
    luaL_getmetatable(state, name); const bool metaExists = !lua_isnil(state, -1); lua_pop(state, 1);
    if (globalExists || metaExists) return luaL_error(state, "Event registrar requires fresh class '%s'", name);
    if constexpr (family != Family::Event) {
        lua_getglobal(state, "Event"); const bool parent = lua_istable(state, -1); lua_pop(state, 1);
        if (!parent) return luaL_error(state, "Event must be registered before '%s'", name);
    }
    lua_newtable(state); const int methods = lua_gettop(state);
    lua_pushvalue(state, methods); lua_setglobal(state, name);
    luaL_newmetatable(state, name); const int meta = lua_gettop(state);
    if constexpr (family != Family::Event) {
        lua_getglobal(state, "Event"); lua_pushnil(state);
        while (lua_next(state, -2)) {
            lua_pushvalue(state, -2); lua_pushvalue(state, -2); lua_settable(state, methods); lua_pop(state, 1);
        }
        lua_pop(state, 1);
    }
    lua_pushliteral(state, "__metatable"); lua_pushvalue(state, methods); lua_settable(state, meta);
    Field(state, meta, "__eq", Equal); Field(state, meta, "__index", Index<family>);
    Field(state, meta, "__newindex", Assign<family>); Field(state, meta, "__tostring", ToString<family>);
    lua_pushliteral(state, "__name"); lua_pushstring(state, name); lua_settable(state, meta);
    lua_pushliteral(state, "__parent"); lua_pushstring(state, family == Family::Event ? "" : "Event"); lua_settable(state, meta);
    // Native family registrars install no __gc. Collection of a Lua wrapper
    // must not delete a borrowed engine event or fabricate event ownership.
    lua_newtable(state); Field(state, lua_gettop(state), "__call", New<family>); lua_setmetatable(state, methods);
    Field(state, methods, "new", New<family>); Field(state, methods, "delete", Delete);
    if constexpr (family == Family::Pc) Field(state, methods, "isKeyPressed", IsKeyPressed);
    lua_pop(state, 2); return 0;
}
}

void bindGuiEventLuaContext(lua_State* state, GuiEventLuaContext& host) {
    if (!host.records || !host.records->allocate || !host.lua.strings || !host.globalDelete.release)
        throw std::invalid_argument("Event family requires live record/String allocators and deletion service");
    if (host.pc && (&host.pc->names != &host.classes || &host.pc->globalDeleteAllocator != &host.globalDelete))
        throw std::invalid_argument("PC Event runtime must share Event names and deletion allocator");
    lua_pushlightuserdata(state, &contextKey); lua_pushlightuserdata(state, &host); lua_rawset(state, LUA_REGISTRYINDEX);
}
void pushGuiEventLua(lua_State* state, EventRecord* event) {
    if (!event) { lua_pushnil(state); return; }
    auto& host = Context(state);
    switch (Kind(state, *event)) {
    case Family::Event: events::PushEventLua(state, event, host.lua); break;
    case Family::PassUp: PushPassUp(state, static_cast<PassUpRecord*>(event)); break;
    case Family::Text: events::PushEventWithTextLua(state, static_cast<events::EventWithTextRecord*>(event), host.lua); break;
    case Family::Pc: input::PushPcInputEvent(state, static_cast<input::InputEvent*>(event), host.lua); break;
    case Family::Time: events::PushTimeStepEventLua(state, static_cast<events::TimeStepEventRecord*>(event), host.lua); break;
    case Family::List: pushGuiVisualListEventLua(state, static_cast<GuiVisualListEventRecord*>(event)); break;
    }
}
EventRecord* readGuiEventLua(lua_State* state, int index) {
    auto** storage = Storage(state, index, "Event");
    auto* event = storage ? *storage : nullptr;
    if (event) (void)Kind(state, *event);
    return event;
}
int registerEventLuaBindings(lua_State* s) { return Register<Family::Event>(s); }
int registerPassUpEventLuaBindings(lua_State* s) { return Register<Family::PassUp>(s); }
int registerEventWithTextLuaBindings(lua_State* s) { return Register<Family::Text>(s); }
int registerStdPcInputEventLuaBindings(lua_State* s) { return Register<Family::Pc>(s); }
int registerTimeStepEventLuaBindings(lua_State* s) { return Register<Family::Time>(s); }
int registerGuiEventLuaBindings(lua_State* s) {
    registerEventLuaBindings(s); registerPassUpEventLuaBindings(s); registerEventWithTextLuaBindings(s);
    registerStdPcInputEventLuaBindings(s); return registerTimeStepEventLuaBindings(s);
}
int registerGuiEventLuaBindings(lua_State* s, GuiEventLuaContext& host) {
    bindGuiEventLuaContext(s, host); return registerGuiEventLuaBindings(s);
}
} // namespace lrc::gui
