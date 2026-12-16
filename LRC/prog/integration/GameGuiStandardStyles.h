#pragma once
#include "GameFoundationBridge.h"
#include "gui/GuiButtonRendererLua.h"
#include "gui/GuiNodeLua.h"
#include "gui/GuiSolidBoxHittester.h"
#include "gui/GuiVisualListRendererLua.h"
#include "gui/StdGuiTextEditRenderer.h"
#include <memory>

namespace lrc::game {
//Original table identities select the proven owner; they are not host code.
inline constexpr std::uint32_t GameGuiSliderTable=0x009ed280;
inline constexpr std::uint32_t GameGuiNodeListTable=0x009ed9c0;
// Borrowed complete native Slider record, never an extension of a separately
// allocated1ac GuiNode. The actual Slider owner supplies this view after RTTI.
struct NativeGameGuiSliderRecord {
    gui::WidgetEventFallbackRecord node;
    union {std::uint32_t untouched1ac;struct {std::uint8_t luaOwned,preserved1ad[3];};};
    float minimum,maximum,value,page,range; //1b0..1c0
    gui::WidgetGeometryExpression minimumKnobSize; //1c4
    gui::WidgetGeometryRecord knob; //1ec..29f
    std::uint8_t horizontal,dragging,untouched2a2[2];
    float dragStart,dragPosition; //2a4/2a8
    std::uint8_t repeatActive,preserved2ad[3]; //2ac
    float repeatDelay,repeatDirection,repeatSpeed,repeatElapsed; //2b0..2bc
    std::array<float,2> lastPointer; //2c0/2c4
    float firstRepeatDelay; //2c8
    std::uint8_t repeated,preserved2cd[3]; //2cc
};
struct NativeGameGuiNodeListDrawRecord {
    gui::WidgetEventFallbackRecord node;
    union {std::uint32_t untouched1ac;struct {std::uint8_t luaOwned,preserved1ad[3];};};
    float baseY,maximumY,minimumY,offsetY; //1b0..1bc
    float baseX,maximumX,minimumX,offsetX; //1c0..1cc
    std::uint8_t boundsCurrent,preserved1d1[3];
    gui::WidgetGeometryExpression spacing; //1d4
    gui::WidgetGeometryExpression border; //1fc,0060c995
};
struct GameGuiStandardStyleState {
    std::int32_t& sliderClass; //00933c28,handler-name map
    std::int32_t& nodeListClass; //00933c40,handler-name map
};
struct GameGuiStandardWidgetViews {
    void* context;
    NativeGameGuiSliderRecord* (*slider)(void*,gui::WidgetEventFallbackRecord&);
    NativeGameGuiNodeListDrawRecord* (*nodeList)(void*,gui::WidgetEventFallbackRecord&);
};
class GameGuiStandardStyleServices {
public:
    GameGuiStandardStyleServices(GameGuiStandardStyleState,GameGuiStandardWidgetViews,
        GameFoundationBridge&,gui::GuiNodeLuaContext&,foundation::DObjectRegistry&,
        gui::GuiVisualLuaContext&,gui::GuiButtonRendererLuaContext&,
        gui::GuiVisualListRendererLuaContext&,gui::GuiTextEditRendererServices&,
        gui::GuiClipStackState,const gui::GuiClipStackBindings&) noexcept;
    ~GameGuiStandardStyleServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiStandardStyleServices& Required();
    gui::GuiNode& Node(gui::WidgetEventFallbackRecord&);
    NativeGameGuiSliderRecord& Slider(gui::WidgetEventFallbackRecord&);
    NativeGameGuiNodeListDrawRecord& NodeList(gui::WidgetEventFallbackRecord&);
    GameGuiStandardStyleState state;
    GameGuiStandardWidgetViews views;
    GameFoundationBridge& foundation;
    gui::GuiNodeLuaContext& nodes;
    foundation::DObjectRegistry& objects;
    gui::GuiVisualLuaContext& visuals;
    gui::GuiButtonRendererLuaContext& buttons;
    gui::GuiVisualListRendererLuaContext& visualLists;
    gui::GuiTextEditRendererServices& textEdits;
    gui::GuiClipStackState clips;
    const gui::GuiClipStackBindings& clipping;
};
class GameGuiSliderRenderer final : public gui::GuiRendererFactory {
public:
    explicit GameGuiSliderRenderer(GameGuiStandardStyleServices&); //00609fb8
    ~GameGuiSliderRenderer() noexcept(false) override;
    const char* ClassName() const override;
    gui::GuiVisual* KnobVisual() const noexcept {return knob_;}
    void SetKnobVisual(gui::GuiVisual*);
    void Draw(gui::WidgetEventFallbackRecord&,events::EventRecord&,
        gui::WidgetEventFallbackContext&) override; //00609fd4
private:
    GameGuiStandardStyleServices& services_;
    gui::GuiVisual* knob_=nullptr;
};
class GameGuiNodeListRenderer final : public gui::GuiRendererFactory {
public:
    explicit GameGuiNodeListRenderer(GameGuiStandardStyleServices&);
    const char* ClassName() const override;
    void Draw(gui::WidgetEventFallbackRecord&,events::EventRecord&,
        gui::WidgetEventFallbackContext&) override; //0060c928
private:
    GameGuiStandardStyleServices& services_;
};
// Factory is semantic DObject with an explicit host token; its result is the
// native 0/1/2/3 hit code, not a collapsed boolean in Slider input handling.
class GameGuiSliderHittester final : public foundation::DObject {
public:
    explicit GameGuiSliderHittester(GameGuiStandardStyleServices&);
    const char* ClassName() const override;
    GameGuiSliderHittester* Create(gui::WidgetEventFallbackRecord&) noexcept;
    std::int32_t Test(gui::WidgetEventFallbackRecord&,const std::array<float,2>&,
        std::int32_t recursive); //006091b4,RET0c
private:
    GameGuiStandardStyleServices& services_;
};
void UpdateGameGuiSliderGeometry(NativeGameGuiSliderRecord&); //00608a94
void CopyGameGuiSliderGeometry(NativeGameGuiSliderRecord&,gui::WidgetGeometryRecord&); //00608888
void DestroyGameGuiTemporaryGeometry(gui::WidgetGeometryRecord&);
void ConstructGameGuiTemporaryGeometry(gui::WidgetGeometryRecord&); //005d8d94(0,0,5)
void ComputeGameGuiGeometry(gui::WidgetGeometryRecord&,const gui::WidgetGeometryMetrics*,
    const gui::WidgetGeometryRectangle*); //005d938c, live x87 arithmetic
gui::GuiRendererFactory* CreateGameGuiDefaultRenderer(const char*);
foundation::DObject* CreateGameGuiDefaultHittester(const char*);
// Called after the existing GuiRenderer/Slider Lua class tables are installed.
// Replaces the incomplete frozen Slider constructor with this source owner and
// installs the observed NodeList renderer class; keeps the same visual handles.
void RegisterGameGuiStandardStyleLua(lua_State*);
int RegisterGameGuiSliderRendererLua(lua_State*); //00880f1c
int RegisterGameGuiNodeListRendererLua(lua_State*); //008683b8
}
static_assert(sizeof(lrc::gui::WidgetEventFallbackRecord)==0x1ac);
static_assert(sizeof(lrc::gui::WidgetGeometryExpression)==0x28);
static_assert(sizeof(lrc::gui::WidgetGeometryRecord)==0xb4);
static_assert(sizeof(lrc::game::NativeGameGuiSliderRecord)==0x2d0);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,node)==0);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,luaOwned)==0x1ac);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,minimum)==0x1b0);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,maximum)==0x1b4);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,value)==0x1b8);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,page)==0x1bc);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,range)==0x1c0);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,minimumKnobSize)==0x1c4);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,knob)==0x1ec);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,horizontal)==0x2a0);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,dragging)==0x2a1);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,dragStart)==0x2a4);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,dragPosition)==0x2a8);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,repeatActive)==0x2ac);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,repeatDelay)==0x2b0);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,repeatDirection)==0x2b4);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,repeatSpeed)==0x2b8);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,repeatElapsed)==0x2bc);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,lastPointer)==0x2c0);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,firstRepeatDelay)==0x2c8);
static_assert(offsetof(lrc::game::NativeGameGuiSliderRecord,repeated)==0x2cc);
static_assert(sizeof(lrc::game::NativeGameGuiNodeListDrawRecord)==0x224);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,node)==0);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,luaOwned)==0x1ac);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,baseY)==0x1b0);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,maximumY)==0x1b4);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,minimumY)==0x1b8);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,offsetY)==0x1bc);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,baseX)==0x1c0);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,maximumX)==0x1c4);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,minimumX)==0x1c8);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,offsetX)==0x1cc);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,boundsCurrent)==0x1d0);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,spacing)==0x1d4);
static_assert(offsetof(lrc::game::NativeGameGuiNodeListDrawRecord,border)==0x1fc);
