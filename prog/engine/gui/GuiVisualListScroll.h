#pragma once
#include "GuiVisualListCore.h"
namespace lrc::gui {
struct GuiVisualListScrollContext {
    foundation::GlobalNameMap*& eventNames; // live 009A1E24
    std::int32_t& scrolled; // live 00933BE0
    void* services;
    std::int32_t (*dispatch)(void*,GuiVisualListRecord&,events::EventRecord&); // actual +04
};
class GuiVisualListScroll {
public:
    GuiVisualListScroll(GuiVisualListCore&,GuiVisualListScrollContext&);
    void Backward(float); // +60 005ED29C, subtract then emit
    void Forward(float); // +64 005ED360, add then emit
    void BackwardDistance(const WidgetGeometryExpression&); // 005F0634 -> +60
    void ForwardDistance(const WidgetGeometryExpression&); // 005F05E0 -> +64
    void Set(float,std::uint8_t notify); // +68 005ED424
    void Begin(); // +6C 005ED4EC
    void End(); // +70 005ED5A8, exact 7EFFFFFF float bits
    void Item(std::int32_t); // +C8 005EFCB4, real numeric/range/event family
    GuiVisualListCore& core() noexcept {return core_;}
private:
    GuiVisualListCore& core_;
    GuiVisualListScrollContext& context_;
    void Emit();
};
// Bind only with the real per-record scroll owner. Shared facade contexts must
// resolve that owner explicitly, not reinterpret an arbitrary service pointer.
void ScrollGuiVisualListItem(void* scrollOwner,GuiVisualListRecord&,std::int32_t);
}

