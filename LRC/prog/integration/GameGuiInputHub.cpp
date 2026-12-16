#include "GameGuiInputHub.h"
#include "lua.h"
#include <windows.h>
#include <mmsystem.h>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiInputHubServices* activeHub;
struct ClassReference {
    foundation::GlobalNameMap*& names;
    std::int32_t value;
    ClassReference(foundation::GlobalNameMap*& names,std::int32_t value,bool retain=true)
        :names(names),value(value) {if(retain)names->AddRef(value);}
    ~ClassReference() noexcept(false) {if(value!=-1)names->Release(value);}
};
struct BorrowedInputEvent {
    input::InputEvent value; //base10/lua tail remain untouched until Lua push
    foundation::GlobalNameMap*& names;
    explicit BorrowedInputEvent(foundation::GlobalNameMap*& names,std::int32_t id,
        input::InputEvent& source,bool joystick,const std::int32_t* action=nullptr):names(names) {
        value.virtualTable=joystick?0x009e5510:0x009e5500;
        value.handler=source.handler;value.propagation=0;value.eventClass=id;
        names->AddRef(id);
        value.data=source.data;
        value.action=action?*action:source.action;names->AddRef(value.action);
        value.ownsStates=0; //borrowed state pointers, source retains ownership
    }
    ~BorrowedInputEvent() noexcept(false) {
        //005cb5fc never deletes source snapshots; only class references expire.
        if(value.action!=-1)names->Release(value.action);
        if(value.eventClass!=-1)names->Release(value.eventClass);
    }
};
std::int32_t fallback(void*,events::EventHubStorage& storage,events::EventRecord& event) {
    return FallbackGameGuiInputHub(reinterpret_cast<NativeGameGuiInputHub*>(&storage),event);
}
}
GameGuiInputHubServices::GameGuiInputHubServices(NativeGameGuiInputHubState value,
    GameFoundationBridge& foundation,foundation::GlobalNameMap*& eventNames,
    foundation::GlobalNameMap*& handlerNames,input::InputEventTypes& types,
    events::EventHubRuntime& eventHub,GameGuiWindowDispatch windows)
    :state(value),foundation(foundation),eventNames(eventNames),handlerNames(handlerNames),
     eventTypes(types),eventHub(eventHub),windows(windows) {}
