#pragma once
#include "WidgetLayoutNode.h"
#include "../recovery/foundation_dobject.h"
#include "../recovery/foundation_string_format.h"
struct lua_State;

namespace lrc::gui {
class WidgetPropertiesAccess final : public foundation::DObject {
public:
    WidgetPropertiesAccess(foundation::DObjectRegistry&, WidgetLayoutNode&); // 005D98DC
    ~WidgetPropertiesAccess() noexcept(false) override; // member/base part of 005D2FD0
    const char* ClassName() const override;
    WidgetLayoutNode* owner;
    foundation::DObject* firstReference;
    foundation::DObject* secondReference;
    void BindHostDeletion(void*, void (*)(void*, WidgetPropertiesAccess&));
    void* HostDeletionContext() const noexcept;
    friend void DestroyWidgetPropertiesAccess(WidgetPropertiesAccess&, std::uint32_t);
protected:
    void DeleteThis() override;
private:
    void* deletionContext_ = nullptr;
    void (*deleteObject_)(void*, WidgetPropertiesAccess&) = nullptr;
};
struct WidgetVisualRuntime {
    foundation::GlobalNameMap*& names;
    foundation::ContainerAllocator*& currentRecords;
    foundation::ContainerAllocator*& currentStrings;
    foundation::ContainerAllocator*& currentObjects;
    foundation::DObjectRegistry& objects;
    foundation::FormatWorkspace& formatting;
    WidgetLayoutContext& layout;
    void* context;
    void (*deleteChild)(void*, WidgetLayoutNode&, std::uint32_t); // virtual +00
    void* deleteContext;
    void (*globalDelete)(void*, void*); // 007A792C
};
void ConstructWidgetVisual(WidgetLayoutNode&, WidgetVisualRuntime&); // 005D8CD0
void ConstructWidgetVisualWithUnusedArgument(WidgetLayoutNode&, const void*,
    WidgetVisualRuntime&); // 005D995C
WidgetPropertiesAccess* AcquireWidgetPropertiesAccess(WidgetLayoutNode&,
    WidgetVisualRuntime&); // 005D97D0
void DestroyWidgetVisual(WidgetLayoutNode&, WidgetVisualRuntime&); // 005D2798
void DestroyWidgetPropertiesAccess(WidgetPropertiesAccess&, std::uint32_t flags); // 005D2FD0
int AddWidgetLuaChild(WidgetLayoutNode&, lua_State*, WidgetVisualRuntime&); // 005D9A30
int DeleteWidgetLuaChildren(WidgetLayoutNode&, lua_State*, WidgetVisualRuntime&); // 005DA104
// Native reservations and semantic C++ owners have separate storage. Real
// DObject methods operate on the semantic owner; host vtables are not native.
// Constructors preserve untouched bytes; destruction leaves raw arrays/name
// fields unchanged where the original does. Callbacks must keep storage valid.
}
