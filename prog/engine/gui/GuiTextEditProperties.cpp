#include "GuiTextEditProperties.h"
#include "GuiTextArithmetic.h"
#include <cstring>
#include <stdexcept>

namespace lrc::gui {
GuiTextEditProperties::GuiTextEditProperties(GuiTextEditRecord& r,GuiTextEditPropertiesContext& c)
    :record_(r),context_(c) {RequireTextEdit();}
void GuiTextEditProperties::RequireTextEdit() const {
    if(record_.node.virtualTable!=0x009ecac0)throw std::invalid_argument("TextEdit properties require actual family");
}
float GuiTextEditProperties::delayTime() const {RequireTextEdit();return record_.delay238;}
float GuiTextEditProperties::stepScroll() const {RequireTextEdit();return record_.step240;}
void GuiTextEditProperties::setDelayTime(float v) {RequireTextEdit();record_.delay238=v;}
void GuiTextEditProperties::setStepScroll(float v) {RequireTextEdit();record_.step240=v;}
std::uint8_t GuiTextEditProperties::centerAligned() const {RequireTextEdit();return record_.flag1B1;}
std::uint8_t GuiTextEditProperties::handleEnterKey() const {RequireTextEdit();return record_.flag230;}
void GuiTextEditProperties::setCenterAligned(std::uint8_t v) {RequireTextEdit();record_.flag1B1=v;}
void GuiTextEditProperties::setHandleEnterKey(std::uint8_t v) {RequireTextEdit();record_.flag230=v;}
std::int32_t GuiTextEditProperties::maxCharCount() const {RequireTextEdit();return record_.maxCount24C;}
std::uint32_t GuiTextEditProperties::textColor() const {
    RequireTextEdit();std::uint32_t v;std::memcpy(&v,record_.textColor224.data(),4);return v;
}
void GuiTextEditProperties::setTextColor(std::uint32_t v) {
    RequireTextEdit();std::memcpy(record_.textColor224.data(),&v,4);
}
const char* GuiTextEditProperties::text() const {
    RequireTextEdit();return record_.text20C.data&&record_.text20C.count>0?
        reinterpret_cast<const char*>(record_.text20C.data):"";
}
const char* GuiTextEditProperties::font() {
    RequireTextEdit();if(!context_.strings)throw std::logic_error("TextEdit current string allocator is absent");
    const auto& name=GetGuiTextFontName(context_.measurement.fonts,context_.fontNameCache,
        *context_.strings,record_.font220);
    return GuiTextFontNameCStr(name);
}
void GuiTextEditProperties::setFont(const char* name) {
    RequireTextEdit();if(!context_.comparison.compare)throw std::logic_error("TextEdit font name comparison is absent");
    auto index=FindGuiTextFont(context_.measurement.fonts,context_.comparison,name);
    if(index<0)index=0;
    if(index==record_.font220)return;
    record_.font220=index;Measure();
}
void GuiTextEditProperties::Measure() {
    RequireTextEdit();auto state=context_.measurement;
    SelectGuiTextFont(state.fonts,record_.font220,0);
    const auto bounds=MeasureGuiText(state,text(),-1);
    namespace a=text_arithmetic;
    const bool invalid=a::LessOrUnordered(a::Load(bounds.right),a::Load(bounds.left))
        ||a::Greater(a::Load(bounds.top),a::Load(bounds.bottom));
    record_.width228=invalid?0.0f:a::Store(a::Subtract(a::Load(bounds.right),a::Load(bounds.left)));
    GuiTextPoint metric;
    GetGuiTextFontMetrics(state.fonts,metric,record_.font220);
    record_.height22C=metric.y;
}
}
