#pragma once
#include "LuaUserdata.h"
#include "../recovery/foundation_containers.h"

namespace dagor::script {

// Static name bytes are validated in recovery/scriptsys_host_literals.json.
// This is not a replacement Lua API or a successful-call fixture.
struct LuaObjectPredicateNames {
    const char* color;
    const char* actualName;
    const char* parentName;
};
const LuaObjectPredicateNames& gameLuaObjectPredicateNames() noexcept;

// 0061698C: final Boolean tests the object pointer stored inside userdata.
// The fallback accepts the metatable's own named type or its parent chain;
// it does not enforce Color ancestry after the first exact Color lookup.
// Native String allocator lifetime is retained through real StringBuffer.
bool hasLiveColorObject(lua_State*, int index,
    lrc::foundation::ContainerAllocator*& currentStrings,
    const LuaObjectPredicateNames& = gameLuaObjectPredicateNames());

} // namespace dagor::script
