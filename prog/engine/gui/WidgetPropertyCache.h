#pragma once
#include "WidgetVisualPropertyObjects.h"

namespace lrc::gui {

// Transitional layout adapter: native Widget +19C is an owned DObject pointer,
// +1A0 is the Lua wrapper flag. The canonical record keeps these eight bytes
// opaque until all consumers can be rerun together. No native/host vtable alias.
class WidgetPropertyOwnerView {
public:
    explicit WidgetPropertyOwnerView(WidgetEventFallbackRecord& record) : record_(record) {}
    foundation::DObject* CachedProperties() const;
    void SetCachedProperties(foundation::DObject*);
    std::uint8_t LuaWrapperFlag() const;
    void SetLuaWrapperFlag(std::uint8_t);
private:
    WidgetEventFallbackRecord& record_;
};

class WidgetPropertyCache final : public foundation::DObject {
public:
    WidgetPropertyCache(foundation::DObjectRegistry&, WidgetEventFallbackRecord*); // 005DADC8; nullable borrowed owner
    ~WidgetPropertyCache() noexcept(false) override;
    const char* ClassName() const override;
    WidgetEventFallbackRecord* owner;
    foundation::DObject* geometryProperties = nullptr;
    foundation::DObject* childProperties = nullptr;
    void BindHostDeletion(void*, void (*)(void*, WidgetPropertyCache&));
    friend void DestroyWidgetPropertyCache(WidgetPropertyCache&, std::uint32_t);
protected:
    void DeleteThis() override;
private:
    void* deletionContext_ = nullptr;
    void (*deleteObject_)(void*, WidgetPropertyCache&) = nullptr;
};

struct WidgetPropertyCacheRuntime {
    foundation::DObjectRegistry& objects;
    foundation::ContainerAllocator*& currentObjects;
    foundation::ContainerAllocator*& currentStrings;
    void* deleteContext;
    void (*globalDelete)(void*, void*);
    void* context;
    foundation::DObject* (*properties)(void*, WidgetEventFallbackRecord&); // Widget virtual +54
    void (*pushOwner)(void*, WidgetEventFallbackRecord&, lua_State*); // Widget virtual +18
};

foundation::DObject* AcquireWidgetPropertyCache(WidgetEventFallbackRecord&,
    WidgetPropertyCacheRuntime&); // 005DACBC
void DestroyWidgetPropertyCache(WidgetPropertyCache&, std::uint32_t); // 005D2E28
foundation::DObject* GetCachedWidgetObjectProperty(WidgetPropertyCache&, std::int32_t,
    WidgetPropertyCacheRuntime&); // 005DF904
// These original Widget child descriptor bodies compose the already verified
// real DObject/RawStorage owner. The Widget-specific dispatch remains explicit.
void ConstructWidgetChildProperties(void*, foundation::DObjectRegistry&,
    foundation::RawStorage&); // 005DFB48
void DestroyWidgetChildProperties(ChildPropertiesAccess&, std::uint32_t); // 005D2D54
foundation::DObject* GetWidgetChildObjectProperty(ChildPropertiesAccess&, std::int32_t,
    WidgetPropertyCacheRuntime&); // 005DF7BC
void PushCachedWidgetOwnerLua(WidgetPropertyCache&, lua_State*,
    WidgetPropertyCacheRuntime&); // 005E03A4
void PushWidgetLuaUserdata(WidgetEventFallbackRecord*, lua_State*,
    foundation::ContainerAllocator*& currentStrings); // 005D3BDC

} // namespace lrc::gui
