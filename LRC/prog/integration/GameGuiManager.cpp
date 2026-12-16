#include "GameGuiManager.h"
#include "ScriptSys/ScriptRuntime.h"
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiManagerServices* activeManager;
NativeGameGuiCursorManager& own(NativeMenuDialog* value) {
    return *reinterpret_cast<NativeGameGuiCursorManager*>(value);
}
void __fastcall destroyThunk(NativeMenuDialog* value,void*,std::uint32_t flags) {
    DestroyGameGuiCursorManager(&own(value),flags);
}
void __fastcall updateThunk(NativeGameGuiCursorManager* value,void*,const gui::GuiTextPoint* point,
    const gui::WidgetGeometryMetrics* metrics) { UpdateGameGuiCursor(value,point,metrics); }
void __fastcall unusedThunk(NativeGameGuiCursorManager*,void*,std::uint32_t) {} //004010c4 RET4
void __fastcall selectThunk(NativeMenuDialog* value,void*,const std::int32_t* id) {
    SelectGameGuiCursor(&own(value),id);
}
std::uint32_t __fastcall availableThunk(NativeGameGuiCursorManager*,void*) { return 1; }
std::uint32_t __fastcall sixWordZeroThunk(NativeGameGuiCursorManager*,void*,std::uint32_t,
    std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t) { return 0; }
std::uint32_t __fastcall pictureThunk(NativeGameGuiCursorManager* value,void*,const std::int32_t* id,
    float width,float height,float hotX,float hotY,const char* name) {
    return AddGameGuiCursorPicture(value,id,width,height,hotX,hotY,name);
}
void __fastcall addThunk(NativeGameGuiCursorManager* value,void*,const std::int32_t* id,gui::GuiVisual* visual) {
    AddGameGuiCursorVisual(value,id,visual);
}
gui::GuiVisual* __fastcall findThunk(NativeGameGuiCursorManager* value,void*,const std::int32_t* id) {
    return FindGameGuiCursorVisual(value,id);
}
void __fastcall luaThunk(NativeGameGuiCursorManager* value,void*,lua_State* state) {
    PushGameGuiCursorManager(state,value);
}
const NativeGameGuiCursorManagerMethods managerMethods = {
    {{reinterpret_cast<std::uintptr_t>(&destroyThunk),reinterpret_cast<std::uintptr_t>(&updateThunk),
      reinterpret_cast<std::uintptr_t>(&unusedThunk)},
     reinterpret_cast<decltype(NativeMenuDialogMethods::setValue)>(&selectThunk)},
    reinterpret_cast<decltype(NativeGameGuiCursorManagerMethods::unused10)>(&unusedThunk),
    reinterpret_cast<decltype(NativeGameGuiCursorManagerMethods::available)>(&availableThunk),
    reinterpret_cast<decltype(NativeGameGuiCursorManagerMethods::unused18)>(&sixWordZeroThunk),
    reinterpret_cast<decltype(NativeGameGuiCursorManagerMethods::addPicture)>(&pictureThunk),
    reinterpret_cast<decltype(NativeGameGuiCursorManagerMethods::addVisual)>(&addThunk),
    reinterpret_cast<decltype(NativeGameGuiCursorManagerMethods::findVisual)>(&findThunk),
    reinterpret_cast<decltype(NativeGameGuiCursorManagerMethods::pushLua)>(&luaThunk)};
