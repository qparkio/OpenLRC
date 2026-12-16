#pragma once
#include "ConsoleEvents.h"
#include "WidgetVisibility.h"
#include "../core/ConsoleControls.h"
namespace lrc::gui {
// Semantic display target; the renderer record remains a separate observed ABI
// prefix. It is never cast to a C++ ConsoleDisplayTarget vtable.
class ConsoleRendererDisplayTarget final:public console::ConsoleDisplayTarget {
    ConsoleRendererRecord& state;
    ConsoleRendererBindings host;
    WidgetVisibilityContext& widgets;
    void* focusContext;
    std::uint32_t (*setFocusResult)(void*,ConsoleWidgetRecord*); // 005EA90C result remains explicit
    std::uint32_t tailResult=0;
    ConsoleRendererBindings VisibilityBindings();
    static std::uint32_t Visible(void*,ConsoleRendererRecord&);
    static void Activate(void*,ConsoleWidgetRecord*,ConsoleWidgetRecord*);
    static void SetVisible(void*,ConsoleWidgetRecord*,std::uint32_t);
    static ConsoleWidgetRecord* Focus(void*);
    static void SetFocus(void*,ConsoleWidgetRecord*);
public:
    ConsoleRendererDisplayTarget(ConsoleRendererRecord&,ConsoleRendererBindings,WidgetVisibilityContext&,void*,std::uint32_t (*)(void*,ConsoleWidgetRecord*));
    void AppendText(const char* text)override;
    std::uint32_t Show();
    std::uint32_t Hide();
    std::uint32_t IsVisible()const;
    static console::ConsoleVisibilityApi ControlsApi();
};
struct ConsoleEventControlsComposition {
    console::ConsoleControlsContext& controls;
    static std::uint32_t Show(void*);
    static std::uint32_t Hide(void*);
    static std::uint32_t Visible(void*);
    static float SlideSpeed(void*);
};
}