GameGuiInputHubServices::~GameGuiInputHubServices() {Deactivate();}
void GameGuiInputHubServices::Activate() {
    if(activeHub&&activeHub!=this)throw std::logic_error("GUI input hub already composed");
    if(!windows.dispatch)throw std::logic_error("GUI window dispatch owner is missing");
    activeHub=this;
}
void GameGuiInputHubServices::Deactivate() noexcept {if(activeHub==this)activeHub=nullptr;}
GameGuiInputHubServices& GameGuiInputHubServices::Required() {
    if(!activeHub)throw std::logic_error("GUI input hub is not composed");return *activeHub;
}
events::EventHubRuntime GameGuiInputHubServices::Runtime() {
    auto result=eventHub;
    result.bindings.fallback=&fallback;
    result.currentNames=&eventNames;
    return result;
}
NativeGameGuiInputHub* CreateGameGuiInputHub() {
    auto& owner=GameGuiInputHubServices::Required();
    auto* allocator=owner.foundation.TemporaryAllocator(); //009b6a38
    auto* value=static_cast<NativeGameGuiInputHub*>(allocator->methods->allocate(allocator,0x5c));
    if(!value)return nullptr;
    auto runtime=owner.Runtime();
    try {events::ConstructEventHub(value->hub,runtime);}
    catch(...) {owner.foundation.ReleaseAnyMemory(value);throw;}
    value->hub.virtualTable=0x009e5594; //explicit source dispatch, never called as PE pointers
    value->lastX=0;value->lastY=0;
    value->doubleClickMilliseconds=400;value->doubleClickDistance=4;
    value->doubleClick[0]=value->doubleClick[1]=value->doubleClick[2]=0;
    const auto now=timeGetTime();
    value->buttonTimes[0]=value->buttonTimes[1]=value->buttonTimes[2]=now;
    //38,4b and padding retain the allocation's bytes.
    return value;
}
void DestroyGameGuiInputHub(NativeGameGuiInputHub* value,std::uint32_t flags) {
    auto& owner=GameGuiInputHubServices::Required();auto runtime=owner.Runtime();
    events::DestroyEventHub(value->hub,flags,runtime);
}
std::int32_t DispatchGameGuiInputHub(NativeGameGuiInputHub* value,events::EventRecord& event) {
    auto runtime=GameGuiInputHubServices::Required().Runtime();
    return events::DispatchEvent(value->hub,event,runtime);
}
std::int32_t FallbackGameGuiInputHub(NativeGameGuiInputHub* hub,events::EventRecord& event) {
    auto& owner=GameGuiInputHubServices::Required();
    ClassReference sourceClass(owner.eventNames,event.eventClass);
    const auto same=[&](std::int32_t first,std::int32_t second) {
        const auto* firstName=owner.eventNames->Name(first);
        return firstName==owner.eventNames->Name(second);
    };
    auto& inputEvent=reinterpret_cast<input::InputEvent&>(event); //only PC/joystick branches read its tail
    gui::GuiWindowContainerRecord* target=nullptr;
    const bool pc=same(sourceClass.value,owner.eventTypes[input::InputEventName::Pc]);
    if(pc)target=reinterpret_cast<gui::GuiWindowContainerRecord*>(inputEvent.data.pc.value);
    const bool joystick=same(sourceClass.value,owner.eventTypes[input::InputEventName::Joystick]);
    if(joystick)target=reinterpret_cast<gui::GuiWindowContainerRecord*>(inputEvent.data.joystick.value);
    auto& registry=owner.state.windows;
    if(!target) {
        for(std::int32_t i=0;i<registry.count;++i) {
            auto* window=reinterpret_cast<gui::GuiWindowContainerRecord**>(registry.data)[i];
            if(window) {const auto result=owner.windows.dispatch(owner.windows.context,window,event);
                if(result)return result;}
        }
        return 0;
    }
    std::int32_t found=0;
    for(;found<registry.count;++found)
        if(reinterpret_cast<gui::GuiWindowContainerRecord**>(registry.data)[found]==target)break;
    if(found>=registry.count)return 0;
    if(!pc) {
        if(!joystick)return owner.windows.dispatch(owner.windows.context,target,event);
        ClassReference argument(owner.eventNames,owner.eventTypes.otherJoystick);
        BorrowedInputEvent converted(owner.eventNames,argument.value,inputEvent,true);
        return owner.windows.dispatch(owner.windows.context,target,converted.value);
    }
    const bool keyboard=same(inputEvent.action,owner.eventTypes[input::InputEventName::KeyboardUp])||
        same(inputEvent.action,owner.eventTypes[input::InputEventName::KeyboardDown])||
        same(inputEvent.action,owner.eventTypes[input::InputEventName::KeyboardRepeat]);
    if(keyboard) {
        BorrowedInputEvent converted(owner.eventNames,owner.eventTypes.otherPc[2],inputEvent,false);
        return owner.windows.dispatch(owner.windows.context,target,converted.value);
    }
    ClassReference action(owner.eventNames,inputEvent.action);
    struct ButtonClasses {input::InputEventName down,up,doubleDown,doubleUp;};
    const ButtonClasses buttons[3]{
        {input::InputEventName::MouseLeftDown,input::InputEventName::MouseLeftUp,
         input::InputEventName::MouseLeftDoubleDown,input::InputEventName::MouseLeftDoubleUp},
        {input::InputEventName::MouseRightDown,input::InputEventName::MouseRightUp,
         input::InputEventName::MouseRightDoubleDown,input::InputEventName::MouseRightDoubleUp},
        {input::InputEventName::MouseMiddleDown,input::InputEventName::MouseMiddleUp,
         input::InputEventName::MouseMiddleDoubleDown,input::InputEventName::MouseMiddleDoubleUp}};
    for(std::int32_t i=0;i<3;++i) {
        if(!same(action.value,owner.eventTypes[buttons[i].down])&&
            !same(action.value,owner.eventTypes[buttons[i].up]))continue;
        input::GuiMouseCoordinates point;
        inputEvent.data.pc.mouse->Position(point.x,point.y);
        const auto* down=&owner.eventTypes.ids[static_cast<unsigned>(buttons[i].down)];
        const auto* doubleDown=&owner.eventTypes.ids[static_cast<unsigned>(buttons[i].doubleDown)];
        const auto* doubleUp=&owner.eventTypes.ids[static_cast<unsigned>(buttons[i].doubleUp)];
        ProcessGameGuiDoubleClick(hub,&action.value,hub->buttonTimes+i,&point,
            down,doubleDown,doubleUp,hub->doubleClick+i);
        break;
    }
    //005cbd59 selects the action before construction, retaining only that ID.
    BorrowedInputEvent converted(owner.eventNames,owner.eventTypes.otherPc[0],inputEvent,
        false,action.value!=-1?&action.value:nullptr);
    return owner.windows.dispatch(owner.windows.context,target,converted.value);
}
std::uint32_t IsGameGuiInputHubClass(std::int32_t consumed) {
    auto& owner=GameGuiInputHubServices::Required();
    ClassReference argument(owner.handlerNames,consumed,false);
    const auto* name=owner.handlerNames->Name(consumed);
    ClassReference own(owner.handlerNames,owner.state.ownClass);
    if(name==owner.handlerNames->Name(own.value))return 1;
    ClassReference copy(owner.handlerNames,consumed);
    const auto* copiedName=owner.handlerNames->Name(consumed);
    bool result;
    {ClassReference base(owner.handlerNames,owner.state.baseClass);
        result=copiedName==owner.handlerNames->Name(base.value);}
    return result;
}
std::int32_t* AcquireGameGuiInputHubClass(std::int32_t* output) {
    auto& owner=GameGuiInputHubServices::Required();*output=owner.state.ownClass;
    owner.handlerNames->AddRef(*output);return output;
}
void PushGameGuiInputHub(lua_State* state,NativeGameGuiInputHub* value) {
    if(!value) {lua_pushnil(state);return;}
    *static_cast<NativeGameGuiInputHub**>(lua_newuserdata(state,4))=value;
    lua_pushliteral(state,"EventHandlerHub");lua_gettable(state,LUA_REGISTRYINDEX);
    lua_setmetatable(state,-2);value->luaOwned=0;
}
void ProcessGameGuiDoubleClick(NativeGameGuiInputHub* hub,std::int32_t* action,
    std::uint32_t* lastTime,const input::GuiMouseCoordinates* point,
    const std::int32_t* down,const std::int32_t* doubleDown,
    const std::int32_t* doubleUp,std::uint8_t* flag) { //005cb4bc,RET1c
    float distanceSquared;
    __asm {
        mov eax,point
        mov ecx,hub
        fld dword ptr [eax]
        fsub dword ptr [ecx+4ch]
        fld dword ptr [eax+4]
        fxch st(1)
        fmul st(0),st(0)
        fxch st(1)
        fsub dword ptr [ecx+50h]
        fmul st(0),st(0)
        faddp st(1),st(0)
        fstp distanceSquared
    }
    const auto now=timeGetTime(); //00793d3c; no engine elapsed-time baseline
    const auto elapsed=static_cast<std::int32_t>(now-*lastTime); //native signed CMP
    auto& owner=GameGuiInputHubServices::Required();
    const auto same=[&](std::int32_t first,std::int32_t second) {
        const auto* name=owner.eventNames->Name(first);return name==owner.eventNames->Name(second);
    };
    if(elapsed>hub->doubleClickMilliseconds||distanceSquared>hub->doubleClickDistance) {
        *flag=0;
    } else if(same(*action,*down)||*flag!=0) {
        const auto* selected=same(*action,*down)?doubleDown:doubleUp;
        const auto old=*action;const auto next=*selected;
        *action=next;owner.eventNames->AddRef(next);
        if(old!=-1)owner.eventNames->Release(old);
        *flag=1;
    }
    //After conversion to double-down it is no longer the down class, so the
    //stored time/point are updated only by an unconverted down event.
    if(same(*action,*down)) {
        *lastTime=now;
        std::memcpy(&hub->lastX,&point->x,4);std::memcpy(&hub->lastY,&point->y,4);
    }
}
}
