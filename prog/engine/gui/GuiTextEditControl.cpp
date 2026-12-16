#include "GuiTextEditControl.h"
#include <stdexcept>

namespace lrc::gui {
GuiTextEditControl::GuiTextEditControl(GuiTextEditRecord& record,GuiTextEditControlContext& context)
    :record_(record),context_(context) {
    RequireTextEdit();
    if(!context_.hitTest)throw std::invalid_argument("TextEdit requires actual typed hit-test endpoint");
}
void GuiTextEditControl::RequireTextEdit() const {
    if(record_.node.virtualTable!=0x009ecac0)
        throw std::invalid_argument("TextEdit controls require native TextEdit family");
}
std::int32_t GuiTextEditControl::Mouse(input::InputEvent& event) {
    RequireTextEdit();
    bool inside=true;
    auto* identity=reinterpret_cast<ConsoleWidgetRecord*>(&record_);
    if(event.handler!=&record_&&record_.node.hitTester) {
        if(!event.data.pc.mouse)throw std::logic_error("native TextEdit hit path dereferences absent mouse snapshot");
        std::array<float,2> position;
        event.data.pc.mouse->Position(position[0],position[1]);
        inside=context_.hitTest(context_.services,record_.node.hitTester,record_,position,1);
    }
    if(!context_.names)throw std::logic_error("TextEdit current event names are absent");
    const auto* action=context_.names->Name(event.action);
    if(action==context_.names->Name(context_.mouseMove))return 1;
    SetFocusedWidget(inside?identity:nullptr,context_.focus);
    SetCapturedWidget(inside?identity:nullptr,context_.capture);
    return inside?1:0;
}
std::int32_t GuiTextEditControl::CancelRepeat(events::EventRecord&) {
    RequireTextEdit();
    record_.repeatActive231=0;record_.repeatStarted23C=0;
    return 0;
}
}
