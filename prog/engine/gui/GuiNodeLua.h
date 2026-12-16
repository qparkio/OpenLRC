#pragma once
#include "GuiVisualLua.h"
#include "BaseWidgetEventComposition.h"
#include "WidgetConstruction.h"
#include "WidgetDestruction.h"
#include "WidgetTreeLookup.h"
#include "WidgetMetricsUpdate.h"
#include "WidgetLuaHookConfiguration.h"
#include "WidgetInputBridge.h"
#include "../core/RecoveredEventHubLua.h"
#include "GuiEventHandlerLua.h"
#include <unordered_map>
#include <vector>
namespace lrc::gui {
class GuiNode;
// Stable explicit semantic services; native Widget record is NOT a GuiVisual
// prefix or DObject. All providers outlive the VM and every attached node.
struct GuiNodeLuaContext {
    events::EventHubRuntime& events;
    foundation::ContainerAllocator*& strings;
    foundation::DObjectRegistry& descriptors;
    dagor::script::LuaPropertyCodec& codec;
    WidgetHierarchyContext& hierarchy;
    WidgetDestructionContext& destruction;
    BaseWidgetEventComposition& dispatch;
    WidgetTreeLookupContext& lookup;
    events::EventHubLuaRuntime* handlers = nullptr;
    WidgetMetricsUpdateContext* metrics = nullptr;
    WidgetLuaHookConfigurationContext* hooks = nullptr;
    WidgetInputBridgeContext* input = nullptr;
    std::int32_t* shownClass = nullptr;
    // Native handler-name provider 009A1E28, distinct from event/object names.
    foundation::GlobalNameMap* handlerNames = nullptr;
    std::int32_t *guiNodeClass = nullptr, *eventHubClass = nullptr, *eventNodeClass = nullptr;
    void* services = nullptr;
    GuiNode* (*mainWindowRoot)(void*) = nullptr; // 0085CD14; borrowed or nil
    std::unordered_map<WidgetEventFallbackRecord*, GuiNode*> nodes;
    GuiDerivedEventHandlerLuaBindings handlerBridge{}; // stable storage for Carson
    GuiEventHandlerLuaContext* handlerContext = nullptr; // same bound context/map
};
class GuiNode {
public:
    explicit GuiNode(GuiNodeLuaContext&); // default 005DAECC
    virtual ~GuiNode() noexcept(false);
    virtual const char* ClassName() const { return "GuiNode"; }
    WidgetEventFallbackRecord& record() noexcept { return record_; }
    GuiNodeLuaContext& context() noexcept { return context_; }
    virtual dagor::script::PropertyAccess& properties();
    virtual std::int32_t dispatch(events::EventRecord&);
    virtual void initControlHandlers(); // base +20 is authentic RET
    virtual void setLuaWrapperOwned(bool);
    virtual std::int32_t acquireHandlerClass();
    virtual bool isHandlerClass(std::int32_t consumed);
    void addChild(GuiNode*);
    void unlink();
    void setBackVisual(GuiVisual*); // raw overwrite; no displaced deletion/D8 write
    void setFrontVisual(GuiVisual*);
    void setVisible(bool);
    void recalcRect();
    void overrideScreen(std::int32_t, std::int32_t);
    GuiNode* findNode(std::int32_t&, bool required = false);
    virtual GuiVisual* findVisual(std::int32_t&, bool required = false);
    struct LuaHandle {
        GuiNode* node;
        std::vector<WidgetEventFallbackRecord**> wrapperSlots;
    };
    std::shared_ptr<LuaHandle> handle() const noexcept { return handle_; }
protected:
    // Derived storage is a complete native record, retained by aliasing owner.
    // Cleanup runs in the BASE destructor while record/callback storage is live.
    using RecordDestroy = void (*)(WidgetEventFallbackRecord&, void*);
    GuiNode(GuiNodeLuaContext&, std::shared_ptr<WidgetEventFallbackRecord>,
            RecordDestroy, void*);
    dagor::script::PropertyCache& propertyCache() noexcept { return properties_; }
private:
    GuiNodeLuaContext& context_;
    std::shared_ptr<WidgetEventFallbackRecord> storage_;
    WidgetEventFallbackRecord& record_;
    RecordDestroy destroyRecord_;
    void* destroyContext_;
    std::shared_ptr<LuaHandle> handle_;
    dagor::script::PropertyCache properties_;
};
void bindGuiNodeLuaContext(lua_State*, GuiNodeLuaContext&);
GuiNodeLuaContext& guiNodeLuaContext(lua_State*);
// Lua5.0 has no public userdata-size query. Both actual wrapper constructors
// record their storage layout separately, without retaining the Lua object.
enum class GuiNodeLuaWrapperKind : std::uint8_t { Unknown, NativeRecord, HostHandle };
void MarkGuiNodeLuaWrapper(lua_State*, int index, GuiNodeLuaWrapperKind);
GuiNodeLuaWrapperKind GuiNodeLuaWrapper(lua_State*, int index);
void ForgetGuiNodeLuaWrapper(lua_State*, int index);
GuiNode* readGuiNodeLua(lua_State*, int);
void pushGuiNodeLua(lua_State*, GuiNode*); // borrowed pointer-prefix; clears +1A0
void pushOwnedGuiNodeLua(lua_State*, GuiNode*); // constructor marker one
// Live Node, Button, VisualList, TextEdit, VideoPlayer, Slider and NodeList
// records in this context; virtual facades preserve the verified native class.
void pushGuiNodeRecordLua(lua_State*, WidgetEventFallbackRecord*);
int registerGuiNodeLuaBindings(lua_State*); // 00868E6C, all 27 method entries
int registerGuiNodeLuaBindings(lua_State*, GuiNodeLuaContext&);
int guiGetMainWindowRootLua(lua_State*); // explicit provider boundary
void bindGuiNodeHandlerBridge(lua_State*); // after both contexts are bound
}
