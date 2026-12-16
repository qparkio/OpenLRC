#pragma once
#include "recovery/foundation_datablock.h"
#include "ScriptSys/ScriptRuntime.h"

namespace lrc::game {
// 00614b30. Leaves the table on the actual Lua stack even when unsupported
// parameters make the Boolean result false. Existing Engine codecs own values.
bool PushDataBlockTable(lua_State*, const foundation::DataBlock&);
//006153f4: table traversal uses original numeric/string key conversion and
// accepts nil/Boolean values as Bool. A false result retains populated fields.
bool ReadDataBlockTable(foundation::DataBlock&, lua_State*, std::int32_t index);
}
