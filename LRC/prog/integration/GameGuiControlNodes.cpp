#include "GameGuiControlNodes.h"
#include "gui/GuiTextArithmetic.h"
#include "GameGuiConsoleList.h"
#include "GameGuiEventDispatch.h"
#include "GameGuiRuntime.h"
#include "GameLuaStrings.h"
#include "gui/GameGuiVideoPlayer.h"
#include "gui/GuiDistanceLua.h"
#include "gui/GuiVisualListLua.h"
#include "gui/GuiButtonLua.h"
#include "gui/WidgetProperties.h"
#include "gui/WidgetLuaDistanceEvaluation.h"
#include "ScriptSys/LuaObjectBinding.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
#include "include/NumericConversion.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
namespace math=gui::text_arithmetic;
std::array<float,2> mousePosition(input::ButtonState& mouse) {
    std::array<float,2> point;
    mouse.Position(point[0],point[1]);
    return point;
}
GameGuiControlNodeServices* activeNodes;
bool family(std::uint32_t token) {
    return token==0x009e7b00||token==0x009ec4a0||token==0x009eb5c0||
        token==0x009ecac0||token==0x009ed280||token==0x009ed9c0||token==0x009e8500||token==0x009eb6a0||token==GameGuiConsoleListTable;
}
events::EventHubStorage& hub(gui::WidgetEventFallbackRecord& r) {
    return reinterpret_cast<events::EventHubStorage&>(r);
}
bool assignSliderValue(NativeGameGuiSliderRecord& slider, float requested) {
    double value = requested;
    if (slider.range > 0)
        value = std::floor(value / slider.range + 0.5) * slider.range;
    const auto lo = (std::min)(slider.minimum, slider.maximum);
    const auto hi = (std::max)(slider.minimum, slider.maximum);
    if (!(value >= lo)) value = lo;
    else if (value > hi) value = hi;
    // Notification compares the unrounded result with the previous float.
    const bool changed = slider.value < value || slider.value > value;
    slider.value = float(value);
    return changed;
}

