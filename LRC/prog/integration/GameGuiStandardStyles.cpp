#include "GameGuiStandardStyles.h"
#include "gui/WidgetGeometry.h"
#include "gui/GuiTextArithmetic.h"
#include "gui/GuiSliderRendererLua.h"
#include "gui/StdGuiBoxVisualLua.h"
#include "ScriptSys/ScriptRuntime.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace math=gui::text_arithmetic;
GameGuiStandardStyleServices* activeStyles;
void requireClass(GameGuiStandardStyleServices& self,gui::WidgetEventFallbackRecord& record,
    std::int32_t& classCell,const char* requested) {
    const auto id=classCell;self.nodes.handlerNames->AddRef(id);
    auto& node=self.Node(record);
    if(!node.isHandlerClass(id)) { //actual +0c consumes the acquired reference
        self.foundation.Diagnostics().SetContext("../../prog/engine/EventSys.h",297);
        self.foundation.Diagnostics().FatalWithShutdown(
            "RTTI_cast - cannot convert from %s to %s",node.ClassName(),requested);
    }
}
foundation::DObject* expressionReference(const gui::WidgetGeometryExpression& expression) {
    foundation::DObject* result;std::memcpy(&result,expression.opaque20.data(),4);return result;
}
void clearExpressionReference(gui::WidgetGeometryExpression& expression) {
    auto* previous=expressionReference(expression);
    std::memset(expression.opaque20.data(),0,4);
    if(previous)previous->Release();
}
void copyExpression(gui::WidgetGeometryExpression& out,const gui::WidgetGeometryExpression& source) {
    //00608888 copies coefficients +04..+1c, then replaces +20 and only byte+24.
    //The destination vtable/remaining padding are deliberately retained.
    auto* previous=expressionReference(out);
    std::memcpy(&out.constant,&source.constant,0x1c);
    auto* next=expressionReference(source);
    std::memcpy(out.opaque20.data(),&next,4);
    if(next)next->AddRef();
    if(previous)previous->Release();
    out.opaque20[4]=source.opaque20[4];
}
struct TemporaryGeometry {
    gui::WidgetGeometryRecord record; //untouched expression bytes keep stack contents
    TemporaryGeometry() {ConstructGameGuiTemporaryGeometry(record);}
    ~TemporaryGeometry() noexcept(false) {DestroyGameGuiTemporaryGeometry(record);}
};
void updateVisual(gui::GuiVisual* visual,gui::WidgetEventFallbackRecord& widget,
    const gui::WidgetGeometryRectangle& rectangle,gui::WidgetEventFallbackContext& context) {
    gui::WidgetGeometryRecord view;view.rectangle=rectangle;
    context.updateVisual(context.context,visual,widget.metrics,view);
}
void drawVisual(void* visual,events::EventRecord& event,gui::WidgetEventFallbackContext& context) {
    context.drawVisual(context.context,visual,event);
}
bool inside(const gui::WidgetGeometryRectangle& rectangle,const std::array<float,2>& point) {
    //JA left/top: unordered comparisons pass those two tests. JBE right/bottom:
    //unordered comparisons fail the half-open far edges. Keep extended sums.
    if(math::Greater(math::Load(rectangle.x),math::Load(point[0])))return false;
    if(math::Greater(math::Load(rectangle.y),math::Load(point[1])))return false;
    if (!(double(rectangle.x) + rectangle.width > point[0])) return false;
    if (!(double(rectangle.y) + rectangle.height > point[1])) return false;
    return true;
}
gui::StdGuiBoxVisual* box(GameGuiStandardStyleServices& self,std::uint32_t back,
    std::uint32_t border,float thickness) {
    auto* result=new gui::StdGuiBoxVisual(self.visuals);
    result->backColor=back;result->borderColor=border;result->borderThickness=thickness;
    auto& geometry=result->layout().properties.geometry;
    geometry.width.parentWidthPercent=100.f;geometry.height.parentHeightPercent=100.f;
    return result;
}
int newSlider(lua_State* lua) {
    lua_remove(lua,1);gui::pushGuiRendererFactoryLua(lua,
        new GameGuiSliderRenderer(GameGuiStandardStyleServices::Required()));return 1;
}
int newNodeList(lua_State* lua) {
    lua_remove(lua,1);gui::pushGuiRendererFactoryLua(lua,
        new GameGuiNodeListRenderer(GameGuiStandardStyleServices::Required()));return 1;
}
GameGuiSliderRenderer& sliderSelf(lua_State* lua) {
    auto* result=dynamic_cast<GameGuiSliderRenderer*>(gui::readGuiRendererFactoryLua(lua,1));
    if(!result){luaL_error(lua,"StdGuiSliderRenderer receiver required");throw std::logic_error("Lua error returned");}
    return *result;
}
int getKnob(lua_State* lua) {
    auto* visual=sliderSelf(lua).KnobVisual();
    if(visual)gui::pushGuiVisualLua(lua,visual);else lua_pushnil(lua);return 1;
}
int setKnob(lua_State* lua) {
    sliderSelf(lua).SetKnobVisual(lua_isnil(lua,2)?nullptr:gui::readGuiVisualLua(lua,2));return 0;
}
int nodeListToString(lua_State* lua) {
    auto* object=gui::readGuiRendererFactoryLua(lua,1);char text[96];
    if(object)std::snprintf(text,sizeof(text),"<StdGuiNodeListRenderer (%X)>",
        static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(object)));
    else std::snprintf(text,sizeof(text),"<StdGuiNodeListRenderer (NULL)>");
    lua_pushstring(lua,text);return 1;
}
void field(lua_State* lua,int table,const char* name,lua_CFunction callback) {
    lua_pushstring(lua,name);lua_pushcfunction(lua,callback);lua_rawset(lua,table);
}
void copyField(lua_State* lua,int destination,int source,const char* name) {
    lua_pushstring(lua,name);lua_pushstring(lua,name);lua_rawget(lua,source);lua_rawset(lua,destination);
}
}
GameGuiStandardStyleServices::GameGuiStandardStyleServices(GameGuiStandardStyleState state,
    GameGuiStandardWidgetViews views,GameFoundationBridge& foundation,gui::GuiNodeLuaContext& nodes,
    foundation::DObjectRegistry& objects,gui::GuiVisualLuaContext& visuals,
    gui::GuiButtonRendererLuaContext& buttons,gui::GuiVisualListRendererLuaContext& lists,
    gui::GuiTextEditRendererServices& edits,gui::GuiClipStackState clips,
    const gui::GuiClipStackBindings& clipping) noexcept
    :state(state),views(views),foundation(foundation),nodes(nodes),objects(objects),visuals(visuals),
     buttons(buttons),visualLists(lists),textEdits(edits),clips(clips),clipping(clipping) {}
