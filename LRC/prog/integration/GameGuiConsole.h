#pragma once
#include "GameFoundationBridge.h"
#include "gui/ConsoleStartup.h"
#include "gui/ConsoleVisibilityComposition.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
//005cc6dc returns +08 of the inline ConsoleRendererRecord at009334e8.
//This four-byte observed display prefix is not ConsoleDisplayTarget's host ABI.
struct NativeGameConsoleDisplay { std::uint32_t virtualTable; };
struct NativeGameGuiConsoleState {
    std::uint8_t& initialization; //009334e4, only bit0 is tested/set
    gui::ConsoleRendererRecord& renderer; //009334e8..0093351b
};
// Native callers load slot+18 directly (00492f15/00491ac6). This bridge
// is an actual Win32 thiscall table, distinct from the observed record's PE
// identity token and the semantic ConsoleDisplayTarget's smaller host vtable.
class GameGuiConsoleServices;
struct NativeGameConsoleView;
struct NativeGameConsoleViewMethods {
    NativeGameConsoleView* (__thiscall* destroy)(NativeGameConsoleView*,std::uint32_t);
    void (__thiscall* initialize)(NativeGameConsoleView*,const char*);
    void (__thiscall* shutdown)(NativeGameConsoleView*);
    void (__thiscall* append)(NativeGameConsoleView*,const char*);
    std::uint32_t (__thiscall* show)(NativeGameConsoleView*);
    std::uint32_t (__thiscall* hide)(NativeGameConsoleView*);
    std::uint32_t (__thiscall* visible)(NativeGameConsoleView*);
    float (__thiscall* height)(NativeGameConsoleView*);
    void (__thiscall* setHeight)(NativeGameConsoleView*,float);
    void (__thiscall* unused24)(NativeGameConsoleView*,std::uint32_t); //004010c4 RET4
    void (__thiscall* exportLines)(NativeGameConsoleView*,console::ConsoleStringArray*);
    void (__thiscall* importLines)(NativeGameConsoleView*,console::ConsoleStringArray*);
};
struct NativeGameConsoleView {
    const NativeGameConsoleViewMethods* methods;
    GameGuiConsoleServices* owner; //borrowed process owner, not copied renderer state
};
static_assert(sizeof(NativeGameConsoleViewMethods)==0x30);
static_assert(offsetof(NativeGameConsoleViewMethods,visible)==0x18);
static_assert(sizeof(NativeGameConsoleView)==8);
struct NativeGameConsoleViewBindings;
class GameGuiConsoleServices {
public:
    GameGuiConsoleServices(NativeGameGuiConsoleState,gui::ConsoleStartupContext&,
        gui::ConsoleRendererBindings,gui::ConsoleEventContext&,
        gui::WidgetVisibilityContext&,void* focusContext,
        std::uint32_t (*focusResult)(void*,gui::ConsoleWidgetRecord*),
        console::ConsoleLifecycleContext&,foundation::LifecycleExitRegistration);
    ~GameGuiConsoleServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiConsoleServices& Required();
    NativeGameConsoleDisplay* Get(); //005cc6dc
    NativeGameConsoleView* RuntimeDisplay(console::ConsoleDisplayTarget*); //0067d06c native consumer ABI
    void Install(NativeGameConsoleDisplay*,const char*); //0067cf4c composition
    void DestroyClassReference(); //005cc080→005cbfd8, does not shut down Lua
    NativeGameGuiConsoleState state;
    gui::ConsoleStartupContext& startup;
    gui::ConsoleRendererBindings renderer;
    gui::ConsoleEventContext& eventContext;
    console::ConsoleLifecycleContext& lifecycle;
    gui::ConsoleRendererDisplayTarget target;
private:
    friend struct NativeGameConsoleViewBindings;
    NativeGameConsoleView runtimeView_{};
    void InitializeAttached(const char*); //same native startup, canonical process VM/wrapper
    foundation::LifecycleExitRegistration exits_;
    console::ConsoleRendererApi previousRenderer_;
    events::EventCallback previousSlide_,previousInput_;
    static void Exit(void*);
    static void InitializeDisplay(void*,console::ConsoleDisplayTarget*,const char*);
    static void ShutdownDisplay(void*,console::ConsoleDisplayTarget*);
    static void ApplyHeight(void*,console::ConsoleDisplayTarget*,std::uint32_t);
    static void ExportLines(void*,console::ConsoleDisplayTarget*,console::ConsoleStringArray&);
    static void ImportLines(void*,console::ConsoleDisplayTarget*,console::ConsoleStringArray&);
    static std::int32_t Slide(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t Input(void*,events::EventRecord&,events::EventHubStorage&);
    bool routes_=false;
};
NativeGameConsoleDisplay* GameGuiConsoleOwner(); //005cc6dc, stable base+08 pointer
void __fastcall InstallGameGuiConsole(NativeGameConsoleDisplay*,const char*); //0067cf4c
}