bool action(GameGuiControlNodeServices& self,const input::InputEvent& event,input::InputEventName name) {
    const auto* incoming=self.host.names->Name(event.action);
    return incoming==self.host.names->Name(self.inputClasses[name]);
}
foundation::DObject* reference(const gui::WidgetGeometryExpression& e) {
    foundation::DObject* value;std::memcpy(&value,e.opaque20.data(),4);return value;
}
void releaseExpression(gui::WidgetGeometryExpression& e) {
    auto* old=reference(e);std::memset(e.opaque20.data(),0,4);if(old)old->Release();
}
void initializeExpression(gui::WidgetGeometryExpression& e,float pixels) {
    e.opaque00=0x009e7ac0;std::memset(&e.constant,0,0x1c);e.constant=pixels;
    std::memset(e.opaque20.data(),0,4); //byte24 and padding untouched
}
void copyExpression(gui::WidgetGeometryExpression& out,const gui::WidgetGeometryExpression& in) {
    auto* old=reference(out);std::memcpy(&out.constant,&in.constant,0x1c);
    auto* next=reference(in);std::memcpy(out.opaque20.data(),&next,4);
    if(next)next->AddRef();if(old)old->Release();
    std::memcpy(out.opaque20.data()+4,in.opaque20.data()+4,1);
}
struct ExpressionCleanup {
    gui::WidgetGeometryExpression& expression;
    ~ExpressionCleanup() noexcept(false) {releaseExpression(expression);}
};
struct BaseCleanup {
    gui::WidgetEventFallbackRecord& record;gui::WidgetDestructionContext& context;
    ~BaseCleanup() noexcept(false) {gui::DestroyBaseWidget(record,context);}
};
struct TemporaryGeometry {
    gui::WidgetGeometryRecord record;
    TemporaryGeometry(){ConstructGameGuiTemporaryGeometry(record);}
    ~TemporaryGeometry() noexcept(false){DestroyGameGuiTemporaryGeometry(record);}
};
struct EventCleanup {
    events::EventRecord& event;foundation::GlobalNameMap*& names;
    ~EventCleanup() noexcept(false){event.virtualTable=0x009d6218;if(event.eventClass!=-1)names->Release(event.eventClass);}
};
bool capacity(void* p,void* block,std::uint32_t bytes) {
    const auto& original=static_cast<GameGuiControlNodeServices*>(p)->nodes.events.bindings;
    return original.allocationHasCapacity(original.context,block,bytes);
}
std::int32_t routed(void* p,gui::WidgetHierarchyRecord& raw,events::EventRecord& event,events::EventHubStorage* sender) {
    return static_cast<GameGuiControlNodeServices*>(p)->Dispatch(reinterpret_cast<gui::WidgetEventFallbackRecord&>(raw),event,
        reinterpret_cast<events::EventHandlerNodeRecord*>(sender));
}
void delegateCallback(void*,void*,gui::WidgetEventFallbackRecord&,events::EventRecord&);
std::int32_t baseFallback(GameGuiControlNodeServices& self,gui::WidgetEventFallbackRecord& widget,events::EventRecord& event) {
    const auto id=event.eventClass;self.host.names->AddRef(id);
    struct NameCleanup {foundation::GlobalNameMap*& names;std::int32_t id;
        ~NameCleanup() noexcept(false){if(id!=-1)names->Release(id);}} cleanup{self.host.names,id};
    const auto same=[&](std::int32_t expected){const auto* actual=self.host.names->Name(id);return actual==self.host.names->Name(expected);};
    if(same(self.host.classes.coordinate)) {
        ComputeGameGuiGeometry(widget.geometry,widget.metrics,widget.parent?&widget.parent->geometry.rectangle:nullptr);
        if(widget.firstVisual)self.host.updateVisual(self.host.context,widget.firstVisual,widget.metrics,widget.geometry);
        if(widget.secondVisual)self.host.updateVisual(self.host.context,widget.secondVisual,widget.metrics,widget.geometry);
        return self.DispatchRoute(widget.downward,event);
    }
    if(same(self.host.classes.hidden)) {
        auto* identity=reinterpret_cast<gui::ConsoleWidgetRecord*>(&widget);
        if(gui::FocusedWidget(self.host.focus)==identity)gui::SetFocusedWidget(nullptr,self.host.focus);
        if(gui::CapturedWidget(self.host.capture)==identity)gui::SetCapturedWidget(nullptr,self.host.capture);
    } else if(same(self.host.classes.draw)) {
        if(widget.drawDelegate)delegateCallback(&self,widget.drawDelegate,widget,event);
        else {
            if(widget.firstVisual)self.host.drawVisual(self.host.context,widget.firstVisual,event);
            auto count=widget.children.count;
            for(std::int32_t i=0;i<count;++i) {
                auto* child=reinterpret_cast<gui::WidgetEventFallbackRecord**>(widget.children.data)[i];
                if(child){self.Dispatch(*child,event);count=widget.children.count;}
            }
            if(widget.secondVisual)self.host.drawVisual(self.host.context,widget.secondVisual,event);
        }
        return 0;
    } else {
        if(widget.flagsF8&8)return 0;
        if(same(self.host.classes.input)) {
            const auto child=self.DispatchRoute(widget.downward,event);if(child)return child;
            if(!widget.hitTester)return 0;
            auto& incoming=static_cast<input::InputEvent&>(event);const auto point=mousePosition(*incoming.data.pc.mouse);
            if(!self.Hit(widget,point,1))return 0;
            input::InputEvent converted;converted.virtualTable=0x009e5500;
            converted.handler=&widget;converted.propagation=0;converted.eventClass=self.host.classes.rootPc;
            self.host.names->AddRef(converted.eventClass);converted.data.pc=incoming.data.pc;
            converted.action=incoming.action;self.host.names->AddRef(converted.action);converted.ownsStates=0;
            struct InputCleanup {input::InputEvent& event;foundation::GlobalNameMap*& names;
                ~InputCleanup() noexcept(false) {
                    event.virtualTable=0x009e5500;
                    if(event.ownsStates){if(event.data.pc.mouse)event.data.pc.mouse->Destroy();if(event.data.pc.keyboard)event.data.pc.keyboard->Destroy();}
                    if(event.action!=-1)names->Release(event.action);event.virtualTable=0x009d6218;
                    if(event.eventClass!=-1)names->Release(event.eventClass);
                }} inputCleanup{converted,self.host.names};
            return self.Dispatch(widget,converted);
        }
        if(same(self.host.classes.rootPc)) {
            const auto action=static_cast<input::InputEvent&>(event).action;
            const auto actionSame=[&](std::int32_t expected){const auto* actual=self.host.names->Name(action);return actual==self.host.names->Name(expected);};
            if(!actionSame(self.host.classes.wheelDown)&&!actionSame(self.host.classes.wheelUp))return 1;
        }
    }
    return self.DispatchRoute(event.propagation?widget.upward:widget.downward,event);
}
std::int32_t fallback(void* p,events::EventHubStorage& raw,events::EventRecord& event) {
    auto& self=*static_cast<GameGuiControlNodeServices*>(p);
    if(raw.virtualTable==0x009e7c20||raw.virtualTable==0x009e7c40) {
        auto& route=reinterpret_cast<gui::WidgetRouteHub&>(raw);
        const gui::WidgetRoutingBindings bindings{&self,routed};
        return raw.virtualTable==0x009e7c20?gui::ForwardWidgetParent(route,event,bindings):gui::ForwardWidgetChildren(route,event,bindings);
    }
    auto& record=reinterpret_cast<gui::WidgetEventFallbackRecord&>(raw);
    if(auto* list=dynamic_cast<GameGuiNodeList*>(&self.Node(record)))return list->Fallback(event);
    return baseFallback(self,record,event);
}
std::int32_t routeCallback(void* p,gui::WidgetRouteHub& route,events::EventRecord& e) {
    return static_cast<GameGuiControlNodeServices*>(p)->DispatchRoute(route,e);
}
std::int32_t nodeCallback(void* p,gui::WidgetEventFallbackRecord& r,events::EventRecord& e,void* sender) {
    return static_cast<GameGuiControlNodeServices*>(p)->Dispatch(r,e,static_cast<events::EventHandlerNodeRecord*>(sender));
}
void updateCallback(void* p,void* visual,gui::WidgetGeometryMetrics* metrics,gui::WidgetGeometryRecord& geometry) {
    auto& host=static_cast<GameGuiControlNodeServices*>(p)->host;host.updateVisual(host.context,visual,metrics,geometry);
}
void drawCallback(void* p,void* visual,events::EventRecord& e) {
    auto& host=static_cast<GameGuiControlNodeServices*>(p)->host;host.drawVisual(host.context,visual,e);
}
void delegateCallback(void* p,void* delegate,gui::WidgetEventFallbackRecord& r,events::EventRecord& e) {
    auto& self=*static_cast<GameGuiControlNodeServices*>(p);
    if(auto* renderer=dynamic_cast<gui::GuiRendererFactory*>(static_cast<foundation::DObject*>(delegate)))
        renderer->Draw(r,e,self.FallbackContext());
    else self.host.drawDelegate(self.host.context,delegate,r,e);
}
bool hitCallback(void* p,void*,gui::WidgetEventFallbackRecord& r,const std::array<float,2>& point,std::int32_t recursive) {
    return static_cast<GameGuiControlNodeServices*>(p)->Hit(r,point,recursive)!=0;
}
std::int32_t hiddenFilter(void*,events::EventRecord& e,events::EventHubStorage&) {
    auto& self=GameGuiControlNodeServices::Required();
    return gui::FilterHiddenWidgetEvent(e,self.host.names,self.host.classes.coordinate);
}
void visibleDispatch(void* p,gui::WidgetVisibilityRecord& r,events::EventRecord& e,void* sender) {
    static_cast<GameGuiControlNodeServices*>(p)->Dispatch(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r),e,
        static_cast<events::EventHandlerNodeRecord*>(sender));
}
std::int32_t inputSlider(void* p,events::EventRecord& e,events::EventHubStorage&) {return static_cast<GameGuiSlider*>(p)->Input(static_cast<input::InputEvent&>(e));}
std::int32_t tickSlider(void* p,events::EventRecord& e,events::EventHubStorage&) {return static_cast<GameGuiSlider*>(p)->Tick(e);}
std::int32_t hiddenSlider(void* p,events::EventRecord& e,events::EventHubStorage&) {return static_cast<GameGuiSlider*>(p)->Hidden(e);}
std::int32_t inputList(void* p,events::EventRecord& e,events::EventHubStorage&) {return static_cast<GameGuiNodeList*>(p)->Input(static_cast<input::InputEvent&>(e));}
void appendHandler(gui::GuiNode& node,std::int32_t id,events::EventCallback callback) {
    auto& self=GameGuiControlNodeServices::Required();self.host.names->AddRef(id);
    auto runtime=self.Runtime();auto& list=events::EnsureEventHandlers(hub(node.record()),id,runtime);
    events::AppendEventHandler(list,&node,callback,8,runtime.bindings);
}
bool derivedClass(gui::GuiNode& node,std::int32_t cell,std::int32_t consumed) {
    auto& names=*node.context().handlerNames;
    struct IdCleanup {foundation::GlobalNameMap& names;std::int32_t id;
        ~IdCleanup() noexcept(false){if(id!=-1)names.Release(id);}} candidateOwner{names,consumed};
    const auto* candidate=names.Name(consumed);names.AddRef(cell);IdCleanup own{names,cell};
    if(candidate==names.Name(cell))return true;
    names.AddRef(consumed); //ancestor consumes a copy; own remains live until it returns
    return node.GuiNode::isHandlerClass(consumed);
}
NativeGameGuiSliderRecord* sliderView(void*,gui::WidgetEventFallbackRecord& r) {
    auto* node=dynamic_cast<GameGuiSlider*>(&GameGuiControlNodeServices::Required().Node(r));return node?&node->sliderRecord():nullptr;
}
NativeGameGuiNodeListDrawRecord* listView(void*,gui::WidgetEventFallbackRecord& r) {
    auto* node=dynamic_cast<GameGuiNodeList*>(&GameGuiControlNodeServices::Required().Node(r));return node?&node->listRecord():nullptr;
}
}
struct GameGuiControlNodeServices::DispatchBindings {
    GameGuiControlNodeServices& owner;
    void* hierarchyContext;
    decltype(gui::WidgetHierarchyContext::dispatch) hierarchyDispatch;
    gui::WidgetMetricsUpdateContext* metrics;
    void* metricsContext;
    decltype(gui::WidgetMetricsUpdateContext::propagate) metricsPropagate;
    decltype(gui::WidgetMetricsUpdateContext::dispatch) metricsDispatch;
    gui::WidgetInputBridgeContext* input;
    void* inputContext;
    decltype(gui::WidgetInputBridgeContext::embeddedHandler) inputDispatch;
    void* destructionContext;
    decltype(gui::WidgetDestructionContext::deletePolymorphic) deletePolymorphic;
    decltype(gui::WidgetDestructionContext::releaseResource) releaseResource;
    DispatchBindings(GameGuiControlNodeServices& o):owner(o),
        hierarchyContext(o.nodes.hierarchy.context),hierarchyDispatch(o.nodes.hierarchy.dispatch),
        metrics(o.nodes.metrics),metricsContext(metrics?metrics->context:nullptr),
        metricsPropagate(metrics?metrics->propagate:nullptr),metricsDispatch(metrics?metrics->dispatch:nullptr),
        input(o.nodes.input),inputContext(input?input->context:nullptr),inputDispatch(input?input->embeddedHandler:nullptr),
        destructionContext(o.nodes.destruction.context),deletePolymorphic(o.nodes.destruction.deletePolymorphic),
        releaseResource(o.nodes.destruction.releaseResource) {
        o.nodes.hierarchy.context=this;
        o.nodes.hierarchy.dispatch=[](void* p,gui::WidgetHierarchyRecord& r,events::EventRecord& e,gui::ConsoleWidgetRecord* sender) {
            static_cast<DispatchBindings*>(p)->owner.Dispatch(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r),e,
                reinterpret_cast<events::EventHandlerNodeRecord*>(sender));
        };
        if(metrics) {
            metrics->context=this;
            metrics->propagate=[](void* p,gui::WidgetEventFallbackRecord& r,gui::WidgetGeometryMetrics* value) {
                auto& self=*static_cast<DispatchBindings*>(p);self.metricsPropagate(self.metricsContext,r,value);
            };
            metrics->dispatch=[](void* p,gui::WidgetEventFallbackRecord& r,events::EventRecord& e,gui::WidgetEventFallbackRecord* sender) {
                return static_cast<DispatchBindings*>(p)->owner.Dispatch(r,e,reinterpret_cast<events::EventHandlerNodeRecord*>(sender));
            };
        }
        if(input) {
            input->context=this;
            input->embeddedHandler=[](void* p,gui::WidgetVisibilityRecord& r,events::EventRecord& e,void* sender) {
                auto& self=static_cast<DispatchBindings*>(p)->owner;
                return self.DispatchRoute(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r).downward,e,
                    static_cast<events::EventHandlerNodeRecord*>(sender));
            };
        }
        o.nodes.destruction.context=this;
        o.nodes.destruction.deletePolymorphic=[](void* p,void* object,std::uint32_t flags) {
            auto& s=*static_cast<DispatchBindings*>(p);auto* record=static_cast<gui::WidgetEventFallbackRecord*>(object);
            if(s.owner.nodes.nodes.count(record))DeleteGameGuiNode(record,flags);
            else s.deletePolymorphic(s.destructionContext,object,flags);
        };
        o.nodes.destruction.releaseResource=[](void* p,void* object) {
            auto& s=*static_cast<DispatchBindings*>(p);s.releaseResource(s.destructionContext,object);
        };
    }
    ~DispatchBindings() {
        auto& h=owner.nodes.hierarchy;if(h.context==this){h.context=hierarchyContext;h.dispatch=hierarchyDispatch;}
        if(metrics&&metrics->context==this){metrics->context=metricsContext;metrics->propagate=metricsPropagate;metrics->dispatch=metricsDispatch;}
        if(input&&input->context==this){input->context=inputContext;input->embeddedHandler=inputDispatch;}
        auto& d=owner.nodes.destruction;if(d.context==this){d.context=destructionContext;d.deletePolymorphic=deletePolymorphic;d.releaseResource=releaseResource;}
    }
};
void GameGuiControlNodeServices::Activate() {
    if(activeNodes&&activeNodes!=this)throw std::logic_error("GUI control nodes already composed");
    if(!nodes.handlerNames||!nodes.events.bindings.allocationHasCapacity||
       !host.updateVisual||!host.drawVisual||!host.drawDelegate||!host.hitTest||
       (nodes.metrics&&!nodes.metrics->propagate)||!nodes.destruction.deletePolymorphic||!nodes.destruction.releaseResource)
        throw std::invalid_argument("GUI control nodes require canonical events/visual endpoints");
    if(!dispatch_)dispatch_=std::make_unique<DispatchBindings>(*this);
    activeNodes=this;
}
GameGuiControlNodeServices& GameGuiControlNodeServices::Required() {
    if(!activeNodes)throw std::logic_error("GUI control nodes are not composed");return *activeNodes;
}
gui::GuiNode& ResolveGameGuiNode(gui::GuiNodeLuaContext& nodes,gui::WidgetEventFallbackRecord& raw) {
    const auto at=nodes.nodes.find(&raw);
    if(!family(raw.virtualTable)||at==nodes.nodes.end()||!at->second||&at->second->record()!=&raw)
        throw std::logic_error("GUI node record has no actual complete owner");
    return *at->second;
}
gui::GuiNode& GameGuiControlNodeServices::Node(gui::WidgetEventFallbackRecord& r){return ResolveGameGuiNode(nodes,r);}
events::EventHubRuntime GameGuiControlNodeServices::Runtime(){auto r=nodes.events;r.bindings={this,capacity,fallback};r.currentNames=&host.names;return r;}
std::int32_t GameGuiControlNodeServices::Dispatch(gui::WidgetEventFallbackRecord& r,events::EventRecord& e,
    events::EventHandlerNodeRecord* sender) {
    (void)Node(r);auto runtime=Runtime();return DispatchGameGuiEvent(hub(r),e,sender,runtime);
}
std::int32_t GameGuiControlNodeServices::DispatchRoute(gui::WidgetRouteHub& r,events::EventRecord& e,
    events::EventHandlerNodeRecord* sender) {
    auto runtime=Runtime();return DispatchGameGuiEvent(r.hub,e,sender,runtime);
}
std::int32_t GameGuiControlNodeServices::Hit(gui::WidgetEventFallbackRecord& r,const std::array<float,2>& point,std::int32_t recursive) {
    auto* object=static_cast<foundation::DObject*>(r.hitTester);
    if(auto* slider=dynamic_cast<GameGuiSliderHittester*>(object))return slider->Test(r,point,recursive);
    //The remaining proven SolidBox test has only 0/1 results. Installed custom
    //host testers stay at their existing explicit semantic virtual endpoint.
    return host.hitTest(host.context,r.hitTester,r,point,recursive)?1:0;
}
void GameGuiControlNodeServices::Emit(gui::WidgetEventFallbackRecord& r,std::int32_t id,std::uint8_t propagation,bool passUp) {
    events::PassUpEventRecord event;event.virtualTable=0x009d6218;event.handler=&r;
    event.propagation=propagation;event.eventClass=id;host.names->AddRef(id);
    EventCleanup cleanup{event,host.names};if(passUp)event.virtualTable=0x009e7a20;
    Dispatch(r,event); //native00701304 ignores incoming sender
}
void GameGuiControlNodeServices::SetVisible(gui::GuiNode& node,std::uint32_t value) {
    if(!nodes.shownClass)throw std::logic_error("GUI shown class is not composed");
    auto runtime=Runtime();gui::WidgetVisibilityContext c{host.names,*nodes.shownClass,host.classes.hidden,
        runtime.bindings,hiddenFilter,this,visibleDispatch};
    gui::SetWidgetVisible(reinterpret_cast<gui::WidgetVisibilityRecord&>(node.record()),value,c);
}
std::int32_t DispatchGameGuiNode(gui::WidgetEventFallbackRecord& r,events::EventRecord& e,
    events::EventHandlerNodeRecord* sender){return GameGuiControlNodeServices::Required().Dispatch(r,e,sender);}
