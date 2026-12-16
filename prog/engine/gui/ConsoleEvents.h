#pragma once
#include "ConsoleRenderer.h"
#include "../core/RecoveredDerivedEvents.h"
#include "../core/UserInputEvents.h"

namespace lrc::gui {
struct ConsoleEventBindings {
    void* context;
    // 006DBA60 returns a ClassId owning one reference, consumed by this caller.
    std::int32_t (*shortcutClass)(void*,const input::InputEvent&);
    std::uint32_t (*showConsole)(void*); // 0067DB90
    std::uint32_t (*hideConsole)(void*); // 0067DB9C
    std::uint32_t (*consoleVisible)(void*); // 0067DD98
    float (*slideSpeed)(void*); // 0067DDA4
    std::uint32_t (*rendererVisible)(void*,ConsoleRendererRecord&); // renderer +18
    void (*widgetVisible)(void*,ConsoleWidgetRecord*,std::uint32_t); // 005DD9CC
    void (*dispatchWidgetEvent)(void*,ConsoleWidgetRecord*,events::EventRecord&,ConsoleWidgetRecord* sender); // widget +04
};
struct ConsoleEventContext {
    foundation::GlobalNameMap*& names; // current 009A1E24, reread at release
    std::int32_t& coordinateEvent; // 009A1DDC
    ConsoleEventBindings bindings;
};
void SetConsoleRendererHeight(ConsoleRendererRecord&,float,ConsoleEventContext&); // 005CC1BC
std::int32_t HandleConsoleInput(ConsoleRendererRecord&,const input::InputEvent&,ConsoleEventContext&); // 005CC498
std::int32_t AdvanceConsoleSlide(ConsoleRendererRecord&,const events::TimeStepEventRecord&,ConsoleEventContext&); // 005CC580
}
