#pragma once
#include "WidgetVisualState.h"
#include "WidgetLayoutLuaBridge.h"
#include <array>

namespace lrc::gui {
// Semantic owners of native 36-byte and 20-byte reservations. Host object
// layout and vtables are deliberately separate from the original x86 layouts.
class GeometryPropertiesAccess final : public foundation::DObject {
public:
    GeometryPropertiesAccess(foundation::DObjectRegistry&, WidgetGeometryRecord&); // 005DFB68
    ~GeometryPropertiesAccess() noexcept(false) override;
    const char* ClassName() const override;
    WidgetGeometryRecord* geometry;
    std::array<foundation::DObject*, 4> expressions{};
    void BindHostDeletion(void*, void (*)(void*, GeometryPropertiesAccess&));
    friend void DestroyGeometryPropertiesAccess(GeometryPropertiesAccess&, std::uint32_t);
protected:
    void DeleteThis() override;
private:
    void* deletionContext_ = nullptr;
    void (*deleteObject_)(void*, GeometryPropertiesAccess&) = nullptr;
};
class ChildPropertiesAccess final : public foundation::DObject {
public:
    ChildPropertiesAccess(foundation::DObjectRegistry&, foundation::RawStorage&); // 005E0718
    ~ChildPropertiesAccess() noexcept(false) override = default;
    const char* ClassName() const override;
    foundation::RawStorage* children;
    void BindHostDeletion(void*, void (*)(void*, ChildPropertiesAccess&));
    friend void DestroyChildPropertiesAccess(ChildPropertiesAccess&, std::uint32_t);
protected:
    void DeleteThis() override;
private:
    void* deletionContext_ = nullptr;
    void (*deleteObject_)(void*, ChildPropertiesAccess&) = nullptr;
};
struct WidgetObjectPropertyRuntime {
    WidgetVisualRuntime& visual;
    WidgetLayoutLuaContext& lua;
    void* context;
    foundation::DObject* (*properties)(void*, WidgetLayoutNode&); // node virtual +24
    void (*moveToFront)(void*, WidgetLayoutNode&); // node virtual +0C
};
foundation::DObject* GetWidgetVisualObjectProperty(WidgetPropertiesAccess&, std::int32_t,
    WidgetObjectPropertyRuntime&); // 005E04D4
foundation::DObject* GetChildObjectProperty(ChildPropertiesAccess&, std::int32_t,
    WidgetObjectPropertyRuntime&); // 005E03C4
void DestroyGeometryPropertiesAccess(GeometryPropertiesAccess&, std::uint32_t); // 005D2C54
void DestroyChildPropertiesAccess(ChildPropertiesAccess&, std::uint32_t); // 005D2EE0
void PushVisualOwnerLua(WidgetPropertiesAccess&, lua_State*, WidgetObjectPropertyRuntime&); // 005E07C8
int UnlinkWidgetLua(WidgetLayoutNode&, lua_State*, WidgetObjectPropertyRuntime&); // 005D9A24
int MoveWidgetLuaToFront(WidgetLayoutNode&, lua_State*, WidgetObjectPropertyRuntime&); // 005DA194
}
