#pragma once
#include "GameGuiStandardStyles.h"
#include "gui/GuiEventLua.h"
#include "gui/GuiNodeProperties.h"
#include <unordered_set>

namespace lrc::gui { struct GuiVisualListLuaContext; struct GuiButtonLuaContext; class GuiVisualList; class GuiButton; }

namespace lrc::game {
struct GameGuiControlNodeState {
    std::int32_t& sliderClass; //00933c28, handler-name provider009a1e28
    std::int32_t& nodeListClass; //00933c40, same provider
    std::int32_t& changed; //00933c20, event-name provider009a1e24
    std::int32_t& changing; //00933c24
    std::int32_t& repeatTick; //009a1e18
    std::int32_t& visualListExtClass; //00933bec, same handler-name provider
};
//008280cd/00840b1d: controls carry only the native object pointer in Lua.
//The canonical GuiNode::LuaHandle tracks this slot outside the userdata.
struct NativeGameGuiNodeLuaWord {
    gui::WidgetEventFallbackRecord* record;
};
static_assert(sizeof(NativeGameGuiNodeLuaWord)==4);
static_assert(offsetof(NativeGameGuiNodeLuaWord,record)==0);
class GameGuiSlider;
class GameGuiNodeList;
// One complete record per widget. The frozen Engine GuiNode facade owns an
// alias to the prefix; its shared storage retains the actual derived extent.
// Dispatch resolves that same nodes map, without changing native table tokens.
class GameGuiControlNodeServices {
public:
    GameGuiControlNodeServices(GameGuiControlNodeState,gui::GuiNodeLuaContext&,
        gui::WidgetEventFallbackContext&,input::InputEventTypes&) noexcept;
    ~GameGuiControlNodeServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiControlNodeServices& Required();
    gui::GuiNode& Node(gui::WidgetEventFallbackRecord&);
    events::EventHubRuntime Runtime();
    gui::WidgetEventFallbackContext& FallbackContext() noexcept {return fallback_;}
    std::int32_t Dispatch(gui::WidgetEventFallbackRecord&,events::EventRecord&,
        events::EventHandlerNodeRecord* incomingSender=nullptr);
    std::int32_t DispatchRoute(gui::WidgetRouteHub&,events::EventRecord&,
        events::EventHandlerNodeRecord* incomingSender=nullptr);
    std::int32_t Hit(gui::WidgetEventFallbackRecord&,const std::array<float,2>&,
        std::int32_t recursive);
    void Emit(gui::WidgetEventFallbackRecord&,std::int32_t,std::uint8_t propagation,
        bool passUp);
    void SetVisible(gui::GuiNode&,std::uint32_t);
    void BindLuaEventEndpoints(lua_State*,gui::GuiEventLuaContext&);
    //Called after lua_close: identity guard and host endpoint restore only.
    void DetachLuaEventEndpoints(lua_State* oldState) noexcept;
    GameGuiControlNodeState state;
    gui::GuiNodeLuaContext& nodes;
    gui::WidgetEventFallbackContext& host;
    input::InputEventTypes& inputClasses;
private:
    gui::WidgetEventFallbackContext fallback_;
    struct DispatchBindings;
    std::unique_ptr<DispatchBindings> dispatch_;
    struct LuaBindings;
    std::unique_ptr<LuaBindings> lua_;
    std::unordered_set<lua_State*> luaStates_;
    void PrepareLuaControls(lua_State*);
    friend void RegisterGameGuiControlNodesLua(lua_State*);
    friend int RegisterGameGuiSliderLua(lua_State*);
    friend int RegisterGameGuiNodeListLua(lua_State*);
    friend int RegisterGameGuiVisualListExtLua(lua_State*);
    friend events::EventHandlerLuaBinding GameGuiNodeFromBinding();
};
class GameGuiSlider final : public gui::GuiNode {
public:
    explicit GameGuiSlider(GameGuiControlNodeServices&); //00607b48/00607e38
    ~GameGuiSlider() noexcept(false) override;
    const char* ClassName() const override {return "GuiSlider";}
    NativeGameGuiSliderRecord& sliderRecord() noexcept;
    dagor::script::PropertyAccess& properties() override; //00607cd0
    void setLuaWrapperOwned(bool) override; //byte+1ac,0060771c
    std::int32_t acquireHandlerClass() override; //00607b20
    bool isHandlerClass(std::int32_t consumed) override; //00607870
    std::int32_t dispatch(events::EventRecord&) override;
    void initControlHandlers() override; //0060a22c, repeated append
    void SetValue(float); //00607bf4, no notification
    void NotifyValue(float,const std::int32_t*); //006086e8
    void Page(std::int32_t); //00608684
    void Delta(float); //00608868
    void SetMinimum(float); //00609194
    void SetMaximum(float); //00609174
    void SetStep(float); //00609134
    void SetPage(float); //00609154
    void RetainNativeReservation() noexcept; //destructor-only native +00 branch
    std::int32_t Input(input::InputEvent&); //00607ee8
    std::int32_t Tick(events::EventRecord&); //00608c9c
    std::int32_t Hidden(events::EventRecord&); //00608d7c
private:
    struct Storage;
    GameGuiSlider(GameGuiControlNodeServices&,std::shared_ptr<Storage>);
    Storage* storage_;
    friend GameGuiSlider* CreateGameGuiSlider();
};
class GameGuiNodeList final : public gui::GuiNode {
public:
    explicit GameGuiNodeList(GameGuiControlNodeServices&); //0060b180
    ~GameGuiNodeList() noexcept(false) override;
    const char* ClassName() const override {return "GuiNodeList";}
    NativeGameGuiNodeListDrawRecord& listRecord() noexcept;
    dagor::script::PropertyAccess& properties() override; //0060ae48
    void setLuaWrapperOwned(bool) override; //byte+1ac,0060aa20
    std::int32_t acquireHandlerClass() override; //0060ae20
    bool isHandlerClass(std::int32_t consumed) override; //0060ab70
    std::int32_t dispatch(events::EventRecord&) override;
    void initControlHandlers() override; //0060d24c
    void ResetScroll(); //0060cb74, no bounds call
    void ComputeBounds(); //0060cfa8, both coordinate dispatches retained
    float Scroll(bool horizontal); //0060b074/0060b2f4
    void SetScroll(bool horizontal,float); //0060b094/0060b338
    std::int32_t Input(input::InputEvent&); //0060afcc
    std::int32_t Fallback(events::EventRecord&); //0060cd88
    void ArrangeVertically(); //0060b5d0
    void AddChildAt(gui::GuiNode*,std::int32_t); //0060be00, one-based position
    void RetainNativeReservation() noexcept;
private:
    struct Storage;
    GameGuiNodeList(GameGuiControlNodeServices&,std::shared_ptr<Storage>);
    Storage* storage_;
    friend GameGuiNodeList* CreateGameGuiNodeList();
};
//005F848C: a complete composite owner, with four actual child controls.
class GameGuiVisualListExt final : public gui::GuiNode {
public:
    GameGuiVisualListExt(GameGuiControlNodeServices&,gui::GuiVisualListLuaContext&,gui::GuiButtonLuaContext&);
    ~GameGuiVisualListExt() noexcept(false) override;
    const char* ClassName() const override {return "GuiVisualListExt";}
    dagor::script::PropertyAccess& properties() override;
    void setLuaWrapperOwned(bool) override;
    std::int32_t acquireHandlerClass() override;
    bool isHandlerClass(std::int32_t consumed) override;
    std::int32_t dispatch(events::EventRecord&) override;
    void initControlHandlers() override; //005FED38, seven ordered appends
    gui::GuiVisualList& List();
    GameGuiSlider& Slider();
    gui::GuiButton& UpButton();
    gui::GuiButton& DownButton();
    float DelayTime() const;
    float StepScroll() const;
    void SetDelayTime(float);
    void SetStepScroll(float);
    void SetUseSlider(bool); //005FE350: false hides the three controls
    void SetSliderWidth(const gui::WidgetGeometryExpression&);
    const gui::WidgetGeometryExpression& SliderWidth() const;
    void RecalculateSlider(); //005FD37C
    std::int32_t ChildEvent(events::EventRecord&); //005F805C
    std::int32_t Tick(events::EventRecord&); //005F83D4
    void RetainNativeReservation() noexcept;
private:
    struct Storage;
    GameGuiVisualListExt(GameGuiControlNodeServices&,std::shared_ptr<Storage>);
    Storage* storage_;
};
gui::GuiNode& ResolveGameGuiNode(gui::GuiNodeLuaContext&,gui::WidgetEventFallbackRecord&);
std::int32_t DispatchGameGuiNode(gui::WidgetEventFallbackRecord&,events::EventRecord&,
    events::EventHandlerNodeRecord* incomingSender=nullptr);
void DeleteGameGuiNode(gui::WidgetEventFallbackRecord*,std::uint32_t flags);
GameGuiStandardWidgetViews GameGuiControlWidgetViews() noexcept;
GameGuiSlider* CreateGameGuiSlider(); //native reservation0x2d0
GameGuiNodeList* CreateGameGuiNodeList(); //native reservation0x224
gui::GuiNode* ReadGameGuiNodeLua(lua_State*,int);
void PushGameGuiNodeLua(lua_State*,gui::GuiNode*,bool owned=false);
int RegisterGameGuiSliderLua(lua_State*); //0086cc3c, same-stack lua_CFunction
int RegisterGameGuiNodeListLua(lua_State*); //0086d644, same-stack lua_CFunction
int RegisterGameGuiVisualListExtLua(lua_State*); //0086ad24
//Existing Engine registrars plus the approved LRC derived-receiver patch.
//Standalone Node/Hub receivers retain their existing Engine callbacks.
int RegisterGameGuiEventHandlerNodeLua(lua_State*); //008645bc
int RegisterGameGuiEventHandlerHubLua(lua_State*); //00864f7c
void RegisterGameGuiControlNodesLua(lua_State*);
events::EventHandlerLuaBinding GameGuiNodeFromBinding();
}