GameGuiStandardStyleServices::~GameGuiStandardStyleServices() {Deactivate();}
void GameGuiStandardStyleServices::Activate() {
    if(activeStyles&&activeStyles!=this)throw std::logic_error("GUI standard style owner already active");
    if(!views.slider||!views.nodeList||!nodes.handlerNames||!clipping.flush||!clipping.setViewport)
        throw std::invalid_argument("GUI styles need actual Slider/NodeList and clipping owners");
    activeStyles=this;
}
void GameGuiStandardStyleServices::Deactivate() noexcept {if(activeStyles==this)activeStyles=nullptr;}
GameGuiStandardStyleServices& GameGuiStandardStyleServices::Required() {
    if(!activeStyles)throw std::logic_error("GUI standard style owner is not composed");return *activeStyles;
}
gui::GuiNode& GameGuiStandardStyleServices::Node(gui::WidgetEventFallbackRecord& record) {
    const auto at=nodes.nodes.find(&record);
    if(at==nodes.nodes.end()||!at->second)throw std::logic_error("GUI style needs a live typed node owner");
    return *at->second;
}
NativeGameGuiSliderRecord& GameGuiStandardStyleServices::Slider(gui::WidgetEventFallbackRecord& record) {
    auto* result=views.slider(views.context,record);
    if(!result||&result->node!=&record)throw std::logic_error("GUI Slider complete record owner is missing");
    return *result;
}
NativeGameGuiNodeListDrawRecord& GameGuiStandardStyleServices::NodeList(gui::WidgetEventFallbackRecord& record) {
    auto* result=views.nodeList(views.context,record);
    if(!result||&result->node!=&record)throw std::logic_error("GUI NodeList complete record owner is missing");
    return *result;
}
void ConstructGameGuiTemporaryGeometry(gui::WidgetGeometryRecord& geometry) {
    geometry.anchorFlags=5;
    for(auto* expression:{&geometry.x,&geometry.y,&geometry.width,&geometry.height}) {
        expression->opaque00=0x009e7ac0;
        std::memset(&expression->constant,0,0x1c);
        std::memset(expression->opaque20.data(),0,4); //byte+24 untouched
    }
    gui::ComputeWidgetGeometry(geometry,nullptr,nullptr);
}
void DestroyGameGuiTemporaryGeometry(gui::WidgetGeometryRecord& geometry) {
    //Native destructor/FH3 chain: height,width,y,x, clear pointer before Release.
    struct Cleanup {
        gui::WidgetGeometryExpression& expression;
        ~Cleanup() noexcept(false){clearExpressionReference(expression);}
    } x{geometry.x},y{geometry.y},width{geometry.width};
    clearExpressionReference(geometry.height);
}
void ComputeGameGuiGeometry(gui::WidgetGeometryRecord& geometry,
    const gui::WidgetGeometryMetrics* metrics,const gui::WidgetGeometryRectangle* parent) {
    gui::ComputeWidgetGeometry(geometry,metrics,parent);
}
void UpdateGameGuiSliderGeometry(NativeGameGuiSliderRecord& slider) {
    auto& knob = slider.knob;
    const auto& parent = slider.node.geometry.rectangle;
    const auto* metrics = slider.node.metrics;
    // Keep each expression's type and any owned reference. Only its seven
    // coefficients are replaced when the handle is laid out.
    for (auto* e : {&knob.x, &knob.y, &knob.width, &knob.height}) {
        e->constant = e->metric2 = e->metric3 = e->metric0Percent = e->metric1Percent = 0;
        e->parentWidthPercent = e->parentHeightPercent = 0;
    }
    knob.anchorFlags = 0;
    knob.width.constant = parent.width;
    knob.height.constant = parent.height;
    const bool horizontal = slider.horizontal != 0;
    const double length = horizontal ? parent.width : parent.height;
    const double range = double(slider.maximum) - slider.minimum;
    const double extent = std::abs(range);
    double size = length, position = 0;
    if (extent > 0 && slider.range <= extent && slider.page <= extent) {
        const double minimum = horizontal
            ? gui::EvaluateWidgetHorizontal(slider.minimumKnobSize, metrics, &parent)
            : gui::EvaluateWidgetVertical(slider.minimumKnobSize, metrics, &parent);
        const double fraction = (std::min)(1.0, slider.page / (extent + slider.range));
        size = (std::max)(minimum, length * fraction);
        position = (length - size) * ((double(slider.value) - slider.minimum) / range);
    }
    if (slider.dragging) {
        const double delta = double(slider.dragPosition) - slider.dragStart;
        position = delta < 0 ? 0 : (std::min)(delta, length - size);
    }
    (horizontal ? knob.x : knob.y).constant = float(position);
    (horizontal ? knob.width : knob.height).constant = float(size);
    gui::ComputeWidgetGeometry(knob, metrics, &parent);
}
void CopyGameGuiSliderGeometry(NativeGameGuiSliderRecord& slider,gui::WidgetGeometryRecord& out) {
    std::memcpy(&out.rectangle,&slider.knob.rectangle,16);
    out.anchorFlags=slider.knob.anchorFlags;
    copyExpression(out.x,slider.knob.x);copyExpression(out.y,slider.knob.y);
    copyExpression(out.width,slider.knob.width);copyExpression(out.height,slider.knob.height);
}
GameGuiSliderRenderer::GameGuiSliderRenderer(GameGuiStandardStyleServices& self)
    :GuiRendererFactory(self.objects,0x009ed2e0),services_(self) {}