void DeleteGameGuiNode(gui::WidgetEventFallbackRecord* r,std::uint32_t flags) {
    if(!r)return;
    //Semantic facades own the full record extent; deleting the raw prefix with
    //the native global allocator would free a different host allocation.
    auto& node=GameGuiControlNodeServices::Required().Node(*r);
    if(!(flags&1u)) {
        if(auto* slider=dynamic_cast<GameGuiSlider*>(&node))slider->RetainNativeReservation();
        else if(auto* list=dynamic_cast<GameGuiNodeList*>(&node))list->RetainNativeReservation();
        else if(auto* video=dynamic_cast<GameGuiVideoPlayer*>(&node))video->RetainNativeReservation();
        else if(auto* extended=dynamic_cast<GameGuiVisualListExt*>(&node))extended->RetainNativeReservation();
        else if(auto* console=dynamic_cast<GameGuiConsoleList*>(&node))console->RetainNativeReservation();
        else throw std::logic_error("destructor-only existing GuiNode requires its actual storage owner");
    }
    delete &node;
}
GameGuiStandardWidgetViews GameGuiControlWidgetViews() noexcept{return {nullptr,sliderView,listView};}
struct GameGuiSlider::Storage {
    NativeGameGuiSliderRecord* native=nullptr;
    bool constructed=false,releaseReservation=true;
    GameGuiControlNodeServices& self;
    explicit Storage(GameGuiControlNodeServices& s):self(s) {
        auto& f=GameFoundationBridge::Required();auto* allocator=f.DefaultAllocator();
        native=static_cast<NativeGameGuiSliderRecord*>(allocator->methods->allocate(allocator,0x2d0));
        if(!native)return;
        auto& record=*native;
        try {
        gui::ConstructBaseWidget(record.node,0,0,5,s.nodes.events);record.node.virtualTable=GameGuiSliderTable;
        initializeExpression(record.minimumKnobSize,5);ConstructGameGuiTemporaryGeometry(record.knob);
        record.minimum=0;record.maximum=99;record.value=0;record.page=10;record.range=1;
        record.horizontal=1;record.dragging=0;record.repeatActive=0;record.repeatDelay=.1f;
        record.repeatDirection=0;record.repeatSpeed=10;record.repeatElapsed=0;
        record.lastPointer={0,0};record.firstRepeatDelay=.3f;record.repeated=0;
        //Lua marker1ac, drag2a4/2a8 and reserved bytes are untouched by ctor.
        constructed=true;
        } catch(...) {f.ReleaseAnyMemory(native);native=nullptr;throw;}
    }
    void Destroy() {
        constructed=false;auto& r=*native;r.node.virtualTable=GameGuiSliderTable;
        BaseCleanup base{r.node,self.nodes.destruction};
        ExpressionCleanup minimum{r.minimumKnobSize};DestroyGameGuiTemporaryGeometry(r.knob);
    }
    ~Storage() noexcept(false) {
        if(constructed)Destroy();
        if(native&&releaseReservation)GameFoundationBridge::Required().ReleaseAnyMemory(native);
    }
};
GameGuiSlider::GameGuiSlider(GameGuiControlNodeServices& self):GameGuiSlider(self,[&self]{
    auto storage=std::make_shared<Storage>(self);if(!storage->native)throw std::bad_alloc();return storage;}()) {}
GameGuiSlider::GameGuiSlider(GameGuiControlNodeServices& self,std::shared_ptr<Storage> storage)
    :GuiNode(self.nodes,std::shared_ptr<gui::WidgetEventFallbackRecord>(storage,&storage->native->node),
        [](gui::WidgetEventFallbackRecord&,void* p) {
            static_cast<Storage*>(p)->Destroy();
        },storage.get()),storage_(storage.get()) {}
GameGuiSlider::~GameGuiSlider() noexcept(false){propertyCache().reset(nullptr,nullptr);}
NativeGameGuiSliderRecord& GameGuiSlider::sliderRecord() noexcept{return *storage_->native;}
void GameGuiSlider::RetainNativeReservation() noexcept {storage_->releaseReservation=false;}
GameGuiSlider* CreateGameGuiSlider() {
    auto& s=GameGuiControlNodeServices::Required();auto storage=std::make_shared<GameGuiSlider::Storage>(s);
    return storage->native?new GameGuiSlider(s,std::move(storage)):nullptr;
}
void GameGuiSlider::setLuaWrapperOwned(bool value){sliderRecord().luaOwned=value?1:0;}
std::int32_t GameGuiSlider::acquireHandlerClass(){auto id=storage_->self.state.sliderClass;context().handlerNames->AddRef(id);return id;}
bool GameGuiSlider::isHandlerClass(std::int32_t id){return derivedClass(*this,storage_->self.state.sliderClass,id);}
std::int32_t GameGuiSlider::dispatch(events::EventRecord& e){return storage_->self.Dispatch(record(),e);}
void GameGuiSlider::initControlHandlers() {
    auto& s=storage_->self;appendHandler(*this,s.host.classes.rootPc,inputSlider);
    appendHandler(*this,s.state.repeatTick,tickSlider);appendHandler(*this,s.host.classes.hidden,hiddenSlider);
}
void GameGuiSlider::SetValue(float value){assignSliderValue(sliderRecord(), value);}
void GameGuiSlider::NotifyValue(float value,const std::int32_t* id) {
    if (assignSliderValue(sliderRecord(), value))
        storage_->self.Emit(record(),*id,1,true);
}
void GameGuiSlider::Page(std::int32_t steps) {
    auto& r=sliderRecord();auto delta=math::FromInteger(steps);
    if(math::Greater(math::Load(r.page),math::Load(0)))delta=math::Multiply(delta,math::Load(r.page));
    else delta=math::Multiply(math::Multiply(delta,math::Load(r.range)),math::Load(10));
    NotifyValue(math::Store(math::AddMemory(delta,r.value)),&storage_->self.state.changed);
}
void GameGuiSlider::Delta(float delta){NotifyValue(math::Store(math::AddMemory(math::Load(delta),sliderRecord().value)),&storage_->self.state.changed);}
void GameGuiSlider::SetMinimum(float value){auto& r=sliderRecord();r.minimum=value;NotifyValue(r.value,&storage_->self.state.changed);}
void GameGuiSlider::SetMaximum(float value){auto& r=sliderRecord();r.maximum=value;NotifyValue(r.value,&storage_->self.state.changed);}
void GameGuiSlider::SetStep(float value){sliderRecord().range = value < 0 ? 0 : value;}
void GameGuiSlider::SetPage(float value){sliderRecord().page = value < 0 ? 0 : value;}
std::int32_t GameGuiSlider::Input(input::InputEvent& e) {
    auto& s=storage_->self;auto& r=sliderRecord();auto& rectangle=r.node.geometry.rectangle;
    if(action(s,e,input::InputEventName::MouseLeftUp)) {
        if(!r.repeated&&!r.dragging)Page(TruncateToInt(r.repeatDirection));r.repeatActive=0;r.repeated=0;
    }
    if(action(s,e,input::InputEventName::MouseMove))r.lastPointer=mousePosition(*e.data.pc.mouse);
    if(action(s,e,input::InputEventName::MouseWheelUp)) {
        Delta(!(r.minimum >= r.maximum) ? r.repeatSpeed:-r.repeatSpeed);return 1;
    }
    if(action(s,e,input::InputEventName::MouseWheelDown)) {
        Delta(!(r.minimum >= r.maximum) ? -r.repeatSpeed:r.repeatSpeed);return 1;
    }
    if(action(s,e,input::InputEventName::MouseMove)&&r.dragging) {
        if(!math::EqualOrUnordered(rectangle.width,0)&&!math::EqualOrUnordered(rectangle.height,0)) {
            TemporaryGeometry geometry;UpdateGameGuiSliderGeometry(r);CopyGameGuiSliderGeometry(r,geometry.record);
            const auto& knob=geometry.record.rectangle;
            const auto available=math::Store(math::Subtract(math::Load(r.horizontal?rectangle.width:rectangle.height),math::Load(r.horizontal?knob.width:knob.height)));
            const auto point=mousePosition(*e.data.pc.mouse);const auto axis=r.horizontal?0u:1u;
            const auto shifted=math::Subtract(math::Subtract(math::Load(point[axis]),math::Multiply(math::Load(r.horizontal?knob.width:knob.height),math::Load(.5f))),math::Load(r.horizontal?rectangle.x:rectangle.y));
            const auto extent=math::Subtract(math::Load(r.maximum),math::Load(r.minimum));
            NotifyValue(math::Store(math::AddMemory(math::Multiply(extent,math::Divide(shifted,math::Load(available))),r.minimum)),&s.state.changing);
            //0060810f..0060814e: callback may change horizontal; select again.
            const auto nextAxis=r.horizontal?0u:1u;
            const auto next=mousePosition(*e.data.pc.mouse);
            r.dragPosition=math::Store(math::Subtract(math::Load(next[nextAxis]),math::Load(nextAxis==0?rectangle.x:rectangle.y)));
        }
        return 1;
    }
    if(action(s,e,input::InputEventName::MouseLeftUp)&&r.dragging) {
        gui::SetCapturedWidget(nullptr,s.host.capture);r.dragging=0;s.Emit(record(),s.state.changed,1,true);return 1;
    }
    if(r.node.hitTester) {
        const auto point=mousePosition(*e.data.pc.mouse);const auto code=s.Hit(record(),point,1);
        if(!code){gui::SetCapturedWidget(nullptr,s.host.capture);r.repeatActive=0;return 0;}
        gui::SetCapturedWidget(reinterpret_cast<gui::ConsoleWidgetRecord*>(&record()),s.host.capture);
        if(code==1) {
            if(action(s,e,input::InputEventName::MouseLeftDown)&&!r.dragging) {
                UpdateGameGuiSliderGeometry(r);r.dragging=1;
                gui::SetCapturedWidget(reinterpret_cast<gui::ConsoleWidgetRecord*>(&record()),s.host.capture);
                const auto first=mousePosition(*e.data.pc.mouse);const auto axis=r.horizontal?0u:1u;
                r.dragStart=math::Store(math::Subtract(math::Load(first[axis]),math::Load(r.horizontal?r.knob.rectangle.x:r.knob.rectangle.y)));
                const auto second=mousePosition(*e.data.pc.mouse);
                r.dragPosition=math::Store(math::Subtract(math::Load(second[axis]),math::Load(r.horizontal?rectangle.x:rectangle.y)));
            }
        } else if(code==2||code==3) {
            if(action(s,e,input::InputEventName::MouseLeftDown)){r.repeatElapsed=0;r.repeatDirection=code==2?-1.f:1.f;r.repeatActive=1;}
        } else {r.repeatActive=0;return 0;}
    }
    return 1;
}
std::int32_t GameGuiSlider::Tick(events::EventRecord& event) {
    auto& s=storage_->self;const auto* id=s.host.names->Name(event.eventClass);
    if(id!=s.host.names->Name(s.state.repeatTick))return 0;
    auto& r=sliderRecord();if(!r.repeatActive)return 0;
    const auto elapsed=math::AddMemory(math::Load(static_cast<events::TimeStepEventRecord&>(event).dt),r.repeatElapsed);
    r.repeatElapsed=math::Store(elapsed); //FST does not consume the extended sum
    if(!math::Greater(elapsed,math::Load(r.firstRepeatDelay))&&!r.repeated)return 0;
    r.repeated=1;
    if(math::Greater(elapsed,math::Load(r.repeatDelay))){Page(TruncateToInt(r.repeatDirection));r.repeatElapsed=0;}
    if(s.Hit(record(),r.lastPointer,1)==1)r.repeatActive=0;return 0;
}
std::int32_t GameGuiSlider::Hidden(events::EventRecord&) {
    auto& r=sliderRecord();if(r.dragging){r.dragging=0;gui::SetCapturedWidget(nullptr,storage_->self.host.capture);NotifyValue(r.value,&storage_->self.state.changed);}return 0;
}
struct GameGuiNodeList::Storage {
    NativeGameGuiNodeListDrawRecord* native=nullptr;
    bool constructed=false,releaseReservation=true;
    GameGuiControlNodeServices& self;
    explicit Storage(GameGuiControlNodeServices& s):self(s) {
        auto& f=GameFoundationBridge::Required();auto* allocator=f.DefaultAllocator();
        native=static_cast<NativeGameGuiNodeListDrawRecord*>(allocator->methods->allocate(allocator,0x224));
        if(!native)return;auto& record=*native;
        try {
        gui::ConstructBaseWidget(record.node,0,0,5,s.nodes.events);record.node.virtualTable=GameGuiNodeListTable;
        initializeExpression(record.spacing,0);initializeExpression(record.border,0);
        //0060b180 constructs expression references before0060cb74 copies them.
        record.baseY=record.maximumY=record.minimumY=record.offsetY=0;
        record.baseX=record.maximumX=record.minimumX=record.offsetX=0;record.boundsCurrent=0;
        gui::WidgetGeometryExpression temporary;initializeExpression(temporary,4);copyExpression(record.spacing,temporary);
        initializeExpression(temporary,2);copyExpression(record.border,temporary);
        constructed=true;
        } catch(...) {f.ReleaseAnyMemory(native);native=nullptr;throw;}
    }
    void Destroy() {
        constructed=false;auto& r=*native;r.node.virtualTable=GameGuiNodeListTable;
        BaseCleanup base{r.node,self.nodes.destruction};ExpressionCleanup spacing{r.spacing};releaseExpression(r.border);
    }
    ~Storage() noexcept(false) {
        if(constructed)Destroy();
        if(native&&releaseReservation)GameFoundationBridge::Required().ReleaseAnyMemory(native);
    }
};
GameGuiNodeList::GameGuiNodeList(GameGuiControlNodeServices& s):GameGuiNodeList(s,[&s]{
    auto storage=std::make_shared<Storage>(s);if(!storage->native)throw std::bad_alloc();return storage;}()) {}
