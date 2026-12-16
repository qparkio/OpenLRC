#pragma once

#include "WidgetGeometry.h"
#include "../recovery/foundation_containers.h"
#include "../recovery/foundation_dobject.h"
#include <array>

struct lua_State;

namespace lrc::gui {

struct GuiDistanceFieldDescriptor {
    const char* name;
    float WidgetGeometryExpression::* member;
};
// Native descriptor indices 0..6 (005DF0D0); constructor reads font fields
// before screen/parent fields, a separately preserved order.
inline constexpr std::array<GuiDistanceFieldDescriptor, 7> GuiDistanceFields{{
    {"pixels", &WidgetGeometryExpression::constant},
    {"screenWidth", &WidgetGeometryExpression::metric0Percent},
    {"screenHeight", &WidgetGeometryExpression::metric1Percent},
    {"parentWidth", &WidgetGeometryExpression::parentWidthPercent},
    {"parentHeight", &WidgetGeometryExpression::parentHeightPercent},
    {"fontWidth", &WidgetGeometryExpression::metric2},
    {"fontHeight", &WidgetGeometryExpression::metric3}
}};

// Current native object allocator 009B6A38 and String allocator 009B6A34.
// globalDelete corresponds to 007A792C, not necessarily allocator.release.
// Descriptor allocations hold semantic C++ DObject/PropertyAccess instances;
// their host size is explicit, not the original 20-byte vtable overlay.
// Everything here must outlive the VM, close-time GC and cached descriptors.
// __properties wrappers borrow the parent's cache: never use them after the
// expression is deleted. No strong reference/back-pointer lifetime is invented.
struct GuiDistanceLuaContext {
    foundation::ContainerAllocator*& objects;
    foundation::ContainerAllocator*& strings;
    foundation::DObjectRegistry& descriptors;
    void* deleteContext;
    void (*globalDelete)(void*, void*);
};

void bindGuiDistanceLuaContext(lua_State*, GuiDistanceLuaContext&);
int registerGuiDistanceLuaBindings(lua_State*); // 00863B70, context already bound
int registerGuiDistanceLuaBindings(lua_State*, GuiDistanceLuaContext&);

// Generated argument pattern: nil -> null; otherwise exact type then actual
// __name/__parent traversal. Returned expression is borrowed, no extra ref.
WidgetGeometryExpression* readGuiDistanceLua(lua_State*, int index);
// 005D3708: transfers deletion responsibility to a pointer-word Lua wrapper;
// null pushes nil; toLua clears byte +24. No borrowed-value GC mode is invented.
void pushGuiDistanceLua(lua_State*, WidgetGeometryExpression*);

} // namespace lrc::gui