GameGuiSliderRenderer::~GameGuiSliderRenderer() noexcept(false) {auto* old=knob_;knob_=nullptr;if(old)delete old;}
const char* GameGuiSliderRenderer::ClassName() const {return "StdGuiSliderRenderer";}
void GameGuiSliderRenderer::SetKnobVisual(gui::GuiVisual* visual) {
    if(visual&&!visual->alive())throw std::logic_error("deleted GUI Slider knob visual");
    knob_=visual; //native overwrite, no deletion/ref/ownership-byte change
}
void GameGuiSliderRenderer::Draw(gui::WidgetEventFallbackRecord& widget,events::EventRecord& event,
    gui::WidgetEventFallbackContext& context) {
    requireClass(services_,widget,services_.state.sliderClass,"GuiSlider");
    auto& slider=services_.Slider(widget);
    if(BackVisual()){updateVisual(BackVisual(),widget,widget.geometry.rectangle,context);drawVisual(BackVisual(),event,context);}
    if(widget.firstVisual)drawVisual(widget.firstVisual,event,context);
    if(knob_) {
        TemporaryGeometry geometry; //draw constructs before actual Slider update
        UpdateGameGuiSliderGeometry(slider);CopyGameGuiSliderGeometry(slider,geometry.record);
        updateVisual(knob_,widget,geometry.record.rectangle,context);drawVisual(knob_,event,context);
    }
    if(FrontVisual()){updateVisual(FrontVisual(),widget,widget.geometry.rectangle,context);drawVisual(FrontVisual(),event,context);}
    if(widget.secondVisual)drawVisual(widget.secondVisual,event,context);
}
GameGuiNodeListRenderer::GameGuiNodeListRenderer(GameGuiStandardStyleServices& self)
    :GuiRendererFactory(self.objects,0x009e556c),services_(self) {}
