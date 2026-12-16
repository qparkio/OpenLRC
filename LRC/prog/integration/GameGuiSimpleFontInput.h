#pragma once
#include "GameGuiWindows.h"
#include "GameGuiRenderer.h"
#include "GameInputShortcuts.h"
#include "game/GamePhysicalMaterialViews.h"
#include "core/GuiInputModules.h"
#include "core/GuiShortcutCreation.h"
#include "core/GuiFontDrawing.h"
#include "core/ConsoleDisplay.h"
#include "gui/ScreenLogRenderer.h"
#include "gui/GuiTextMeasurement.h"
#include "CutScenes/CutsceneEditorAccess.h"
#include <memory>

namespace lrc::game {
struct NativeGameGuiSimpleFontInput;
//The first interface is the frame receiver at009a1244. The independent
//EventHandlerNode base begins at+04; its Lua word is left untouched by ctor.
struct NativeGameGuiSimpleFontMethods {
    void (__thiscall* update)(NativeGameGuiSimpleFontInput*,std::int32_t milliseconds); //704058,RET4
    void (__thiscall* beginFrame)(NativeGameGuiSimpleFontInput*); //704250
    void (__thiscall* render)(NativeGameGuiSimpleFontInput*,std::uint32_t unused); //70428c,RET4
    void (__thiscall* unused0c)(NativeGameGuiSimpleFontInput*,std::uint32_t,std::uint32_t); //70310c,RET8
    void (__thiscall* unused10)(NativeGameGuiSimpleFontInput*,std::uint32_t); //4010c4,RET4
    void (__thiscall* statistics)(NativeGameGuiSimpleFontInput*,float,float,float); //704414,RET0c
    std::uint32_t (__thiscall* available)(NativeGameGuiSimpleFontInput*); //525288
};
struct NativeGameGuiSimpleFontInput {
    const NativeGameGuiSimpleFontMethods* methods;
    events::EventHandlerNodeRecord handler; //04,vtable a03358;08 untouched
    input::GuiShortcutSet* shortcuts; //0c,ctor leaves untouched
    std::int32_t classes[13]; //10..40,constructed -1,reverse destruction
    std::int32_t width,height; //44/48,assigned at module initialization
    std::uint32_t previousMouseButtons; //4c,assigned after centering mouse
};
struct NativeGameGuiBeginFrame;
struct NativeGameGuiBeginFrameMethods {void (__thiscall* begin)(NativeGameGuiBeginFrame*);};
struct NativeGameGuiBeginFrame {const NativeGameGuiBeginFrameMethods* methods;};
struct GameGuiSimpleFontInputState {
    NativeGameGuiSimpleFontInput*& owner; //009a22ac
    NativeGameGuiSimpleFontInput*& frameReceiver; //009a1244
    foundation::ModuleRecord*& module; //009a22b0
    gui::GuiWindowContainerRecord*& window; //009a21c8
    gui::ConsoleWidgetRecord*& root; //009a21cc
    NativeGameGuiBeginFrame*& beginFrame; //009a120c
    std::uint8_t& inputEnabled; //009a1228
    std::uint8_t& renderEnabled; //0092d3c8
    std::uint8_t& accelerators; //009a22a8
    std::uint8_t& wire; //009a1214
    std::uint8_t& useFog; //0092d17c
    std::uint8_t& fogRB; //009a1218
    std::uint8_t& screenshot; //009a1248
    std::uint8_t& cubeScreenshot; //009a124c
    std::uint8_t& screenMovie; //009a1250
    std::uint8_t& restartHdr; //009a1254
    std::uint32_t& frameCount; //009b884c
    std::uint32_t& secondaryCount; //009b8850
    std::uint32_t& thirdCount; //009b8854
    std::int32_t& timeEvent; //009a1e18
    std::int32_t& coordinateEvent; //009a1ddc
    std::int32_t& drawEvent; //009a1de0
};
struct GameGuiSimpleFontDrawing {
    fonts::GuiFontState& coreFonts; //009a1410,distinct from GUI font catalog
    fonts::GuiFontDrawState& coreDraw;
    fonts::GuiFontDrawContext& coreContext;
    gui::ScreenLog& log;
    gui::ScreenLogState logState;
    const gui::ScreenLogDrawBindings& logDrawing;
    gui::GuiTextMeasurementState measurement;
    gui::GuiTextDrawingState text;
    const gui::GuiTextDrawingBindings& textDrawing;
    char* statisticsBuffer; //009ba3f0,borrowed CRT formatting storage
    char (&formattedBuffer)[1024]; //same005cfd0c GUI formatting workspace
};
struct GameGuiMaterialDisplayState {
    std::uint8_t& enabled; //0092d2b4
    std::uint8_t& sourceEnabled; //009a1864
    std::uint8_t& show; //009a186c
    GamePhysicalMaterialViews& materials; //one canonical PhysicalMaterials
};
class GameGuiSimpleFontInputServices {
public:
    GameGuiSimpleFontInputServices(GameGuiSimpleFontInputState,GameGuiSimpleFontDrawing,
        GameGuiMaterialDisplayState,GameFoundationBridge&,input::InputEventRuntime&,
        input::GuiInputModule& keyboard,input::GuiInputModule& mouse,
        input::GuiShortcutCreationContext&,foundation::ModuleRegistry&,
        console::ConsoleDisplayState&,cutscene::EditorShowGlobals&);
    ~GameGuiSimpleFontInputServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiSimpleFontInputServices& Required();
    foundation::InitializationModule* ModuleBinding(foundation::ModuleRecord*);
    GameGuiSimpleFontInputState state;
    GameGuiSimpleFontDrawing drawing;
    GameGuiMaterialDisplayState materialDisplay;
    GameFoundationBridge& foundation;
    input::InputEventRuntime& input;
    input::GuiInputModule& keyboard;
    input::GuiInputModule& mouse;
    input::GuiShortcutCreationContext& shortcutCreation;
    foundation::ModuleRegistry& modules;
    console::ConsoleDisplayState& console;
    cutscene::EditorShowGlobals& editor;
private:
    std::unique_ptr<foundation::InitializationModule> moduleBinding_;
};
void RegisterGameGuiSimpleFontInput(); //007055ec
void PublishGameGuiSimpleFontInput(); //007056f8
void InitializeGameGuiSimpleFontInput(); //00705184
void ShutdownGameGuiSimpleFontInput(); //007055bc
void DestroyGameGuiSimpleFontInput(NativeGameGuiSimpleFontInput*,std::uint32_t); //00703fc8,secondary thunk
void DestroyGameGuiSimpleFontModule(foundation::ModuleRecord*,std::uint32_t); //00703f5c
void __fastcall UpdateGameGuiSimpleFontInput(NativeGameGuiSimpleFontInput*,void*,std::int32_t); //00704058
void BeginGameGuiSimpleFontFrame(); //00704250
//The same original body with borrowed canonical painter/counter words. This
//lets the existing GUI receiver forward its Begin without a second receiver
//or a direct Act call. CurrentScene+1c is BeginFrame,not Activate+08.
void BeginGameGuiSimpleFontFrame(NativeGameGuiBeginFrame*,std::uint32_t& frameCount,
    std::uint32_t& secondaryCount,std::uint32_t& thirdCount);
void __fastcall RenderGameGuiSimpleFontInput(NativeGameGuiSimpleFontInput*,void*,std::uint32_t); //0070428c
void __fastcall DrawGameGuiSimpleFontStatistics(NativeGameGuiSimpleFontInput*,void*,float,float,float); //00704414
//Shared with the process receiver: the same13 original ClassIds and gameGui set.
void InitializeGameGuiGlobalShortcuts(NativeGameGuiSimpleFontInput&,foundation::GlobalNameMap&,input::GuiShortcutCreationContext&);
void ReleaseGameGuiGlobalShortcuts(NativeGameGuiSimpleFontInput&,foundation::GlobalNameMap&);
bool HandleGameGuiShortcutDialogInput(NativeGameGuiSimpleFontInput&,std::int32_t shortcut,
    foundation::GlobalNameMap&,std::uint8_t& accelerators);
std::int32_t HandleGameGuiSimpleFontInput(NativeGameGuiSimpleFontInput*,events::EventRecord&,void* sender); //007046cc,RET8
//Scene-input portion of007046cc, shared with the process-owned GUI receiver.
//The caller retains the shortcut ClassId until the scene and GUI have consumed it.
std::int32_t HandleGameGuiSceneInput(NativeGameGuiSimpleFontInput*,input::InputEvent&,
    std::int32_t shortcut,foundation::GlobalNameMap*,input::InputEventTypes&);
std::uint32_t IsGameGuiSimpleFontInputHandlerClass(std::int32_t consumed); //00521efc
std::int32_t* AcquireGameGuiSimpleFontInputHandlerClass(std::int32_t*); //00521fb8,hiddenoutRET4
void PushGameGuiSimpleFontInputHandler(lua_State*,NativeGameGuiSimpleFontInput*); //00521fe0
gui::GuiTextRectangle& __fastcall GameGuiGlyphRectangle(std::uint32_t character); //005cf66c
void __fastcall DrawGameGuiPhysicalMaterials(std::uint8_t beginDrawing); //006c4594
void __fastcall DrawGameGuiText(const char* text,std::int32_t length); //005cfd38
}
static_assert(sizeof(lrc::game::NativeGameGuiSimpleFontMethods)==0x1c);
static_assert(sizeof(lrc::game::NativeGameGuiSimpleFontInput)==0x50);
static_assert(offsetof(lrc::game::NativeGameGuiSimpleFontInput,handler)==0x04);
static_assert(offsetof(lrc::game::NativeGameGuiSimpleFontInput,shortcuts)==0x0c);
static_assert(offsetof(lrc::game::NativeGameGuiSimpleFontInput,classes)==0x10);
static_assert(offsetof(lrc::game::NativeGameGuiSimpleFontInput,previousMouseButtons)==0x4c);
