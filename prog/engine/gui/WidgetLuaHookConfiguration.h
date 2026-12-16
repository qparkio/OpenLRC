#pragma once

#include "WidgetEventFallback.h"
#include "../recovery/foundation_dobject.h"

struct lua_State;

namespace lrc::gui {

// Only the observed native prefix is required. Create is native virtual +20,
// supplied by the concrete registered factory through the typed host boundary.
struct WidgetHookFactoryRecord {
    std::uint32_t virtualTable;
};

struct WidgetHookFactoryEntry {
    WidgetHookFactoryRecord* factory;
    std::int32_t name;
};
static_assert(sizeof(WidgetHookFactoryEntry) == 8);

struct WidgetLuaHookConfigurationContext {
    foundation::GlobalNameMap*& names; // current 009A1E2C
    foundation::RawStorage& drawFactories; // registry 00933B20
    foundation::RawStorage& hitFactories; // registry 00933B30
    void* context;
    foundation::DObject* (*create)(void*, WidgetHookFactoryRecord&,
        WidgetEventFallbackRecord&); // factory virtual +20
};

// These portable record slots hold semantic DObject pointers. A raw native
// object/vtable must be adapted before passing it to the recovered host class.
// Missing registration and a null factory result both clear the previous hook.
int ConfigureWidgetLuaDrawDelegate(WidgetEventFallbackRecord&, lua_State*,
    WidgetLuaHookConfigurationContext&); // 005DBECC
int ConfigureWidgetLuaHitTester(WidgetEventFallbackRecord&, lua_State*,
    WidgetLuaHookConfigurationContext&); // 005DBFEC

} // namespace lrc::gui
