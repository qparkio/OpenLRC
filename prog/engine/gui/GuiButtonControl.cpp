#include "GuiButtonControl.h"
#include <stdexcept>

namespace lrc::gui {
namespace {
void RequireButton(const GuiButtonControlRecord& button) {
    if(button.node.virtualTable!=0x009ec4a0)
        throw std::invalid_argument("GuiButtonControl requires actual 009EC4A0 record");
}
}
GuiButtonControl::GuiButtonControl(GuiButtonControlRecord& record,GuiButtonControlContext& context)
    :record_(record),context_(context) {
    RequireButton(record_);
    if(!context_.eventNames||!context_.soundNames||!context_.dispatch||
       !context_.handlers.bindings.allocationHasCapacity)
        throw std::invalid_argument("GuiButton control requires real name/dispatch/allocation services");
}
bool GuiButtonControl::IsAction(const input::InputEvent& event,input::InputEventName expected) const {
    const auto* actual=context_.eventNames->Name(event.action);
    return actual==context_.eventNames->Name(context_.inputClasses[expected]);
}
void GuiButtonControl::Emit(std::int32_t id) {
    events::PassUpEventRecord event; // full 24-byte native extent, including Lua +14 marker
    event.virtualTable=0x009d6218;event.handler=&record_;event.propagation=1;event.eventClass=id;
    context_.eventNames->AddRef(id);event.virtualTable=0x009e7a20;
    auto destroy=[&] {
        event.virtualTable=0x009d6218;
        if(event.eventClass!=-1)context_.eventNames->Release(event.eventClass);
    };
    try {context_.dispatch(context_.services,record_,event,nullptr);}
    catch(...) {destroy();throw;} // no heap deletion of stack PassUpEvent
    destroy();
}
void GuiButtonControl::SetState(std::uint32_t requested,std::uint32_t notify,
    std::uint32_t bit,std::int32_t& onClass,std::int32_t& offClass) {
    RequireButton(record_);
    const auto value=static_cast<std::uint8_t>(requested);
    const bool changed=value!=static_cast<std::uint32_t>((record_.node.flagsF8&bit)!=0);
    if(value)record_.node.flagsF8|=bit;else record_.node.flagsF8&=~bit;
    if(changed&&static_cast<std::uint8_t>(notify))Emit(value?onClass:offClass);
}
void GuiButtonControl::SetPressed(std::uint32_t requested,std::uint32_t notify) {
    SetState(requested,notify,2,context_.classes.pressed,context_.classes.released);
}
void GuiButtonControl::SetHilited(std::uint32_t requested,std::uint32_t notify) {
    SetState(requested,notify,4,context_.classes.hilited,context_.classes.unhilited);
}
std::int32_t GuiButtonControl::HandleInput(input::InputEvent& event) {
    RequireButton(record_);
    if(IsAction(event,input::InputEventName::MouseWheelDown))return 0;
    if(IsAction(event,input::InputEventName::MouseWheelUp))return 0;
    if(!event.data.pc.mouse||!context_.mouseButtons)
        throw std::logic_error("GuiButton mouse aggregate snapshot service is not bound");
    const auto mask=context_.mouseButtons(context_.services,*event.data.pc.mouse)&3;
    bool hit=true;
    if(event.handler!=&record_) {
        // Read tester once before Position: the native body keeps this pointer
        // across the snapshot virtual call and subsequent host reentry.
        auto* tester=record_.node.hitTester;
        if(tester) {
            if(!context_.hitTest)throw std::logic_error("GuiButton hit delegate service is not bound");
            std::array<float,2> position;
            event.data.pc.mouse->Position(position[0],position[1]);
            hit=context_.hitTest(context_.services,tester,record_,position,1);
        }
    }
    SetHilited(hit,1);SetPressed(mask!=0&&hit,1);
    auto* desired=hit?reinterpret_cast<ConsoleWidgetRecord*>(&record_):nullptr;
    if(CapturedWidget(context_.capture)!=desired)SetCapturedWidget(desired,context_.capture);
    if(hit&&IsAction(event,input::InputEventName::MouseLeftDoubleUp)) {
        Emit(record_.properties.dblclickEventNameId);return 0;
    }
    if(mask==0&&hit) {
        bool activate=IsAction(event,input::InputEventName::MouseLeftUp);
        if(!activate)activate=IsAction(event,input::InputEventName::MouseRightUp);
        if(activate) {
            if(!context_.playSound)throw std::logic_error("GuiButton consuming sound playback service is not bound");
            const auto sound=record_.clickSound;
            context_.soundNames->AddRef(sound);
            context_.playSound(context_.services,sound); // owns acquired argument
            // Deliberately reread action and configured class AFTER sound.
            Emit(IsAction(event,input::InputEventName::MouseRightUp)?
                record_.properties.rclickEventNameId:record_.properties.pressEventNameId);
            return 1;
        }
    }
    if(event.handler==&record_)return 1;
    return hit?2:0;
}
std::int32_t GuiButtonControl::HandleHidden(events::EventRecord&) {
    RequireButton(record_);SetHilited(0,1);SetPressed(0,1);
    SetCapturedWidget(nullptr,context_.capture);return 0;
}
std::int32_t GuiButtonControl::HandleCaptureLost(events::EventRecord&) {
    RequireButton(record_);
    if(CapturedWidget(context_.capture)==reinterpret_cast<ConsoleWidgetRecord*>(&record_)) {
        SetHilited(0,1);SetPressed(0,1);
    }
    return 0; // native does not clear capture in this callback
}
std::int32_t GuiButtonControl::InputCallback(void* object,events::EventRecord& event,events::EventHubStorage&) {
    if(event.virtualTable!=0x009e5500)
        throw std::invalid_argument("GuiButton input callback requires real PC InputEvent");
    return static_cast<GuiButtonControl*>(object)->HandleInput(static_cast<input::InputEvent&>(event));
}
std::int32_t GuiButtonControl::HiddenCallback(void* object,events::EventRecord& event,events::EventHubStorage&) {
    return static_cast<GuiButtonControl*>(object)->HandleHidden(event);
}
std::int32_t GuiButtonControl::CaptureLostCallback(void* object,events::EventRecord& event,events::EventHubStorage&) {
    return static_cast<GuiButtonControl*>(object)->HandleCaptureLost(event);
}
void GuiButtonControl::InitializeHandlers() {
    RequireButton(record_);
    auto install=[&](std::int32_t& id,events::EventCallback callback) {
        context_.eventNames->AddRef(id);
        events::EventHubRuntime runtime{*context_.eventNames,context_.handlers.defaultRecords,
            context_.handlers.globalDelete,context_.handlers.bindings};
        auto& handlers=events::EnsureEventHandlers(reinterpret_cast<events::EventHubStorage&>(record_),id,runtime);
        events::AppendEventHandler(handlers,this,callback,8,runtime.bindings);
    };
    install(context_.classes.rootPc,InputCallback);
    install(context_.classes.hidden,HiddenCallback);
    install(context_.classes.captureLost,CaptureLostCallback);
}
}
