#pragma once
#include "GuiSliderRendererLua.h"
#include "GuiClippingTransforms.h"
#include "GuiTextArithmetic.h"
#include "GuiVisualListCore.h"

namespace lrc::gui {
struct GuiVisualLuaContext;
// Proposed core contract: Herschel must approve and implement from a live
// semantic owner; no vtable-tag-to-tail conversion is permitted here.
struct GuiVisualListSelectedDrawRecord {
    std::uint8_t selected;
    WidgetGeometryRectangle rectangle;
};
class GuiVisualListRendererView {
public:
    virtual ~GuiVisualListRendererView() = default;
    virtual WidgetEventFallbackRecord& node() = 0;
    virtual void updateLayout() = 0; // actual list virtual +C4
    // Must preserve native 005D90D0 extended return through clip sums.
    virtual text_arithmetic::Extended borderInset() = 0;
    virtual std::uint32_t itemCount() const = 0; // raw +1B8 DWORD; Draw tests full value != 0
    virtual std::int32_t mouseIndex() const = 0; // +358
    virtual GuiVisual* item(std::int32_t) = 0; // live array +1BC
    virtual std::int32_t selectedRecordCount() const = 0; // +1F4
    virtual GuiVisualListSelectedDrawRecord selectedRecord(std::int32_t) = 0; // +210, stride BC
    virtual std::int32_t firstVisible() const = 0; // +350
    virtual std::int32_t lastVisible() const = 0; // +354, inclusive
};
// Real full-record adapter. The provider MUST execute actual +C4 layout;
// construction rejects a missing endpoint, never substitutes an empty update.
class GuiVisualListCoreRendererView final : public GuiVisualListRendererView {
public:
    GuiVisualListCoreRendererView(GuiVisualListCore&,void* services,
        void (*layout)(void*,GuiVisualListRecord&));
    WidgetEventFallbackRecord& node() override;
    void updateLayout() override;
    text_arithmetic::Extended borderInset() override;
    std::uint32_t itemCount() const override;
    std::int32_t mouseIndex() const override;
    GuiVisual* item(std::int32_t) override;
    std::int32_t selectedRecordCount() const override;
    GuiVisualListSelectedDrawRecord selectedRecord(std::int32_t) override;
    std::int32_t firstVisible() const override;
    std::int32_t lastVisible() const override;
private:
    GuiVisualListCore& core_;
    void* services_;
    void (*layout_)(void*,GuiVisualListRecord&);
};
struct GuiVisualListRendererBridge {
    foundation::GlobalNameMap*& handlerNames;
    std::int32_t& visualListClass; // 00933BE8
    void* context;
    bool (*isClass)(void*,WidgetEventFallbackRecord&,std::int32_t consumed);
    GuiVisualListRendererView* (*view)(void*,WidgetEventFallbackRecord&);
};
struct GuiVisualListRendererLuaContext {
    foundation::DObjectRegistry& objects;
    GuiRendererVisualBridge visuals;
    GuiVisualListRendererBridge* list = nullptr;
    GuiClipStackState* clips = nullptr;
    const GuiClipStackBindings* clipBindings = nullptr;
};
class StdGuiVisualListRenderer final : public GuiRendererFactory {
public:
    explicit StdGuiVisualListRenderer(GuiVisualListRendererLuaContext&);
    ~StdGuiVisualListRenderer() noexcept(false) override;
    const char* ClassName() const override;
    GuiVisual* SelectedHilight() const noexcept {return selected_;}
    GuiVisual* MouseHilight() const noexcept {return mouse_;}
    void SetSelectedHilight(GuiVisual*);
    void SetMouseHilight(GuiVisual*);
    void Draw(WidgetEventFallbackRecord&,events::EventRecord&,WidgetEventFallbackContext&) override;
private:
    GuiVisualListRendererLuaContext& context_;
    GuiVisual *selected_=nullptr,*mouse_=nullptr;
};
void bindGuiVisualListRendererLuaContext(lua_State*,GuiVisualListRendererLuaContext&);
int registerGuiVisualListRendererLuaBindings(lua_State*); // 00866E58
int registerGuiVisualListRendererLuaBindings(lua_State*,GuiVisualListRendererLuaContext&);
StdGuiVisualListRenderer* readGuiVisualListRendererLua(lua_State*,int);
StdGuiVisualListRenderer* registerDefaultGuiVisualListRenderer(GuiVisualListRendererLuaContext&,
    GuiRendererLuaRegistry&,GuiVisualLuaContext&); // borrowed StdVisualList registry owner
}
