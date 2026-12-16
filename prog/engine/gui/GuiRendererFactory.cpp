#include "GuiRendererFactory.h"
#include "GuiVisualLua.h"
#include <stdexcept>

namespace lrc::gui {
GuiRendererFactory::GuiRendererFactory(foundation::DObjectRegistry& objects,
    std::uint32_t nativeTable) : DObject(objects), token_{{nativeTable}, this} {}

GuiRendererFactory::~GuiRendererFactory() noexcept(false) {
    // 005D2B60: current back then front; overwrite never deletes displaced owners.
    auto* back = back_; back_ = nullptr; if (back) delete back;
    auto* front = front_; front_ = nullptr; if (front) delete front;
}
const char* GuiRendererFactory::ClassName() const { return "GuiRenderer"; }
GuiRendererFactory* GuiRendererFactory::Create(WidgetEventFallbackRecord&) { return this; }
void GuiRendererFactory::SetBackVisual(GuiVisual* visual) {
    if (visual && !visual->alive()) throw std::logic_error("deleted GuiVisual attachment");
    back_ = visual;
}
void GuiRendererFactory::SetFrontVisual(GuiVisual* visual) {
    if (visual && !visual->alive()) throw std::logic_error("deleted GuiVisual attachment");
    front_ = visual;
}
void GuiRendererFactory::Draw(WidgetEventFallbackRecord& widget,
    events::EventRecord& event, WidgetEventFallbackContext& services) {
    // 005DE190 has no grayed suppression or family query. Typed callbacks
    // perform the actual visual +10/+14 and child widget +04 protocols.
    if (!services.updateVisual || !services.drawVisual || !services.dispatchWidget)
        throw std::logic_error("GuiRenderer draw services are not bound");
    if (back_) {
        services.updateVisual(services.context, back_, widget.metrics, widget.geometry);
        services.drawVisual(services.context, back_, event);
    }
    if (widget.firstVisual) services.drawVisual(services.context, widget.firstVisual, event);
    auto count = widget.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto** children = reinterpret_cast<WidgetEventFallbackRecord**>(widget.children.data);
        if (children[index]) {
            services.dispatchWidget(services.context, *children[index], event, nullptr);
            count = widget.children.count;
        }
    }
    if (front_) {
        services.updateVisual(services.context, front_, widget.metrics, widget.geometry);
        services.drawVisual(services.context, front_, event);
    }
    if (widget.secondVisual) services.drawVisual(services.context, widget.secondVisual, event);
}
void DrawGuiRendererDelegate(WidgetEventFallbackContext& services, void* delegate,
    WidgetEventFallbackRecord& widget, events::EventRecord& event) {
    if (!delegate) throw std::invalid_argument("renderer delegate is null");
    // Widget slots already contain semantic DObjects, not untrusted userdata.
    auto* renderer = dynamic_cast<GuiRendererFactory*>(static_cast<foundation::DObject*>(delegate));
    if (!renderer) throw std::invalid_argument("draw delegate is not a semantic renderer");
    renderer->Draw(widget, event, services);
}
} // namespace lrc::gui