void selectIndex(NativeGameGuiCursorManager& manager) {
    manager.currentIndex=-1;
    auto& service=GameGuiManagerServices::Required();
    for(std::int32_t i=0;i<manager.cursors.count;++i) {
        //006dfb6c is name POINTER identity, not strcmp. Both lookups reread
        //the canonical name owner and native table after preceding calls.
        const char* candidate=service.objectNames->Name(manager.cursors.entries[i].name);
        const char* selected=service.objectNames->Name(manager.currentName);
        if(candidate==selected) {manager.currentIndex=i;break;}
    }
}
std::int32_t appendCursor(NativeGameGuiCursorManager& manager) {
    auto& tab=manager.cursors;
    auto at=tab.count;
    if(tab.capacity<at+1) {
        auto* allocator=tab.allocator;
        const auto requested=(at+1>tab.capacity+8?at+1:tab.capacity+8)*8;
        auto* previous=tab.entries;
        const auto fits=allocator->methods->hasCapacity(allocator,previous,requested);
        const auto bytes=allocator->methods->blockSize(allocator,previous);
        if(fits) {
            tab.capacity=bytes/8;
            // hasCapacity reports reuse of the existing allocation; its
            // boolean result is not a replacement address for that block.
            tab.entries=previous;
            ++tab.count;
        } else {
            at=lrc_score_host::insertArray(reinterpret_cast<void**>(&tab.entries),&tab.capacity,&tab.count,
                allocator,at,1,8,nullptr,8);
            if(at<0) return at; //caller preserves its subsequent invalid native write
        }
    } else ++tab.count;
    tab.entries[at].name=-1;
    tab.entries[at].visual=nullptr;
    return at;
}
struct DrawEvent {
    events::EventRecord record;
    DrawEvent() {
        auto& service=GameGuiManagerServices::Required();
        events::InitializeEvent(record,service.state.drawClass,*service.eventNames);
    }
    ~DrawEvent() {
        record.virtualTable=0x009d6218;
        if(record.eventClass!=-1) GameGuiManagerServices::Required().eventNames->Release(record.eventClass);
    }
};
}
GameGuiManagerServices::GameGuiManagerServices(NativeGameGuiManagerState value,GameFoundationBridge& foundation,
    foundation::GlobalNameMap*& objects,foundation::GlobalNameMap*& events,gui::GuiVisualLuaContext& visuals,
    gui::GuiPictureResources& pictures,gui::GuiPictureDrawing& drawing) noexcept
    :state(value),foundation(foundation),objectNames(objects),eventNames(events),visuals(visuals),
     pictures(pictures),drawing(drawing) {}