const char* GameGuiNodeListRenderer::ClassName() const {return "StdGuiNodeListRenderer";}
void GameGuiNodeListRenderer::Draw(gui::WidgetEventFallbackRecord& widget,events::EventRecord& event,
    gui::WidgetEventFallbackContext& context) {
    if(BackVisual()){updateVisual(BackVisual(),widget,widget.geometry.rectangle,context);drawVisual(BackVisual(),event,context);}
    if(widget.firstVisual)drawVisual(widget.firstVisual,event,context);
    requireClass(services_,widget,services_.state.nodeListClass,"GuiNodeList");
    auto& list=services_.NodeList(widget);
    const auto border=gui::EvaluateWidgetVertical(list.border,widget.metrics,&widget.geometry.rectangle);
    const auto& rectangle=widget.geometry.rectangle;
    gui::GuiTextRectangle clip{
        math::Store(math::AddMemory(border,rectangle.x)),math::Store(math::AddMemory(border,rectangle.y)),
        math::Store(math::Subtract(math::AddMemory(math::Load(rectangle.x),rectangle.width),border)),
        math::Store(math::Subtract(math::AddMemory(math::Load(rectangle.y),rectangle.height),border))};
    gui::NormalizeGuiRectangle(clip,services_.clips.swapScratch);
    gui::PushGuiClipRectangle(services_.clips,services_.clipping,&clip);
    auto count=widget.children.count;
    for(std::int32_t i=0;i<count;++i) {
        auto** children=reinterpret_cast<gui::WidgetEventFallbackRecord**>(widget.children.data);
        if(children[i]){context.dispatchWidget(context.context,*children[i],event,nullptr);count=widget.children.count;}
    }
    gui::PopGuiClipRectangle(services_.clips,services_.clipping);
    if(FrontVisual()){updateVisual(FrontVisual(),widget,widget.geometry.rectangle,context);drawVisual(FrontVisual(),event,context);}
    if(widget.secondVisual)drawVisual(widget.secondVisual,event,context);
}
GameGuiSliderHittester::GameGuiSliderHittester(GameGuiStandardStyleServices& self)
    :DObject(self.objects),services_(self) {}
