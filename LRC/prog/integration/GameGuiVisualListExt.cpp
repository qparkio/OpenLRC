#include "GameGuiControlNodes.h"
#include "gui/WidgetGeometry.h"
#include "gui/GuiTextArithmetic.h"
#include "GameGuiRuntime.h"
#include "gui/GuiVisualListLua.h"
#include "gui/GuiVisualListLayout.h"
#include "gui/GuiButtonLua.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace arithmetic=gui::text_arithmetic;
struct NativeVisualListExt {
    gui::WidgetEventFallbackRecord node;
    std::uint8_t luaOwned,padding1ad[3];
    gui::WidgetEventFallbackRecord *slider,*list,*upButton,*downButton;
    std::uint8_t useSlider,repeatActive,padding1c2[2];
    float stepScroll,repeatDirection,elapsed,untouched1d0,untouched1d4,delayTime;
    std::uint8_t repeated,padding1dd[3];
    gui::WidgetGeometryExpression width;
};
static_assert(sizeof(NativeVisualListExt)==0x208);
static_assert(offsetof(NativeVisualListExt,slider)==0x1b0);
static_assert(offsetof(NativeVisualListExt,delayTime)==0x1d8);
static_assert(offsetof(NativeVisualListExt,width)==0x1e0);

foundation::DObject* expressionReference(const gui::WidgetGeometryExpression& value) {
    foundation::DObject* result;std::memcpy(&result,value.opaque20.data(),4);return result;
}
void clearExpression(gui::WidgetGeometryExpression& value) {
    auto* old=expressionReference(value);std::memset(value.opaque20.data(),0,4);if(old)old->Release();
}
void assignExpression(gui::WidgetGeometryExpression& to,const gui::WidgetGeometryExpression& from) {
    auto* old=expressionReference(to);std::memcpy(&to.constant,&from.constant,0x1c);
    auto* next=expressionReference(from);std::memcpy(to.opaque20.data(),&next,4);
    if(next)next->AddRef();if(old)old->Release();to.opaque20[4]=from.opaque20[4];
}
void installHook(gui::GuiNode& node,const char* text,bool draw) {
    auto& hooks=*node.context().hooks;const auto id=hooks.names->Acquire(text);
    auto& table=draw?hooks.drawFactories:hooks.hitFactories;
    foundation::DObject* next=nullptr;
    try {
        for(std::int32_t i=0;i<table.count;++i) {
            auto& entry=reinterpret_cast<gui::WidgetHookFactoryEntry*>(table.data)[i];
            if(entry.name==id&&entry.factory){next=hooks.create(hooks.context,*entry.factory,node.record());break;}
        }
        if(next)next->AddRef();
        auto& slot=draw?node.record().drawDelegate:node.record().hitTester;
        auto* old=static_cast<foundation::DObject*>(slot);slot=next;
        if(next)next->AddRef();if(old)old->Release();if(next)next->Release();
    } catch(...) {if(id!=-1)hooks.names->Release(id);throw;}
    if(id!=-1)hooks.names->Release(id);
}
void append(gui::GuiNode& node,std::int32_t id,events::EventCallback callback) {
    auto& services=GameGuiControlNodeServices::Required();services.host.names->AddRef(id);
    auto runtime=services.Runtime();auto& hub=reinterpret_cast<events::EventHubStorage&>(node.record());
    auto& list=events::EnsureEventHandlers(hub,id,runtime);
    events::AppendEventHandler(list,&node,callback,8,runtime.bindings);
}
std::int32_t childEvent(void* node,events::EventRecord& e,events::EventHubStorage&) {
    return static_cast<GameGuiVisualListExt*>(node)->ChildEvent(e);
}
std::int32_t tick(void* node,events::EventRecord& e,events::EventHubStorage&) {
    return static_cast<GameGuiVisualListExt*>(node)->Tick(e);
}
class Properties final : public foundation::DObject,public dagor::script::PropertyAccess {
    using Type=dagor::script::PropertyType;
public:
    explicit Properties(GameGuiVisualListExt& node):DObject(node.context().descriptors),node_(node) {
        auto base=gui::createGuiNodePropertyDescriptor(node);base_.reset(base.access,base.owner);
    }
    const char* ClassName() const override {return "PropertiesAccess";}
    int count() const override {return 15;}
    Type type(int i) const override {
        if(i>=8&&i<=11)return Type::Object;if(i==12||i==13)return Type::Real;
        if(i==14)return Type::Boolean;return base_.get()->type(i);
    }
    const char* name(int i) const override {
        static const char* tail[]{"list","slider","upButton","downButton","delayTime","stepScroll","useSlider"};
        return i>=8&&i<=14?tail[i-8]:base_.get()->name(i);
    }
    //Native009EB7A0+34 inherits005DF874: useSlider is a write-only property.
    bool getBoolean(int i) const override {return base_.get()->getBoolean(i);}
    bool setBoolean(int i,bool value) override {if(i==14){node_.SetUseSlider(value);return true;}return base_.get()->setBoolean(i,value);}
    float getReal(int i) const override {if(i==12)return node_.DelayTime();if(i==13)return node_.StepScroll();return base_.get()->getReal(i);}
    bool setReal(int i,float value) override {
        if(i==12){node_.SetDelayTime(value);return true;}if(i==13){node_.SetStepScroll(value);return true;}return base_.get()->setReal(i,value);
    }
    const char* getString(int i) const override {return base_.get()->getString(i);}
    bool setString(int i,const char* text) override {return base_.get()->setString(i,text);}
    PropertyAccess* getObject(int i) const override {
        if(i==8)return &node_.List().properties();if(i==9)return &node_.Slider().properties();
        if(i==10)return &node_.UpButton().properties();if(i==11)return &node_.DownButton().properties();
        return base_.get()->getObject(i);
    }
    void pushObjectLua(lua_State* lua) override {PushGameGuiNodeLua(lua,&node_);}
private:
    GameGuiVisualListExt& node_;dagor::script::PropertyCache base_;
};
}

