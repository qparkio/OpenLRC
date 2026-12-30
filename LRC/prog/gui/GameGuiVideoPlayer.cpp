#include "GameGuiVideoPlayer.h"
#include "include/native_dx9_texture_objects.h"
#include "integration/GameGuiControlNodes.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameLuaStrings.h"
#include "integration/GameLuaNumbers.h"
#include "game/GameTrackStorage.h"
#include "gui/GuiEventLua.h"
#include "gui/WidgetLuaDistanceEvaluation.h"
#include "gui/WidgetVisibility.h"
#include "ScriptSys/LuaObjectBinding.h"
#include <algorithm>
#include <cstdint>
#include <new>
#include <stdexcept>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::game {
namespace {
GameGuiVideoServices* activeGuiVideos;
constexpr std::uint32_t guiVideoTable=0x009e8500;
bool nameCapacity(void* p,void* block,std::uint32_t bytes) {
    auto* a=static_cast<NativeScoreAllocator*>(p);
    return a->methods->hasCapacity(a,block,bytes);
}
void nameContext(void*,const char* source,std::int32_t line) {
    GameGuiVideoServices::Required().foundation.Diagnostics().SetContext(source,line);
}
void nameInvalidRelease(void*,std::int32_t references,const char* name,
    std::int32_t id,const char* label) {
    GameGuiVideoServices::Required().foundation.Diagnostics().FatalWithShutdown(
        "attempt to decrement refcount %d of name='%s', id=%d in global name map %s",
        references,name,id,label);
}
void releaseVideoClassAtExit(void*) { ReleaseGameGuiVideoPlayerClass(); }
struct ConsumedHandlerId {
    std::int32_t id;
    ~ConsumedHandlerId() noexcept(false) {
        if(id!=-1)GameGuiVideoServices::Required().state.handlerClasses->Release(id);
    }
};
std::int32_t drawVideo(void* object, events::EventRecord&, events::EventHubStorage&) {
    auto& services = GameGuiVideoServices::Required();
    auto& self = *static_cast<NativeGuiVideoPlayer*>(object);
    if (!self.player) return 0;
    auto* frame = self.player->methods->frame(self.player, nullptr);
    const auto& rect = self.node.geometry.rectangle;
    if (services.hostDrawFrame) {
        services.hostDrawFrame(services.hostDrawContext, frame, rect);
        return 0;
    }

    auto& drawing = services.drawing;
    drawing.endDrawing(drawing.context);
    struct ResumeGui {
        gui::WidgetLayoutContext& layout;
        ~ResumeGui() noexcept(false) { layout.beginDrawing(layout.context, 0, 0); }
    } resume{drawing};
    const auto& clip = gui::GetGuiClipRectangle(services.renderer);
    const float width = clip.right - clip.left, height = clip.bottom - clip.top;
    if (!(width > 0 && height > 0)) return 0;
    auto& q = *services.textureQuads;
    fonts::PrepareGuiFontDrawing(q.fonts, q.fontDraw, q.glyphs.drawing);
    fonts::SetGuiFontColor(q.fontDraw, q.glyphs.drawing, frame ? 0xffffffffu : 0xff000000u);
    const auto x = [&](double value) { return float(value * 640 / width); };
    const auto y = [&](double value) { return float(value * 480 / height); };
    fonts::DrawGuiFontTextureQuad(q.fonts, q.fontDraw, q.glyphs, frame,
        x(rect.x), y(rect.y), x(double(rect.x) + rect.width), y(double(rect.y) + rect.height),
        0, 0, 1, 0, 0, 1);
    return 0;
}
bool widgetCapacity(void* p,void* block,std::uint32_t bytes) {
    auto& original=static_cast<GameGuiVideoServices*>(p)->nodes.events.bindings;
    return original.allocationHasCapacity(original.context,block,bytes);
}
std::int32_t routedWidget(void*,gui::WidgetHierarchyRecord& widget,events::EventRecord& event,
    events::EventHubStorage*) {
    return DispatchGameGuiWidgetEvent(reinterpret_cast<gui::WidgetEventFallbackRecord&>(widget),event);
}
std::int32_t fallbackHub(void*,events::EventHubStorage& hub,events::EventRecord& event) {
    if(hub.virtualTable==0x009e7c20||hub.virtualTable==0x009e7c40) {
        auto& route=reinterpret_cast<gui::WidgetRouteHub&>(hub);
        const gui::WidgetRoutingBindings routing{nullptr,&routedWidget};
        return hub.virtualTable==0x009e7c20?gui::ForwardWidgetParent(route,event,routing):
            gui::ForwardWidgetChildren(route,event,routing);
    }
    auto& s=GameGuiVideoServices::Required();
    auto fallback=s.fallback;
    fallback.dispatchHub=[](void*,gui::WidgetRouteHub& route,events::EventRecord& e) {
        return DispatchGameGuiRouteEvent(route,e);
    };
    fallback.dispatchWidget=[](void*,gui::WidgetEventFallbackRecord& widget,events::EventRecord& e,void*) {
        return DispatchGameGuiWidgetEvent(widget,e);
    };
    return gui::HandleWidgetFallback(reinterpret_cast<gui::WidgetEventFallbackRecord&>(hub),event,fallback);
}
std::int32_t hiddenFilter(void*,events::EventRecord& event,events::EventHubStorage&) {
    auto& s=GameGuiVideoServices::Required();
    return gui::FilterHiddenWidgetEvent(event,s.fallback.names,s.fallback.classes.coordinate);
}
void visibilityDispatch(void*,gui::WidgetVisibilityRecord& widget,events::EventRecord& event,void*) {
    DispatchGameGuiWidgetEvent(reinterpret_cast<gui::WidgetEventFallbackRecord&>(widget),event);
}
void setVisible(gui::GuiNode& node,bool visible) {
    auto& s=GameGuiVideoServices::Required();
    if(!s.nodes.shownClass)throw std::logic_error("Shown-event class must be composed");
    gui::WidgetVisibilityContext context{s.fallback.names,*s.nodes.shownClass,
        s.fallback.classes.hidden,{&s,&widgetCapacity,nullptr},&hiddenFilter,nullptr,&visibilityDispatch};
    gui::SetWidgetVisible(reinterpret_cast<gui::WidgetVisibilityRecord&>(node.record()),visible,context);
}
//Generated native52283c follows registered __parent names recursively. These
//are pointer-prefix arguments; the trailing host handle is never read here.
void* findNamedUserdata(lua_State* state,int index,const char* name) {
    if(!name||!*name)return nullptr;
    if(auto* result=luaL_checkudata(state,index,name))return result;
    const auto previous=lua_gettop(state);luaL_getmetatable(state,name);
    if(lua_gettop(state)==previous)return nullptr;
    lua_pushliteral(state,"__parent");lua_gettable(state,-2);
    GameLuaString parent("");
    if(lua_type(state,-1)!=LUA_TNIL)parent.Assign(lua_tostring(state,-1));
    lua_pop(state,2);
    return parent.Empty()?nullptr:findNamedUserdata(state,index,parent.CStr());
}
void* argumentStorage(lua_State* state,int index,const char* expected) {
    if(lua_type(state,index)==LUA_TNIL)return nullptr;
    void* userdata;
    {GameLuaString type(expected);userdata=luaL_checkudata(state,index,type.CStr());}
    if(!userdata&&lua_getmetatable(state,index)) {
        lua_pushliteral(state,"__name");lua_gettable(state,-2);
        GameLuaString type("");
        if(lua_type(state,-1)!=LUA_TNIL)type.Assign(lua_tostring(state,-1));
        lua_pop(state,2);
        if(!type.Empty())userdata=findNamedUserdata(state,index,type.CStr());
    }
    if(!userdata){GameLuaString type(expected);luaL_typerror(state,index,type.CStr());}
    return userdata;
}
NativeGuiVideoPlayer* videoArgument(lua_State* state,int index) {
    auto* storage=static_cast<NativeGuiVideoPlayer**>(argumentStorage(state,index,"GuiVideoPlayer"));
    return storage?*storage:nullptr;
}
gui::GuiNode& selfNode(lua_State* state) {
    auto* node=ReadGameGuiNodeLua(state,1);lua_remove(state,1);return *node;
}
std::int32_t __fastcall openVideo(NativeGuiVideoPlayer* self,void*,lua_State* state) { //005e1d30
    ReleaseGameGuiVideoPlayerMovie(*self);
    lrc_score_host::assignString(&self->filename,lua_tostring(state,1));
    self->player=CreateGameOggVideo(track_storage::Text(self->filename));
    if (!self->player && GameGuiVideoServices::Required().videos.failClosedOnLoadError)
        return luaL_error(state,"Cannot open original GUI movie: %s",track_storage::Text(self->filename));
    bool loop=true;
    if(lua_gettop(state)>1&&lua_type(state,2)!=LUA_TNIL)loop=lua_toboolean(state,2)!=0;
    if(self->player)self->player->methods->setAutoRewind(self->player,loop?1:0);
    return 0;
}
std::int32_t __fastcall closeVideo(NativeGuiVideoPlayer* self,void*,lua_State*) { //005e1ea4
    lrc_score_host::assignString(&self->filename,nullptr);ReleaseGameGuiVideoPlayerMovie(*self);return 0;
}
std::int32_t __fastcall startVideo(NativeGuiVideoPlayer* self,void*,lua_State* state) { //005e1f80
    const auto value=lua_gettop(state)>0?lua_numbers::Truncate(state,1):100;
    if(self->player)self->player->methods->start(self->player,value);return 0;
}
std::int32_t __fastcall stopVideo(NativeGuiVideoPlayer* self,void*,lua_State* state) { //005e234c
    const auto value=lua_gettop(state)>0&&lua_toboolean(state,1)!=0;
    if(self->player)self->player->methods->stop(self->player,value?1:0);return 0;
}
std::int32_t __fastcall videoFinished(NativeGuiVideoPlayer* self,void*,lua_State* state) { //005e1fe0
    const auto value=self->player?self->player->methods->isFinished(self->player):1;
    lua_pushboolean(state,value!=0);return 1;
}
std::int32_t __fastcall videoFilename(NativeGuiVideoPlayer* self,void*,lua_State* state) { //005e2018
    lua_pushstring(state,track_storage::Text(self->filename));return 1;
}
using LuaVideoMethod=std::int32_t(__thiscall*)(NativeGuiVideoPlayer*,lua_State*);
struct VideoMethodRecord{const char* name;LuaVideoMethod method;};
const VideoMethodRecord videoMethods[]{ //0092b080,six stride08 descriptors
    {"openVideo",reinterpret_cast<LuaVideoMethod>(&openVideo)},
    {"closeVideo",reinterpret_cast<LuaVideoMethod>(&closeVideo)},
    {"start",reinterpret_cast<LuaVideoMethod>(&startVideo)},
    {"stop",reinterpret_cast<LuaVideoMethod>(&stopVideo)},
    {"isFinished",reinterpret_cast<LuaVideoMethod>(&videoFinished)},
    {"getFileName",reinterpret_cast<LuaVideoMethod>(&videoFilename)}};
int invokeVideo(lua_State* state) { //0052213c
    auto* self=videoArgument(state,1);lua_remove(state,1);
    const auto* method=static_cast<const VideoMethodRecord*>(lua_touserdata(state,lua_upvalueindex(1)));
    return method->method(self,state);
}
int newVideo(lua_State* state) { //00522ad4
    lua_remove(state,1);auto* video=CreateGameGuiVideoPlayer();
    if (!video && GameGuiVideoServices::Required().videos.failClosedOnLoadError)
        return luaL_error(state,"Cannot allocate the original GuiVideoPlayer");
    gui::pushOwnedGuiNodeLua(state,video);
    //Original reaches this store even if allocation returnedNULL.
    reinterpret_cast<NativeGuiVideoPlayer*>(video?&video->record():nullptr)->luaOwned=1;
    return 1;
}
int deleteNode(lua_State* state) {auto* node=ReadGameGuiNodeLua(state,1);lua_remove(state,1);delete node;return 0;}
int accessVideo(lua_State* state) {
    auto& node=selfNode(state);
    return dagor::script::LuaObjectBinding("GuiVideoPlayer",false).dispatch(state,node.properties(),&node.context().codec,false);
}
int assignVideo(lua_State* state) {
    auto& node=selfNode(state);
    return dagor::script::LuaObjectBinding("GuiVideoPlayer",false).dispatch(state,node.properties(),&node.context().codec,true);
}
int equalNodes(lua_State* state) {
    auto* a=static_cast<void**>(lua_touserdata(state,1));auto* b=static_cast<void**>(lua_touserdata(state,2));
    lua_pushboolean(state,a==b||(a&&b&&*a==*b));return 1;
}
int videoToString(lua_State* state) { //00522ca0
    auto* self=static_cast<NativeGuiVideoPlayer**>(lua_touserdata(state,1));
    GameLuaString result;
    {
        GameLuaString type("GuiVideoPlayer");result.Assign(nullptr);
        if(type.value.characters&&type.value.count>0) {
            if(self&&*self) {
                const char* name=GameGuiVideoServices::Required().nodes.destruction.objectNames->Name(
                    static_cast<std::int32_t>((*self)->node.opaque190)); //009a1e2c
                const std::int32_t arguments[]{static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(type.CStr())),
                    static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(*self)),
                    static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(name))};
                lrc_score_host::formatString(&result.value,0x200,"<%s (%X) '%s'>",arguments);
            } else {
                const std::int32_t arguments[]{static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(type.CStr()))};
                lrc_score_host::formatString(&result.value,0x100,"<%s (NULL)>",arguments);
            }
        }
    }
    lua_pushstring(state,result.CStr());return 1;
}
struct NameArgument {
    foundation::GlobalNameMap*& names;std::int32_t id=-1;
    NameArgument(lua_State* state,foundation::GlobalNameMap*& map):names(map) {
        if(lua_type(state,1)==LUA_TSTRING)id=names->Acquire(lua_tostring(state,1));
        else if(lua_type(state,1)==LUA_TNUMBER) {
            const auto candidate=lua_numbers::Truncate(state,1);
            if(names->ReferenceCount(candidate)>0){id=candidate;names->AddRef(id);}
        }
    }
    ~NameArgument() noexcept(false){if(id!=-1)names->Release(id);}
};
int initNode(lua_State* state){selfNode(state).initControlHandlers();return 0;}
int addChild(lua_State* state){auto& n=selfNode(state);n.addChild(ReadGameGuiNodeLua(state,1));return 0;}
int unlinkNode(lua_State* state){selfNode(state).unlink();return 0;}
int backVisual(lua_State* state){auto& n=selfNode(state);gui::pushGuiVisualLua(state,static_cast<gui::GuiVisual*>(n.record().firstVisual));return 1;}
int frontVisual(lua_State* state){auto& n=selfNode(state);gui::pushGuiVisualLua(state,static_cast<gui::GuiVisual*>(n.record().secondVisual));return 1;}
int setBack(lua_State* state){auto& n=selfNode(state);n.setBackVisual(gui::readGuiVisualLua(state,1));return 0;}
int setFront(lua_State* state){auto& n=selfNode(state);n.setFrontVisual(gui::readGuiVisualLua(state,1));return 0;}
int recalcNode(lua_State* state) {
    auto& n=selfNode(state);events::EventRecord event;
    event.virtualTable=0x009d6218;event.handler=&n.record();event.propagation=0;
    event.eventClass=n.context().hierarchy.coordinateClass;
    auto& names=GameGuiVideoServices::Required().fallback.names;
    names->AddRef(event.eventClass);DispatchGameGuiWidgetEvent(n.record(),event);
    if(event.eventClass!=-1)names->Release(event.eventClass);return 0;
}
int moveFront(lua_State* state){auto& n=selfNode(state);if(auto* p=n.record().parent)ResolveGameGuiVideoNode(*p).addChild(&n);return 0;}
template<bool hide> int visibleNode(lua_State* state) {
    auto& n=selfNode(state);const auto requested=lua_gettop(state)==0||lua_toboolean(state,1)!=0;
    setVisible(n,hide?!requested:requested);return 0;
}
int isVisible(lua_State* state){auto& n=selfNode(state);lua_pushboolean(state,(n.record().flagsF8&1)==0);return 1;}
int nodeUid(lua_State* state){auto& n=selfNode(state);lua_pushnumber(state,static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&n.record())));return 1;}
int overrideScreen(lua_State* state) {
    auto& n=selfNode(state);const auto w=lua_numbers::Truncate(state,-2);const auto h=lua_numbers::Truncate(state,-1);
    n.overrideScreen(w,h);return 0;
}
template<bool vertical> int evalDistance(lua_State* state) {
    auto& n=selfNode(state);gui::WidgetLuaDistanceContext context{n.context().strings};
    return vertical?gui::EvaluateWidgetLuaVertical(n.record(),state,context):gui::EvaluateWidgetLuaHorizontal(n.record(),state,context);
}
template<bool visual,bool required> int lookupNode(lua_State* state) {
    auto& n=selfNode(state);NameArgument name(state,n.context().destruction.objectNames);
    if constexpr(visual) {
        auto* result=n.findVisual(name.id,required);gui::pushGuiVisualLua(state,result);
    } else {
        auto* result=required?gui::RequireNamedWidget(n.record(),name.id,n.context().lookup):
            gui::FindNamedWidget(n.record(),name.id,n.context().lookup);
        gui::pushGuiNodeLua(state,result?&ResolveGameGuiVideoNode(*result):nullptr);
    }
    return 1;
}
template<bool hit> int configureNode(lua_State* state) {
    auto& n=selfNode(state);auto& context=*n.context().hooks;
    return hit?gui::ConfigureWidgetLuaHitTester(n.record(),state,context):gui::ConfigureWidgetLuaDrawDelegate(n.record(),state,context);
}
template<int kind> int listenNode(lua_State* state) {
    auto& n=selfNode(state);auto& runtime=*n.context().handlers;
    auto& hub=reinterpret_cast<events::EventHubStorage&>(n.record());
    if constexpr(kind==0)return events::AppendEventHandlerLua(hub,state,runtime);
    else if constexpr(kind==1)return events::PrependEventHandlerLua(hub,state,runtime);
    else return events::RemoveEventHandlerLua(hub,state,runtime);
}
std::int32_t modalForward(void* widget,events::EventRecord& event,events::EventHubStorage&) {
    auto& node=ResolveGameGuiVideoNode(*static_cast<gui::WidgetEventFallbackRecord*>(widget));
    return gui::ForwardWidgetInput(reinterpret_cast<gui::WidgetVisibilityRecord&>(node.record()),event,*node.context().input);
}
int makeModal(lua_State* state) {
    auto& n=selfNode(state);const auto enabled=lua_gettop(state)==0||lua_toboolean(state,1)!=0;
    auto& list=reinterpret_cast<events::EventHubStorage&>(n.record()).before;
    events::RemoveEventHandler(list,&n.record(),&modalForward);
    if(enabled)events::PrependEventHandler(list,&n.record(),&modalForward,8);return 0;
}
int handleNodeEvent(lua_State* state) {
    auto& n=selfNode(state);auto* e=gui::readGuiEventLua(state,1);
    lua_pushnumber(state,DispatchGameGuiWidgetEvent(n.record(),*e));return 1;
}
void field(lua_State* state,int table,const char* name,lua_CFunction callback) {
    lua_pushstring(state,name);lua_pushcfunction(state,callback);lua_rawset(state,table);
}
void installNodeMethods(lua_State* state,int methods) {
    const luaL_reg inherited[]{
        {"addHandler",&listenNode<0>},{"removeHandler",&listenNode<2>},
        {"addHandlerFirst",&listenNode<0>},{"addHandlerLast",&listenNode<1>},
        {"initControlHandlers",&initNode},{"evalX",&evalDistance<false>},{"evalY",&evalDistance<true>},
        {"getBackVisual",&backVisual},{"getFrontVisual",&frontVisual},
        {"setBackVisual",&setBack},{"setFrontVisual",&setFront},
        {"setRenderer",&configureNode<false>},{"setHittester",&configureNode<true>},
        {"recalcRect",&recalcNode},{"unlink",&unlinkNode},{"addChild",&addChild},{"moveToFront",&moveFront},
        {"show",&visibleNode<false>},{"hide",&visibleNode<true>},
        {"findNode",&lookupNode<false,false>},{"getNode",&lookupNode<false,true>},
        {"findVisual",&lookupNode<true,false>},{"getVisual",&lookupNode<true,true>},
        {"makeModal",&makeModal},{"getUID",&nodeUid},{"overrideScreen",&overrideScreen},
        {"isVisible",&isVisible},{"handleEvent",&handleNodeEvent},{nullptr,nullptr}};
    for(auto* e=inherited;e->name;++e)field(state,methods,e->name,e->func);
}
void pushHandler(void*,lua_State* state,void* object) {
    auto& s=GameGuiVideoServices::Required();
    auto* record=static_cast<gui::WidgetEventFallbackRecord*>(object);
    const auto it=s.nodes.nodes.find(record);
    if(it!=s.nodes.nodes.end())gui::pushGuiNodeLua(state,it->second);
    else if(record&&(record->virtualTable==0x009e7c20||record->virtualTable==0x009e7c40))
        events::PushEventHubLua(state,static_cast<events::EventHubRecord*>(object),s.nodes.handlerContext->lua);
    else {
        auto binding=gui::guiEventHandlerFromBinding();binding.push(binding.context,state,object);
    }
}
std::int32_t forwardScript(void* object,events::EventRecord& event,events::EventHubStorage& sender) {
    auto& s=GameGuiVideoServices::Required();
    return events::CallScriptEventHandler(*static_cast<events::ScriptEventHandlerRecord*>(object),event,
        reinterpret_cast<events::EventHandlerNodeRecord&>(sender),{&s,
            [](void*,lua_State* state,events::EventRecord& event){gui::pushGuiEventLua(state,&event);},
            [](void*,lua_State* state,events::EventHandlerNodeRecord& sender){pushHandler(nullptr,state,&sender);},
            [](void* p,lua_State* state){
                auto& context=*static_cast<GameGuiVideoServices*>(p)->nodes.handlerContext;
                if(context.reportException)context.reportException(context.exceptionContext,state);
            }});
}
}
struct GameGuiVideoServices::NameMapBinding {
    foundation::ContainerAllocator records;
    foundation::GlobalNameStorage* storage;
    std::unique_ptr<foundation::GlobalNameMap> owner;
    NameMapBinding(foundation::GlobalNameStorage* data,NativeScoreAllocator* allocator)
        :records(BorrowGameNativeAllocator(allocator)),storage(data) {
        ::new(storage)foundation::GlobalNameStorage;
        foundation::ConstructGlobalNameStorage(*storage,"EventHandlerClassGlobalNameMap",records);
        owner=std::make_unique<foundation::GlobalNameMap>(*storage,
            GameGuiVideoServices::Required().foundation.StringBackend(),
            foundation::GlobalNameCallbacks{allocator,&nameCapacity,&nameContext,&nameInvalidRelease});
    }
    ~NameMapBinding(){owner.reset();GameGuiVideoServices::Required().foundation.ReleaseAnyMemory(storage);}
};
GameGuiVideoServices::GameGuiVideoServices(GameGuiVideoClassState state,GameFoundationBridge& f,
    GameOggVideoServices& videos,gui::GuiNodeLuaContext& nodes,gui::WidgetEventFallbackContext& fallback,
    gui::WidgetLayoutContext& drawing,gui::GuiRendererParameters renderer,
    GameGuiTextureQuadServices& quads,foundation::LifecycleExitRegistration exits)
    :state(state),foundation(f),videos(videos),nodes(nodes),fallback(fallback),
    drawing(drawing),renderer(renderer),textureQuads(&quads),atExit(exits) {}
