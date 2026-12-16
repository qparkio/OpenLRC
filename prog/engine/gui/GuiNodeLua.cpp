#include "GuiNodeLua.h"
#include "GuiNodeProperties.h"
#include "GuiEventLua.h"
#include "WidgetLuaDistanceEvaluation.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <stdexcept>
#include <string>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
char wrapperKindsKey;
struct NodeUserdata {
    WidgetEventFallbackRecord* record; // native-compatible pointer word FIRST
    std::shared_ptr<GuiNode::LuaHandle> handle;
};
static_assert(sizeof(NodeUserdata)==12,"GuiNode host wrapper requires its actual Win32 layout");
void WrapperKinds(lua_State* s, bool create) {
    lua_pushlightuserdata(s,&wrapperKindsKey);lua_rawget(s,LUA_REGISTRYINDEX);
    if(lua_isnil(s,-1)&&create) {
        lua_pop(s,1);lua_newtable(s);
        lua_pushlightuserdata(s,&wrapperKindsKey);lua_pushvalue(s,-2);lua_rawset(s,LUA_REGISTRYINDEX);
    }
}
void* FamilyStorage(lua_State* s, int index, const char* expected) {
    if (lua_isnil(s,index)) return nullptr;
    void* result = nullptr;
    if (lua_type(s,index)==LUA_TUSERDATA && lua_getmetatable(s,index)) {
        lua_pushliteral(s,"__name");lua_rawget(s,-2);
        std::string actual=lua_type(s,-1)==LUA_TSTRING?lua_tostring(s,-1):"";lua_pop(s,1);
        luaL_getmetatable(s,actual.c_str());bool registered=lua_rawequal(s,-1,-2)!=0;lua_pop(s,2);
        std::string current=actual;std::vector<std::string> visited;
        while (registered&&!current.empty()) {
            if (std::find(visited.begin(),visited.end(),current)!=visited.end()) break;
            visited.push_back(current);luaL_getmetatable(s,current.c_str());
            if (!lua_istable(s,-1)) {lua_pop(s,1);break;}
            if (current==expected) {lua_pop(s,1);result=luaL_checkudata(s,index,actual.c_str());break;}
            lua_pushliteral(s,"__parent");lua_rawget(s,-2);
            current=lua_type(s,-1)==LUA_TSTRING?lua_tostring(s,-1):"";lua_pop(s,2);
        }
    }
    if(result&&!std::strcmp(expected,"GuiNode")&&GuiNodeLuaWrapper(s,index)==GuiNodeLuaWrapperKind::Unknown)
        result=nullptr;
    if (!result) luaL_typerror(s,index,expected);
    return result;
}
GuiNode& Self(lua_State* s) {
    auto* node=readGuiNodeLua(s,1);
    if (!node) {luaL_error(s,"null GuiNode");throw std::logic_error("Lua error returned");}
    lua_remove(s,1);return *node;
}
GuiNode& Resolve(GuiNodeLuaContext& c,WidgetEventFallbackRecord& record) {
    auto i=c.nodes.find(&record);
    if ((record.virtualTable!=0x009e7b00 && record.virtualTable!=0x009ec4a0 &&
         record.virtualTable!=0x009eb5c0 && record.virtualTable!=0x009ecac0 &&
         record.virtualTable!=0x009e8500 && record.virtualTable!=0x009ed280 &&
         record.virtualTable!=0x009ed9c0 && record.virtualTable!=0x009eb6a0 &&
         record.virtualTable!=0x009ee380)||i==c.nodes.end()||!i->second||&i->second->record()!=&record)
        throw std::logic_error("GuiNode record is outside the live base family");
    return *i->second;
}
std::int32_t Truncate(double value) {
    unsigned short originalControl, truncateControl;
    std::int32_t result;
    __asm fnstcw originalControl
    truncateControl=static_cast<unsigned short>(originalControl|0x0c00);
    __asm fldcw truncateControl
    __asm fld qword ptr value
    __asm fistp result
    __asm fldcw originalControl
    return result;
}
struct NameArgument {
    foundation::GlobalNameMap*& names;
    std::int32_t id=-1;
    NameArgument(lua_State* s,foundation::GlobalNameMap*& map):names(map) {
        if (lua_type(s,1)==LUA_TSTRING) id=names->Acquire(lua_tostring(s,1));
        else if (lua_type(s,1)==LUA_TNUMBER) {
            const auto candidate=Truncate(lua_tonumber(s,1));
            if (names->ReferenceCount(candidate)>0) {id=candidate;names->AddRef(id);}
        }
    }
    ~NameArgument() {if(id!=-1)names->Release(id);}
};
int New(lua_State* s) {lua_remove(s,1);pushOwnedGuiNodeLua(s,new GuiNode(guiNodeLuaContext(s)));return 1;}
int Index(lua_State* s) {auto& n=Self(s);return dagor::script::LuaObjectBinding(n.ClassName(),false).dispatch(s,n.properties(),&n.context().codec,false);}
int NewIndex(lua_State* s) {auto& n=Self(s);return dagor::script::LuaObjectBinding(n.ClassName(),false).dispatch(s,n.properties(),&n.context().codec,true);}
int Equal(lua_State* s) {lua_pushboolean(s,readGuiNodeLua(s,1)==readGuiNodeLua(s,2));return 1;}
int ToString(lua_State* s) {
    auto* n=readGuiNodeLua(s,1);
    if(!n)lua_pushliteral(s,"<GuiNode (NULL)>");
    else lua_pushfstring(s,"<GuiNode (%p) '%s'>",&n->record(),n->context().destruction.objectNames->Name(static_cast<std::int32_t>(n->record().opaque190)));
    return 1;
}
int Delete(lua_State* s) {auto* n=readGuiNodeLua(s,1);lua_remove(s,1);delete n;return 0;}
int GarbageCollect(lua_State* s) {
    if(GuiNodeLuaWrapper(s,1)!=GuiNodeLuaWrapperKind::HostHandle)
        return luaL_error(s,"GuiNode GC requires its actual host handle wrapper");
    auto* wrapper=static_cast<NodeUserdata*>(lua_touserdata(s,1));
    auto& slots=wrapper->handle->wrapperSlots;
    slots.erase(std::remove(slots.begin(),slots.end(),&wrapper->record),slots.end());
    wrapper->~NodeUserdata();ForgetGuiNodeLuaWrapper(s,1);return 0; // host storage only, never native node GC
}
int Init(lua_State* s) {Self(s).initControlHandlers();return 0;}
int AddChild(lua_State* s) {auto& n=Self(s);n.addChild(readGuiNodeLua(s,1));return 0;}
int Unlink(lua_State* s) {Self(s).unlink();return 0;}
int Front(lua_State* s) {auto& n=Self(s);pushGuiVisualLua(s,static_cast<GuiVisual*>(n.record().secondVisual));return 1;}
int Back(lua_State* s) {auto& n=Self(s);pushGuiVisualLua(s,static_cast<GuiVisual*>(n.record().firstVisual));return 1;}
int SetFront(lua_State* s) {auto& n=Self(s);n.setFrontVisual(readGuiVisualLua(s,1));return 0;}
int SetBack(lua_State* s) {auto& n=Self(s);n.setBackVisual(readGuiVisualLua(s,1));return 0;}
int Recalc(lua_State* s) {Self(s).recalcRect();return 0;}
int Move(lua_State* s) {
    auto& n=Self(s);if(auto* p=n.record().parent)Resolve(n.context(),*p).addChild(&n);return 0;
}
template<bool hide> int Visible(lua_State* s) {
    auto& n=Self(s);const bool requested=lua_gettop(s)==0?true:lua_toboolean(s,1)!=0;
    if(!n.context().shownClass)return luaL_error(s,"GuiNode visibility event classes are not bound");
    n.setVisible(hide?!requested:requested);return 0;
}
int IsVisible(lua_State* s) {auto& n=Self(s);lua_pushboolean(s,(n.record().flagsF8&1)==0);return 1;}
int UID(lua_State* s) {
    auto& n=Self(s);static_assert(sizeof(void*)==4,"GuiNode UID contract requires Win32");
    lua_pushnumber(s,static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&n.record())));return 1;
}
int Screen(lua_State* s) {
    auto& n=Self(s);if(!n.context().metrics)return luaL_error(s,"GuiNode metrics/font services are not bound");
    const auto w=Truncate(lua_tonumber(s,-2));const auto h=Truncate(lua_tonumber(s,-1));n.overrideScreen(w,h);return 0;
}
template<bool vertical> int Eval(lua_State* s) {
    auto& n=Self(s);
    // Tighten only foreign ABI acceptance: the recovered evaluator's generated
    // actual-name fallback alone is not a proof of distance payload ancestry.
    (void)FamilyStorage(s,1,"GuiDistance");
    WidgetLuaDistanceContext c{n.context().strings};
    return vertical?EvaluateWidgetLuaVertical(n.record(),s,c):EvaluateWidgetLuaHorizontal(n.record(),s,c);
}
template<bool visual,bool required> int Lookup(lua_State* s) {
    auto& n=Self(s);NameArgument name(s,n.context().destruction.objectNames);
    if constexpr(visual) {
        auto* result=n.findVisual(name.id);
        if(!result&&required)return luaL_error(s,"Can't find GuiVisual '%s' in sub-tree of '%s'",name.names->Name(name.id),name.names->Name(static_cast<std::int32_t>(n.record().opaque190)));
        pushGuiVisualLua(s,result);
    } else {
        auto* result=n.findNode(name.id);
        if(!result&&required)return luaL_error(s,"Can't find GuiNode '%s' in sub-tree of '%s'",name.names->Name(name.id),name.names->Name(static_cast<std::int32_t>(n.record().opaque190)));
        pushGuiNodeLua(s,result);
    }
    return 1;
}
template<bool hit> int Configure(lua_State* s) {
    auto& n=Self(s);auto* c=n.context().hooks;
    if(!c||!c->create)return luaL_error(s,"GuiNode renderer/hittester factory service is not bound");
    return hit?ConfigureWidgetLuaHitTester(n.record(),s,*c):ConfigureWidgetLuaDrawDelegate(n.record(),s,*c);
}
template<int kind> int Listen(lua_State* s) {
    auto& n=Self(s);auto* runtime=n.context().handlers;
    if(!runtime||!runtime->forwardHandlerEvent)return luaL_error(s,"GuiNode Lua handler services are not bound");
    auto& hub=reinterpret_cast<events::EventHubStorage&>(n.record());
    if constexpr(kind==0)return events::AppendEventHandlerLua(hub,s,*runtime); // 00701B1C
    else if constexpr(kind==1)return events::PrependEventHandlerLua(hub,s,*runtime); // 007015F0
    else return events::RemoveEventHandlerLua(hub,s,*runtime);
}
std::int32_t ModalForward(void* widget,events::EventRecord& e,events::EventHubStorage&) {
    auto& n=*static_cast<GuiNode*>(widget);
    return ForwardWidgetInput(reinterpret_cast<WidgetVisibilityRecord&>(n.record()),e,*n.context().input);
}
int Modal(lua_State* s) {
    auto& n=Self(s);auto* c=n.context().input;
    if(!c||!c->embeddedHandler)return luaL_error(s,"GuiNode modal input services are not bound");
    const bool enabled=lua_gettop(s)==0||lua_toboolean(s,1)!=0;
    auto& before=reinterpret_cast<events::EventHubStorage&>(n.record()).before;
    events::RemoveEventHandler(before,&n,ModalForward);
    if(enabled)events::PrependEventHandler(before,&n,ModalForward,8);
    return 0;
}
int Handle(lua_State* s) {
    auto& n=Self(s);auto* e=readGuiEventLua(s,1);
    if(!e)return luaL_error(s,"GuiNode handleEvent requires a live Event");
    lua_pushnumber(s,n.dispatch(*e));return 1;
}
void Field(lua_State* s,int table,const char* name,lua_CFunction f) {lua_pushstring(s,name);lua_pushcfunction(s,f);lua_rawset(s,table);}
void Wrap(lua_State* s,GuiNode* n,bool owned) {
    if(!n){lua_pushnil(s);return;}
    auto* wrapper=new(lua_newuserdata(s,sizeof(NodeUserdata)))NodeUserdata{&n->record(),n->handle()};
    wrapper->handle->wrapperSlots.push_back(&wrapper->record);
    luaL_getmetatable(s,n->ClassName());if(lua_isnil(s,-1))luaL_error(s,"GuiNode class must be registered before wrapping");lua_setmetatable(s,-2);
    MarkGuiNodeLuaWrapper(s,-1,GuiNodeLuaWrapperKind::HostHandle);
    n->setLuaWrapperOwned(owned);
}
}
void MarkGuiNodeLuaWrapper(lua_State* s,int index,GuiNodeLuaWrapperKind kind) {
    if(lua_type(s,index)!=LUA_TUSERDATA||
        (kind!=GuiNodeLuaWrapperKind::NativeRecord&&kind!=GuiNodeLuaWrapperKind::HostHandle))
        throw std::invalid_argument("GuiNode wrapper marker requires actual userdata and storage layout");
    void* storage=lua_touserdata(s,index);
    const auto previous=GuiNodeLuaWrapper(s,index);
    if(previous!=GuiNodeLuaWrapperKind::Unknown&&previous!=kind)
        throw std::logic_error("GuiNode userdata already has a different storage layout");
    WrapperKinds(s,true);
    // A lightuserdata key keeps the layout available during __gc, without
    // keeping the userdata alive. Its own GC removes the key before reuse.
    lua_pushlightuserdata(s,storage);lua_pushnumber(s,static_cast<unsigned>(kind));lua_rawset(s,-3);lua_pop(s,1);
}
GuiNodeLuaWrapperKind GuiNodeLuaWrapper(lua_State* s,int index) {
    if(lua_type(s,index)!=LUA_TUSERDATA)return GuiNodeLuaWrapperKind::Unknown;
    void* storage=lua_touserdata(s,index);WrapperKinds(s,false);
    if(!lua_istable(s,-1)){lua_pop(s,1);return GuiNodeLuaWrapperKind::Unknown;}
    lua_pushlightuserdata(s,storage);lua_rawget(s,-2);
    const auto value=lua_type(s,-1)==LUA_TNUMBER?lua_tonumber(s,-1):0;lua_pop(s,2);
    return value==static_cast<unsigned>(GuiNodeLuaWrapperKind::NativeRecord)?GuiNodeLuaWrapperKind::NativeRecord:
        value==static_cast<unsigned>(GuiNodeLuaWrapperKind::HostHandle)?GuiNodeLuaWrapperKind::HostHandle:
        GuiNodeLuaWrapperKind::Unknown;
}
void ForgetGuiNodeLuaWrapper(lua_State* s,int index) {
    if(lua_type(s,index)!=LUA_TUSERDATA)return;
    void* storage=lua_touserdata(s,index);WrapperKinds(s,false);
    if(lua_istable(s,-1)) {lua_pushlightuserdata(s,storage);lua_pushnil(s);lua_rawset(s,-3);}
    lua_pop(s,1);
}
GuiNode::GuiNode(GuiNodeLuaContext& c):GuiNode(c,
    std::make_shared<WidgetEventFallbackRecord>(),
    [](WidgetEventFallbackRecord& r,void* p) {DestroyBaseWidget(r,static_cast<GuiNodeLuaContext*>(p)->destruction);},&c) {
    ConstructDefaultBaseWidget(record_,c.events);
}
GuiNode::GuiNode(GuiNodeLuaContext& c,std::shared_ptr<WidgetEventFallbackRecord> storage,
    RecordDestroy destroy,void* destroyContext):context_(c),storage_(std::move(storage)),
    record_(*storage_),destroyRecord_(destroy),destroyContext_(destroyContext),
    handle_(std::make_shared<LuaHandle>(LuaHandle{this,{}})) {
    if(!destroyRecord_)throw std::invalid_argument("GuiNode storage requires real destruction");
    c.nodes.emplace(&record_,this);
}
void GuiNode::initControlHandlers() {} // native base +20 = RET 00453994
void GuiNode::setLuaWrapperOwned(bool owned) {record_.opaque19C[4]=owned?1:0;}
std::int32_t GuiNode::acquireHandlerClass() {
    if(!context_.handlerNames||!context_.guiNodeClass)throw std::logic_error("GuiNode class provider missing");
    context_.handlerNames->AddRef(*context_.guiNodeClass);return *context_.guiNodeClass;
}
bool GuiNode::isHandlerClass(std::int32_t consumed) {
    auto& h=context_;auto& names=*h.handlerNames;const auto* candidate=names.Name(consumed);
    names.AddRef(*h.guiNodeClass);bool match=candidate==names.Name(*h.guiNodeClass);
    if(!match){names.AddRef(consumed);match=events::IsEventHubClass(consumed,*h.eventHubClass,*h.eventNodeClass,names);}
    if(*h.guiNodeClass!=-1)names.Release(*h.guiNodeClass);
    if(consumed!=-1)names.Release(consumed);return match;
}
GuiNode::~GuiNode() noexcept(false) {
    for(auto** slot:handle_->wrapperSlots)*slot=nullptr;handle_->node=nullptr;
    properties_.reset(nullptr,nullptr);
    destroyRecord_(record_,destroyContext_);
    context_.nodes.erase(&record_);
}
dagor::script::PropertyAccess& GuiNode::properties() {
    if(!properties_.get()) {auto descriptor=createGuiNodePropertyDescriptor(*this);if(!descriptor.access||!descriptor.owner)throw std::logic_error("GuiNode property factory returned no descriptor");properties_.reset(descriptor.access,descriptor.owner);}
    return *properties_.get();
}
std::int32_t GuiNode::dispatch(events::EventRecord& e) {return context_.dispatch.DispatchWidget(record_,e);}
void GuiNode::addChild(GuiNode* child) {AppendWidgetChild(reinterpret_cast<WidgetHierarchyRecord&>(record_),child?reinterpret_cast<WidgetHierarchyRecord*>(&child->record()):nullptr,context_.hierarchy);}
void GuiNode::unlink() {DetachWidgetFromParent(reinterpret_cast<WidgetHierarchyRecord&>(record_),context_.hierarchy);}
void GuiNode::setBackVisual(GuiVisual* v) {record_.firstVisual=v;}
void GuiNode::setFrontVisual(GuiVisual* v) {record_.secondVisual=v;}
void GuiNode::setVisible(bool visible) {if(!context_.shownClass)throw std::logic_error("GuiNode shown event class missing");context_.dispatch.SetVisible(record_,visible,*context_.shownClass);}
void GuiNode::recalcRect() {
    events::EventRecord e; e.virtualTable=0x009d6218;e.handler=&record_;e.propagation=0;e.eventClass=context_.hierarchy.coordinateClass;
    context_.events.names.AddRef(e.eventClass);dispatch(e);if(e.eventClass!=-1)context_.events.names.Release(e.eventClass);
}
void GuiNode::overrideScreen(std::int32_t w,std::int32_t h) {if(!context_.metrics)throw std::logic_error("GuiNode metrics service missing");UpdateWidgetMetrics(record_,w,h,*context_.metrics);}
GuiNode* GuiNode::findNode(std::int32_t& id,bool required) {
    auto* record=required?RequireNamedWidget(record_,id,context_.lookup):FindNamedWidget(record_,id,context_.lookup);
    return record?&Resolve(context_,*record):nullptr;
}
GuiVisual* GuiNode::findVisual(std::int32_t& id,bool required) {return static_cast<GuiVisual*>(required?RequireWidgetVisual(record_,id,context_.lookup):FindWidgetVisual(record_,id,context_.lookup));}
void bindGuiNodeLuaContext(lua_State* s,GuiNodeLuaContext& c) {
    if(!c.strings||!c.events.defaultRecords||!c.events.globalDelete.release||!c.hierarchy.names||!c.destruction.objectNames)
        throw std::invalid_argument("GuiNode requires stable real allocators and name providers");
    lua_pushlightuserdata(s,&contextKey);lua_pushlightuserdata(s,&c);lua_rawset(s,LUA_REGISTRYINDEX);
}
GuiNodeLuaContext& guiNodeLuaContext(lua_State* s) {lua_pushlightuserdata(s,&contextKey);lua_rawget(s,LUA_REGISTRYINDEX);auto* c=static_cast<GuiNodeLuaContext*>(lua_touserdata(s,-1));lua_pop(s,1);if(!c)throw std::logic_error("GuiNode context missing");return *c;}
GuiNode* readGuiNodeLua(lua_State* s,int index) {
    auto* storage=static_cast<NodeUserdata*>(FamilyStorage(s,index,"GuiNode"));
    if(!storage||!storage->record)return nullptr;
    // The first pointer word is sufficient for foreign-compatible native
    // borrowed wrappers; do not assume their trailing shared-handle layout.
    return &Resolve(guiNodeLuaContext(s),*storage->record);
}
void pushGuiNodeLua(lua_State* s,GuiNode* n) {Wrap(s,n,false);}
void pushOwnedGuiNodeLua(lua_State* s,GuiNode* n) {Wrap(s,n,true);}
void pushGuiNodeRecordLua(lua_State* s,WidgetEventFallbackRecord* r) {pushGuiNodeLua(s,r?&Resolve(guiNodeLuaContext(s),*r):nullptr);}
int guiGetMainWindowRootLua(lua_State* s) {auto& c=guiNodeLuaContext(s);if(!c.mainWindowRoot)return luaL_error(s,"main-window root provider is not bound");pushGuiNodeLua(s,c.mainWindowRoot(c.services));return 1;}
void bindGuiNodeHandlerBridge(lua_State* s) {
    auto& c=guiNodeLuaContext(s);
    if(!c.handlerNames||!c.guiNodeClass||!c.eventHubClass||!c.eventNodeClass)
        throw std::invalid_argument("GuiNode handler-class provider is not bound");
    if(!c.handlerContext||&c.handlerContext->hubLua.handlerClasses!=c.handlerNames||
        &c.handlerContext->hubLua!=c.handlers||
        std::strcmp(c.handlerNames->Name(*c.guiNodeClass),"CLSID_GuiNode")||
        std::strcmp(c.handlerNames->Name(*c.eventHubClass),"CLSID_EventHandlerHub")||
        std::strcmp(c.handlerNames->Name(*c.eventNodeClass),"CLSID_EventHandlerNode"))
        throw std::invalid_argument("GuiNode bridge requires the bound handler context and actual acquired class IDs");
    c.handlerBridge={&c,
        [](void*,lua_State* state,events::EventHandlerNodeRecord& r){pushGuiNodeRecordLua(state,reinterpret_cast<WidgetEventFallbackRecord*>(&r));},
        [](void* p,events::EventHandlerNodeRecord& r){return Resolve(*static_cast<GuiNodeLuaContext*>(p),reinterpret_cast<WidgetEventFallbackRecord&>(r)).ClassName();},
        [](void* p,events::EventHandlerNodeRecord& r){auto& h=*static_cast<GuiNodeLuaContext*>(p);return Resolve(h,reinterpret_cast<WidgetEventFallbackRecord&>(r)).acquireHandlerClass();},
        [](void* p,events::EventHandlerNodeRecord& r,std::int32_t consumed){auto& h=*static_cast<GuiNodeLuaContext*>(p);return Resolve(h,reinterpret_cast<WidgetEventFallbackRecord&>(r)).isHandlerClass(consumed);},
        [](void* p,events::EventHandlerNodeRecord& r,events::EventRecord* e,events::EventHandlerNodeRecord*){if(!e)throw std::invalid_argument("null GuiNode event");return Resolve(*static_cast<GuiNodeLuaContext*>(p),reinterpret_cast<WidgetEventFallbackRecord&>(r)).dispatch(*e);}};
    bindGuiNodeEventHandlerLuaBridge(s,c.handlerBridge);
}
int registerGuiNodeLuaBindings(lua_State* s) {
    (void)guiNodeLuaContext(s);lua_getglobal(s,"EventHandlerHub");if(!lua_istable(s,-1))return luaL_error(s,"EventHandlerHub must be registered before GuiNode");lua_pop(s,1);
    lua_newtable(s);const int methods=lua_gettop(s);lua_pushvalue(s,methods);lua_setglobal(s,"GuiNode");
    lua_getglobal(s,"EventHandlerHub");lua_pushnil(s);while(lua_next(s,-2)){lua_pushvalue(s,-2);lua_pushvalue(s,-2);lua_rawset(s,methods);lua_pop(s,1);}lua_pop(s,1);
    luaL_newmetatable(s,"GuiNode");const int meta=lua_gettop(s);
    lua_pushliteral(s,"__name");lua_pushliteral(s,"GuiNode");lua_rawset(s,meta);
    lua_pushliteral(s,"__parent");lua_pushliteral(s,"EventHandlerHub");lua_rawset(s,meta);
    lua_pushliteral(s,"__metatable");lua_pushvalue(s,methods);lua_rawset(s,meta);
    Field(s,meta,"__index",Index);Field(s,meta,"__newindex",NewIndex);Field(s,meta,"__eq",Equal);Field(s,meta,"__tostring",ToString);Field(s,meta,"__gc",GarbageCollect);
    Field(s,methods,"new",New);Field(s,methods,"delete",Delete);
    const luaL_reg entries[]{
        {"addHandler",Listen<0>},{"removeHandler",Listen<2>},{"addHandlerFirst",Listen<0>},{"addHandlerLast",Listen<1>},
        {"initControlHandlers",Init},{"evalX",Eval<false>},{"evalY",Eval<true>},
        {"getBackVisual",Back},{"getFrontVisual",Front},{"setBackVisual",SetBack},{"setFrontVisual",SetFront},
        {"setRenderer",Configure<false>},{"setHittester",Configure<true>},{"recalcRect",Recalc},{"unlink",Unlink},{"addChild",AddChild},{"moveToFront",Move},
        {"show",Visible<false>},{"hide",Visible<true>},{"findNode",Lookup<false,false>},{"getNode",Lookup<false,true>},
        {"findVisual",Lookup<true,false>},{"getVisual",Lookup<true,true>},{"makeModal",Modal},{"getUID",UID},{"overrideScreen",Screen},{"isVisible",IsVisible},{nullptr,nullptr}};
    for(auto* e=entries;e->name;++e)Field(s,methods,e->name,e->func);
    Field(s,methods,"handleEvent",Handle); // genuine inherited virtual dispatch
    lua_newtable(s);Field(s,lua_gettop(s),"__call",New);lua_setmetatable(s,methods);lua_pop(s,2);return 0;
}
int registerGuiNodeLuaBindings(lua_State* s,GuiNodeLuaContext& c) {bindGuiNodeLuaContext(s,c);return registerGuiNodeLuaBindings(s);}
}