GameGuiNodeList::GameGuiNodeList(GameGuiControlNodeServices& s,std::shared_ptr<Storage> storage)
    :GuiNode(s.nodes,std::shared_ptr<gui::WidgetEventFallbackRecord>(storage,&storage->native->node),
        [](gui::WidgetEventFallbackRecord&,void* p) {
            static_cast<Storage*>(p)->Destroy();
        },storage.get()),storage_(storage.get()) {}
GameGuiNodeList::~GameGuiNodeList() noexcept(false){propertyCache().reset(nullptr,nullptr);}
NativeGameGuiNodeListDrawRecord& GameGuiNodeList::listRecord() noexcept{return *storage_->native;}
void GameGuiNodeList::RetainNativeReservation() noexcept {storage_->releaseReservation=false;}
GameGuiNodeList* CreateGameGuiNodeList() {
    auto& s=GameGuiControlNodeServices::Required();auto storage=std::make_shared<GameGuiNodeList::Storage>(s);
    return storage->native?new GameGuiNodeList(s,std::move(storage)):nullptr;
}
void GameGuiNodeList::setLuaWrapperOwned(bool value){listRecord().luaOwned=value?1:0;}
std::int32_t GameGuiNodeList::acquireHandlerClass(){const auto id=storage_->self.state.nodeListClass;context().handlerNames->AddRef(id);return id;}
bool GameGuiNodeList::isHandlerClass(std::int32_t id){return derivedClass(*this,storage_->self.state.nodeListClass,id);}
std::int32_t GameGuiNodeList::dispatch(events::EventRecord& e){return storage_->self.Dispatch(record(),e);}
void GameGuiNodeList::initControlHandlers(){appendHandler(*this,storage_->self.host.classes.rootPc,inputList);}
void GameGuiNodeList::ResetScroll() {
    auto& r=listRecord();r.boundsCurrent=0;r.baseY=r.maximumY=r.minimumY=r.offsetY=0;
    r.baseX=r.maximumX=r.minimumX=r.offsetX=0;
    {gui::WidgetGeometryExpression temporary;initializeExpression(temporary,4);ExpressionCleanup cleanup{temporary};copyExpression(r.spacing,temporary);}
    {gui::WidgetGeometryExpression temporary;initializeExpression(temporary,2);ExpressionCleanup cleanup{temporary};copyExpression(r.border,temporary);}
}
// Shared by the object wrapper and the Win32 widget dispatcher. The latter
// owns only a draw record and has no GameGuiNodeList C++ object.
void CalculateGameGuiNodeBounds(void* record, float y, float x) {
    auto& list = *static_cast<NativeGameGuiNodeListDrawRecord*>(record);
    const auto& nodes = list.node.children;
    if (nodes.count <= 0 || !nodes.data) return;
    auto** children = reinterpret_cast<gui::WidgetEventFallbackRecord**>(nodes.data);
    const auto& container = list.node.geometry.rectangle;
    const auto& first = children[0]->geometry.rectangle;
    double left = double(first.x) - container.x;
    double top = double(first.y) - container.y;
    double right = double(first.x) + first.width - container.x;
    double bottom = double(first.y) + first.height - container.y;
    for (int i = 1; i < nodes.count; ++i) {
        const auto& child = children[i]->geometry.rectangle;
        const double childY = double(child.y) - container.y;
        const double childX = double(child.x) - container.x;
        top = (std::min)(top, childY);
        bottom = (std::max)(bottom, childY + child.height);
        // The retail NodeList selects a new left edge by row (0060d0e6).
        // This affects horizontal scroll limits in multi-column lists.
        if (childY < left) left = childX;
        right = (std::max)(right, childX + child.width);
    }

    const double border = list.border.constant;
    const double spacing = list.spacing.constant;
    const double padding = border + spacing;
    const auto limits = [&](double low, double high, float extent, float base,
                            float& minimum, float& maximum) {
        const double start = low - padding;
        const double end = ((border * 2 - extent + spacing * 2) + start - low) + high;
        minimum = float((std::min)(start, double(base)));
        maximum = float((std::max)(end, double(base)));
    };
    limits(top, bottom, container.height, list.baseY, list.minimumY, list.maximumY);
    limits(left, float(right), container.width, list.baseX, list.minimumX, list.maximumX);
    list.offsetY = y;
    list.offsetX = x;
    list.boundsCurrent = 1;
}
void GameGuiNodeList::ComputeBounds() {
    auto& r=listRecord();const float savedY=r.offsetY,savedX=r.offsetX;
    r.baseY=0;r.baseX=0;r.offsetY=0;r.offsetX=0;
    storage_->self.Emit(record(),storage_->self.host.classes.coordinate,0,false);
    //Empty branch returns with both offsets zero and does not set1d0.
    if(r.node.children.count<=0)return;
    CalculateGameGuiNodeBounds(&r,savedY,savedX);
    storage_->self.Emit(record(),storage_->self.host.classes.coordinate,0,false);
}
float GameGuiNodeList::Scroll(bool horizontal){auto& r=listRecord();if(!r.boundsCurrent)ComputeBounds();return horizontal?r.offsetX:r.offsetY;}
void GameGuiNodeList::SetScroll(bool horizontal,float value) {
    auto& r=listRecord();if(!r.boundsCurrent)ComputeBounds();
    const auto minimum=math::Load(horizontal?r.minimumX:r.minimumY);
    const auto incoming=math::Load(value);
    auto chosen=math::LessOrUnordered(incoming,minimum)?minimum:incoming;
    const auto maximum=math::Load(horizontal?r.maximumX:r.maximumY);
    if(math::LessOrUnordered(maximum,chosen))chosen=maximum;
    (horizontal?r.offsetX:r.offsetY)=math::Store(chosen);
    storage_->self.Emit(record(),storage_->self.host.classes.coordinate,0,false);
}
std::int32_t GameGuiNodeList::Input(input::InputEvent& e) {
    if(action(storage_->self,e,input::InputEventName::MouseWheelUp)) {
        SetScroll(false,math::Store(math::AddMemory(math::Load(Scroll(false)),10)));return 1;
    }
    if(action(storage_->self,e,input::InputEventName::MouseWheelDown)) {
        SetScroll(false,math::Store(math::AddMemory(math::Load(Scroll(false)),-10)));return 1;
    }
    return 0;
}
std::int32_t GameGuiNodeList::Fallback(events::EventRecord& e) {
    auto& s=storage_->self;auto& r=listRecord();const auto id=e.eventClass;s.host.names->AddRef(id);
    struct NameCleanup{foundation::GlobalNameMap*& names;std::int32_t id;~NameCleanup() noexcept(false){if(id!=-1)names->Release(id);}} cleanup{s.host.names,id};
    const auto* actual=s.host.names->Name(id);
    if(actual==s.host.names->Name(s.host.classes.input)) {
        if(!record().hitTester)return 0;
        auto& input=static_cast<input::InputEvent&>(e);const auto point=mousePosition(*input.data.pc.mouse);
        if(!s.Hit(record(),point,1))return 0;
    } else if(s.host.names->Name(id)==s.host.names->Name(s.host.classes.coordinate)) {
        auto& rect=record().geometry.rectangle;
        rect.y=math::Store(math::Subtract(math::Load(rect.y),math::Load(r.offsetY)));
        rect.x=math::Store(math::Subtract(math::Load(rect.x),math::Load(r.offsetX)));
        const auto result=s.DispatchRoute(record().downward,e);
        rect.x=math::Store(math::AddMemory(math::Load(rect.x),r.offsetX));
        rect.y=math::Store(math::AddMemory(math::Load(rect.y),r.offsetY));
        if(record().firstVisual)s.host.updateVisual(s.host.context,record().firstVisual,record().metrics,record().geometry);
        if(record().secondVisual)s.host.updateVisual(s.host.context,record().secondVisual,record().metrics,record().geometry);
        ComputeGameGuiGeometry(record().geometry,record().metrics,record().parent?&record().parent->geometry.rectangle:nullptr);
        return result;
    }
    return baseFallback(s,record(),e);
}
void GameGuiNodeList::ArrangeVertically() {
    auto& r=listRecord();auto y=math::Load(r.border.constant);std::int32_t index=0;
    while(index<record().children.count) {
        y=math::AddMemory(y,r.spacing.constant);
        auto* child=reinterpret_cast<gui::WidgetEventFallbackRecord**>(record().children.data)[index];
        child->geometry.anchorFlags&=~12u;
        child=reinterpret_cast<gui::WidgetEventFallbackRecord**>(record().children.data)[index];
        std::memset(&child->geometry.y.constant,0,0x1c);
        child=reinterpret_cast<gui::WidgetEventFallbackRecord**>(record().children.data)[index];
        child->geometry.y.constant=math::Store(y);
        child=reinterpret_cast<gui::WidgetEventFallbackRecord**>(record().children.data)[index++];
        y=math::AddMemory(y,child->geometry.rectangle.height);
    }
    ComputeBounds();
}
void GameGuiNodeList::AddChildAt(gui::GuiNode* child,std::int32_t position) {
    auto& raw=child->record();child->unlink();auto& list=record().children;auto* pointer=&raw;
    lrc_score_host::insertArray(reinterpret_cast<void**>(&list.data),&list.capacity,&list.count,
        GameFoundationBridge::Required().NativeAllocatorForBackend(*record().childAllocator),position-1,1,4,&pointer,8);
    raw.parent=&record();gui::PropagateWidgetValue(reinterpret_cast<gui::WidgetHierarchyRecord&>(raw),
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(record().metrics)),context().hierarchy);
    storage_->self.Emit(raw,storage_->self.host.classes.coordinate,0,false);
}
namespace {
using Access=dagor::script::PropertyAccess;
using Cache=dagor::script::PropertyCache;
using Type=dagor::script::PropertyType;
class DistanceAccess final : public foundation::DObject,public Access {
public:
    DistanceAccess(gui::GuiNode& node,gui::WidgetGeometryExpression& value):DObject(node.context().descriptors),value_(value) {}
    const char* ClassName() const override{return "PropertiesAccess";}
    int count() const override{return 7;}
    Type type(int i) const override{return i>=0&&i<7?Type::Real:Type::Missing;}
    const char* name(int i) const override{return i>=0&&i<7?gui::GuiDistanceFields[i].name:nullptr;}
    float getReal(int i) const override{return i>=0&&i<7?value_.*gui::GuiDistanceFields[i].member:0.f;}
    bool setReal(int i,float value) override {if(i<0||i>=7)return false;value_.*gui::GuiDistanceFields[i].member=value;return true;}
private:gui::WidgetGeometryExpression& value_;
};
class ControlAccess final : public foundation::DObject,public Access {
public:
    explicit ControlAccess(gui::GuiNode& node):DObject(node.context().descriptors),node_(node) {
        auto inherited=gui::createGuiNodePropertyDescriptor(node);base_.reset(inherited.access,inherited.owner);
    }
    const char* ClassName() const override{return "PropertiesAccess";}
    int count() const override{return dynamic_cast<GameGuiSlider*>(&node_)?19:10;}
    Type type(int i) const override {
        if(dynamic_cast<GameGuiSlider*>(&node_)) {
            if(i>=8&&i<=15)return Type::Real;if(i==16||i==17)return Type::Boolean;if(i==18)return Type::Object;
        } else if(i==8||i==9)return Type::Object;
        return base_.get()->type(i);
    }
    const char* name(int i) const override {
        static const char* slider[]{"min","max","pos","pageSize","wheelScrollSize","unit","delayTime","stepScroll","horizontal","vertical","minKnobSize"};
        if(dynamic_cast<GameGuiSlider*>(&node_)&&i>=8&&i<=18)return slider[i-8];
        if(dynamic_cast<GameGuiNodeList*>(&node_)){if(i==8)return "itemSpacing";if(i==9)return "borderSize";}
        return base_.get()->name(i);
    }
    bool getBoolean(int i) const override {
        if(auto* slider=dynamic_cast<GameGuiSlider*>(&node_)) {
            if(i==16)return slider->sliderRecord().horizontal!=0;if(i==17)return slider->sliderRecord().horizontal==0;
        }
        return base_.get()->getBoolean(i);
    }
    bool setBoolean(int i,bool value) override {
        if(auto* slider=dynamic_cast<GameGuiSlider*>(&node_)) {
            if(i==16||i==17){slider->sliderRecord().horizontal=(i==16?value:!value)?1:0;return true;}
        }
        return base_.get()->setBoolean(i,value);
    }
    float getReal(int i) const override {
        auto* slider=dynamic_cast<GameGuiSlider*>(&node_);if(!slider)return 0;
        auto& r=slider->sliderRecord();switch(i) {
            case 8:return r.minimum;case 9:return r.maximum;case 10:return r.value;case 11:return r.page;
            case 12:return r.repeatSpeed;case 13:return r.range;case 14:return r.firstRepeatDelay;case 15:return r.repeatDelay;
            default:return 0;
        }
    }
    bool setReal(int i,float value) override {
        auto* slider=dynamic_cast<GameGuiSlider*>(&node_);if(!slider)return false;auto& r=slider->sliderRecord();
        switch(i) {
            case 8:slider->SetMinimum(value);break;case 9:slider->SetMaximum(value);break;
            case 10:slider->NotifyValue(value,&GameGuiControlNodeServices::Required().state.changed);break;
            case 11:slider->SetPage(value);break;case 12:r.repeatSpeed=value;break;
            case 13:slider->SetStep(value);break;case 14:r.firstRepeatDelay=value;break;case 15:r.repeatDelay=value;break;
            default:return false;
        }
        return true;
    }
    const char* getString(int i) const override{return base_.get()->getString(i);}
    bool setString(int i,const char* text) override{return base_.get()->setString(i,text);}
    Access* getObject(int i) const override {
        gui::WidgetGeometryExpression* value=nullptr;Cache* cache=nullptr;
        if(auto* slider=dynamic_cast<GameGuiSlider*>(&node_)) {
            if(i==18){value=&slider->sliderRecord().minimumKnobSize;cache=&first_;}
        } else if(auto* list=dynamic_cast<GameGuiNodeList*>(&node_)) {
            if(i==8){value=&list->listRecord().spacing;cache=&first_;}
            if(i==9){value=&list->listRecord().border;cache=&second_;}
        }
        if(!value)return base_.get()->getObject(i);
        if(!cache->get()){auto* descriptor=new DistanceAccess(node_,*value);cache->reset(descriptor,descriptor);}
        return cache->get();
    }
    void pushObjectLua(lua_State* lua) override{PushGameGuiNodeLua(lua,&node_);}
private:
    gui::GuiNode& node_;Cache base_;mutable Cache first_,second_;
};
void* registeredFamilyStorage(lua_State* lua,int index,const char* expected,bool required) {
    if(lua_isnil(lua,index))return nullptr;
    void* result=nullptr;
    if(lua_type(lua,index)==LUA_TUSERDATA&&lua_getmetatable(lua,index)) {
        lua_pushliteral(lua,"__name");lua_rawget(lua,-2);
        const std::string actual=lua_type(lua,-1)==LUA_TSTRING?lua_tostring(lua,-1):"";lua_pop(lua,1);
        luaL_getmetatable(lua,actual.c_str());const bool registered=lua_rawequal(lua,-1,-2)!=0;lua_pop(lua,2);
        std::string current=actual;std::vector<std::string> visited;
        while(registered&&!current.empty()) {
            if(std::find(visited.begin(),visited.end(),current)!=visited.end())break;
            visited.push_back(current);luaL_getmetatable(lua,current.c_str());
            if(!lua_istable(lua,-1)){lua_pop(lua,1);break;}
            if(current==expected){lua_pop(lua,1);result=luaL_checkudata(lua,index,actual.c_str());break;}
            lua_pushliteral(lua,"__parent");lua_rawget(lua,-2);
            current=lua_type(lua,-1)==LUA_TSTRING?lua_tostring(lua,-1):"";lua_pop(lua,2);
        }
    }
    //The existing Engine NodeUserdata is pointer + shared_ptr<LuaHandle>.
    //Lua5.0 lua_strlen(userdata) is always zero, not its allocation size.
    //Accept only a wrapper tagged by one of the two actual constructors,
    //beside the registered class ancestry checked above.
    if(result&&gui::GuiNodeLuaWrapper(lua,index)==gui::GuiNodeLuaWrapperKind::Unknown)result=nullptr;
    if(!result&&required)luaL_typerror(lua,index,expected);return result;
}
void* familyStorage(lua_State* lua,int index,const char* expected) {
    return registeredFamilyStorage(lua,index,expected,true);
}
void removeWrapperSlot(gui::GuiNode& node,void* storage) {
    auto& slots=node.handle()->wrapperSlots;
    auto* slot=static_cast<gui::WidgetEventFallbackRecord**>(storage);
    slots.erase(std::remove(slots.begin(),slots.end(),slot),slots.end());
}
int garbageCollectNode(lua_State* lua) {
    auto* storage=familyStorage(lua,1,"GuiNode");if(!storage)return 0;
    if(gui::GuiNodeLuaWrapper(lua,1)==gui::GuiNodeLuaWrapperKind::HostHandle) {
        //Old constructors for the other proven families retain their original
        //Engine GC. Its exact payload tail is never interpreted here.
        const auto original=lua_tocfunction(lua,lua_upvalueindex(1));
        if(!original||original==garbageCollectNode)return luaL_error(lua,"unsupported GuiNode host wrapper GC");
        return original(lua);
    }
    gui::WidgetEventFallbackRecord* record=nullptr;std::memcpy(&record,storage,4);
    if(!record){gui::ForgetGuiNodeLuaWrapper(lua,1);return 0;}
    auto& node=ResolveGameGuiNode(gui::guiNodeLuaContext(lua),*record);
    removeWrapperSlot(node,storage);std::memset(storage,0,4);
    gui::ForgetGuiNodeLuaWrapper(lua,1);
    return 0; //slot lifetime only; explicit delete owns native destruction
}
void installNodeGarbageCollector(lua_State* lua,int meta) {
    lua_pushliteral(lua,"__gc");lua_rawget(lua,meta);
    if(lua_tocfunction(lua,-1)==garbageCollectNode){lua_pop(lua,1);return;}
    if(!lua_isnil(lua,-1)&&!lua_iscfunction(lua,-1)) {
        lua_pop(lua,1);throw std::logic_error("GuiNode wrapper has no proven host GC");
    }
    lua_pushcclosure(lua,garbageCollectNode,1);
    lua_pushliteral(lua,"__gc");lua_insert(lua,-2);lua_rawset(lua,meta);
}
gui::GuiNode& self(lua_State* lua) {
    auto* result=ReadGameGuiNodeLua(lua,1);
    if(!result){luaL_error(lua,"null GuiNode");throw std::logic_error("Lua error returned");}
    lua_remove(lua,1);return *result;
}
GameGuiSlider& sliderSelf(lua_State* lua) {
    auto* result=dynamic_cast<GameGuiSlider*>(&self(lua));
    if(!result){luaL_error(lua,"GuiSlider receiver required");throw std::logic_error("Lua error returned");}return *result;
}
GameGuiNodeList& listSelf(lua_State* lua) {
    auto* result=dynamic_cast<GameGuiNodeList*>(&self(lua));
    if(!result){luaL_error(lua,"GuiNodeList receiver required");throw std::logic_error("Lua error returned");}return *result;
}
template<int kind> int newNode(lua_State* lua) {
    lua_remove(lua,1);auto& services=GameGuiControlNodeServices::Required();
    if constexpr(kind==0)PushGameGuiNodeLua(lua,new gui::GuiNode(services.nodes),true);
    else if constexpr(kind==1) {
        auto* node=CreateGameGuiSlider();PushGameGuiNodeLua(lua,node,true);
    } else {
        auto* node=CreateGameGuiNodeList();PushGameGuiNodeLua(lua,node,true);
    }
    return 1;
}
int indexNode(lua_State* lua){auto& node=self(lua);return dagor::script::LuaObjectBinding(node.ClassName(),false).dispatch(lua,node.properties(),&node.context().codec,false);}
int writeNode(lua_State* lua){auto& node=self(lua);return dagor::script::LuaObjectBinding(node.ClassName(),false).dispatch(lua,node.properties(),&node.context().codec,true);}
int equalNode(lua_State* lua){lua_pushboolean(lua,ReadGameGuiNodeLua(lua,1)==ReadGameGuiNodeLua(lua,2));return 1;}
int tostringNode(lua_State* lua) {
    auto* node=ReadGameGuiNodeLua(lua,1);
    GameLuaString result;
    {
        GameLuaString type(lua_tostring(lua,lua_upvalueindex(1)));result.Assign(nullptr);
        if(type.value.characters&&type.value.count>0) {
            const auto typeWord=static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(type.CStr()));
            if(node) {
                const char* name=node->context().destruction.objectNames->Name(
                    static_cast<std::int32_t>(node->record().opaque190));
                const std::int32_t arguments[]{typeWord,
                    static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(&node->record())),
                    static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(name))};
                lrc_score_host::formatString(&result.value,0x200,"<%s (%X) '%s'>",arguments);
            } else {
                const std::int32_t arguments[]{typeWord};
                lrc_score_host::formatString(&result.value,0x100,"<%s (NULL)>",arguments);
            }
        }
    }
    lua_pushstring(lua,result.CStr());
    return 1;
}
int deleteNode(lua_State* lua) {
    auto* storage=familyStorage(lua,1,"GuiNode");auto* node=ReadGameGuiNodeLua(lua,1);
    if(storage) {
        if(node)removeWrapperSlot(*node,storage);
        std::memset(storage,0,4); //0080f3f4 clears the word before destructor
    }
    lua_remove(lua,1);if(node)DeleteGameGuiNode(&node->record(),1);return 0;
}
int initNode(lua_State* lua){self(lua).initControlHandlers();return 0;}
int addChild(lua_State* lua){auto& parent=self(lua);parent.addChild(ReadGameGuiNodeLua(lua,1));return 0;}
int unlinkNode(lua_State* lua){self(lua).unlink();return 0;}
int moveNode(lua_State* lua){auto& node=self(lua);if(auto* p=node.record().parent)ResolveGameGuiNode(node.context(),*p).addChild(&node);return 0;}
template<bool hide> int visibleNode(lua_State* lua) {
    auto& node=self(lua);const auto value=lua_gettop(lua)==0?true:lua_toboolean(lua,1)!=0;
    GameGuiControlNodeServices::Required().SetVisible(node,hide?!value:value);return 0;
}
int isVisible(lua_State* lua){lua_pushboolean(lua,(self(lua).record().flagsF8&1u)==0);return 1;}
int uidNode(lua_State* lua){lua_pushnumber(lua,static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&self(lua).record())));return 1;}
int recalcNode(lua_State* lua){auto& node=self(lua);GameGuiControlNodeServices::Required().Emit(node.record(),node.context().hierarchy.coordinateClass,0,false);return 0;}
int screenNode(lua_State* lua){auto& node=self(lua);node.overrideScreen(TruncateToInt(lua_tonumber(lua,-2)),TruncateToInt(lua_tonumber(lua,-1)));return 0;}
template<bool front> int getVisual(lua_State* lua){auto& node=self(lua);gui::pushGuiVisualLua(lua,static_cast<gui::GuiVisual*>(front?node.record().secondVisual:node.record().firstVisual));return 1;}
template<bool front> int setVisual(lua_State* lua){auto& node=self(lua);auto* visual=gui::readGuiVisualLua(lua,1);if constexpr(front)node.setFrontVisual(visual);else node.setBackVisual(visual);return 0;}
template<bool hit> int configureNode(lua_State* lua) {
    auto& node=self(lua);auto* context=node.context().hooks;
    if(!context)throw std::logic_error("GUI hook factory tables are not composed");
    return hit?gui::ConfigureWidgetLuaHitTester(node.record(),lua,*context):gui::ConfigureWidgetLuaDrawDelegate(node.record(),lua,*context);
}
template<int kind> int listenNode(lua_State* lua) {
    auto& node=self(lua);auto* runtime=node.context().handlers;
    if(!runtime)throw std::logic_error("GUI script handler runtime is not composed");
    if constexpr(kind==0)return events::AppendEventHandlerLua(hub(node.record()),lua,*runtime);
    else if constexpr(kind==1)return events::PrependEventHandlerLua(hub(node.record()),lua,*runtime);
    else return events::RemoveEventHandlerLua(hub(node.record()),lua,*runtime);
}
template<bool vertical> int evaluateNode(lua_State* lua) {
    auto& node=self(lua);(void)gui::readGuiDistanceLua(lua,1);gui::WidgetLuaDistanceContext c{node.context().strings};
    return vertical?gui::EvaluateWidgetLuaVertical(node.record(),lua,c):gui::EvaluateWidgetLuaHorizontal(node.record(),lua,c);
}
struct NameArgument {
    foundation::GlobalNameMap*& names;std::int32_t id=-1;
    NameArgument(lua_State* lua,foundation::GlobalNameMap*& names):names(names) {
        if(lua_type(lua,1)==LUA_TSTRING)id=names->Acquire(lua_tostring(lua,1));
        else if(lua_type(lua,1)==LUA_TNUMBER){const auto candidate=TruncateToInt(lua_tonumber(lua,1));if(names->ReferenceCount(candidate)>0){id=candidate;names->AddRef(id);}}
    }
    ~NameArgument() noexcept(false){if(id!=-1)names->Release(id);}
};
template<bool visual,bool required> int findNode(lua_State* lua) {
    auto& node=self(lua);NameArgument name(lua,node.context().destruction.objectNames);
    if constexpr(visual) {
        auto* found=node.findVisual(name.id);
        if(!found&&required)return luaL_error(lua,"Can't find GuiVisual '%s' in sub-tree of '%s'",name.names->Name(name.id),name.names->Name(static_cast<std::int32_t>(node.record().opaque190)));
        gui::pushGuiVisualLua(lua,found);
    } else {
        auto* found=gui::FindNamedWidget(node.record(),name.id,node.context().lookup);
        if(!found&&required)return luaL_error(lua,"Can't find GuiNode '%s' in sub-tree of '%s'",name.names->Name(name.id),name.names->Name(static_cast<std::int32_t>(node.record().opaque190)));
        PushGameGuiNodeLua(lua,found?&ResolveGameGuiNode(node.context(),*found):nullptr);
    }
    return 1;
}
std::int32_t modalForward(void* p,events::EventRecord& e,events::EventHubStorage&) {
    auto& node=*static_cast<gui::GuiNode*>(p);if(!node.context().input)throw std::logic_error("GUI modal input is not composed");
    return gui::ForwardWidgetInput(reinterpret_cast<gui::WidgetVisibilityRecord&>(node.record()),e,*node.context().input);
}
int modalNode(lua_State* lua) {
    auto& node=self(lua);const bool enable=lua_gettop(lua)==0||lua_toboolean(lua,1)!=0;
    auto& before=hub(node.record()).before;events::RemoveEventHandler(before,&node,modalForward);
    if(enable)events::PrependEventHandler(before,&node,modalForward,8);return 0;
}
int handleNode(lua_State* lua){auto& node=self(lua);auto* e=gui::readGuiEventLua(lua,1);if(!e)return luaL_error(lua,"GuiNode handleEvent requires a live Event");lua_pushnumber(lua,DispatchGameGuiNode(node.record(),*e));return 1;}
int sliderSetValue(lua_State* lua){auto& node=sliderSelf(lua);node.NotifyValue(static_cast<float>(lua_tonumber(lua,1)),&GameGuiControlNodeServices::Required().state.changed);return 0;}
int sliderGetValue(lua_State* lua){lua_pushnumber(lua,sliderSelf(lua).sliderRecord().value);return 1;}
int initScrollParams(lua_State* lua){listSelf(lua).ComputeBounds();return 0;} //0060cd7c
template<bool horizontal,int operation> int scrollGet(lua_State* lua) {
    auto& node=listSelf(lua);auto& r=node.listRecord();
    //0060b218/238/258/278 return stored limits, without lazy initialization.
    if constexpr(operation==0)if(!r.boundsCurrent)node.ComputeBounds();
    const auto value=operation==0?(horizontal?r.offsetX:r.offsetY):operation<0?(horizontal?r.minimumX:r.minimumY):(horizontal?r.maximumX:r.maximumY);
    lua_pushnumber(lua,value);return 1;
}
template<bool horizontal> int scrollSet(lua_State* lua){auto& node=listSelf(lua);node.SetScroll(horizontal,static_cast<float>(lua_tonumber(lua,1)));return 0;}
template<bool horizontal,int direction> int scrollBy(lua_State* lua) {
    auto& node=listSelf(lua);const auto value=static_cast<float>(lua_tonumber(lua,1));
    const auto current=math::Load(node.Scroll(horizontal));
    if constexpr(direction>0)node.SetScroll(horizontal,math::Store(math::AddMemory(current,value)));
    else node.SetScroll(horizontal,math::Store(math::Subtract(current,math::Load(value))));
    return 0;
}
template<bool horizontal,bool maximum> int scrollEnd(lua_State* lua) {
    auto& node=listSelf(lua);auto& r=node.listRecord();if(!r.boundsCurrent)node.ComputeBounds();
    node.SetScroll(horizontal,horizontal?(maximum?r.maximumX:r.minimumX):(maximum?r.maximumY:r.minimumY));return 0;
}
int arrange(lua_State* lua){listSelf(lua).ArrangeVertically();return 0;}
int addChildAt(lua_State* lua){auto& node=listSelf(lua);auto* child=ReadGameGuiNodeLua(lua,1);if(child)node.AddChildAt(child,TruncateToInt(lua_tonumber(lua,2)));return 0;}
int childCount(lua_State* lua){lua_pushnumber(lua,listSelf(lua).record().children.count);return 1;}
int getChild(lua_State* lua) {
    auto& node = listSelf(lua);
    const int number = TruncateToInt(lua_tonumber(lua, 1));
    const auto& table = node.record().children;
    if (number < 1 || number > table.count) {
        lua_pushnil(lua);
        return 1;
    }
    auto* record = reinterpret_cast<gui::WidgetEventFallbackRecord**>(table.data)[number - 1];
    PushGameGuiNodeLua(lua,&ResolveGameGuiNode(node.context(),*record));return 1;
}
int childIndex(lua_State* lua) {
    auto& node=listSelf(lua);auto* child=ReadGameGuiNodeLua(lua,1);if(!child)return 0;auto& table=node.record().children;
    std::int32_t index=0;for(;index<table.count;++index)if(reinterpret_cast<gui::WidgetEventFallbackRecord**>(table.data)[index]==(child?&child->record():nullptr))break;
    lua_pushnumber(lua,index<table.count?index+1:0);return 1;
}
void field(lua_State* lua,int table,const char* name,lua_CFunction callback){lua_pushstring(lua,name);lua_pushcfunction(lua,callback);lua_rawset(lua,table);}
void tostringField(lua_State* lua,int table,const char* name) {
    lua_pushliteral(lua,"__tostring");lua_pushstring(lua,name);
    lua_pushcclosure(lua,tostringNode,1);lua_rawset(lua,table);
}
void copyTable(lua_State* lua,int source,int destination) {
    lua_pushnil(lua);while(lua_next(lua,source)){lua_pushvalue(lua,-2);lua_pushvalue(lua,-2);lua_rawset(lua,destination);lua_pop(lua,1);}
}
const luaL_reg commonMethods[]{
    {"delete",deleteNode},{"initControlHandlers",initNode},{"evalX",evaluateNode<false>},{"evalY",evaluateNode<true>},
    {"getBackVisual",getVisual<false>},{"getFrontVisual",getVisual<true>},{"setBackVisual",setVisual<false>},{"setFrontVisual",setVisual<true>},
    {"setRenderer",configureNode<false>},{"setHittester",configureNode<true>},{"recalcRect",recalcNode},{"unlink",unlinkNode},{"addChild",addChild},{"moveToFront",moveNode},
    {"show",visibleNode<false>},{"hide",visibleNode<true>},{"findNode",findNode<false,false>},{"getNode",findNode<false,true>},
    {"findVisual",findNode<true,false>},{"getVisual",findNode<true,true>},{"makeModal",modalNode},{"getUID",uidNode},{"overrideScreen",screenNode},{"isVisible",isVisible},
    {"addHandler",listenNode<0>},{"addHandlerFirst",listenNode<0>},{"addHandlerLast",listenNode<1>},{"removeHandler",listenNode<2>},{"handleEvent",handleNode},{nullptr,nullptr}};