GameGuiManagerServices::~GameGuiManagerServices() {Deactivate();}
void GameGuiManagerServices::Activate() {
    if(activeManager&&activeManager!=this) throw std::logic_error("Game GUI manager is already composed");
    activeManager=this;
}
void GameGuiManagerServices::Deactivate() noexcept {if(activeManager==this)activeManager=nullptr;}
GameGuiManagerServices& GameGuiManagerServices::Required() {
    if(!activeManager)throw std::logic_error("Game GUI manager is not composed");return *activeManager;
}
const NativeGameGuiCursorManagerMethods& GameGuiCursorManagerMethods() {return managerMethods;}
NativeGameGuiCursorManager* CreateGameGuiCursorManager() { //005c1a28
    auto& service=GameGuiManagerServices::Required();
    auto* allocator=service.foundation.DefaultAllocator(); //direct009b6a28
    auto* manager=static_cast<NativeGameGuiCursorManager*>(allocator->methods->allocate(allocator,0x24));
    if(!manager)return nullptr;
    manager->currentName=-1; //005c1a6c; untouched08 and luaOwned remain untouched
    manager->methods=&managerMethods.dialog;
    manager->cursors.initialize(service.foundation.DefaultAllocator()); //reread009b6a28 after allocation
    manager->currentIndex=-1;
    return manager;
}
void DestroyGameGuiCursorManager(NativeGameGuiCursorManager* manager,std::uint32_t flags) { //005c1064
    auto& service=GameGuiManagerServices::Required();
    for(std::int32_t i=0;i<manager->cursors.count;++i) {
        auto& entry=manager->cursors.entries[i];
        if(entry.visual) {delete entry.visual;entry.visual=nullptr;}
        if(entry.name!=-1)service.objectNames->Release(entry.name);
    }
    if(manager->cursors.entries)
        manager->cursors.allocator->methods->release(manager->cursors.allocator,manager->cursors.entries);
    //005c1160's base destructor releases only the current ClassId. Native
    //stored table words are identity after ordinary destruction, not callables.
    manager->methods=reinterpret_cast<const NativeMenuDialogMethods*>(std::uintptr_t(0x009e4ab8));
    if(manager->currentName!=-1)service.objectNames->Release(manager->currentName);
    manager->methods=reinterpret_cast<const NativeMenuDialogMethods*>(std::uintptr_t(0x009e4090));
    if(flags&1u)service.foundation.ReleaseAnyMemory(manager);
}
void SelectGameGuiCursor(NativeGameGuiCursorManager* manager,const std::int32_t* name) { //005c14e4→005c1548
    auto& service=GameGuiManagerServices::Required();
    const auto old=manager->currentName;
    manager->currentName=*name;
    service.objectNames->AddRef(manager->currentName);
    if(old!=-1)service.objectNames->Release(old);
    selectIndex(*manager);
}
void UpdateGameGuiCursor(NativeGameGuiCursorManager* manager,const gui::GuiTextPoint* point,
    const gui::WidgetGeometryMetrics* metrics) { //005c13e8
    const auto at=manager->currentIndex;
    if(at<0||at>=manager->cursors.count)return;
    auto* visual=manager->cursors.entries[at].visual;
    if(!visual)return;
    gui::WidgetGeometryRectangle bounds;
    std::memcpy(&bounds.x,&point->x,4);std::memcpy(&bounds.y,&point->y,4);
    bounds.width=bounds.height=0.0f;
    visual->update(metrics,&bounds);
    DrawEvent event;
    visual->draw(&event.record);
}
void AddGameGuiCursorVisual(NativeGameGuiCursorManager* manager,const std::int32_t* name,gui::GuiVisual* visual) {
    auto& service=GameGuiManagerServices::Required();
    std::int32_t at=0;
    for(;at<manager->cursors.count;++at) {
        const auto* candidate=service.objectNames->Name(manager->cursors.entries[at].name);
        const auto* requested=service.objectNames->Name(*name);
        if(candidate==requested)break;
    }
    if(at>=manager->cursors.count) {
        at=appendCursor(*manager);
        const auto old=manager->cursors.entries[at].name;
        manager->cursors.entries[at].name=*name;
        service.objectNames->AddRef(*name);
        if(old!=-1)service.objectNames->Release(old);
    }
    auto* previous=manager->cursors.entries[at].visual;
    if(previous) {delete previous;manager->cursors.entries[at].visual=nullptr;}
    manager->cursors.entries[at].visual=visual; //same-pointer overwrite also deletes it
    selectIndex(*manager);
}
gui::GuiVisual* FindGameGuiCursorVisual(NativeGameGuiCursorManager* manager,const std::int32_t* name) {
    auto& service=GameGuiManagerServices::Required();
    for(std::int32_t i=0;i<manager->cursors.count;++i) {
        const auto* candidate=service.objectNames->Name(manager->cursors.entries[i].name);
        const auto* requested=service.objectNames->Name(*name);
        if(candidate==requested)return manager->cursors.entries[i].visual;
    }
    return nullptr;
}
std::uint32_t AddGameGuiCursorPicture(NativeGameGuiCursorManager* manager,const std::int32_t* name,
    float width,float height,float hotX,float hotY,const char* picture) {
    auto& service=GameGuiManagerServices::Required();
    //The existing Engine exposes this visual as a semantic owner, not its
    //0x290 native ABI. Its real property/resource/draw bodies are reused here.
    auto* visual=new gui::StdGuiPictureVisual(service.visuals,service.pictures,service.drawing);
    auto& geometry=visual->layout().properties.geometry;
    geometry.anchorFlags=0;
    std::memcpy(&geometry.width.constant,&width,4);
    std::memcpy(&geometry.height.constant,&height,4);
    std::uint32_t negatedX,negatedY;
    std::memcpy(&negatedX,&hotX,4);std::memcpy(&negatedY,&hotY,4);
    negatedX^=0x80000000u;negatedY^=0x80000000u;
    std::memcpy(&geometry.x.constant,&negatedX,4);std::memcpy(&geometry.y.constant,&negatedY,4);
    visual->setPicture(picture);
    AddGameGuiCursorVisual(manager,name,visual);
    return 1;
}
void PushGameGuiCursorManager(lua_State* state,NativeGameGuiCursorManager* manager) {
    if(!manager) {lua_pushnil(state);return;}
    auto** userdata=static_cast<NativeGameGuiCursorManager**>(lua_newuserdata(state,4));
    *userdata=manager;
    lua_pushliteral(state,"StdGuiCursor");lua_gettable(state,LUA_REGISTRYINDEX);
    lua_setmetatable(state,-2);
    manager->luaOwned=0;
}
}
