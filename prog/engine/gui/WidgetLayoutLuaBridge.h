#pragma once
#include "WidgetLayoutNode.h"
#include "../recovery/foundation_string_format.h"
struct lua_State;

namespace lrc::gui {
struct WidgetLayoutLuaContext {
    foundation::GlobalNameMap*& names;
    foundation::ContainerAllocator*& currentStrings;
    foundation::FormatWorkspace& formatting;
    void* context;
    WidgetLayoutNode* (*find)(void*, WidgetLayoutNode&, std::int32_t&); // virtual +18
    int (*apply)(void*, WidgetLayoutNode&, lua_State*); // virtual +34
};
int SetWidgetLuaVisible(WidgetLayoutNode&, lua_State*); // 005DA1A0
int SetWidgetLuaHidden(WidgetLayoutNode&, lua_State*); // 005DA1E8
int FindWidgetLuaChild(WidgetLayoutNode&, lua_State*, WidgetLayoutLuaContext&); // 005DA25C
int RequireWidgetLuaChild(WidgetLayoutNode&, lua_State*, WidgetLayoutLuaContext&); // 005DA37C
// Callback-returned pointers must remain alive. Numeric NameIDs must be finite
// and signed-int representable. Required lookup raises GameLuaError when absent.
// The host exception type represents the original state/status transport; it
// does not reproduce the Win32 EH ABI or a returning error helper's null fault.
}
