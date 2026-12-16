#pragma once
#include "recovery/foundation_datablock.h"
#include "ScriptSys/ScriptRuntime.h"

namespace lrc::game {
// 00614ec4. The userdata borrows the actual semantic Engine DataBlock object.
// This is an explicit host-object boundary, not a DataBlock32 layout cast.
// The caller must keep that object alive for every Lua reference to it; the
// native metatable has no __gc and neither owns nor pins the pointed-to block.
void PushBorrowedDataBlock(lua_State*, foundation::DataBlock*);
}