struct GameGuiVisualListExt::Storage {
    NativeVisualListExt* native=nullptr;
    bool constructed=false,releaseReservation=true;
    GameGuiControlNodeServices& services;
    Storage(GameGuiControlNodeServices& s):services(s) {
        auto* allocator=GameFoundationBridge::Required().DefaultAllocator();
        native=static_cast<NativeVisualListExt*>(allocator->methods->allocate(allocator,0x208));
        if(!native)throw std::bad_alloc();
        try {
            gui::ConstructBaseWidget(native->node,0,0,5,s.nodes.events);native->node.virtualTable=0x009eb6a0;
            native->slider=native->list=native->upButton=native->downButton=nullptr;
            native->repeatActive=0;native->stepScroll=.1f;native->repeatDirection=0;native->elapsed=0;
            native->untouched1d0=native->untouched1d4=0;native->delayTime=.3f;native->repeated=0;
            native->width.opaque00=0x009e7ac0;std::memset(&native->width.constant,0,0x1c);
            native->width.constant=20;std::memset(native->width.opaque20.data(),0,4);constructed=true;
        } catch(...) {GameFoundationBridge::Required().ReleaseAnyMemory(native);native=nullptr;throw;}
    }
    void Destroy() {
        if(!constructed)return;constructed=false;
        //The base owns all four children and their callbacks. Never delete the
        //borrowed child aliases a second time after DestroyBaseWidget.
        clearExpression(native->width);gui::DestroyBaseWidget(native->node,services.nodes.destruction);
    }
    ~Storage() noexcept(false) {
        if(constructed)Destroy();if(native&&releaseReservation)GameFoundationBridge::Required().ReleaseAnyMemory(native);
    }
};
GameGuiVisualListExt::GameGuiVisualListExt(GameGuiControlNodeServices& services,
        gui::GuiVisualListLuaContext& listContext,gui::GuiButtonLuaContext& buttonContext)
    :GameGuiVisualListExt(services,std::make_shared<Storage>(services)) {
    auto& r=*storage_->native;
    auto* list=new gui::GuiVisualList(listContext);addChild(list);r.list=&list->record();
    auto& lr=list->record();lr.geometry.width.parentWidthPercent=100;lr.geometry.width.constant=-20;
    lr.geometry.height.parentHeightPercent=100;lr.geometry.anchorFlags=4;
    installHook(*list,"StdVisualList",true);installHook(*list,"SolidBox",false);list->initControlHandlers();
    auto* slider=CreateGameGuiSlider();if(!slider)throw std::bad_alloc();addChild(slider);r.slider=&slider->record();
    auto& sr=slider->record();assignExpression(sr.geometry.width,r.width);sr.geometry.height.parentHeightPercent=100;
    sr.geometry.height.constant=-40;sr.geometry.anchorFlags=6;slider->sliderRecord().horizontal=0;
    installHook(*slider,"GuiSliderHittester",false);installHook(*slider,"StdGuiSliderRenderer",true);
    slider->initControlHandlers();slider->SetPage(arithmetic::Store(gui::EvaluateWidgetVertical(list->listRecord().fixedItemHeight,record().metrics,&record().geometry.rectangle)));slider->SetMaximum(0);
    auto* up=new gui::GuiButton(buttonContext);addChild(up);r.upButton=&up->record();
    assignExpression(up->record().geometry.width,r.width);assignExpression(up->record().geometry.height,r.width);
    up->record().geometry.anchorFlags=2;installHook(*up,"SolidBox",false);installHook(*up,"StdButton",true);up->initControlHandlers();
    auto* down=new gui::GuiButton(buttonContext);addChild(down);r.downButton=&down->record();
    assignExpression(down->record().geometry.width,r.width);assignExpression(down->record().geometry.height,r.width);
    down->record().geometry.anchorFlags=10;installHook(*down,"SolidBox",false);installHook(*down,"StdButton",true);down->initControlHandlers();
}
GameGuiVisualListExt::GameGuiVisualListExt(GameGuiControlNodeServices& s,std::shared_ptr<Storage> storage)
    :GuiNode(s.nodes,std::shared_ptr<gui::WidgetEventFallbackRecord>(storage,&storage->native->node),
        [](gui::WidgetEventFallbackRecord&,void* state){static_cast<Storage*>(state)->Destroy();},storage.get()),storage_(storage.get()) {}