const luaL_reg listMethods[]{
    {"initScrollParams",initScrollParams},{"getMaxVertScroll",scrollGet<false,1>},{"getMinVertScroll",scrollGet<false,-1>},
    {"getMaxHorScroll",scrollGet<true,1>},{"getMinHorScroll",scrollGet<true,-1>},{"getVertScroll",scrollGet<false,0>},{"setVertScroll",scrollSet<false>},
    {"getHorScroll",scrollGet<true,0>},{"setHorScroll",scrollSet<true>},{"vertScrollUp",scrollBy<false,1>},{"vertScrollDown",scrollBy<false,-1>},
    {"horScrollLeft",scrollBy<true,1>},{"horScrollRight",scrollBy<true,-1>},{"vertScrollTop",scrollEnd<false,false>},{"vertScrollBottom",scrollEnd<false,true>},
    //Both original descriptor entries point to0060b59c, which calls firstX.
    {"horScrollRightEnd",scrollEnd<true,false>},{"horScrollLeftEnd",scrollEnd<true,false>},{"arrangeVertically",arrange},{"addChildAtPos",addChildAt},
    {"getChild",getChild},{"getChildIndex",childIndex},{"getNumChildren",childCount},{nullptr,nullptr}};
}
dagor::script::PropertyAccess& GameGuiSlider::properties() {
    auto& cache=propertyCache();if(!cache.get()){auto* access=new ControlAccess(*this);cache.reset(access,access);}return *cache.get();
}
dagor::script::PropertyAccess& GameGuiNodeList::properties() {
    auto& cache=propertyCache();if(!cache.get()){auto* access=new ControlAccess(*this);cache.reset(access,access);}return *cache.get();
}
gui::GuiNode* ReadGameGuiNodeLua(lua_State* lua,int index) {
    auto* storage=familyStorage(lua,index,"GuiNode");gui::WidgetEventFallbackRecord* record=nullptr;
    if(storage)std::memcpy(&record,storage,4);
    return record?&ResolveGameGuiNode(gui::guiNodeLuaContext(lua),*record):nullptr;
}
void PushGameGuiNodeLua(lua_State* lua,gui::GuiNode* node,bool owned) {
    if(!node){lua_pushnil(lua);return;}
    //Resolve the same complete owner before publishing any pointer word.
    auto& context=gui::guiNodeLuaContext(lua);
    if(&ResolveGameGuiNode(context,node->record())!=node)
        throw std::logic_error("GuiNode Lua wrapper owner does not match the bound context");
    auto* storage=lua_newuserdata(lua,sizeof(NativeGameGuiNodeLuaWord));
    auto* record=&node->record();std::memcpy(storage,&record,4);
    node->handle()->wrapperSlots.push_back(static_cast<gui::WidgetEventFallbackRecord**>(storage));
    luaL_getmetatable(lua,node->ClassName());
    if(!lua_istable(lua,-1))return static_cast<void>(luaL_error(lua,"GuiNode class must be registered before wrapping"));
    installNodeGarbageCollector(lua,lua_gettop(lua));lua_setmetatable(lua,-2);
    gui::MarkGuiNodeLuaWrapper(lua,-1,gui::GuiNodeLuaWrapperKind::NativeRecord);
    node->setLuaWrapperOwned(owned);
}
struct GameGuiControlNodeServices::LuaBindings {
    GameGuiControlNodeServices& owner;
    lua_State* state;
    gui::GuiEventLuaContext& eventContext;
    events::HandlerQueryBindings queries;
    events::EventCallback forward;
    events::EventHandlerLuaBinding from;
    gui::GuiDerivedEventHandlerLuaBindings bridge;
    const gui::GuiDerivedEventHandlerLuaBindings* boundBridge;
    LuaBindings(GameGuiControlNodeServices& o,lua_State* s,gui::GuiEventLuaContext& e):owner(o),state(s),eventContext(e),
        queries(o.nodes.handlers->queries),forward(o.nodes.handlers->forwardHandlerEvent),from(e.handlers),
        bridge(o.nodes.handlerBridge),boundBridge(o.nodes.handlerContext->guiNode) {}
    static void PushEvent(void*,lua_State* lua,events::EventRecord& event){gui::pushGuiEventLua(lua,&event);}
    static void PushSender(void* p,lua_State* lua,events::EventHandlerNodeRecord& raw) {
        auto& self=*static_cast<LuaBindings*>(p);
        if(family(raw.virtualTable))PushGameGuiNodeLua(lua,&self.owner.Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(raw)));
        else gui::pushGuiEventHandlerLua(lua,&raw);
    }
    static void PushFrom(void* p,lua_State* lua,void* raw) {
        if(!raw){lua_pushnil(lua);return;}
        PushSender(p,lua,*static_cast<events::EventHandlerNodeRecord*>(raw));
    }
    static void Report(void* p,lua_State* lua) {
        auto& h=*static_cast<LuaBindings*>(p)->owner.nodes.handlerContext;
        if(h.reportException)h.reportException(h.exceptionContext,lua);
    }
    static std::int32_t Forward(void* raw,events::EventRecord& event,events::EventHubStorage& sender) {
        auto& self=*GameGuiControlNodeServices::Required().lua_;
        auto& script=*static_cast<events::ScriptEventHandlerRecord*>(raw);
        if(script.virtualTable!=0x00a1f080)throw std::logic_error("GUI Lua callback requires actual ScriptEventHandler");
        return events::CallScriptEventHandler(script,event,reinterpret_cast<events::EventHandlerNodeRecord&>(sender),
            {&self,PushEvent,PushSender,Report});
    }
    static bool QueryClass(void* p,events::EventHandlerNodeRecord& raw,std::int32_t consumed) {
        auto& self=*static_cast<LuaBindings*>(p);
        if(family(raw.virtualTable))return self.owner.Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(raw)).isHandlerClass(consumed);
        return self.queries.isClass(self.queries.context,raw,consumed);
    }
    static bool QueryMatches(void* p,events::EventHandlerNodeRecord& raw,const events::ScriptHandlerKey& key) {
        auto& self=*static_cast<LuaBindings*>(p);
        if(family(raw.virtualTable)){(void)self.owner.Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(raw));return false;} //0048fda8 RET4
        return self.queries.matches(self.queries.context,raw,key);
    }
    ~LuaBindings() {
        auto& h=*owner.nodes.handlers;
        if(h.queries.context==this){h.queries=queries;h.forwardHandlerEvent=forward;}
        if(eventContext.handlers.context==this)eventContext.handlers=from;
        owner.nodes.handlerBridge=bridge;owner.nodes.handlerContext->guiNode=boundBridge;
    }
};
GameGuiControlNodeServices::GameGuiControlNodeServices(GameGuiControlNodeState state,gui::GuiNodeLuaContext& nodes,
    gui::WidgetEventFallbackContext& host,input::InputEventTypes& classes) noexcept
    :state(state),nodes(nodes),host(host),inputClasses(classes),
     fallback_{host.names,host.classes,host.focus,host.capture,this,routeCallback,nodeCallback,
        updateCallback,drawCallback,delegateCallback,hitCallback} {}
