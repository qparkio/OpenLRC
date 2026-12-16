#pragma once
#include "GameFoundationBridge.h"
#include "gui/GameMenuController.h"
#include "gui/GuiVisualLua.h"
#include "gui/StdGuiPictureVisual.h"
#include "gui/GuiTextFonts.h"

namespace lrc::game {
struct NativeGameGuiCursorManager;
struct NativeGameGuiCursorEntry {
    std::int32_t name;
    gui::GuiVisual* visual; //explicit semantic visual handle, not a native vtable
};
struct NativeGameGuiCursorManagerMethods {
    NativeMenuDialogMethods dialog; //00 deleting,04 update,08 RET4,0c ClassId
    void (__thiscall* unused10)(NativeGameGuiCursorManager*,std::uint32_t); //004010c4,RET4
    std::uint32_t (__thiscall* available)(NativeGameGuiCursorManager*); //00525288,returns1
    std::uint32_t (__thiscall* unused18)(NativeGameGuiCursorManager*,std::uint32_t,
        std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t); //006f9064,RET18,returns0
    std::uint32_t (__thiscall* addPicture)(NativeGameGuiCursorManager*,const std::int32_t*,
        float,float,float,float,const char*); //005c17dc,RET18
    void (__thiscall* addVisual)(NativeGameGuiCursorManager*,const std::int32_t*,gui::GuiVisual*); //005c1578,RET8
    gui::GuiVisual* (__thiscall* findVisual)(NativeGameGuiCursorManager*,const std::int32_t*); //005c1778,RET4
    void (__thiscall* pushLua)(NativeGameGuiCursorManager*,lua_State*); //005c18d4,RET4
};
struct NativeGameGuiCursorManager {
    const NativeMenuDialogMethods* methods; //prefix shared with menu009333f4
    std::int32_t currentName; //04,owned ClassId
    std::uint32_t untouched08;
    ScoreNativeTable<NativeGameGuiCursorEntry> cursors; //0c..1b
    std::int32_t currentIndex; //1c
    std::uint8_t luaOwned,padding21[3]; //20,constructor leaves untouched
};
struct NativeGameGuiManagerState {
    NativeGameGuiCursorManager*& manager; //00933400
    std::int32_t& arrowName; //00933404
    std::int32_t& defaultName; //00933408,same NativeMenuState.dialogValue
    std::int32_t& drawClass; //009a1de0
};
class GameGuiManagerServices {
public:
    GameGuiManagerServices(NativeGameGuiManagerState,GameFoundationBridge&,
        foundation::GlobalNameMap*& objectNames,foundation::GlobalNameMap*& eventNames,
        gui::GuiVisualLuaContext&,gui::GuiPictureResources&,gui::GuiPictureDrawing&) noexcept;
    ~GameGuiManagerServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiManagerServices& Required();
    NativeGameGuiManagerState state;
    GameFoundationBridge& foundation;
    foundation::GlobalNameMap*& objectNames; //009a1e2c,canonical game names
    foundation::GlobalNameMap*& eventNames; //009a1e24
    gui::GuiVisualLuaContext& visuals;
    gui::GuiPictureResources& pictures;
    gui::GuiPictureDrawing& drawing;
};
NativeGameGuiCursorManager* CreateGameGuiCursorManager(); //005c1a28,allocation24
void DestroyGameGuiCursorManager(NativeGameGuiCursorManager*,std::uint32_t); //005c1064
void SelectGameGuiCursor(NativeGameGuiCursorManager*,const std::int32_t*); //005c14e4
void UpdateGameGuiCursor(NativeGameGuiCursorManager*,const gui::GuiTextPoint*,
    const gui::WidgetGeometryMetrics*); //005c13e8
void AddGameGuiCursorVisual(NativeGameGuiCursorManager*,const std::int32_t*,gui::GuiVisual*); //005c1578
gui::GuiVisual* FindGameGuiCursorVisual(NativeGameGuiCursorManager*,const std::int32_t*); //005c1778
std::uint32_t AddGameGuiCursorPicture(NativeGameGuiCursorManager*,const std::int32_t*,
    float width,float height,float hotX,float hotY,const char*); //005c17dc
void PushGameGuiCursorManager(lua_State*,NativeGameGuiCursorManager*); //005c18d4
const NativeGameGuiCursorManagerMethods& GameGuiCursorManagerMethods();
}
static_assert(sizeof(lrc::game::NativeGameGuiCursorManager)==0x24);
static_assert(offsetof(lrc::game::NativeGameGuiCursorManager,cursors)==0x0c);
static_assert(offsetof(lrc::game::NativeGameGuiCursorManager,luaOwned)==0x20);
static_assert(offsetof(lrc::game::NativeGameGuiCursorManagerMethods,addVisual)==0x20);
static_assert(offsetof(lrc::game::NativeGameGuiCursorManagerMethods,pushLua)==0x28);
