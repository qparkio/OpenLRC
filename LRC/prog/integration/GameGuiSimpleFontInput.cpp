#include "GameGuiSimpleFontInput.h"
#include "GameGuiManager.h"
#include "GameGuiHotkeys.h"
#include "GameGuiDrawPrimitives.h"
#include "GameGuiPictureCatalog.h"
#include "GameCurrentScene.h"
#include "GameFlyScene.h"
#include "GameApplicationProcess.h"
#include "recovery/physical_materials.h"
#include "core/RecoveredBinaryFont.h"
#include <cfloat>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace math=gui::text_arithmetic;
GameGuiSimpleFontInputServices* activeSimpleFont;
// Exact original literals00A03390..00A03448. Ghidra identifier underscores are not filename/event bytes.
const char* const shortcutNames[13]={"system/quit","game/modeswitch","game/setup_accel",
    "game/wire","game/use_fog","game/fog_rb","game/screenshot","game/cubeshot",
    "game/screenmovie","csedit/show","csedit/hide","gui/togglerender","game/restart_hdr"};
foundation::GlobalNameMap*& eventNames() {return GameGuiInputHubServices::Required().eventNames;}
struct ClassReference {
    std::int32_t& value;
    ~ClassReference() noexcept(false) {if(value!=-1)eventNames()->Release(value);}
};
struct StackEventReference {
    events::EventRecord& value;
    ~StackEventReference() noexcept(false) {
        value.virtualTable=0x009d6218;
        if(value.eventClass!=-1)eventNames()->Release(value.eventClass);
    }
};
gui::WidgetEventFallbackRecord& rootRecord(gui::ConsoleWidgetRecord* root) {
    return *reinterpret_cast<gui::WidgetEventFallbackRecord*>(root);
}
std::int32_t __cdecl forwardSimpleFont(void* value,events::EventRecord& event,
    events::EventHubStorage& sender) { //005cc094 common secondary-handler forward
    auto* owner=reinterpret_cast<NativeGameGuiSimpleFontInput*>(
        static_cast<unsigned char*>(value)-4);
    return HandleGameGuiSimpleFontInput(owner,event,&sender);
}
//All GUI events here are produced by frozen OwnGuiMouseSnapshot or the
//GuiInputDeviceAdapter. Their Button(i) returns exactly bit i of the original
//DWORD, for every i in[0,31]. No semantic C++ object is overlaid with raw ABI.
//Read again after scene callbacks, as native snapshot virtual+08 does.
std::uint32_t snapshotButtons(input::ButtonState& snapshot) {
    if(auto* live=dynamic_cast<input::GuiInputDeviceAdapter*>(&snapshot))
        return input::GuiMouseButtons(live->Record()); //one backend read,not32live queries
    std::uint32_t result=0;
    for(std::uint32_t i=0;i<32;++i)
        result|=(snapshot.Button(static_cast<std::int32_t>(i))!=0?1u:0u)<<i;
    return result;
}
input::GuiInputDriverRecord& currentMouseRecord(GameGuiSimpleFontInputServices& self) {
    auto* current=self.input.devices.mouse(self.input.devices.context);
    auto* adapter=dynamic_cast<input::GuiInputDeviceAdapter*>(current);
    if(!adapter)throw std::logic_error("Current GUI mouse needs its canonical native device adapter");
    return adapter->Record();
}
//This observed cursor dispatch prefix is shared by the actual cursor manager.
//The menu's shorter NativeMenuDialogMethods intentionally declares only+0c.
struct CursorMethods {
    void (__thiscall* destroy)(NativeMenuDialog*,std::uint32_t);
    void (__thiscall* update)(NativeMenuDialog*,const gui::GuiTextPoint*,const gui::WidgetGeometryMetrics*);
    void (__thiscall* advance)(NativeMenuDialog*,float);
    void (__thiscall* value)(NativeMenuDialog*,const std::int32_t*);
    void (__thiscall* unused)(NativeMenuDialog*,std::uint32_t);
    std::uint32_t (__thiscall* available)(NativeMenuDialog*);
};
const CursorMethods& cursorDispatch(NativeMenuDialog* value) {
    return *reinterpret_cast<const CursorMethods*>(value->methods);
}
std::int32_t truncateToInteger(math::Extended value) {
    std::uint16_t previous,current;std::int32_t result;
    __asm fnstcw previous
    current=static_cast<std::uint16_t>(previous|0x0c00u);
    __asm fldcw current
    __asm fld tbyte ptr value
    __asm fistp result
    __asm fldcw previous
    return result;
}
std::int32_t signedBits(std::uint32_t bits) {std::int32_t result;std::memcpy(&result,&bits,4);return result;}
void __fastcall frameUpdate(NativeGameGuiSimpleFontInput* self,void*,std::int32_t value) {
    UpdateGameGuiSimpleFontInput(self,nullptr,value);
}
void __fastcall frameBegin(NativeGameGuiSimpleFontInput*,void*) {BeginGameGuiSimpleFontFrame();}
void __fastcall frameRender(NativeGameGuiSimpleFontInput* self,void*,std::uint32_t value) {
    RenderGameGuiSimpleFontInput(self,nullptr,value);
}
void __fastcall unusedTwo(NativeGameGuiSimpleFontInput*,void*,std::uint32_t,std::uint32_t) {} //70310c
void __fastcall unusedOne(NativeGameGuiSimpleFontInput*,void*,std::uint32_t) {} //4010c4
void __fastcall frameStatistics(NativeGameGuiSimpleFontInput* self,void*,float a,float b,float c) {
    DrawGameGuiSimpleFontStatistics(self,nullptr,a,b,c);
}
std::uint32_t __fastcall available(NativeGameGuiSimpleFontInput*,void*) {return 1;} //525288
const NativeGameGuiSimpleFontMethods simpleFontMethods={
    reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::update)>(frameUpdate),
    reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::beginFrame)>(frameBegin),
    reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::render)>(frameRender),
    reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::unused0c)>(unusedTwo),
    reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::unused10)>(unusedOne),
    reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::statistics)>(frameStatistics),
    reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::available)>(available)};
