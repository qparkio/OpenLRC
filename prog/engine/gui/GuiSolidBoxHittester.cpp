#include "GuiSolidBoxHittester.h"
#include "GuiTextArithmetic.h"

namespace lrc::gui {

GuiSolidBoxHittester::GuiSolidBoxHittester(foundation::DObjectRegistry& registry)
    : DObject(registry) {}

const char* GuiSolidBoxHittester::ClassName() const { return "GuiHittester"; }

GuiSolidBoxHittester* GuiSolidBoxHittester::Create(WidgetEventFallbackRecord&) noexcept {
    return this;
}

bool GuiSolidBoxHittester::Test(const WidgetEventFallbackRecord& widget,
    const std::array<float, 2>& position, std::int32_t) const noexcept {
    using namespace text_arithmetic;
    const auto& rectangle = widget.geometry.rectangle;
    const auto x = Load(position[0]);
    const auto left = Load(rectangle.x);
    // 005DF05A JBE after FCOM(left,x): unordered passes this bound.
    if (Greater(left, x)) return false;
    const auto top = Load(rectangle.y);
    const auto y = Load(position[1]);
    // 005DF06D JAE after FCOM(y,top): unordered fails this bound.
    if (LessOrUnordered(y, top)) return false;
    const auto right = Add(left, Load(rectangle.width));
    // 005DF089 JB after FCOM(x,right): unordered passes this bound.
    if (!LessOrUnordered(x, right)) return false;
    const auto bottom = Add(top, Load(rectangle.height));
    // 005DF09B JA after FCOM(bottom,y): unordered fails this bound.
    return Greater(bottom, y);
}

} // namespace lrc::gui
