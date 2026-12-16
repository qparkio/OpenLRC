#include "GuiTextEdit.h"
#include "GuiTextArithmetic.h"
#include <cstring>
#include <limits>
#include <stdexcept>

namespace lrc::gui {
namespace {
struct TickRecord : events::EventRecord {float delta;};
static_assert(offsetof(TickRecord,delta)==0x14);
void ReleaseExpression(WidgetGeometryExpression& expression,WidgetDestructionContext& context) {
    void* resource;std::memcpy(&resource,expression.opaque20.data(),4);
    std::memset(expression.opaque20.data(),0,4);
    if(resource)context.releaseResource(context.context,resource);
}
void Border(WidgetGeometryExpression& expression) {
    expression.opaque00=0x009e7ac0;expression.constant=2.0f;
    expression.metric2=expression.metric3=expression.metric0Percent=expression.metric1Percent=0;
    expression.parentWidthPercent=expression.parentHeightPercent=0;
    std::memset(expression.opaque20.data(),0,4);
}
}
events::EventHubRuntime GuiTextEdit::Runtime() {
    if(!context_.names)throw std::logic_error("TextEdit event names are absent");
    return {*context_.names,context_.events.defaultRecords,context_.events.globalDelete,
        {this,Capacity,Fallback},&context_.names};
}
bool GuiTextEdit::Capacity(void* p,void* block,std::uint32_t bytes) {
    auto& binding=static_cast<GuiTextEdit*>(p)->context_.events.bindings;
    return binding.allocationHasCapacity(binding.context,block,bytes);
}
std::int32_t GuiTextEdit::Fallback(void* p,events::EventHubStorage&,events::EventRecord& event) {
    auto& owner=*static_cast<GuiTextEdit*>(p);
    return HandleWidgetFallback(owner.record_->node,event,owner.context_.fallback);
}
GuiTextEdit::GuiTextEdit(GuiTextEditContext& context):context_(context) {
    if(!context.names||!context.strings||!context.events.defaultRecords
        ||!context.events.bindings.allocationHasCapacity||!context.currentTextDriver
        ||!context.destruction.releaseResource||!context.controls.hitTest
        ||context.names!=&context.events.names)
        throw std::invalid_argument("TextEdit requires coherent real providers");
    auto& allocator=*context.events.defaultRecords;
    record_=static_cast<GuiTextEditRecord*>(allocator.allocate(allocator.context,0x250));
    if(!record_)throw std::bad_alloc();
    auto runtime=Runtime();
    bool baseConstructed=false,stringConstructed=false;
    try {
    ConstructDefaultBaseWidget(record_->node,runtime);baseConstructed=true;
    record_->node.virtualTable=0x009ecac0;
    record_->firstVisible1AC=0;record_->flag1B1=0;
    Border(record_->borderX);Border(record_->borderY);
    record_->text20C={};record_->textAllocator218=context.strings;stringConstructed=true;
    foundation::AssignStringStorage(record_->text20C,*record_->textAllocator218,"");
    record_->caret21C=0;record_->font220=0;record_->textColor224.fill(255);
    record_->width228=record_->height22C=0;
    properties_=std::make_unique<GuiTextEditProperties>(*record_,context.properties);
    properties_->Measure();
    record_->flag230=record_->repeatActive231=record_->repeatStarted23C=0;
    record_->repeat234=0;record_->delay238=0.5f;
    const std::uint32_t step=0x3d072b02;std::memcpy(&record_->step240,&step,4);
    record_->button244=record_->value248=0;record_->cursorVisible1B0=1;
    record_->blink208=0;record_->maxCount24C=-1;
    controls_=std::make_unique<GuiTextEditControl>(*record_,context.controls);
    // Native ctor deliberately leaves Lua-owned +204 and padding untouched.
    } catch(...) {
        // Host construction-failure cleanup; partial base ctor unwind remains
        // the existing recovered constructor's explicit exceptional boundary.
        if(stringConstructed&&record_->text20C.data)record_->textAllocator218->release(
            record_->textAllocator218->context,record_->text20C.data);
        if(baseConstructed)DestroyBaseWidget(record_->node,context.destruction);
        context.events.globalDelete.release(context.events.globalDelete.context,record_);
        record_=nullptr;throw;
    }
}
GuiTextEdit::~GuiTextEdit() noexcept(false) {
    if(!record_)return;
    record_->node.virtualTable=0x009ecac0;
    if(record_->text20C.data)record_->textAllocator218->release(
        record_->textAllocator218->context,record_->text20C.data);
    ReleaseExpression(record_->borderY,context_.destruction);
    ReleaseExpression(record_->borderX,context_.destruction);
    DestroyBaseWidget(record_->node,context_.destruction);
    context_.events.globalDelete.release(context_.events.globalDelete.context,record_);
}
void GuiTextEdit::RequireLive() const {
    if(!record_||record_->node.virtualTable!=0x009ecac0)
        throw std::invalid_argument("TextEdit operation requires actual live family");
}
void GuiTextEdit::SetText(const char* source) {
    RequireLive();auto& text=record_->text20C;auto& allocator=*record_->textAllocator218;
    foundation::AssignStringStorage(text,allocator,source?source:"");
    const auto maximum=record_->maxCount24C;
    if(maximum!=-1&&maximum<(text.count>0?text.count-1:0)) {
        const auto bytes=text.count;
        auto* copy=static_cast<unsigned char*>(allocator.allocate(allocator.context,bytes));
        allocator.getSize(allocator.context,copy);
        if(!copy)throw std::bad_alloc(); // native writes through null at this boundary
        std::memcpy(copy,text.data,bytes);
        if(maximum<0){allocator.release(allocator.context,copy);
            throw std::logic_error("native negative TextEdit limit indexes before temporary String");}
        copy[maximum]=0;
        try {foundation::AssignStringStorage(text,allocator,reinterpret_cast<char*>(copy));}
        catch(...) {allocator.release(allocator.context,copy);throw;}
        allocator.release(allocator.context,copy);
    }
    record_->caret21C=text.count>0?text.count-1:0;
    properties_->Measure();
}
void GuiTextEdit::SetMaxCharCount(std::int32_t maximum) {
    RequireLive();record_->maxCount24C=maximum;SetText(properties_->text());
}
void GuiTextEdit::Emit(std::int32_t id) {
    events::PassUpEventRecord event;
    event.virtualTable=0x009e7a20;event.handler=record_;event.propagation=1;event.eventClass=id;
    context_.names->AddRef(id);
    auto destroyEvent=[&]() {
        event.virtualTable=0x009d6218;
        if(event.eventClass!=-1)context_.names->Release(event.eventClass);
    };
    try {Dispatch(event);}catch(...) {
        destroyEvent();throw;
    }
    destroyEvent();
}
std::int32_t GuiTextEdit::EditKey() {
    RequireLive();auto& r=*record_;auto& text=r.text20C;bool changed=false;int handled=0;
    auto length=[&](){return text.count>0?text.count-1:0;};
    auto remove=[&](int index) {
        const auto trailing=text.count-index-1;
        if(trailing>0)std::memmove(text.data+index,text.data+index+1,trailing);
        --text.count;changed=true;
    };
    switch(r.button244) {
    case 0x0e:
        if(r.caret21C>0){--r.caret21C;if(r.firstVisible1AC>0)--r.firstVisible1AC;
            if(r.caret21C>=0&&r.caret21C<text.count)remove(r.caret21C);}
        handled=1;break;
    case 0xd3:
        if(r.caret21C>=0&&r.caret21C<length())remove(r.caret21C);
        handled=1;break;
    case 0xcb:
        if(r.caret21C>0){--r.caret21C;if(r.firstVisible1AC>0)--r.firstVisible1AC;}
        handled=1;break;
    case 0xcd:if(r.caret21C<length())++r.caret21C;handled=1;break;
    case 0xc7:r.caret21C=0;handled=1;break;
    case 0xcf:r.caret21C=length();handled=1;break;
    case 0x1c:if(r.flag230){Emit(context_.classes.enter);handled=1;}break;
    default: {
        auto* driver=context_.currentTextDriver(context_.services);
        if(!driver)throw std::logic_error("native TextEdit Capture dereferences absent text driver");
        driver->Capture();driver=context_.currentTextDriver(context_.services);
        if(!driver)throw std::logic_error("native TextEdit Translate dereferences absent current text driver");
        const unsigned char byte=driver->Translate(r.button244,1);
        if(byte&&(r.maxCount24C==-1||r.maxCount24C>length())) {
            const auto index=r.caret21C>=0&&r.caret21C<text.count?r.caret21C:text.count;
            foundation::InsertRecords(text,*r.textAllocator218,index,1,1,&byte,8);
            ++r.caret21C;changed=true;handled=1;
        }
        break;
    }}
    properties_->Measure();
    if(changed)Emit(context_.classes.changed);
    return handled;
}
std::int32_t GuiTextEdit::Keyboard(input::InputEvent& event) {
    RequireLive();auto& r=*record_;r.button244=event.data.pc.button;
    auto matches=[&](int id){const auto* name=context_.names->Name(event.action);return name==context_.names->Name(id);};
    if(matches(context_.classes.keyboardDown)) {
        r.repeat234=0;r.repeatActive231=1;r.value248=r.button244;return EditKey();
    }
    if(matches(context_.classes.keyboardUp)) {
        if(!event.data.pc.keyboard)throw std::logic_error("native TextEdit key-up dereferences absent keyboard snapshot");
        if(static_cast<std::uint8_t>(event.data.pc.keyboard->Button(r.value248)))r.button244=r.value248;
        else {r.repeatActive231=0;r.repeatStarted23C=0;}
    }
    return 0;
}
std::int32_t GuiTextEdit::Repeat(float delta,std::int32_t eventClass) {
    RequireLive();const auto* name=context_.names->Name(eventClass);
    if(name!=context_.names->Name(context_.classes.timeStep)||!record_->repeatActive231)return 0;
    namespace a=text_arithmetic;auto sum=a::AddMemory(a::Load(delta),record_->repeat234);
    if(a::Greater(sum,a::Load(record_->delay238))||record_->repeatStarted23C) {
        record_->repeatStarted23C=1;
        if(a::Greater(sum,a::Load(record_->step240))) {record_->repeat234=0;EditKey();return 0;}
    }
    record_->repeat234=a::Store(sum);return 0;
}
std::int32_t GuiTextEdit::Blink(float delta) {
    RequireLive();namespace a=text_arithmetic;auto sum=a::AddMemory(a::Load(delta),record_->blink208);
    const auto threshold=a::Load(0.25f);
    // Native JA(threshold,sum) skips toggle on strictly smaller ordered sum;
    // unordered toggles but exits its JAE remainder loop after one subtraction.
    if(!a::Greater(threshold,sum)) {
        record_->cursorVisible1B0=record_->cursorVisible1B0?0:1;
        do {sum=a::AddMemory(sum,-0.25f);}while((a::Compare(sum,threshold)&0x0100)==0);
    }
    record_->blink208=a::Store(sum);return 0;
}
std::int32_t GuiTextEdit::Dispatch(events::EventRecord& event) {
    RequireLive();auto runtime=Runtime();return events::DispatchEvent(
        reinterpret_cast<events::EventHubStorage&>(record_->node),event,runtime);
}
std::int32_t GuiTextEdit::RepeatCallback(void* p,events::EventRecord& v,events::EventHubStorage&) {
    return static_cast<GuiTextEdit*>(p)->Repeat(static_cast<TickRecord&>(v).delta,v.eventClass);
}
std::int32_t GuiTextEdit::BlinkCallback(void* p,events::EventRecord& v,events::EventHubStorage&) {
    return static_cast<GuiTextEdit*>(p)->Blink(static_cast<TickRecord&>(v).delta);
}
std::int32_t GuiTextEdit::KeyboardCallback(void* p,events::EventRecord& v,events::EventHubStorage&) {
    return static_cast<GuiTextEdit*>(p)->Keyboard(static_cast<input::InputEvent&>(v));
}
std::int32_t GuiTextEdit::MouseCallback(void* p,events::EventRecord& v,events::EventHubStorage&) {
    return static_cast<GuiTextEdit*>(p)->controls_->Mouse(static_cast<input::InputEvent&>(v));
}
std::int32_t GuiTextEdit::CancelCallback(void* p,events::EventRecord& v,events::EventHubStorage&) {
    return static_cast<GuiTextEdit*>(p)->controls_->CancelRepeat(v);
}
void GuiTextEdit::InitializeControlHandlers() {
    RequireLive();auto runtime=Runtime();auto& hub=reinterpret_cast<events::EventHubStorage&>(record_->node);
    auto append=[&](int id,events::EventCallback callback){context_.names->AddRef(id);
        auto& list=events::EnsureEventHandlers(hub,id,runtime);events::AppendEventHandler(list,this,callback,8,runtime.bindings);};
    append(context_.classes.timeStep,RepeatCallback);append(context_.classes.processKeyboard,KeyboardCallback);
    append(context_.classes.processMouse,MouseCallback);append(context_.classes.timeStep,BlinkCallback);
    append(context_.classes.hidden,CancelCallback);append(context_.classes.shown,CancelCallback);
}
}