NativeGameGuiSimpleFontInput* createSimpleFont(GameGuiSimpleFontInputServices& self) {
    auto* allocator=self.foundation.Manager2Allocator(); //captured009b6a2c,no lazy initialization
    auto* result=static_cast<NativeGameGuiSimpleFontInput*>(allocator->methods->allocate(allocator,0x50));
    if(result) {
        result->methods=&simpleFontMethods;result->handler.virtualTable=0x00a03358;
        for(auto& id:result->classes)id=-1; //48f1e4,array ctor7bebc9
        //Lua word08,shortcut0c,width44,height48,buttons4c stay untouched.
    }
    return result;
}
void initializeModule(foundation::InitializationModule&) {InitializeGameGuiSimpleFontInput();}
void shutdownModule(foundation::InitializationModule&) {ShutdownGameGuiSimpleFontInput();}
const char* moduleName(foundation::InitializationModule&) {return "new_gui";} //a0348c/70517c
void appendRenderMessage(GameGuiSimpleFontInputServices& self,bool print) {
    auto* allocator=self.foundation.StringAllocator();
    NativeScoreString text={0,0,nullptr,allocator};
    struct Cleanup {NativeScoreString& value;~Cleanup() noexcept(false) {
        if(value.characters)value.allocator->methods->release(value.allocator,value.characters);}} cleanup{text};
    const char* state=self.state.renderEnabled?"enabled":"disabled";
    auto* destination=static_cast<char*>(allocator->methods->reallocate(allocator,nullptr,1));
    const auto capacity=allocator->methods->blockSize(allocator,destination); //even null
    if(destination) {
        text.count=1;text.characters=destination;text.capacity=capacity;*destination=0;
        self.foundation.AppendFormatString(text,0x40,"gui render is %s now\n",
            foundation::FormatArguments32{reinterpret_cast<const unsigned char*>(&state)});
    }
    if(print)console::WriteConsoleText(self.console,
        text.characters&&text.count>0?text.characters:"");
}
void drawText(const char* text) {
    auto& self=GameGuiSimpleFontInputServices::Required();
    gui::DrawGuiText(self.drawing.text,self.drawing.textDrawing,text,-1);
}
void setCursor(float x,float y) {
    gui::SetGuiTextCursor(GameGuiRendererServices::Required().state.cursor,{x,y});
}
void setColor(std::uint32_t value) {gui::SetGuiDrawColor(GameGuiRendererServices::Required().state.draw,value);}
void drawFormatted(std::int32_t index,const char* name,const char* className) {
    auto& self=GameGuiSimpleFontInputServices::Required();
    struct Arguments {std::int32_t index;const char* name;const char* className;} arguments{index,name,className};
    gui::GuiFormattedTextBindings binding{&self,
        [](void*,char* destination,std::uint32_t count,const char* format,void* args) {
            auto crt=console::CrtConsoleFormatting();
            return crt.vformat(crt.context,destination,count,format,static_cast<unsigned char*>(args));},
        [](void* value,const char* text,std::int32_t length) {
            auto& owner=*static_cast<GameGuiSimpleFontInputServices*>(value);
            gui::DrawGuiText(owner.drawing.text,owner.drawing.textDrawing,text,length);}};
    gui::DrawGuiFormattedArguments(self.drawing.formattedBuffer,binding,"%d: %s",&arguments);
}
void drawStatisticText(math::Extended x) {
    auto& self=GameGuiSimpleFontInputServices::Required();
    const auto whiteX=math::Store(x); //FST does not pop original extended x
    setCursor(math::Store(math::AddMemory(x,2.f)),22.f);
    setColor(0xff000000);drawText(self.drawing.statisticsBuffer);
    setCursor(whiteX,20.f);setColor(0xffffffff);drawText(self.drawing.statisticsBuffer);
}
}
GameGuiSimpleFontInputServices::GameGuiSimpleFontInputServices(GameGuiSimpleFontInputState state,
    GameGuiSimpleFontDrawing drawing,GameGuiMaterialDisplayState materialDisplay,
    GameFoundationBridge& foundation,input::InputEventRuntime& input,
    input::GuiInputModule& keyboard,input::GuiInputModule& mouse,
    input::GuiShortcutCreationContext& shortcutCreation,foundation::ModuleRegistry& modules,
    console::ConsoleDisplayState& console,cutscene::EditorShowGlobals& editor)
    :state(state),drawing(drawing),materialDisplay(materialDisplay),foundation(foundation),input(input),
     keyboard(keyboard),mouse(mouse),shortcutCreation(shortcutCreation),modules(modules),console(console),editor(editor) {}