const char* GameGuiSliderHittester::ClassName() const {return "GuiHittester";}
GameGuiSliderHittester* GameGuiSliderHittester::Create(gui::WidgetEventFallbackRecord&) noexcept {return this;}
std::int32_t GameGuiSliderHittester::Test(gui::WidgetEventFallbackRecord& widget,
    const std::array<float,2>& point,std::int32_t) {
    auto& node=services_.Node(widget);
    auto id=node.acquireHandlerClass();
    struct ClassCleanup {foundation::GlobalNameMap*& names;std::int32_t& id;
        ~ClassCleanup() noexcept(false){if(id!=-1)names->Release(id);}};
    {ClassCleanup cleanup{services_.nodes.handlerNames,id};
        //The actual discarded Name calls precede RTTI and remain observable.
        services_.nodes.handlerNames->Name(id);
        services_.nodes.handlerNames->Name(services_.state.sliderClass);}
    requireClass(services_,widget,services_.state.sliderClass,"GuiSlider");
    auto& slider=services_.Slider(widget);
    if(!inside(widget.geometry.rectangle,point))return 0;
    UpdateGameGuiSliderGeometry(slider); //hit updates before constructing local geometry
    TemporaryGeometry geometry;CopyGameGuiSliderGeometry(slider,geometry.record);
    if(inside(geometry.record.rectangle,point))return 1;
    //Horizontal uses JA(knobX,pointX), vertical JB(pointY,knobY). Their NaN
    //behaviour differs; retain the byte-selected branch from00609466.
    bool before=slider.horizontal?
        math::Greater(math::Load(geometry.record.rectangle.x),math::Load(point[0])):
        math::LessOrUnordered(math::Load(point[1]),math::Load(geometry.record.rectangle.y));
    if(math::Greater(math::Load(slider.minimum),math::Load(slider.maximum)))before=!before;
    return before?2:3;
}
gui::GuiRendererFactory* CreateGameGuiDefaultRenderer(const char* name) {
    auto& self=GameGuiStandardStyleServices::Required();
    if(std::strcmp(name,"StdBox")==0) {
        auto* renderer=new gui::GuiRendererFactory(self.objects);
        renderer->SetBackVisual(box(self,0xff969696,0xff101010,1.f));return renderer;
    }
    if(std::strcmp(name,"StdButton")==0) {
        auto* renderer=new gui::StdGuiButtonRenderer(self.buttons);
        renderer->SetUpVisual(box(self,0xffb4b4b4,0xff000000,1.f));
        renderer->SetDownVisual(box(self,0xffaaaaaa,0xff000000,2.f));
        renderer->SetHiliteVisual(box(self,0xffc8c8c8,0xff000000,1.f));return renderer;
    }
    if(std::strcmp(name,"StdTextEdit")==0)
        return new gui::StdGuiTextEditRenderer(self.objects,self.textEdits,0x5f); //00606caf
    if(std::strcmp(name,"StdVisualList")==0) {
        auto* renderer=new gui::StdGuiVisualListRenderer(self.visualLists);
        renderer->SetBackVisual(box(self,0xff787878,0xff101010,1.f));
        renderer->SetSelectedHilight(box(self,0xff646464,0xff000000,0.f));return renderer;
    }
    if(std::strcmp(name,"StdNodeList")==0) {
        auto* renderer=new GameGuiNodeListRenderer(self);
        renderer->SetBackVisual(box(self,0xff787878,0xff101010,1.f));return renderer;
    }
    if(std::strcmp(name,"StdGuiSliderRenderer")==0) {
        auto* renderer=new GameGuiSliderRenderer(self);
        renderer->SetKnobVisual(box(self,0xff787878,0xff101010,1.f));return renderer;
    }
    throw std::invalid_argument("unknown native GUI default renderer name");
}
foundation::DObject* CreateGameGuiDefaultHittester(const char* name) {
    auto& self=GameGuiStandardStyleServices::Required();
    if(std::strcmp(name,"SolidBox")==0)return new gui::GuiSolidBoxHittester(self.objects);
    if(std::strcmp(name,"GuiSliderHittester")==0)return new GameGuiSliderHittester(self);
    throw std::invalid_argument("unknown native GUI default hittester name");
}
int RegisterGameGuiSliderRendererLua(lua_State* lua) {
    //Existing semantic base wrappers retain a HOST DObject ref; native wrappers
    //were four-byte borrowed handles. This is an explicit lifetime boundary.
    lua_getglobal(lua,"StdGuiSliderRenderer");
    const auto registered=lua_istable(lua,-1)!=0;lua_pop(lua,1);
    if(!registered)gui::registerStdGuiSliderRendererLuaBindings(lua);
    lua_getglobal(lua,"StdGuiSliderRenderer");
    if(!lua_istable(lua,-1)){lua_pop(lua,1);throw std::logic_error("GUI renderer Lua base must be registered first");}
    field(lua,lua_gettop(lua),"new",newSlider);field(lua,lua_gettop(lua),"getKnobVisual",getKnob);
    field(lua,lua_gettop(lua),"setKnobVisual",setKnob);
    lua_newtable(lua);field(lua,lua_gettop(lua),"__call",newSlider);lua_setmetatable(lua,-2);lua_pop(lua,1);
    return 0;
}
int RegisterGameGuiNodeListRendererLua(lua_State* lua) {
    //008683b8 precedes GuiNode/GuiSlider registration. Only GuiRenderer and
    //the same semantic visual/DObject wrapper services are required here.
    lua_getglobal(lua,"GuiRenderer");
    if(!lua_istable(lua,-1)){lua_pop(lua,1);throw std::logic_error("GuiRenderer Lua class is missing");}
    const auto base=lua_gettop(lua);lua_newtable(lua);const auto methods=lua_gettop(lua);
    lua_pushnil(lua);while(lua_next(lua,base)) {
        lua_pushvalue(lua,-2);lua_pushvalue(lua,-2);lua_rawset(lua,methods);lua_pop(lua,1);
    }
    field(lua,methods,"new",newNodeList);
    luaL_newmetatable(lua,"StdGuiNodeListRenderer");const auto meta=lua_gettop(lua);
    luaL_getmetatable(lua,"GuiRenderer");const auto baseMeta=lua_gettop(lua);
    for(const char* key:{"__eq","__index","__newindex","__gc"})copyField(lua,meta,baseMeta,key);
    lua_pop(lua,1);field(lua,meta,"__tostring",nodeListToString);
    lua_pushliteral(lua,"__name");lua_pushliteral(lua,"StdGuiNodeListRenderer");lua_rawset(lua,meta);
    lua_pushliteral(lua,"__parent");lua_pushliteral(lua,"GuiRenderer");lua_rawset(lua,meta);
    lua_pushliteral(lua,"__metatable");lua_pushvalue(lua,methods);lua_rawset(lua,meta);
    lua_newtable(lua);field(lua,lua_gettop(lua),"__call",newNodeList);lua_setmetatable(lua,methods);
    lua_pushvalue(lua,methods);lua_setglobal(lua,"StdGuiNodeListRenderer");lua_pop(lua,3);
    return 0;
}
void RegisterGameGuiStandardStyleLua(lua_State* lua) {
    RegisterGameGuiSliderRendererLua(lua);RegisterGameGuiNodeListRendererLua(lua);
}
}
