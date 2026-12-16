#include "GameGuiWindows.h"
#include <stdexcept>
#include <unordered_map>

namespace lrc::game {
namespace {
GameGuiWindowServices* activeWindows;
class WindowBinding {
public:
    WindowBinding(gui::GuiWindowContainerRecord& value,gui::GuiWindowContainerContext& context)
        :record(value),context(context),
        captureContext{context.handlerNames,context.guiNodeClass,record.window,context.services,
            context.isWidget,context.currentMouseDriver,context.dispatchWidget},
        focusContext{context.handlerNames,context.guiNodeClass,record.window,context.services,
            context.isWidget,context.setFocus,context.dispatchWidget},
        inputContext{context.eventNames,context.classes,context.services,context.dispatchWidget} {}
    events::EventHubRuntime Runtime() {
        return {*context.eventNames,context.events.defaultRecords,context.events.globalDelete,
            {this,Capacity,Fallback},&context.eventNames};
    }
    void Construct(std::uint32_t window) { //005ead44
        auto runtime=Runtime();events::ConstructEventHub(record.hub,runtime);hubLive=true;
        record.hub.virtualTable=0x009e9848;
        record.root=nullptr;record.captured=nullptr;record.focused=nullptr;
        record.window=window;record.metrics.values={640,480,8,15};
        try {
            //Host adapters borrow the already constructed record. They make
            //the source virtual fallback callable during root callbacks.
            capture=std::make_unique<gui::GuiCaptureContainer>(CaptureRecord(),captureContext);
            focus=std::make_unique<gui::GuiFocusContainer>(FocusRecord(),focusContext);
            input=std::make_unique<gui::GuiContainerInputRouting>(
                gui::GuiContainerInputState{record.hub,record.root,record.captured,record.focused},inputContext);
            auto* root=context.createRoot(context.services,0x1ac,0.f,0.f,5);
            record.root=reinterpret_cast<gui::ConsoleWidgetRecord*>(root);
            //005eae1d deliberately dereferences the result even after OOM.
            root->geometry.width.metric0Percent=100.f;
            root->geometry.height.metric1Percent=100.f;
            context.propagateMetrics(context.services,*root,&record.metrics);
            capture->InitializeHandlers(runtime,context.eventNames,context.classes.captureGain,context.classes.captureLoss);
            focus->InitializeHandlers(runtime,context.eventNames,context.classes.focusGain,context.classes.focusLoss);
            input->InitializeHandlers(runtime);
        } catch(...) {
            //Ctor EH state0 destroys the EventHub base. The raw root slot is
            //not an owning member cleanup; successful root construction is
            //not followed by a synthetic deletion if registration throws.
            hubLive=false;events::DestroyEventHub(record.hub,0,runtime);throw;
        }
    }
    void Destroy() { //005ea278
        record.hub.virtualTable=0x009e9848;
        if(context.selectedCapture==&CaptureRecord())context.selectedCapture=nullptr;
        if(context.selectedFocus==&FocusRecord())context.selectedFocus=nullptr;
        const auto count=context.registry.count;
        auto** entries=reinterpret_cast<gui::GuiWindowContainerRecord**>(context.registry.data);
        for(std::int32_t i=0;i<count;++i)if(entries[i]==&record){entries[i]=nullptr;break;}
        auto runtime=Runtime();
        try {
            if(record.root)context.deleteRoot(context.services,
                *reinterpret_cast<gui::WidgetEventFallbackRecord*>(record.root),1);
        } catch(...) {
            hubLive=false;events::DestroyEventHub(record.hub,0,runtime);throw;
        }
        hubLive=false;events::DestroyEventHub(record.hub,0,runtime);
        //Raw root remains unchanged while it is deleted; other aliases remain.
    }
    gui::WidgetCaptureContainer& CaptureRecord() noexcept {
        return reinterpret_cast<gui::WidgetCaptureContainer&>(record);
    }
    gui::WidgetFocusContainer& FocusRecord() noexcept {
        return reinterpret_cast<gui::WidgetFocusContainer&>(record);
    }
    gui::GuiWindowContainerRecord& record;
    gui::GuiWindowContainerContext& context;
    gui::GuiCaptureContainerContext captureContext;
    gui::GuiFocusContainerContext focusContext;
    gui::GuiContainerInputContext inputContext;
    std::unique_ptr<gui::GuiCaptureContainer> capture;
    std::unique_ptr<gui::GuiFocusContainer> focus;
    std::unique_ptr<gui::GuiContainerInputRouting> input;
    bool hubLive=false;
private:
    static bool Capacity(void* value,void* block,std::uint32_t bytes) {
        auto& binding=static_cast<WindowBinding*>(value)->context.events.bindings;
        return binding.allocationHasCapacity(binding.context,block,bytes);
    }
    static std::int32_t Fallback(void* value,events::EventHubStorage& hub,events::EventRecord& event) {
        return gui::GuiContainerInputRouting::FallbackCallback(static_cast<WindowBinding*>(value)->input.get(),hub,event);
    }
};
std::int32_t dispatch(void*,gui::GuiWindowContainerRecord* value,events::EventRecord& event) {
    return DispatchGameGuiWindow(value,event);
}
struct HandlerClass {
    foundation::GlobalNameMap*& names;std::int32_t id;
    HandlerClass(foundation::GlobalNameMap*& names,std::int32_t id,bool retain=true)
        :names(names),id(id){if(retain)names->AddRef(id);}
    ~HandlerClass() noexcept(false){if(id!=-1)names->Release(id);}
};
}
struct GameGuiWindowServices::State {
    std::unordered_map<gui::GuiWindowContainerRecord*,std::unique_ptr<WindowBinding>> windows;
    WindowBinding& Find(gui::GuiWindowContainerRecord& value) {
        const auto found=windows.find(&value);
        if(found==windows.end())throw std::logic_error("native GUI window callbacks are not composed");
        return *found->second;
    }
};
GameGuiWindowServices::GameGuiWindowServices(NativeGameGuiWindowState state,GameFoundationBridge& foundation,
    gui::GuiWindowContainerContext& context):state(state),foundation(foundation),context(context),bindings_(std::make_unique<State>()) {}
GameGuiWindowServices::~GameGuiWindowServices(){Deactivate();}
void GameGuiWindowServices::Activate() {
    if(activeWindows&&activeWindows!=this)throw std::logic_error("GUI window services already composed");
    if(&state.windows!=&context.registry||!context.eventNames||!context.handlerNames||
        !context.createRoot||!context.propagateMetrics||!context.deleteRoot||!context.isWidget||
        !context.currentMouseDriver||!context.setFocus||!context.dispatchWidget||
        !context.events.bindings.allocationHasCapacity)
        throw std::logic_error("GUI window services need the actual registry/root/input providers");
    activeWindows=this;
}
void GameGuiWindowServices::Deactivate() noexcept {if(activeWindows==this)activeWindows=nullptr;}
GameGuiWindowServices& GameGuiWindowServices::Required(){
    if(!activeWindows)throw std::logic_error("GUI window services are not composed");return *activeWindows;
}
GameGuiWindowDispatch GameGuiWindowServices::DispatchBinding() noexcept{return {this,dispatch};}
events::EventHubRuntime GameGuiWindowServices::Runtime(gui::GuiWindowContainerRecord& value) {
    return bindings_->Find(value).Runtime();
}
gui::GuiWindowContainerRecord* __fastcall CreateGameGuiWindow(std::uint32_t window) { //ECX HWND
    if(!window)return nullptr;
    auto& owner=GameGuiWindowServices::Required();auto& storage=owner.state.windows;
    auto** entries=reinterpret_cast<gui::GuiWindowContainerRecord**>(storage.data);
    const auto count=storage.count;gui::GuiWindowContainerRecord* value=nullptr;
    for(std::int32_t i=0;i<count;++i)if(entries[i]&&entries[i]->window==window){value=entries[i];break;}
    if(!value) {
        auto* allocator=owner.foundation.TemporaryAllocator();
        value=static_cast<gui::GuiWindowContainerRecord*>(allocator->methods->allocate(allocator,0x5c));
        if(value) {
            try {
                auto binding=std::make_unique<WindowBinding>(*value,owner.context);
                auto* stable=binding.get();owner.bindings_->windows.emplace(value,std::move(binding));
                stable->Construct(window);
            } catch(...) {
                owner.bindings_->windows.erase(value);owner.foundation.ReleaseAnyMemory(value);throw;
            }
        }
    }
    //The native wrapper adds an alias even when it found an existing HWND.
    //Construction/allocator callbacks may have replaced registry storage.
    auto liveCount=storage.count;entries=reinterpret_cast<gui::GuiWindowContainerRecord**>(storage.data);
    std::int32_t at=0;for(;at<liveCount;++at)if(!entries[at])break;
    if(at>=liveCount) {
        gui::GuiWindowContainerRecord* empty=nullptr;
        if(liveCount+1>storage.capacity) {
            auto* allocator=owner.state.allocator;
            const auto capacity=(liveCount+10)/10*10;
            auto* next=static_cast<gui::GuiWindowContainerRecord**>(allocator->methods->reallocate(allocator,entries,capacity*4));
            const auto bytes=allocator->methods->blockSize(allocator,next); //even NULL
            if(next) {
                storage.capacity=bytes/4;storage.data=reinterpret_cast<unsigned char*>(next);
                at=storage.count;next[at]=empty;++storage.count;
            } else at=lrc_score_host::insertArray(reinterpret_cast<void**>(&storage.data),&storage.capacity,
                &storage.count,owner.state.allocator,storage.count,1,4,&empty,10);
        } else {at=liveCount;entries[at]=empty;storage.count=storage.count+1;}
        entries=reinterpret_cast<gui::GuiWindowContainerRecord**>(storage.data);
    }
    entries[at]=value;return value;
}
void DestroyGameGuiWindow(gui::GuiWindowContainerRecord* value,std::uint32_t flags) {
    auto& owner=GameGuiWindowServices::Required();auto& binding=owner.bindings_->Find(*value);
    binding.Destroy();owner.bindings_->windows.erase(value);
    if(flags&1u)owner.foundation.ReleaseAnyMemory(value);
}
void __fastcall DestroyGameGuiWindowByHandle(std::uint32_t window) {
    auto& storage=GameGuiWindowServices::Required().state.windows;
    auto** entries=reinterpret_cast<gui::GuiWindowContainerRecord**>(storage.data);const auto count=storage.count;
    for(std::int32_t i=0;i<count;++i)if(entries[i]&&entries[i]->window==window){DestroyGameGuiWindow(entries[i],1);break;}
}
gui::GuiWindowContainerRecord* __fastcall FindGameGuiWindow(std::uint32_t window) {
    auto& storage=GameGuiWindowServices::Required().state.windows;
    const auto count=storage.count;
    auto** entries=reinterpret_cast<gui::GuiWindowContainerRecord**>(storage.data);
    for(std::int32_t i=0;i<count;++i)if(entries[i]&&entries[i]->window==window)return entries[i];
    return nullptr; //005eafa8 captured table/count, record.window+58
}
std::int32_t DispatchGameGuiWindow(gui::GuiWindowContainerRecord* value,events::EventRecord& event) {
    auto runtime=GameGuiWindowServices::Required().Runtime(*value);return events::DispatchEvent(value->hub,event,runtime);
}
std::uint32_t IsGameGuiWindowClass(std::int32_t consumed) {
    auto& owner=GameGuiWindowServices::Required();HandlerClass argument(owner.context.handlerNames,consumed,false);
    const auto* name=owner.context.handlerNames->Name(consumed);
    HandlerClass own(owner.context.handlerNames,owner.state.windowClass);
    if(name==owner.context.handlerNames->Name(own.id))return 1;
    owner.context.handlerNames->AddRef(consumed);
    return IsGameGuiInputHubClass(consumed);
}
std::int32_t* AcquireGameGuiWindowClass(std::int32_t* output) {
    auto& owner=GameGuiWindowServices::Required();*output=owner.state.windowClass;
    owner.context.handlerNames->AddRef(*output);return output;
}
const char* GameGuiWindowClassName(){return "GuiOsWindow";} //009e9880
}