GameGuiSimpleFontInputServices::~GameGuiSimpleFontInputServices() {Deactivate();}
void GameGuiSimpleFontInputServices::Activate() {
    if(activeSimpleFont&&activeSimpleFont!=this)throw std::logic_error("Game SimpleFontInput owner already active");
    activeSimpleFont=this;
}
void GameGuiSimpleFontInputServices::Deactivate() noexcept {if(activeSimpleFont==this)activeSimpleFont=nullptr;}
GameGuiSimpleFontInputServices& GameGuiSimpleFontInputServices::Required() {
    if(!activeSimpleFont)throw std::logic_error("Game SimpleFontInput owner is not active");return *activeSimpleFont;
}
foundation::InitializationModule* GameGuiSimpleFontInputServices::ModuleBinding(foundation::ModuleRecord* record) {
    if(!record)throw std::bad_alloc(); //native Register(NULL) cannot produce an initialized module
    if(!moduleBinding_||&moduleBinding_->record!=record)
        moduleBinding_=std::make_unique<foundation::InitializationModule>(foundation::InitializationModule{
            *record,this,moduleName,initializeModule,shutdownModule});
    return moduleBinding_.get();
}
void RegisterGameGuiSimpleFontInput() { //7055ec,registration happens on every call
    auto& self=GameGuiSimpleFontInputServices::Required();
    input::InitializeMessageBuffer(self.input.messages);self.state.inputEnabled=1;
    self.keyboard.Install();self.mouse.Install();
    auto* module=self.state.module;
    if(!module) {
        auto* allocator=self.foundation.Manager2Allocator();
        module=static_cast<foundation::ModuleRecord*>(allocator->methods->allocate(allocator,0x10));
        if(module){foundation::ConstructMaskedModule(*module,0x21,100);module->virtualTable=0x00a03374;}
        self.state.module=module;
    }
    self.modules.Register(self.ModuleBinding(module));
    if(!self.state.owner)self.state.owner=createSimpleFont(self);
    PublishGameGuiSimpleFontInput(); //second allocation attempt after first returned null
}
void PublishGameGuiSimpleFontInput() { //7056f8
    auto& self=GameGuiSimpleFontInputServices::Required();
    auto* value=self.state.owner;
    if(!value){value=createSimpleFont(self);self.state.owner=value;}
    self.state.frameReceiver=value;
}
void DestroyGameGuiSimpleFontModule(foundation::ModuleRecord* module,std::uint32_t flags) { //703f5c
    foundation::DestroyModuleBase(*module);
    if(flags&1)GameGuiSimpleFontInputServices::Required().foundation.ReleaseAnyMemory(module);
}
void DestroyGameGuiSimpleFontInput(NativeGameGuiSimpleFontInput* value,std::uint32_t flags) {
    std::int32_t remaining=13;
    bool armed=true;
    struct Cleanup {NativeGameGuiSimpleFontInput& value;std::int32_t& remaining;bool& armed;
        ~Cleanup() noexcept(false) {
            if(!armed)return;
            while(remaining){const auto id=value.classes[--remaining];if(id!=-1)eventNames()->Release(id);}
            value.handler.virtualTable=0x009d6228;}} cleanup{*value,remaining,armed};
    while(remaining){const auto id=value->classes[--remaining];if(id!=-1)eventNames()->Release(id);}
    value->handler.virtualTable=0x009d6228;
    armed=false;
    if(flags&1)GameGuiSimpleFontInputServices::Required().foundation.ReleaseAnyMemory(value);
    //Shortcut set is removed by module shutdown, not by this destructor.
}
void InitializeGameGuiSimpleFontInput() { //705184
    auto& self=GameGuiSimpleFontInputServices::Required();
    auto& windows=GameGuiWindowServices::Required();
    self.state.window=CreateGameGuiWindow(windows.state.currentWindow);
    auto* secondary=self.state.owner?&self.state.owner->handler:nullptr;
    auto runtime=windows.Runtime(*self.state.window);
    events::AppendEventHandler(self.state.window->hub.before,secondary,forwardSimpleFont,8,runtime.bindings);
    auto& parameters=GameGuiRendererServices::Required().state.parameters;
    self.state.window->metrics.values[0]=truncateToInteger(gui::GetGuiViewportWidth(parameters));
    self.state.window->metrics.values[1]=truncateToInteger(gui::GetGuiViewportHeight(parameters));
    gui::GuiTextPoint metrics;
    gui::GetGuiTextFontMetrics(GameGuiFontServices::Required().state.fonts,metrics,-1);
    self.state.window->metrics.values[2]=truncateToInteger(math::Load(metrics.x));
    self.state.window->metrics.values[3]=truncateToInteger(math::Load(metrics.y));
    SetGameMouseBounds(0,0,self.state.window->metrics.values[0]-1,self.state.window->metrics.values[1]-1);
    self.state.root=self.state.window->root;
    {events::EventRecord event;events::InitializeEvent(event,self.state.coordinateEvent,*eventNames());
     event.handler=self.state.root;StackEventReference cleanup{event};
     windows.context.dispatchWidget(windows.context.services,*self.state.root,event,self.state.root);}
    auto* owner=self.state.owner;auto* root=self.state.root;
    owner->width=rootRecord(root).metrics->values[0];owner->height=rootRecord(root).metrics->values[1];
    input::GuiMouseCoordinates position{
        math::Store(math::FromInteger(owner->width/2)),math::Store(math::FromInteger(owner->height/2))};
    input::SetGuiMousePosition(currentMouseRecord(self),position);owner->previousMouseButtons=0;
    InitializeGameGuiGlobalShortcuts(*owner,*eventNames(),self.shortcutCreation);
    self.drawing.log.Clear();
}
void ShutdownGameGuiSimpleFontInput() { //7055bc
    auto& self=GameGuiSimpleFontInputServices::Required();auto* owner=self.state.owner;
    self.drawing.log.Clear();input::RemoveGuiShortcutSet(owner->shortcuts,GameInputShortcutServices::Required().runtime);
    owner->shortcuts=nullptr;
    DestroyGameGuiWindowByHandle(GameGuiWindowServices::Required().state.currentWindow);
    ClearGameGuiPictureCatalog(); //006fa9d4
}
void __fastcall UpdateGameGuiSimpleFontInput(NativeGameGuiSimpleFontInput*,void*,std::int32_t milliseconds) {
    auto& self=GameGuiSimpleFontInputServices::Required();
    if(milliseconds) {
        auto* hub=GameGuiInputHubServices::Required().state.hub; //capture before arithmetic and event construction
        const auto seconds=math::Store(math::Divide(math::FromInteger(milliseconds),math::Load(1000.f)));
        if(hub) {
            struct TimeEvent:events::EventRecord {float seconds;std::uint32_t untouched18;};
            TimeEvent event;events::InitializeEvent(event,self.state.timeEvent,*eventNames());
            event.virtualTable=0x00a02db8;event.seconds=seconds;StackEventReference cleanup{event};
            DispatchGameGuiInputHub(hub,event);
        }
        if(auto* dialog=GameMenuServices::Required().state.dialog)cursorDispatch(dialog).advance(dialog,seconds);
        self.drawing.log.Update(seconds);
    }
    for(;;) {
        auto* hub=GameGuiInputHubServices::Required().state.hub; //capture before ReadNextInputEvent
        auto* event=input::ReadNextInputEvent(self.input);if(!event)break;
        if(hub)DispatchGameGuiInputHub(hub,*event);
        if(event->virtualTable==0x009e5510)input::DeleteJoystickInputEvent(event,1,self.input);
        else input::DeletePcInputEvent(event,1,self.input);
    }
    if(auto* scene=GameCurrentScene())GameExtendedSceneDispatch(*scene).update(scene); //no dt argument
}
void BeginGameGuiSimpleFontFrame() { //704250
    auto& state=GameGuiSimpleFontInputServices::Required().state;
    BeginGameGuiSimpleFontFrame(state.beginFrame,state.frameCount,state.secondaryCount,state.thirdCount);
}
void BeginGameGuiSimpleFontFrame(NativeGameGuiBeginFrame* painter,std::uint32_t& first,
    std::uint32_t& second,std::uint32_t& third) {
    if(painter)painter->methods->begin(painter);
    if(auto* scene=GameCurrentScene())DispatchGameSceneBeginFrame(scene,first,second);
    first=0;second=0;third=0;
}
void __fastcall RenderGameGuiSimpleFontInput(NativeGameGuiSimpleFontInput*,void*,std::uint32_t) { //70428c,RET4
    auto& self=GameGuiSimpleFontInputServices::Required();if(!self.state.renderEnabled)return;
    input::GuiMouseCoordinates mousePosition;input::GuiMousePosition(currentMouseRecord(self),mousePosition);
    auto* scene=GameCurrentScene();
    if(scene){fonts::PrepareGuiFontDrawing(self.drawing.coreFonts,self.drawing.coreDraw,self.drawing.coreContext);
        GameExtendedSceneDispatch(*scene).render(scene);}
    auto* metrics=rootRecord(self.state.root).metrics; //native dereferences root before its later null test
    BeginGameGuiDrawing(metrics->values[0],metrics->values[1]);
    if(auto* root=self.state.root) {
        events::EventRecord event;events::InitializeEvent(event,self.state.drawEvent,*eventNames());
        StackEventReference cleanup{event};auto& windows=GameGuiWindowServices::Required();
        windows.context.dispatchWidget(windows.context.services,*root,event,nullptr);
    }
    if(!scene||GameExtendedSceneDispatch(*scene).showCursor(scene)) {
        auto* dialog=GameMenuServices::Required().state.dialog;
        if(dialog&&static_cast<std::uint8_t>(input::QueryGuiMouseBackend(currentMouseRecord(self)))&&
            static_cast<std::uint8_t>(cursorDispatch(dialog).available(dialog))) {
            dialog=GameMenuServices::Required().state.dialog;
            gui::GuiTextPoint point{mousePosition.x,mousePosition.y};
            cursorDispatch(dialog).update(dialog,&point,self.state.root?rootRecord(self.state.root).metrics:nullptr);
        }
    }
    gui::RenderScreenLog(self.drawing.logState,self.drawing.logDrawing);
    DrawGameGuiPhysicalMaterials(0);EndGameGuiDrawing();
}
void __fastcall DrawGameGuiSimpleFontStatistics(NativeGameGuiSimpleFontInput*,void*,float first,float second,float fps) {
    auto& self=GameGuiSimpleFontInputServices::Required();BeginGameGuiDrawing(0,0);
    auto& parameters=GameGuiRendererServices::Required().state.parameters;
    std::sprintf(self.drawing.statisticsBuffer,"%.1f",static_cast<double>(first));
    auto rectangle=gui::MeasureGuiText(self.drawing.measurement,self.drawing.statisticsBuffer,-1);
    const auto label=gui::MeasureGuiText(self.drawing.measurement,"9999.99",-1);
    const float labelWidth=math::Store(math::Subtract(math::Load(label.right),math::Load(label.left)));
    auto width=math::Subtract(math::Load(rectangle.right),math::Load(rectangle.left));
    auto x=math::Add(gui::GetGuiRendererScaleX(parameters),math::SubtractFromMemory(-25.f,width));
    x=math::Subtract(x,math::Add(math::Load(labelWidth),math::Load(labelWidth)));
    drawStatisticText(x);
    std::sprintf(self.drawing.statisticsBuffer,"%.1f",static_cast<double>(second));
    rectangle=gui::MeasureGuiText(self.drawing.measurement,self.drawing.statisticsBuffer,-1);
    width=math::Subtract(math::Load(rectangle.right),math::Load(rectangle.left));
    x=math::Add(gui::GetGuiRendererScaleX(parameters),
        math::Subtract(math::SubtractFromMemory(-25.f,width),math::Load(labelWidth)));
    drawStatisticText(x);
    std::sprintf(self.drawing.statisticsBuffer,"%.1ffps",static_cast<double>(fps));
    rectangle=gui::MeasureGuiText(self.drawing.measurement,self.drawing.statisticsBuffer,-1);
    width=math::Subtract(math::Load(rectangle.right),math::Load(rectangle.left));
    x=math::Add(gui::GetGuiRendererScaleX(parameters),math::SubtractFromMemory(-5.f,width));
    drawStatisticText(x);EndGameGuiDrawing();
}
std::int32_t HandleGameGuiSceneInput(NativeGameGuiSimpleFontInput* owner,input::InputEvent& inputEvent,
    std::int32_t shortcut,foundation::GlobalNameMap* names,input::InputEventTypes& types) {
    auto* scene=GameCurrentScene();
    if(!scene)return 0;
    const auto* currentClass=names->Name(inputEvent.eventClass);
    if(currentClass==names->Name(types.otherPc[0])) {
        float x,y;inputEvent.data.pc.mouse->Position(x,y);
        const auto buttons=snapshotButtons(*inputEvent.data.pc.mouse);
        const auto handled=GameExtendedSceneDispatch(*scene).mouse(scene,x,y,buttons,owner->previousMouseButtons,&inputEvent);
        owner->previousMouseButtons=snapshotButtons(*inputEvent.data.pc.mouse);
        if(handled)return 1;
    } else if(currentClass==names->Name(types.otherPc[2])) {
        const auto* action=names->Name(inputEvent.action);
        const auto down=action!=names->Name(types[input::InputEventName::KeyboardUp]);
        if(GameExtendedSceneDispatch(*scene).key(scene,inputEvent.data.pc.button,down,&inputEvent))return 1;
    }
    return shortcut!=-1&&DispatchGameSceneShortcut(scene,&shortcut)?1:0;
}
void InitializeGameGuiGlobalShortcuts(NativeGameGuiSimpleFontInput& owner,
    foundation::GlobalNameMap& names,input::GuiShortcutCreationContext& creation) {
    for(std::int32_t index=0;index<13;++index) {
        const auto old=owner.classes[index];owner.classes[index]=names.Acquire(shortcutNames[index]);
        if(old!=-1)names.Release(old);
    }
    owner.shortcuts=input::CreateGuiShortcutSet("gameGui",owner.classes,13,creation);
    input::EnableGuiShortcutSet(owner.shortcuts,GameInputShortcutServices::Required().runtime);
}
void ReleaseGameGuiGlobalShortcuts(NativeGameGuiSimpleFontInput& owner,foundation::GlobalNameMap& names) {
    if(owner.shortcuts) {
        input::RemoveGuiShortcutSet(owner.shortcuts,GameInputShortcutServices::Required().runtime);
        owner.shortcuts=nullptr;
    }
    for(auto& id:owner.classes) {if(id!=-1)names.Release(id);id=-1;}
}
bool HandleGameGuiShortcutDialogInput(NativeGameGuiSimpleFontInput& owner,std::int32_t shortcut,
    foundation::GlobalNameMap& names,std::uint8_t& accelerators) {
    if(shortcut<0||owner.classes[2]<0||names.Name(shortcut)!=names.Name(owner.classes[2]))return false;
    //007046CC: this branch returns before scene forwarding, with result0.
    const bool opening=accelerators==0;
    if(opening)InstallGameGuiShortcutDialog("gui/shortcutdlg.gui");
    else StopGameGuiShortcutDialog();
    accelerators=opening?1:0;
    return true;
}
std::int32_t HandleGameGuiSimpleFontInput(NativeGameGuiSimpleFontInput* owner,events::EventRecord& event,void*) {
    auto& self=GameGuiSimpleFontInputServices::Required();
    auto& inputEvent=reinterpret_cast<input::InputEvent&>(event);
    auto shortcut=input::FindGuiShortcut(inputEvent,GameInputShortcutServices::Required().runtime);
    ClassReference cleanup{shortcut};
    auto matches=[&](std::int32_t index){const auto* left=eventNames()->Name(shortcut);
        return left==eventNames()->Name(owner->classes[index]);};
    if(matches(0)){self.foundation.Diagnostics().Exit(0);return 1;}
    if(matches(11)){self.state.renderEnabled=!self.state.renderEnabled;
        appendRenderMessage(self,true);appendRenderMessage(self,false);return 1;}
    if(matches(1)){ToggleGameFlyScene();return 0;}
    if(HandleGameGuiShortcutDialogInput(*owner,shortcut,*eventNames(),self.state.accelerators))return 0;
    if(matches(3)){self.state.wire=!self.state.wire;return 0;}
    if(matches(4)){self.state.useFog=!self.state.useFog;return 0;}
    if(matches(5)){self.state.fogRB=!self.state.fogRB;return 0;}
    if(matches(6)){self.state.screenshot=1;return 0;}
    if(matches(7)){self.state.cubeScreenshot=1;return 0;}
    if(matches(8)){self.state.screenMovie=!self.state.screenMovie;return 0;}
    if(matches(12)){self.state.restartHdr=1;return 0;}
    if(matches(9)){cutscene::ShowCutsceneEditor(self.editor);return 1;}
    if(matches(10)){input::DisableGuiShortcutSet(self.editor.shortcuts,self.editor.input.registry);
        dagor::script::callTableFunctionIfPresent(self.editor.state,"csedit","Hide");return 1;}
    if(HandleGameGuiSceneInput(owner,inputEvent,shortcut,eventNames(),self.input.types))return 1;
    auto* hub=GameGuiInputHubServices::Required().state.hub;
    if(shortcut!=-1&&hub) {
        events::PassUpEventRecord pass;events::InitializeEvent(pass,shortcut,*eventNames());
        StackEventReference eventCleanup{pass};return DispatchGameGuiInputHub(hub,pass);
    }
    return 0;
}
std::uint32_t IsGameGuiSimpleFontInputHandlerClass(std::int32_t consumed) {
    auto& self=GameGuiInputHubServices::Required();
    const char* left=self.handlerNames->Name(consumed);
    const auto own=self.state.baseClass;self.handlerNames->AddRef(own);
    const auto matches=left==self.handlerNames->Name(own);
    if(own!=-1)self.handlerNames->Release(own);
    if(consumed!=-1)self.handlerNames->Release(consumed);
    return matches;
}
std::int32_t* AcquireGameGuiSimpleFontInputHandlerClass(std::int32_t* output) {
    auto& self=GameGuiInputHubServices::Required();
    *output=self.state.baseClass;self.handlerNames->AddRef(*output);return output;
}
void PushGameGuiSimpleFontInputHandler(lua_State* lua,NativeGameGuiSimpleFontInput* owner) {
    auto& foundation=GameGuiSimpleFontInputServices::Required().foundation;
    events::EventLuaContext context{&foundation.CapturedAllocator(foundation.StringAllocator())};
    events::PushHandlerNodeLua(lua,owner?&owner->handler:nullptr,context);
}
gui::GuiTextRectangle& __fastcall GameGuiGlyphRectangle(std::uint32_t character) { //5cf66c
    auto& state=GameGuiSimpleFontInputServices::Required().drawing.measurement;
    if(!(state.scratchFlags&1)){state.scratchFlags|=1;state.scratch={FLT_MAX,FLT_MAX,-FLT_MAX,-FLT_MAX};}
    const auto index=static_cast<std::uint8_t>(character);
    const auto* glyphs=reinterpret_cast<const fonts::Glyph*>(state.fonts.selected->font.glyphs.data);
    const auto height=state.fonts.selected->font.metrics[2];
    state.scratch.left=0.f;
    state.scratch.top=math::Store(math::FromInteger(signedBits(0u-height)));
    state.scratch.right=math::Store(math::FromInteger(glyphs[index].advance));state.scratch.bottom=0.f;
    return state.scratch;
}
void __fastcall DrawGameGuiPhysicalMaterials(std::uint8_t beginDrawing) { //6c4594
    auto& self=GameGuiSimpleFontInputServices::Required();auto& state=self.materialDisplay;
    if(!state.enabled||!state.sourceEnabled||!state.show)return;
    if(beginDrawing)BeginGameGuiDrawing(0,0);
    const auto count=state.materials.MaterialCount();
    auto rect=GameGuiGlyphRectangle('W');
    auto width=math::Subtract(math::Load(rect.right),math::Load(rect.left));
    const auto firstWidth=math::Store(math::AddMemory(math::Multiply(width,math::Load(20.f)),30.f));
    rect=GameGuiGlyphRectangle('W');width=math::Subtract(math::Load(rect.right),math::Load(rect.left));
    const auto secondWidth=math::Store(math::AddMemory(math::Multiply(width,math::Load(10.f)),40.f));
    rect=GameGuiGlyphRectangle('A');const auto extendedHeight=math::Subtract(math::Load(rect.bottom),math::Load(rect.top));
    const auto height=math::Store(extendedHeight);
    const auto right=math::Store(math::AddMemory(math::Load(firstWidth),40.f));
    const auto bottom=math::Store(math::Add(extendedHeight,math::AddMemory(
        math::Multiply(math::AddMemory(extendedHeight,10.f),math::FromInteger(count-1)),40.f)));
    auto& primitives=GameGuiDrawPrimitivesServices::Required();
    const std::uint32_t background=0xc8c8c8c8,border=0xc8000000;
    gui::DrawGuiPanel(primitives.state,primitives.drawing,background,border,20.f,20.f,right,bottom,1.f);
    float y=30.f;
    for(std::int32_t index=0;index<count;++index) {
        if(index<count-1) {
            setColor(border);const auto lineY=math::Store(math::AddMemory(math::AddMemory(math::Load(5.f),height),y));
            DrawGameGuiThickLine(30.f,lineY,math::Store(math::AddMemory(math::Load(firstWidth),30.f)),lineY,1.f);
        }
        const auto* material=state.materials.Material(index);
        const auto rowBottom=math::Store(math::AddMemory(math::Load(height),y));
        std::uint32_t materialColor;std::memcpy(&materialColor,&material->color,4);
        gui::DrawGuiPanel(primitives.state,primitives.drawing,materialColor,border,30.f,y,50.f,rowBottom,1.f);
        setColor(0xff000000);
        const auto shadowY=math::Store(math::AddMemory(math::AddMemory(math::Load(1.f),height),y));
        setCursor(71.f,shadowY);
        auto* name=material->name.characters&&material->name.count>0?material->name.characters:"";
        drawFormatted(index,name,state.materials.Owner().ClassName(material->classId));
        setCursor(math::Store(math::AddMemory(math::AddMemory(math::Load(secondWidth),1.f),30.f)),shadowY);
        drawText(state.materials.Owner().ClassName(material->classId));
        std::memcpy(&materialColor,&material->color,4);setColor(materialColor);setCursor(70.f,rowBottom);
        name=material->name.characters&&material->name.count>0?material->name.characters:"";
        drawFormatted(index,name,state.materials.Owner().ClassName(material->classId));
        setCursor(math::Store(math::AddMemory(math::Load(secondWidth),30.f)),rowBottom);
        drawText(state.materials.Owner().ClassName(material->classId));
        y=math::Store(math::Add(math::AddMemory(math::Load(10.f),height),math::Load(y)));
    }
    if(beginDrawing)EndGameGuiDrawing();
}
void __fastcall DrawGameGuiText(const char* text,std::int32_t length) {
    auto& self=GameGuiSimpleFontInputServices::Required();
    gui::DrawGuiText(self.drawing.text,self.drawing.textDrawing,text,length);
}
}