GameGuiVideoServices::GameGuiVideoServices(GameGuiVideoClassState state,GameFoundationBridge& f,
    GameOggVideoServices& videos,gui::GuiNodeLuaContext& nodes,gui::WidgetEventFallbackContext& fallback,
    gui::WidgetLayoutContext& drawing,gui::GuiRendererParameters renderer,
    foundation::LifecycleExitRegistration exits,void* drawContext,
    void(*drawFrame)(void*,dagor_native::dx9::Texture2DRecord*,const gui::WidgetGeometryRectangle&))
    :state(state),foundation(f),videos(videos),nodes(nodes),fallback(fallback),
    drawing(drawing),renderer(renderer),textureQuads(nullptr),hostDrawContext(drawContext),
    hostDrawFrame(drawFrame),atExit(exits) {
    if(!drawFrame)throw std::invalid_argument("GuiVideoPlayer needs a concrete drawing endpoint");
}
GameGuiVideoServices::~GameGuiVideoServices(){ownedNames_.reset();Deactivate();}
void GameGuiVideoServices::Activate() {
    if(activeGuiVideos&&activeGuiVideos!=this)throw std::logic_error("GuiVideoPlayer adapter already composed");
    activeGuiVideos=this;
}
void GameGuiVideoServices::Deactivate() noexcept {
    if(activeGuiVideos==this)activeGuiVideos=nullptr;
}
void GameGuiVideoServices::InstallLuaRoutes(lua_State* vm) {
    if(&GameGuiControlNodeServices::Required().nodes!=&nodes)
        throw std::logic_error("GuiVideoPlayer must share the canonical control-node context");
    RegisterGameGuiControlNodesLua(vm);
}
GameGuiVideoServices& GameGuiVideoServices::Required() {
    if(!activeGuiVideos)throw std::logic_error("GuiVideoPlayer adapter must be composed");return *activeGuiVideos;
}
void GameGuiVideoServices::InitializeClass() { //005e2254
    state.classWord0=0;state.classWord1=1;
    if(!state.handlerClasses) {
        auto* allocator=foundation.RequiredManager2Allocator();
        auto* storage=static_cast<lrc::foundation::GlobalNameStorage*>(allocator->methods->allocate(allocator,0x24));
        if(storage) {
            try {ownedNames_=std::make_unique<NameMapBinding>(storage,foundation.RequiredManager2Allocator());}
            catch(...){foundation.ReleaseAnyMemory(storage);throw;}
            state.handlerClasses=ownedNames_->owner.get();
        } else state.handlerClasses=nullptr;
    }
    nodes.handlerNames=state.handlerClasses;
    state.classId=state.handlerClasses->Acquire("CLSID_GuiVideoPlayer");
    atExit.add(atExit.context,&releaseVideoClassAtExit,this);
}
void InitializeGameGuiVideoPlayerClass(){GameGuiVideoServices::Required().InitializeClass();}
void ReleaseGameGuiVideoPlayerClass() {
    auto& s=GameGuiVideoServices::Required();
    if(s.state.classId!=-1)s.state.handlerClasses->Release(s.state.classId); //ID not reset
}
void ReleaseGameGuiVideoPlayerMovie(NativeGuiVideoPlayer& self) { //005e18d0
    if(self.player){self.player->methods->release(self.player);self.player=nullptr;}
}
void ConstructGameGuiVideoPlayer(NativeGuiVideoPlayer& self) { //005e2044
    auto& s=GameGuiVideoServices::Required();gui::ConstructBaseWidget(self.node,0.0f,0.0f,5,s.nodes.events);
    self.node.virtualTable=guiVideoTable;
    self.filename={0,0,nullptr,lrc_score_host::stringAllocator};
    if(!self.filename.allocator)self.filename.allocator=s.foundation.RequiredStringAllocator();
    self.player=nullptr;s.state.instanceCount=static_cast<std::int32_t>(
        static_cast<std::uint32_t>(s.state.instanceCount)+1u);
}
void DestroyGameGuiVideoPlayer(NativeGuiVideoPlayer& self) { //005e1838
    auto& s=GameGuiVideoServices::Required();self.node.virtualTable=guiVideoTable;
    ReleaseGameGuiVideoPlayerMovie(self);s.state.instanceCount=static_cast<std::int32_t>(
        static_cast<std::uint32_t>(s.state.instanceCount)-1u);
    if(self.filename.characters)self.filename.allocator->methods->release(self.filename.allocator,self.filename.characters);
    gui::DestroyBaseWidget(self.node,s.nodes.destruction);
}
struct GameGuiVideoPlayer::Storage {
    NativeGuiVideoPlayer* native=nullptr;bool constructed=false,releaseReservation=true;
    ~Storage() noexcept(false) {
        if(constructed)DestroyGameGuiVideoPlayer(*native);
        if(native&&releaseReservation)GameGuiVideoServices::Required().foundation.ReleaseAnyMemory(native);
    }
};
GameGuiVideoPlayer::GameGuiVideoPlayer(GameGuiVideoServices& s,std::shared_ptr<Storage> storage)
    :gui::GuiNode(s.nodes,std::shared_ptr<gui::WidgetEventFallbackRecord>(storage,&storage->native->node),
        [](gui::WidgetEventFallbackRecord&,void* p){
            auto& owner=*static_cast<Storage*>(p);owner.constructed=false;DestroyGameGuiVideoPlayer(*owner.native);
        },storage.get()),storage_(storage.get()) {}
