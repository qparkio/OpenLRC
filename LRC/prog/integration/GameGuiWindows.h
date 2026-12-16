#pragma once
#include "GameGuiInputHub.h"
#include <memory>

namespace lrc::game {
struct NativeGameGuiWindowState {
    foundation::RawStorage& windows; //00933ba8/3bac/3bb0
    NativeScoreAllocator*& allocator; //00933bb4, captured Tab allocator
    std::uint32_t& currentWindow; //009a11e0, borrowed HWND
    std::int32_t& windowClass; //00933b48
};
// Owns host callback adapters only. Native windows are separately allocated5c
// records. This owner must outlive their registered EventHub callbacks.
class GameGuiWindowServices {
public:
    GameGuiWindowServices(NativeGameGuiWindowState,GameFoundationBridge&,
        gui::GuiWindowContainerContext&);
    ~GameGuiWindowServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiWindowServices& Required();
    GameGuiWindowDispatch DispatchBinding() noexcept;
    events::EventHubRuntime Runtime(gui::GuiWindowContainerRecord&);
    NativeGameGuiWindowState state;
    GameFoundationBridge& foundation;
    gui::GuiWindowContainerContext& context;
private:
    struct State;
    std::unique_ptr<State> bindings_;
    friend gui::GuiWindowContainerRecord* __fastcall CreateGameGuiWindow(std::uint32_t);
    friend void DestroyGameGuiWindow(gui::GuiWindowContainerRecord*,std::uint32_t);
    friend std::int32_t DispatchGameGuiWindow(gui::GuiWindowContainerRecord*,events::EventRecord&);
};
gui::GuiWindowContainerRecord* __fastcall CreateGameGuiWindow(std::uint32_t window); //005eab34
void __fastcall DestroyGameGuiWindowByHandle(std::uint32_t window); //005eaf70
gui::GuiWindowContainerRecord* __fastcall FindGameGuiWindow(std::uint32_t window); //005eafa8
void DestroyGameGuiWindow(gui::GuiWindowContainerRecord*,std::uint32_t flags); //005ea258/278
std::int32_t DispatchGameGuiWindow(gui::GuiWindowContainerRecord*,events::EventRecord&); //00701304
std::uint32_t IsGameGuiWindowClass(std::int32_t consumedClass); //005ea4b4
std::int32_t* AcquireGameGuiWindowClass(std::int32_t* output); //005ea6bc,hiddenoutRET4
const char* GameGuiWindowClassName(); //005ea6dc
}
