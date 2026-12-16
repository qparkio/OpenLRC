#pragma once
#include "GameGuiControlNodes.h"
#include "GameProcessGuiDrawing.h"
#include "gui/ConsoleRenderer.h"

namespace lrc::game {
inline constexpr std::uint32_t GameGuiConsoleListTable=0x009ee380;
// Complete allocation from0060e448/0060e27c. The ordinary GuiNode prefix is
// retained by the same aliasing-storage protocol as Slider and NodeList.
struct NativeGameGuiConsoleListRecord {
    gui::WidgetEventFallbackRecord node;
    std::uint8_t luaOwned,preserved1ad[3];
    console::ConsoleStringArray lines; //1b0..1bf, captured Score allocator
    float scroll,totalHeight; //1c0/1c4
    std::int32_t font; //1c8
    float borderX,borderY; //1cc/1d0
    std::uint32_t color; //1d4
    float textSpacing; //1d8
    std::uint8_t dirty,preserved1dd[3];
};
static_assert(sizeof(NativeGameGuiConsoleListRecord)==0x1e0);
static_assert(offsetof(NativeGameGuiConsoleListRecord,lines)==0x1b0);
static_assert(offsetof(NativeGameGuiConsoleListRecord,scroll)==0x1c0);
static_assert(offsetof(NativeGameGuiConsoleListRecord,dirty)==0x1dc);

// Native line-storage operations are separated from the virtual owner so the
// original allocation/streaming contracts can be checked without a GPU or VM.
void AppendGameGuiConsoleText(NativeGameGuiConsoleListRecord&,
    foundation::ContainerAllocator*& strings,const char*); //00610f24
void RemoveFirstGameGuiConsoleLine(NativeGameGuiConsoleListRecord&); //00611544
void ClearGameGuiConsoleLines(NativeGameGuiConsoleListRecord&); //0061161c
void ReplaceGameGuiConsoleLines(NativeGameGuiConsoleListRecord&,
    const console::ConsoleStringArray&); //00610ba0
void ScrollGameGuiConsoleLines(NativeGameGuiConsoleListRecord&,float); //00611714/64
void RecalculateGameGuiConsoleScroll(NativeGameGuiConsoleListRecord&,float lineHeight); //00611a3c/abc

struct GameGuiConsoleListServices {
    GameGuiControlNodeServices& controls;
    GameProcessGuiDrawing& drawing;
    gui::GuiRendererLuaRegistry& renderers;
    gui::GuiVisualLuaContext& visuals;
    std::int32_t& listClass; //00934468 in canonical handler-name map
    void Activate();
    void Deactivate() noexcept;
    static GameGuiConsoleListServices& Required();
};
class GameGuiConsoleList final:public gui::GuiNode {
public:
    explicit GameGuiConsoleList(GameGuiConsoleListServices&);
    ~GameGuiConsoleList() noexcept(false) override;
    const char* ClassName() const override {return "GuiConsoleList";}
    NativeGameGuiConsoleListRecord& listRecord() noexcept;
    dagor::script::PropertyAccess& properties() override;
    void setLuaWrapperOwned(bool) override;
    std::int32_t acquireHandlerClass() override;
    bool isHandlerClass(std::int32_t consumed) override;
    std::int32_t dispatch(events::EventRecord&) override;
    void initControlHandlers() override {} //00611e5c is an authentic RET
    void RetainNativeReservation() noexcept;
    void Append(const char*);
    void RemoveFirst();
    void Clear();
    void Replace(const console::ConsoleStringArray&);
    void Scroll(float);
    void SetFont(const char*);
    const char* Font() const;
private:
    struct Storage;
    GameGuiConsoleList(GameGuiConsoleListServices&,std::shared_ptr<Storage>);
    Storage* storage_;
};
class GameGuiConsoleListRenderer final:public gui::GuiRendererFactory {
public:
    explicit GameGuiConsoleListRenderer(GameGuiConsoleListServices&);
    const char* ClassName() const override {return "GuiRenderer";} //native005d3d24
    void Draw(gui::WidgetEventFallbackRecord&,events::EventRecord&,
        gui::WidgetEventFallbackContext&) override; //00611790
private:
    GameGuiConsoleListServices& services_;
};
GameGuiConsoleList& ResolveGameGuiConsoleList(gui::ConsoleListRecord*);
//0060ff50 registers the class, its five methods and StdConsoleList renderer.
//The original configuration script gui/console.gui constructs the actual graph.
int RegisterGameGuiConsoleListLua(lua_State*);
}