GameGuiVideoPlayer* CreateGameGuiVideoPlayer() {
    auto& s=GameGuiVideoServices::Required();auto storage=std::make_shared<GameGuiVideoPlayer::Storage>();
    auto* allocator=s.foundation.DefaultAllocator();
    storage->native=static_cast<NativeGuiVideoPlayer*>(allocator->methods->allocate(allocator,0x1c8));
    if(!storage->native)return nullptr;
    ConstructGameGuiVideoPlayer(*storage->native);storage->constructed=true;
    return new GameGuiVideoPlayer(s,std::move(storage));
}
NativeGuiVideoPlayer& GameGuiVideoPlayer::NativeView() noexcept{return reinterpret_cast<NativeGuiVideoPlayer&>(record());}
void GameGuiVideoPlayer::RetainNativeReservation() noexcept {storage_->releaseReservation=false;}
void GameGuiVideoPlayer::setLuaWrapperOwned(bool owned){NativeView().luaOwned=owned?1:0;}
std::int32_t GameGuiVideoPlayer::acquireHandlerClass() {
    auto& s=GameGuiVideoServices::Required();s.state.handlerClasses->AddRef(s.state.classId);return s.state.classId;
}
bool GameGuiVideoPlayer::isHandlerClass(std::int32_t id) { //005e1a50
    auto& s=GameGuiVideoServices::Required();ConsumedHandlerId candidate{id};
    const auto* name=s.state.handlerClasses->Name(id);const auto ownId=s.state.classId;
    s.state.handlerClasses->AddRef(ownId);ConsumedHandlerId own{ownId};
    if(name==s.state.handlerClasses->Name(ownId))return true;
    s.state.handlerClasses->AddRef(id);return gui::GuiNode::isHandlerClass(id);
}
void GameGuiVideoPlayer::initControlHandlers() { //005e2390
    auto& s=GameGuiVideoServices::Required();const auto id=s.fallback.classes.draw;
    s.fallback.names->AddRef(id);
    auto& list=events::EnsureEventHandlers(reinterpret_cast<events::EventHubStorage&>(record()),id,s.nodes.events);
    events::AppendEventHandler(list,&NativeView(),&drawVideo,8,s.nodes.events.bindings);
}
std::int32_t GameGuiVideoPlayer::dispatch(events::EventRecord& event){return DispatchGameGuiWidgetEvent(record(),event);}
gui::GuiNode& ResolveGameGuiVideoNode(gui::WidgetEventFallbackRecord& record) {
    return ResolveGameGuiNode(GameGuiControlNodeServices::Required().nodes,record);
}
std::int32_t DispatchGameGuiWidgetEvent(gui::WidgetEventFallbackRecord& widget,events::EventRecord& event) {
    return DispatchGameGuiNode(widget,event);
}
std::int32_t DispatchGameGuiRouteEvent(gui::WidgetRouteHub& route,events::EventRecord& event) {
    return GameGuiControlNodeServices::Required().DispatchRoute(route,event);
}
void RegisterGuiVideoPlayerLua(lua_State* state) { //0052f3c0
    lua_getglobal(state,"GuiNode");const auto parent=lua_gettop(state);
    lua_newtable(state);const auto methods=lua_gettop(state);
    lua_pushvalue(state,methods);lua_setglobal(state,"GuiVideoPlayer");
    lua_pushnil(state);while(lua_next(state,parent)) {
        lua_pushvalue(state,-2);lua_pushvalue(state,-2);lua_rawset(state,methods);lua_pop(state,1);
    }
    luaL_newmetatable(state,"GuiVideoPlayer");const auto meta=lua_gettop(state);
    lua_pushliteral(state,"__name");lua_pushliteral(state,"GuiVideoPlayer");lua_rawset(state,meta);
    lua_pushliteral(state,"__parent");lua_pushliteral(state,"GuiNode");lua_rawset(state,meta);
    lua_pushliteral(state,"__metatable");lua_pushvalue(state,methods);lua_rawset(state,meta);
    field(state,meta,"__index",&accessVideo);field(state,meta,"__newindex",&assignVideo);
    field(state,meta,"__eq",&equalNodes);field(state,meta,"__tostring",&videoToString);
    //Use the actual public GuiNode wrapper's GC. Only the first pointer word
    //is inspected by native argument routes; no private shared_ptr ABI is cast.
    luaL_getmetatable(state,"GuiNode");lua_pushliteral(state,"__gc");lua_rawget(state,-2);
    lua_pushliteral(state,"__gc");lua_pushvalue(state,-2);lua_rawset(state,meta);lua_pop(state,2);
    field(state,methods,"new",&newVideo);
    field(state,methods,"delete",&deleteNode);
    installNodeMethods(state,methods);
    for(int i=0;i<6;++i) {
        lua_pushstring(state,videoMethods[i].name);lua_pushlightuserdata(state,const_cast<VideoMethodRecord*>(&videoMethods[i]));
        lua_pushcclosure(state,&invokeVideo,1);lua_rawset(state,methods);
    }
    lua_newtable(state);field(state,lua_gettop(state),"__call",&newVideo);lua_setmetatable(state,methods);
    lua_pop(state,3);
    GameGuiVideoServices::Required().InstallLuaRoutes(state);
}
}
