#pragma once
#include "GameGuiConsole.h"
#include "GameGuiConsoleList.h"
#include "GameGuiConsoleHost.h"

namespace lrc::game {
class GameProcessGui;
class GameProcessFoundation;
// Single composition of the original display record, existing window graph,
// typed focus/event routing and the application's command/history owners.
class GameGuiConsoleComposition final {
public:
    GameGuiConsoleComposition(GameProcessGui&,GameProcessFoundation&,
        GameGuiControlNodeServices&,GameProcessGuiDrawing&,gui::GuiRendererLuaRegistry&,
        gui::GuiVisualLuaContext&,std::int32_t& listClass,
        std::int32_t& timeStep,std::int32_t& handlerInput,
        std::int32_t& editorInput,std::int32_t& rootInput,
        console::ConsoleDisplayState&,console::ConsoleControlsContext&);
    ~GameGuiConsoleComposition();
    void Shutdown(); //before deleting the canonical window or renderer registry
private:
    GameProcessGui& gui_;
    GameProcessFoundation& foundation_;
    GameGuiControlNodeServices& controls_;
    console::ConsoleControlsContext& consoleControls_;
    GameGuiConsoleListServices listServices_;
    events::EventHubRuntime runtime_;
    gui::WidgetVisibilityContext visibility_;
    gui::ConsoleStartupContext startup_;
    gui::ConsoleEventContext events_;
    gui::ConsoleRendererBindings renderer_;
    console::ConsoleLifecycleContext lifecycle_;
    GameGuiConsoleServices owner_;
    console::ConsoleVisibilityApi previousControls_;
    static std::int32_t Hidden(void*,events::EventRecord&,events::EventHubStorage&);
    static void VisibilityDispatch(void*,gui::WidgetVisibilityRecord&,events::EventRecord&,void*);
    static gui::ConsoleWidgetRecord* Root(void*);
    static void ClearRootLifetime(void*,gui::ConsoleWidgetRecord*);
    static void RegisterLua(void*,lua_State*);
    static gui::ConsoleWidgetRecord* Find(void*,gui::ConsoleWidgetRecord*,std::int32_t);
    static gui::ConsoleListRecord* FindList(void*,gui::ConsoleWidgetRecord*,std::int32_t);
    static bool IsList(void*,gui::ConsoleListRecord*,std::int32_t);
    static events::EventHubStorage& Hub(void*,gui::ConsoleWidgetRecord*);
    static gui::ConsoleWidgetRecord* Focus(void*);
    static std::uint32_t SetFocusResult(void*,gui::ConsoleWidgetRecord*);
    static void SetFocus(void*,gui::ConsoleWidgetRecord*);
    static void Dispatch(void*,gui::ConsoleWidgetRecord*,events::EventRecord&,gui::ConsoleWidgetRecord*);
    static void HideRenderer(void*,gui::ConsoleRendererRecord&);
    static void* CreateShortcut(void*,const char*,const std::int32_t*,std::int32_t);
    static void EnableShortcut(void*,void*);
    static void RemoveShortcut(void*,void*);
    static std::int32_t Shortcut(void*,const input::InputEvent&);
    static void DiagnosticContext(void*,const char*,std::int32_t);
    static void Diagnostic(void*,const char*,const char*);
    static std::uint32_t ShowConsole(void*);
    static std::uint32_t HideConsole(void*);
    static std::uint32_t ConsoleVisible(void*);
    static float SlideSpeed(void*);
    static std::uint32_t RendererVisible(void*,gui::ConsoleRendererRecord&);
    static void WidgetVisible(void*,gui::ConsoleWidgetRecord*,std::uint32_t);
    static void ActivateChild(void*,gui::ConsoleWidgetRecord*,gui::ConsoleWidgetRecord*);
    static void CloseLua(void*,void*);
    static void Append(void*,gui::ConsoleListRecord*,const char*);
    static void RemoveFirst(void*,gui::ConsoleListRecord*);
    static void Replace(void*,gui::ConsoleListRecord*,console::ConsoleStringArray&);
    static std::uint32_t Capacity(void*,foundation::ContainerAllocator&,void*,std::uint32_t);
    static foundation::ContainerAllocator& TemporaryAllocator(void*);
    static std::uint32_t ShowDisplay(void*,console::ConsoleDisplayTarget*);
    static std::uint32_t HideDisplay(void*,console::ConsoleDisplayTarget*);
    static std::uint32_t VisibleDisplay(void*,console::ConsoleDisplayTarget*);
    void RequireDisplay(console::ConsoleDisplayTarget*);
};
}
