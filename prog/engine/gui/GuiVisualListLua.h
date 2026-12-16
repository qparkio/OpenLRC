#pragma once
#include "GuiNodeLua.h"
#include "GuiVisualListCore.h"
#include "GuiVisualListScroll.h"
#include "GuiVisualListProperties.h"

namespace lrc::gui {
class GuiVisualList;
struct GuiVisualListControlContext;
struct GuiVisualListLuaContext {
    GuiNodeLuaContext& node;
    GuiVisualListCoreContext& core;
    std::int32_t& listClass; // native handler-name slot 00933BE8
    void* services;
    // Native 005FFA30 installs four real input/time handlers. A missing
    // implementation is an error; it never becomes a successful empty init.
    void (*initializeHandlers)(void*, GuiVisualList&) = nullptr;
    GuiVisualListScrollContext* scroll = nullptr;
    GuiVisualListControlContext* control = nullptr;
};

// Owns one complete 0x380 native-layout record through the base's aliasing
// owner. The core endpoint remains alive through tail/base graph destruction.
class GuiVisualList final : public GuiNode, public GuiVisualListPropertyOwner {
public:
    explicit GuiVisualList(GuiVisualListLuaContext&);
    ~GuiVisualList() noexcept(false) override;
    const char* ClassName() const override { return "GuiVisualList"; }
    GuiVisualListRecord& listRecord() noexcept;
    GuiVisualListCore& core() noexcept;
    GuiVisualListScroll& scroll();
    GuiVisualListLuaContext& listContext() noexcept;
    dagor::script::PropertyAccess& properties() override;
    void initControlHandlers() override;
    void setLuaWrapperOwned(bool) override;
    std::int32_t acquireHandlerClass() override;
    bool isHandlerClass(std::int32_t consumed) override;
    GuiVisual* findVisual(std::int32_t&, bool required = false) override;

    GuiNode& propertyNode() override { return *this; }
    GuiVisualListPropertyFields& propertyFields() override;
    foundation::RawStorage& propertyItems() override;
    foundation::RawStorage& propertySelection() override;
    dagor::script::PropertyAccess& visualProperties(GuiVisual&) override;
    void pushPropertyOwnerLua(lua_State*) override;
    std::int32_t selectedIndex() const override;
    void resetSelectionAnchor() override;
    void unselectAll() override;
    void selectIndex(std::int32_t, bool) override;
    void refreshActivationState() override;
private:
    struct Storage;
    GuiVisualList(GuiVisualListLuaContext&, std::shared_ptr<Storage>);
    Storage* storage_;
};
void bindGuiVisualListLuaContext(lua_State*, GuiVisualListLuaContext&);
GuiVisualListLuaContext& guiVisualListLuaContext(lua_State*);
GuiVisualList* readGuiVisualListLua(lua_State*, int);
void pushGuiVisualListLua(lua_State*, GuiVisualList*);
// All 26 own native methods are registered against genuine core/scroll
// operations. Full input/time initialization and table-to-visual conversion
// acceptance remain separate gates.
int registerGuiVisualListLuaBindings(lua_State*, GuiVisualListLuaContext&);
}
