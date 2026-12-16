#include "LuaTypeDescription.h"

namespace dagor::script {

lrc::foundation::RawStorage& describeLuaValueType(lua_State* state, int index,
    lrc::foundation::RawStorage& destination,
    lrc::foundation::ContainerAllocator*& capturedAllocator,
    lrc::foundation::ContainerAllocator*& currentStrings) {
    const int type = lua_type(state, index);
    // Exact 009020D0 jump-table/literal mapping is preserved in
    // recovery/scriptsys_host_literals.json. Do not use lua_typename: its
    // spellings differ from these game-specific literal bytes.
    const char* description;
    switch (type) {
    case LUA_TNIL: description = "nil"; break;
    case LUA_TBOOLEAN: description = "boolean"; break;
    case LUA_TLIGHTUSERDATA: description = "light_userdata"; break;
    case LUA_TNUMBER: description = "number"; break;
    case LUA_TSTRING: description = "string"; break;
    case LUA_TTABLE: description = "table"; break;
    case LUA_TFUNCTION: description = "function"; break;
    case LUA_TUSERDATA: description = "userdata"; break;
    case LUA_TTHREAD: description = "thead"; break;
    default: description = "unknown"; break;
    }
    destination = {};
    capturedAllocator = currentStrings;
    try {
        lrc::foundation::AssignStringStorage(destination, *capturedAllocator, description);
    } catch (...) {
        // Every original construction state unwinds through Tab cleanup.
        // Its release leaves the record words intact, as normal String teardown.
        if (destination.data)
            capturedAllocator->release(capturedAllocator->context, destination.data);
        throw;
    }
    return destination;
}

} // namespace dagor::script
