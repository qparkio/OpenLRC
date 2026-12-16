#pragma once
#include "ScriptRuntime.h"
#include "../recovery/foundation_containers.h"

namespace dagor::script {

// 00617650..00617CB3. Constructs a String type description in destination,
// capturing current allocator after lua_type. Old destination is overwritten
// without freeing it; this is construction, not assignment to a live String.
// Native returns the destination record, with one stack argument callee-popped.
// Original thread spelling is "thead"; light userdata is "light_userdata".
lrc::foundation::RawStorage& describeLuaValueType(lua_State*, int index,
    lrc::foundation::RawStorage& destination,
    lrc::foundation::ContainerAllocator*& capturedAllocator,
    lrc::foundation::ContainerAllocator*& currentStrings);

} // namespace dagor::script
