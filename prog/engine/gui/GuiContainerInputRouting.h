#pragma once
#include "ConsoleRenderer.h"
#include "../core/UserInputEvents.h"

namespace lrc::gui {
// Borrowed actual slots, allowing capture/focus records to share the same root
// without manufacturing a larger native record or aliasing one prefix as another.
struct GuiContainerInputState {
    events::EventHubStorage& hub; // native container identity/prefix
    ConsoleWidgetRecord*& root; // +4C
    ConsoleWidgetRecord*& captured; // +50
    ConsoleWidgetRecord*& focused; // +54
};
struct GuiContainerInputClasses {
    std::int32_t& mouse; // 009A1DEC
    std::int32_t& processMouse; // 009A1DF0
    std::int32_t& captureGain; // 009A1DF4
    std::int32_t& captureLoss; // 009A1DF8
    std::int32_t& keyboard; // 009A1DFC
    std::int32_t& processKeyboard; // 009A1E00
    std::int32_t& focusGain; // 009A1E08
    std::int32_t& focusLoss; // 009A1E0C
};
struct GuiContainerInputContext {
    foundation::GlobalNameMap*& names; // live 009A1E24 on each operation
    GuiContainerInputClasses classes;
    void* services;
    std::int32_t (*dispatchWidget)(void*,ConsoleWidgetRecord&,events::EventRecord&,void* sender);
};
// Stable registered owner. All storage/services borrowed and must outlive lists.
class GuiContainerInputRouting {
public:
    GuiContainerInputRouting(GuiContainerInputState,GuiContainerInputContext&);
    GuiContainerInputRouting(const GuiContainerInputRouting&)=delete;
    GuiContainerInputRouting& operator=(const GuiContainerInputRouting&)=delete;
    std::int32_t Mouse(input::InputEvent&); // 005EB138
    std::int32_t Keyboard(input::InputEvent&); // 005EB32C
    std::int32_t Fallback(events::EventRecord&); // 005EB578
    // Adds mouse then keyboard constructor registrations to a constructed hub.
    void InitializeHandlers(events::EventHubRuntime&);
    // Bind runtime fallback with bindings.context=this (capacity may use adapter).
    static std::int32_t FallbackCallback(void*,events::EventHubStorage&,events::EventRecord&);
private:
    GuiContainerInputState state_;
    GuiContainerInputContext& context_;
    void RequireContainer() const;
    std::int32_t Route(input::InputEvent&,bool keyboard);
    void DestroyTemporary(input::InputEvent&);
    static std::int32_t MouseCallback(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t KeyboardCallback(void*,events::EventRecord&,events::EventHubStorage&);
};
}