GameGuiControlNodeServices::~GameGuiControlNodeServices(){Deactivate();}
void GameGuiControlNodeServices::Deactivate() noexcept {
    luaStates_.clear();lua_.reset();dispatch_.reset();if(activeNodes==this)activeNodes=nullptr;
}
void GameGuiControlNodeServices::DetachLuaEventEndpoints(lua_State* oldState) noexcept {
    //oldState may already have been closed. Never access its Lua registry here.
    luaStates_.erase(oldState);
    if(luaStates_.empty())lua_.reset();
}
void GameGuiControlNodeServices::BindLuaEventEndpoints(lua_State* lua,gui::GuiEventLuaContext& e) {
    //The HUD and race dialog use separate Lua states simultaneously. The
    //canonical widget/event providers are shared; each VM keeps its registry.
    if(lua_) {
        if(&lua_->eventContext!=&e)throw std::logic_error("GUI Lua states need the same event owner");
    }
    if(!nodes.handlers||!nodes.handlerContext||&nodes.handlerContext->hubLua!=nodes.handlers||
       &nodes.handlers->handlerClasses!=nodes.handlerNames||
       !nodes.handlers->queries.isClass||!nodes.handlers->queries.matches)
        throw std::invalid_argument("GUI control Lua needs the same live handler context/name map");
    if(!lua_)lua_=std::make_unique<LuaBindings>(*this,lua,e);
    //Binding the Engine contexts above resets their generic dispatch hooks.
    //Reinstall the canonical native-record bridge for every attached VM.
    nodes.handlers->queries={lua_.get(),LuaBindings::QueryClass,LuaBindings::QueryMatches};
    nodes.handlers->forwardHandlerEvent=LuaBindings::Forward;e.handlers={lua_.get(),LuaBindings::PushFrom};
    nodes.handlerBridge={this,
        [](void* p,lua_State* lua,events::EventHandlerNodeRecord& r){PushGameGuiNodeLua(lua,&static_cast<GameGuiControlNodeServices*>(p)->Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r)));},
        [](void* p,events::EventHandlerNodeRecord& r){return static_cast<GameGuiControlNodeServices*>(p)->Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r)).ClassName();},
        [](void* p,events::EventHandlerNodeRecord& r){return static_cast<GameGuiControlNodeServices*>(p)->Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r)).acquireHandlerClass();},
        [](void* p,events::EventHandlerNodeRecord& r,std::int32_t id){return static_cast<GameGuiControlNodeServices*>(p)->Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r)).isHandlerClass(id);},
        [](void* p,events::EventHandlerNodeRecord& r,events::EventRecord* e,events::EventHandlerNodeRecord* sender){
            if(!e)throw std::invalid_argument("null GUI control event");return static_cast<GameGuiControlNodeServices*>(p)->Dispatch(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r),*e,sender);}};
    gui::bindGuiNodeEventHandlerLuaBridge(lua,nodes.handlerBridge);
    luaStates_.insert(lua);
}
namespace {
template<int operation> int handlerFamilyMethod(lua_State* lua) {
    //Only the registered GuiNode ancestry and its canonical live owner may
    //take the LRC path. Standalone Node/Hub retain their original C callback.
    if(!registeredFamilyStorage(lua,1,"GuiNode",false)) {
        const auto original=lua_tocfunction(lua,lua_upvalueindex(1));
        if(!original)return luaL_error(lua,"handler class has no original callback");
        return original(lua); //same receiver/arguments/stack; no Lua call frame
    }
    if constexpr(operation==0)return handleNode(lua);
    else if constexpr(operation==1)return listenNode<0>(lua);
    else if constexpr(operation==2)return listenNode<1>(lua);
    else return listenNode<2>(lua);
}
template<int operation> void patchHandlerMethod(lua_State* lua,int methods,const char* name) {
    lua_pushstring(lua,name);lua_rawget(lua,methods);
    if(!lua_iscfunction(lua,-1)) {
        lua_pop(lua,1);throw std::logic_error("handler class is missing its original C callback");
    }
    lua_pushcclosure(lua,handlerFamilyMethod<operation>,1);
    lua_pushstring(lua,name);lua_insert(lua,-2);lua_rawset(lua,methods);
}
void patchHandlerClass(lua_State* lua,const char* name,bool hubClass) {
    lua_getglobal(lua,name);
    if(!lua_istable(lua,-1)){lua_pop(lua,1);throw std::logic_error("handler class must be registered before its LRC patch");}
    const auto methods=lua_gettop(lua);patchHandlerMethod<0>(lua,methods,"handleEvent");
    if(hubClass) {
        patchHandlerMethod<1>(lua,methods,"addHandler");patchHandlerMethod<1>(lua,methods,"addHandlerFirst");
        patchHandlerMethod<2>(lua,methods,"addHandlerLast");patchHandlerMethod<3>(lua,methods,"removeHandler");
    }
    lua_pop(lua,1);
}
void patchClass(lua_State* lua,const char* name) {
    lua_getglobal(lua,name);if(!lua_istable(lua,-1)){lua_pop(lua,1);return;}
    const auto methods=lua_gettop(lua);
    for(auto* e=commonMethods;e->name;++e)field(lua,methods,e->name,e->func);
    if(!std::strcmp(name,"GuiNode"))field(lua,methods,"new",newNode<0>);
    luaL_getmetatable(lua,name);if(!lua_istable(lua,-1)){lua_pop(lua,2);throw std::logic_error("GUI class has no registered metatable");}
    const auto meta=lua_gettop(lua);
    field(lua,meta,"__index",indexNode);field(lua,meta,"__newindex",writeNode);
    field(lua,meta,"__eq",equalNode);tostringField(lua,meta,name);
    installNodeGarbageCollector(lua,meta);
    if(!std::strcmp(name,"GuiNode")){lua_getmetatable(lua,methods);field(lua,lua_gettop(lua),"__call",newNode<0>);lua_pop(lua,1);}
    lua_pop(lua,2);
}
template<bool list> void registerControl(lua_State* lua) {
    const auto* name=list?"GuiNodeList":"GuiSlider";
    lua_getglobal(lua,"GuiNode");if(!lua_istable(lua,-1)){lua_pop(lua,1);throw std::logic_error("GuiNode must be registered before its controls");}
    const auto base=lua_gettop(lua);
    lua_getglobal(lua,name);if(!lua_istable(lua,-1)){lua_pop(lua,1);lua_newtable(lua);}
    const auto methods=lua_gettop(lua);copyTable(lua,base,methods);lua_pushvalue(lua,methods);lua_setglobal(lua,name);
    field(lua,methods,"new",newNode<list?2:1>);
    if constexpr(list)for(auto* e=listMethods;e->name;++e)field(lua,methods,e->name,e->func);
    //0086cc3c adds no Slider-specific method descriptor: value is accessed
    //through native PropertiesAccess. NodeList has the22entries0092b440.
    luaL_getmetatable(lua,"GuiNode");const auto baseMeta=lua_gettop(lua);
    luaL_newmetatable(lua,name);const auto meta=lua_gettop(lua);copyTable(lua,baseMeta,meta);
    lua_pushliteral(lua,"__name");lua_pushstring(lua,name);lua_rawset(lua,meta);
    lua_pushliteral(lua,"__parent");lua_pushliteral(lua,"GuiNode");lua_rawset(lua,meta);
    lua_pushliteral(lua,"__metatable");lua_pushvalue(lua,methods);lua_rawset(lua,meta);
    field(lua,meta,"__index",indexNode);field(lua,meta,"__newindex",writeNode);
    field(lua,meta,"__eq",equalNode);tostringField(lua,meta,name);
    //The inherited LRC GC distinguishes the four-byte wrapper from the exact
    //legacy Engine payload; it does not read a shared_ptr tail in a control.
    installNodeGarbageCollector(lua,meta);
    lua_newtable(lua);field(lua,lua_gettop(lua),"__call",newNode<list?2:1>);lua_setmetatable(lua,methods);
    lua_pop(lua,4);
}
int newVisualListExt(lua_State* lua) {
    lua_remove(lua,1);
    auto* node=new GameGuiVisualListExt(GameGuiControlNodeServices::Required(),gui::guiVisualListLuaContext(lua),gui::guiButtonLuaContext(lua));
    PushGameGuiNodeLua(lua,node,true);return 1;
}
GameGuiVisualListExt& visualListExtSelf(lua_State* lua) {
    auto* result=dynamic_cast<GameGuiVisualListExt*>(&self(lua));
    if(!result){luaL_error(lua,"GuiVisualListExt receiver required");throw std::logic_error("Lua error returned");}return *result;
}
int visualListExtDelegate(lua_State* lua) {
    auto* node=dynamic_cast<GameGuiVisualListExt*>(ReadGameGuiNodeLua(lua,1));
    if(!node)return luaL_error(lua,"GuiVisualListExt receiver required");
    //005F8514..005FC404 delegate to the actual child, preserving the same
    //argument conversions, ownership, selection and notifications as its API.
    lua_getglobal(lua,"GuiVisualList");lua_pushvalue(lua,lua_upvalueindex(1));lua_rawget(lua,-2);
    const auto callback=lua_tocfunction(lua,-1);lua_pop(lua,2);
    if(!callback)return luaL_error(lua,"GuiVisualList child method is not registered");
    PushGameGuiNodeLua(lua,&node->List());lua_replace(lua,1);return callback(lua);
}
int visualListExtRecalculate(lua_State* lua){visualListExtSelf(lua).RecalculateSlider();return 0;}
int visualListExtWidth(lua_State* lua) {
    auto& node=visualListExtSelf(lua);auto* width=gui::readGuiDistanceLua(lua,1);
    if(!width)return luaL_error(lua,"GuiDistance required");node.SetSliderWidth(*width);return 0;
}
int visualListExtGetWidth(lua_State* lua) {
    auto& node=visualListExtSelf(lua);auto* allocator=GameFoundationBridge::Required().TemporaryAllocator();
    auto* width=static_cast<gui::WidgetGeometryExpression*>(allocator->methods->allocate(allocator,0x28));
    if(!width){lua_pushnil(lua);return 1;}initializeExpression(*width,0);copyExpression(*width,node.SliderWidth());
    gui::pushGuiDistanceLua(lua,width);return 1;
}
void registerVisualListExt(lua_State* lua) {
    const auto* name="GuiVisualListExt";
    lua_getglobal(lua,"GuiNode");const auto base=lua_gettop(lua);lua_newtable(lua);const auto methods=lua_gettop(lua);
    copyTable(lua,base,methods);field(lua,methods,"new",newVisualListExt);
    static const char* delegated[]{"addItemFirst","addItemLast","addItem","clearItems","removeItemFirst","removeItemLast",
        "removeItem","scrollUp","scrollDown","scrollTop","scrollBottom","getSelectedIndex","getSelectedItem",
        "selectItem","unselectItem","isSelected","unselectAll","scrollItem","itemCount","getItem","getItemIndex"};
    for(const char* method:delegated){lua_pushstring(lua,method);lua_pushstring(lua,method);lua_pushcclosure(lua,visualListExtDelegate,1);lua_rawset(lua,methods);}
    field(lua,methods,"setSliderWidth",visualListExtWidth);field(lua,methods,"getSliderWidth",visualListExtGetWidth);
    field(lua,methods,"recalcSlider",visualListExtRecalculate);lua_pushvalue(lua,methods);lua_setglobal(lua,name);
    luaL_getmetatable(lua,"GuiNode");const auto baseMeta=lua_gettop(lua);luaL_newmetatable(lua,name);const auto meta=lua_gettop(lua);
    copyTable(lua,baseMeta,meta);lua_pushliteral(lua,"__name");lua_pushstring(lua,name);lua_rawset(lua,meta);
    lua_pushliteral(lua,"__parent");lua_pushliteral(lua,"GuiNode");lua_rawset(lua,meta);
    lua_pushliteral(lua,"__metatable");lua_pushvalue(lua,methods);lua_rawset(lua,meta);
    field(lua,meta,"__index",indexNode);field(lua,meta,"__newindex",writeNode);field(lua,meta,"__eq",equalNode);
    tostringField(lua,meta,name);installNodeGarbageCollector(lua,meta);
    lua_newtable(lua);field(lua,lua_gettop(lua),"__call",newVisualListExt);lua_setmetatable(lua,methods);lua_pop(lua,4);
}
}
void GameGuiControlNodeServices::PrepareLuaControls(lua_State* lua) {
    if(!lua_||luaStates_.find(lua)==luaStates_.end()||!nodes.handlers||nodes.handlers->queries.context!=lua_.get())
        throw std::logic_error("BindLuaEventEndpoints must precede GUI control registration");
    // An application may already bind its canonical real renderer registry.
    // Keep that exact provider; the original runtime remains the lazy default.
    if(!nodes.hooks)nodes.hooks=&GameGuiRuntimeServices::Required().Hooks();
    for(const char* name:{"GuiNode","GuiButton","GuiVisualList","GuiTextEdit","GuiVideoPlayer"})patchClass(lua,name);
}
int RegisterGameGuiSliderLua(lua_State* lua) {
    GameGuiControlNodeServices::Required().PrepareLuaControls(lua);
    registerControl<false>(lua);return 0;
}
int RegisterGameGuiNodeListLua(lua_State* lua) {
    GameGuiControlNodeServices::Required().PrepareLuaControls(lua);
    registerControl<true>(lua);return 0;
}
int RegisterGameGuiVisualListExtLua(lua_State* lua) {
    GameGuiControlNodeServices::Required().PrepareLuaControls(lua);registerVisualListExt(lua);return 0;
}
int RegisterGameGuiEventHandlerNodeLua(lua_State* lua) {
    const auto result=gui::registerEventHandlerNodeLuaBindings(lua);
    patchHandlerClass(lua,"EventHandlerNode",false);return result;
}
int RegisterGameGuiEventHandlerHubLua(lua_State* lua) {
    const auto result=gui::registerEventHandlerHubLuaBindings(lua);
    patchHandlerClass(lua,"EventHandlerHub",true);return result;
}
void RegisterGameGuiControlNodesLua(lua_State* lua) {
    RegisterGameGuiSliderLua(lua);RegisterGameGuiNodeListLua(lua);
}
events::EventHandlerLuaBinding GameGuiNodeFromBinding() {
    auto& s=GameGuiControlNodeServices::Required();
    if(!s.lua_)throw std::logic_error("GUI Event.from requires bound Lua endpoints");
    return {s.lua_.get(),GameGuiControlNodeServices::LuaBindings::PushFrom};
}
} // namespace lrc::game
