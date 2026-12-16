#pragma once
#include "GameProcessFoundation.h"
#include "GameProcessInput.h"
#include "GameProcessVideo.h"
#include "GameGuiSimpleFontInput.h"
#include "gui/GameMenuController.h"
#include "gui/GameMinimapVisual.h"
#include "gui/GameLifeBarVisual.h"
#include <memory>

namespace lrc::console {struct ConsoleDisplayState;struct ConsoleHistoryContext;struct ConsoleControlsContext;class CommandDispatcher;}

namespace lrc::game {
class GameProcessMovies;
class GameProcessGuiDrawing;
// One host attachment of the recovered Lua/GUI owners. The menu itself is
// executed from the original installed scripts, with their property/event tree.
class GameProcessGui final {
public:
    GameProcessGui(GameProcessFoundation&,GameProcessInput&,GameProcessVideo&,GameProcessMovies&);
    ~GameProcessGui();
    GameProcessGui(const GameProcessGui&)=delete;
    GameProcessGui& operator=(const GameProcessGui&)=delete;
    void Activate();
    void Initialize(const char* fontPath,const char* hotkeyPath);
    void InitializeFonts(const char* fontPath);
    void InitializeHotkeys(const char* hotkeyPath);
    void BindFrameReceiver(NativeGameGuiSimpleFontInput*&);
    void Update(float seconds);
    void Draw();
    void DrawTextureQuad(dagor_native::dx9::Texture2DRecord*,float left,float top,float right,float bottom,
        float baseU,float baseV,float axisXU,float axisXV,float axisYU,float axisYV);
    void BeforeReset();
    void AfterReset();
    void Shutdown();
    dagor::script::GameLuaRuntime& Lua() noexcept;
    lua_State* CreateScriptState();
    void CloseScriptState(lua_State*);
    gui::ScreenLogDrawBindings& ScreenDrawing() noexcept;
    GameProcessGuiDrawing& Drawing() noexcept;
    std::int32_t& DrawEventClass() noexcept; //009a1de0
    const dagor::script::GameLuaRegistrars& Registrars() noexcept;
    GameMenuServices& Menu() noexcept;
    //Minimap services (0053a594 family) need this owner's visual Lua context, picture
    //catalog and texture bindings. The minimap cells and traffic producer belong to Main.
    void ComposeMinimap(NativeMinimapState,GameMinimapTraffic&,std::uint32_t& mathCpu);
    void ComposeLifeBar(); //HUD life bar visual services
    void ComposeConsole(console::ConsoleDisplayState&,console::ConsoleHistoryContext&,
        console::ConsoleControlsContext&,console::CommandDispatcher&);
    foundation::GlobalNameMap*& SoundNames() noexcept;
    static GameProcessGui& Required();
    // Window deactivation cancels the native hover/press capture without a click.
    static void CancelMouseCaptureIfActive();
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