GameGuiVisualListExt::~GameGuiVisualListExt() noexcept(false){propertyCache().reset(nullptr,nullptr);}
dagor::script::PropertyAccess& GameGuiVisualListExt::properties() {
    if(!propertyCache().get()){auto* access=new Properties(*this);propertyCache().reset(access,access);}return *propertyCache().get();
}
void GameGuiVisualListExt::setLuaWrapperOwned(bool value){storage_->native->luaOwned=value?1:0;}
std::int32_t GameGuiVisualListExt::acquireHandlerClass() {
    auto id=storage_->services.state.visualListExtClass;context().handlerNames->AddRef(id);return id;
}
bool GameGuiVisualListExt::isHandlerClass(std::int32_t consumed) {
    auto& names=*context().handlerNames;const bool match=names.Name(consumed)==names.Name(storage_->services.state.visualListExtClass);
    if(match){if(consumed!=-1)names.Release(consumed);return true;}return GuiNode::isHandlerClass(consumed);
}
std::int32_t GameGuiVisualListExt::dispatch(events::EventRecord& event){return storage_->services.Dispatch(record(),event);}
gui::GuiVisualList& GameGuiVisualListExt::List(){return dynamic_cast<gui::GuiVisualList&>(storage_->services.Node(*storage_->native->list));}
GameGuiSlider& GameGuiVisualListExt::Slider(){return dynamic_cast<GameGuiSlider&>(storage_->services.Node(*storage_->native->slider));}
gui::GuiButton& GameGuiVisualListExt::UpButton(){return dynamic_cast<gui::GuiButton&>(storage_->services.Node(*storage_->native->upButton));}
gui::GuiButton& GameGuiVisualListExt::DownButton(){return dynamic_cast<gui::GuiButton&>(storage_->services.Node(*storage_->native->downButton));}
float GameGuiVisualListExt::DelayTime() const{return storage_->native->delayTime;}
float GameGuiVisualListExt::StepScroll() const{return storage_->native->stepScroll;}
void GameGuiVisualListExt::SetDelayTime(float value){storage_->native->delayTime=value;}
void GameGuiVisualListExt::SetStepScroll(float value){storage_->native->stepScroll=value;}
void GameGuiVisualListExt::SetUseSlider(bool value) {
    storage_->native->useSlider=value?1:0;if(!value) {
        storage_->services.SetVisible(Slider(),0);storage_->services.SetVisible(UpButton(),0);storage_->services.SetVisible(DownButton(),0);
    }
}
void GameGuiVisualListExt::RetainNativeReservation() noexcept{storage_->releaseReservation=false;}
void GameGuiVisualListExt::SetSliderWidth(const gui::WidgetGeometryExpression& width) {
    //005FCB44 only updates the retained expression. The child geometry is
    //configured separately by gui.VisualListExt; do not invent a relayout here.
    assignExpression(storage_->native->width,width);
}
const gui::WidgetGeometryExpression& GameGuiVisualListExt::SliderWidth() const{return storage_->native->width;}
void GameGuiVisualListExt::initControlHandlers() {
    auto& s=storage_->services;auto& core=List().listContext().core;auto& scroll=*List().listContext().scroll;
    auto& buttons=UpButton().buttonContext().control.classes;
    append(*this,s.state.repeatTick,tick);append(*this,scroll.scrolled,childEvent);append(*this,core.itemsChanged,childEvent);
    append(*this,s.state.changed,childEvent);append(*this,s.state.changing,childEvent);
    append(*this,buttons.released,childEvent);append(*this,buttons.pressed,childEvent);
}
void GameGuiVisualListExt::RecalculateSlider() {
    using namespace arithmetic;auto& list=List();auto& r=list.listRecord();
    const auto& rectangle=r.node.geometry.rectangle;
    auto border=r.vertical?gui::EvaluateWidgetVertical(r.borderSize,r.node.metrics,&rectangle)
        :Load(static_cast<float>(gui::EvaluateWidgetHorizontal(r.borderSize,r.node.metrics,&rectangle)));
    const auto available=Store(Subtract(Load(r.vertical?rectangle.height:rectangle.width),Add(border,border)));
    const auto extent=Store(gui::GuiVisualListContentExtent(list.core()));
    //005FD3B3 compares content with viewport before dividing/storing range.
    float range=0;if(!LessOrUnordered(Load(extent),Load(available))) {
        auto fraction=Divide(Load(available),Load(extent));
        range=Store(Multiply(Subtract(Load(extent),Load(available)),fraction));Slider().SetPage(Store(fraction));
    }
    Slider().SetMaximum(range);
}
std::int32_t GameGuiVisualListExt::ChildEvent(events::EventRecord& event) {
    auto& s=storage_->services;auto& r=*storage_->native;
    const auto same=[&](std::int32_t id){return s.host.names->Name(event.eventClass)==s.host.names->Name(id);};
    auto* from=event.handler;
    if(from==r.upButton||from==r.downButton) {
        auto& button=UpButton().buttonContext().control.classes;
        if(same(button.released)) {
            r.repeatActive=0;List().scroll().Set(arithmetic::Store(arithmetic::AddMemory(arithmetic::Load(List().listRecord().currentScroll),r.repeatDirection)),1);r.repeated=0;return 1;
        }
        if(same(button.pressed)) {
            r.elapsed=0;r.repeatActive=1;r.repeatDirection=Slider().sliderRecord().page;
            if(from==r.upButton)r.repeatDirection=-r.repeatDirection;return 1;
        }
    } else if(from==r.list) {
        if(same(List().listContext().scroll->scrolled)){Slider().SetValue(List().listRecord().currentScroll);return 1;}
        if(same(List().listContext().core.itemsChanged)){RecalculateSlider();return 1;}
    } else if(from==r.slider&&(same(s.state.changed)||same(s.state.changing))) {
        List().scroll().Set(Slider().sliderRecord().value,0); //return0: native event continues up
    }
    return 0;
}
std::int32_t GameGuiVisualListExt::Tick(events::EventRecord& event) {
    auto& r=*storage_->native;if(!r.repeatActive)return 0;
    auto time=arithmetic::AddMemory(arithmetic::Load(static_cast<events::TimeStepEventRecord&>(event).dt),r.elapsed);
    if(!arithmetic::Greater(time,arithmetic::Load(r.delayTime))&&!r.repeated){r.elapsed=arithmetic::Store(time);return 0;}
    r.repeated=1;if(!arithmetic::Greater(time,arithmetic::Load(r.stepScroll))){r.elapsed=arithmetic::Store(time);return 0;}
    r.elapsed=0;List().scroll().Set(arithmetic::Store(arithmetic::AddMemory(arithmetic::Load(List().listRecord().currentScroll),r.repeatDirection)),1);return 0;
}
}
