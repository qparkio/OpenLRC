#include "GameGuiRuntime.h"
#include "ScriptSys/ScriptRuntime.h"
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
#include <cstring>
#include <map>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiRuntimeServices* activeRuntime;
gui::WidgetHookFactoryEntry* entries(foundation::RawStorage& table) {
    return reinterpret_cast<gui::WidgetHookFactoryEntry*>(table.data);
}
std::uint32_t factoryTable(foundation::DObject& owner) {
    //Identity tokens are data only. Actual calls use the typed host owner.
    const auto* name=owner.ClassName();
    if(!std::strcmp(name,"StdGuiSliderRenderer"))return 0x009ed2e0;
    if(!std::strcmp(name,"StdGuiNodeListRenderer"))return 0x009e556c;
    if(!std::strcmp(name,"StdGuiVisualListRenderer"))return 0x009e5544;
    if(!std::strcmp(name,"StdGuiButtonRenderer"))return 0x009ec480;
    if(!std::strcmp(name,"StdGuiTextEditRenderer"))return 0x009ecb20;
    if(dynamic_cast<GameGuiSliderHittester*>(&owner))return 0x009e5520;
    if(dynamic_cast<gui::GuiSolidBoxHittester*>(&owner))return 0x009e55d0;
    if(dynamic_cast<gui::GuiRendererFactory*>(&owner))return 0x009e7b60;
    throw std::invalid_argument("GUI factory has no recovered concrete owner");
}
struct FactoryCleanup {
    GameGuiRuntimeServices& self;gui::WidgetHookFactoryRecord*& token;
    ~FactoryCleanup() noexcept(false) {
        auto* previous=token;token=nullptr;
        if(previous)self.Factory(previous)->Release();
    }
};
struct NameCleanup {
    foundation::GlobalNameMap*& names;std::int32_t& id;
    ~NameCleanup() noexcept(false) {if(id!=-1)names->Release(id);}
};
void destroyEntry(GameGuiRuntimeServices& self,gui::WidgetHookFactoryEntry& entry) {
    FactoryCleanup cleanup{self,entry.factory};
    if(entry.name!=-1)self.names->Release(entry.name);
    //FactoryCleanup clears before Release, including the name-release unwind.
}
std::int32_t truncateNumber(double value) { //005d3e7c,not nearbyint
    unsigned short previous,truncating;std::int32_t result;
    __asm fnstcw previous
    truncating=static_cast<unsigned short>(previous|0x0c00);
    __asm fldcw truncating
    __asm fld qword ptr value
    __asm fistp result
    __asm fldcw previous
    return result;
}
struct LuaName {
    foundation::GlobalNameMap*& names;std::int32_t id=-1;
    explicit LuaName(lua_State* lua):names(GameGuiRuntimeServices::Required().names) {
        const auto type=lua_type(lua,1);
        if(type==LUA_TNUMBER) {
            const auto candidate=truncateNumber(lua_tonumber(lua,1));
            if(names->ReferenceCount(candidate)>0){id=candidate;names->AddRef(id);}
        } else if(type==LUA_TSTRING)id=names->Acquire(lua_tostring(lua,1));
    }
    ~LuaName() noexcept(false) {if(id!=-1)names->Release(id);}
};
int addRenderer(lua_State* lua) { //0085a7e0
    LuaName name(lua);
    auto* renderer=lua_type(lua,2)==LUA_TNIL?nullptr:gui::readGuiRendererFactoryLua(lua,2);
    AddGameGuiRenderer(&name.id,renderer);return 0;
}
int removeRenderer(lua_State* lua) { //0085aedc
    LuaName name(lua);RemoveGameGuiRenderer(&name.id);return 0;
}
foundation::DObject* createHook(void* context,gui::WidgetHookFactoryRecord& factory,
    gui::WidgetEventFallbackRecord& record) {
    return static_cast<GameGuiRuntimeServices*>(context)->CreateHook(factory,record);
}
const char* moduleName(foundation::InitializationModule&) {return "GUI";} //005ca518
void initializeModule(foundation::InitializationModule&) {InitializeGameGuiRuntime();}
void shutdownModule(foundation::InitializationModule&) {ShutdownGameGuiRuntime();}
}
struct GameGuiRuntimeServices::Bindings {
    struct Token {gui::WidgetHookFactoryRecord record;foundation::DObject* owner;};
    std::map<foundation::DObject*,std::unique_ptr<Token>> factories;
    std::map<gui::WidgetHookFactoryRecord*,Token*> tokens;
    gui::WidgetLuaHookConfigurationContext hooks;
    std::unique_ptr<foundation::InitializationModule> module;
    explicit Bindings(GameGuiRuntimeServices& self)
        :hooks{self.names,self.state.renderers.entries,self.state.hittesters.entries,
            &self,createHook} {}
    foundation::InitializationModule& Module(foundation::ModuleRecord& record) {
        if(!module||&module->record!=&record)
            module=std::make_unique<foundation::InitializationModule>(
                foundation::InitializationModule{record,nullptr,moduleName,initializeModule,shutdownModule});
        return *module;
    }
};
GameGuiRuntimeServices::GameGuiRuntimeServices(GameGuiRuntimeState state,
    GameFoundationBridge& foundation,foundation::GlobalNameMap*& names,
    foundation::ModuleRegistry& modules,GameGuiStandardStyleServices& styles,
    GameGuiInputHubServices& input,GameGuiManagerServices& cursors,
    GameGuiWindowServices& windows,GameMenuServices& menu)
    :state(state),foundation(foundation),names(names),modules(modules),styles(styles),
     input(input),cursors(cursors),windows(windows),menu(menu),
     bindings_(std::make_unique<Bindings>(*this)) {}
GameGuiRuntimeServices::~GameGuiRuntimeServices(){Deactivate();}
void GameGuiRuntimeServices::Activate() {
    if(activeRuntime&&activeRuntime!=this)throw std::logic_error("GUI runtime already composed");
    if(!names||&input.state.windows!=&windows.state.windows||
       &cursors.objectNames!=&names||&styles.nodes.destruction.objectNames!=&names)
        throw std::invalid_argument("GUI runtime requires canonical window/name owners");
    activeRuntime=this;
}
void GameGuiRuntimeServices::Deactivate() noexcept {if(activeRuntime==this)activeRuntime=nullptr;}
GameGuiRuntimeServices& GameGuiRuntimeServices::Required() {
    if(!activeRuntime)throw std::logic_error("GUI runtime is not composed");return *activeRuntime;
}
gui::WidgetLuaHookConfigurationContext& GameGuiRuntimeServices::Hooks() noexcept {return bindings_->hooks;}
gui::WidgetHookFactoryRecord* GameGuiRuntimeServices::Token(foundation::DObject* owner) {
    if(!owner)return nullptr;
    auto& token=bindings_->factories[owner];
    if(!token) {
        token=std::make_unique<Bindings::Token>(Bindings::Token{{factoryTable(*owner)},owner});
        bindings_->tokens.emplace(&token->record,token.get());
    }
    token->record.virtualTable=factoryTable(*owner); //host address can be reused
    return &token->record;
}
foundation::DObject* GameGuiRuntimeServices::Factory(gui::WidgetHookFactoryRecord* token) const {
    if(!token)return nullptr;
    const auto at=bindings_->tokens.find(token);
    if(at==bindings_->tokens.end())throw std::logic_error("foreign raw GUI factory token");
    return at->second->owner;
}
foundation::DObject* GameGuiRuntimeServices::CreateHook(gui::WidgetHookFactoryRecord& token,
    gui::WidgetEventFallbackRecord& record) {
    auto* owner=Factory(&token);
    if(auto* renderer=dynamic_cast<gui::GuiRendererFactory*>(owner))return renderer->Create(record);
    if(auto* slider=dynamic_cast<GameGuiSliderHittester*>(owner))return slider->Create(record);
    if(auto* solid=dynamic_cast<gui::GuiSolidBoxHittester*>(owner))return solid->Create(record);
    throw std::logic_error("GUI factory Create owner is missing");
}
void GameGuiRuntimeServices::Add(GameGuiFactoryTable selected,const std::int32_t* name,
    foundation::DObject* owner) { //005d3f78/005d459c,identical source algorithms
    if(!owner)return;
    auto& table=selected.entries;
    auto* incoming=Token(owner);
    auto* captured=entries(table);const auto count=table.count;const auto identity=*name;
    for(std::int32_t i=0;i<count;++i)if(captured[i].name==identity) {
        auto* temporary=incoming;owner->AddRef();FactoryCleanup cleanup{*this,temporary};
        auto* previous=captured[i].factory;captured[i].factory=temporary;
        owner->AddRef();if(previous)Factory(previous)->Release();return;
    }
    gui::WidgetHookFactoryEntry temporary{nullptr,-1};
    FactoryCleanup factoryCleanup{*this,temporary.factory};
    NameCleanup nameCleanup{names,temporary.name};
    {
        auto* assigning=incoming;owner->AddRef();FactoryCleanup cleanup{*this,assigning};
        temporary.factory=assigning;owner->AddRef();
    }
    temporary.name=*name;names->AddRef(temporary.name);
    auto at=table.count;const auto next=at+1;
    if(table.capacity<next) {
        auto* allocator=selected.allocator;auto* oldData=table.data;
        const auto requested=std::uint32_t(next>table.capacity+8?next:table.capacity+8)*8u;
        const auto enough=allocator->methods->hasCapacity(allocator,oldData,requested);
        const auto bytes=allocator->methods->blockSize(allocator,oldData); //even when false
        if(enough) {
            at=table.count;table.capacity=bytes>>3;
            table.data=reinterpret_cast<unsigned char*>(std::uintptr_t(1));
            table.count=at+1; //native MOVZX BL boolean is published as data pointer
        } else {
            //The raw source is copied by00796d70 and then copy-constructed below.
            at=lrc_score_host::insertArray(reinterpret_cast<void**>(&table.data),
                &table.capacity,&table.count,selected.allocator,table.count,1,8,&temporary,8);
            if(at<0)return;
        }
    } else table.count=next;
    auto* output=entries(table)+at; //captured before the first AddRef call
    if(output) {
        output->factory=temporary.factory;
        if(output->factory)Factory(output->factory)->AddRef();
        output->name=temporary.name;names->AddRef(output->name);
    }
}
void GameGuiRuntimeServices::Remove(GameGuiFactoryTable selected,const std::int32_t* name) {
    auto& table=selected.entries;auto count=table.count;
    for(std::int32_t i=0;i<count;++i)if(entries(table)[i].name==*name) {
        destroyEntry(*this,entries(table)[i]);count=table.count;
        const auto remaining=count-i-1;
        if(remaining>0) {
            std::memmove(entries(table)+i,entries(table)+i+1,std::size_t(remaining)*8);
            count=table.count;
        }
        table.count=--count;
        //Native advances i after erase: adjacent duplicate identities are skipped.
    }
}
void GameGuiRuntimeServices::Clear(GameGuiFactoryTable selected) {
    auto& table=selected.entries;
    for(std::int32_t i=0;i<table.count;++i)destroyEntry(*this,entries(table)[i]);
    if(table.data)selected.allocator->methods->release(selected.allocator,table.data);
    table.data=nullptr;table.count=0;table.capacity=0; //captured allocator retained
}
void __fastcall AddGameGuiRenderer(const std::int32_t* name,gui::GuiRendererFactory* value) {
    auto& self=GameGuiRuntimeServices::Required();self.Add(self.state.renderers,name,value);
}
void __fastcall RemoveGameGuiRenderer(const std::int32_t* name) {
    auto& self=GameGuiRuntimeServices::Required();self.Remove(self.state.renderers,name);
}
void __fastcall AddGameGuiHittester(const std::int32_t* name,foundation::DObject* value) {
    auto& self=GameGuiRuntimeServices::Required();self.Add(self.state.hittesters,name,value);
}
void ClearGameGuiRenderers(){auto& self=GameGuiRuntimeServices::Required();self.Clear(self.state.renderers);}
void ClearGameGuiHittesters(){auto& self=GameGuiRuntimeServices::Required();self.Clear(self.state.hittesters);}
void InitializeGameGuiRuntime() { //005ca520
    auto& self=GameGuiRuntimeServices::Required();
    self.input.state.hub=CreateGameGuiInputHub();
    self.cursors.state.manager=CreateGameGuiCursorManager();
    if(auto* manager=self.cursors.state.manager) {
        self.menu.state.dialog=reinterpret_cast<NativeMenuDialog*>(manager);
        SelectGameGuiCursor(manager,&self.cursors.state.defaultName);
        auto* arrow=new gui::StdGuiPictureVisual(self.cursors.visuals,self.cursors.pictures,self.cursors.drawing);
        auto& geometry=arrow->layout().properties.geometry;
        geometry.anchorFlags=0;geometry.width.constant=32.f;geometry.height.constant=32.f;
        geometry.x.constant=-8.f;geometry.y.constant=-8.f;
        auto& setting=arrow->properties();auto& lookup=arrow->properties(); //two observable getters
        setting.setString(lookup.find("picture"),"ui/arrowcur");
        AddGameGuiCursorVisual(manager,&self.cursors.state.arrowName,arrow);
    }
    for(const char* name:{"StdBox","StdButton","StdTextEdit","StdVisualList","StdNodeList","StdGuiSliderRenderer"}) {
        auto* factory=CreateGameGuiDefaultRenderer(name); //factory before ClassId acquisition
        auto id=self.names->Acquire(name);NameCleanup cleanup{self.names,id};
        AddGameGuiRenderer(&id,factory);
    }
    for(const char* name:{"SolidBox","GuiSliderHittester"}) {
        auto id=self.names->Acquire(name);NameCleanup cleanup{self.names,id};
        auto* factory=CreateGameGuiDefaultHittester(name); //ClassId before factory
        AddGameGuiHittester(&id,factory);
    }
}
void ShutdownGameGuiRuntime() { //005cb254
    auto& self=GameGuiRuntimeServices::Required();auto& windows=self.windows.state.windows;
    auto count=windows.count;
    for(std::int32_t i=0;i<count;++i) {
        auto* window=reinterpret_cast<gui::GuiWindowContainerRecord**>(windows.data)[i];
        if(window){DestroyGameGuiWindow(window,1);count=windows.count;}
    }
    ClearGameGuiRenderers();ClearGameGuiHittesters();
    if(self.input.state.hub){DestroyGameGuiInputHub(self.input.state.hub,1);self.input.state.hub=nullptr;}
    if(self.cursors.state.manager){DestroyGameGuiCursorManager(self.cursors.state.manager,1);self.cursors.state.manager=nullptr;}
    self.menu.state.dialog=nullptr;
}
void RegisterGameGuiRuntimeModule() { //005cb2da..005cb320
    auto& self=GameGuiRuntimeServices::Required();auto* module=self.state.module;
    if(!module) {
        auto* allocator=self.foundation.Manager2Allocator(); //direct009b6a2c
        module=static_cast<foundation::ModuleRecord*>(allocator->methods->allocate(allocator,0x10));
        if(module){foundation::ConstructMaskedModule(*module,0x21,100);module->virtualTable=0x009e55b4;}
        self.state.module=module;
    }
    if(!module)throw std::logic_error("GUI module allocation returned native null registration target");
    self.modules.Register(&self.bindings_->Module(*module));
}
void DestroyGameGuiRuntimeModule(foundation::ModuleRecord* value,std::uint32_t flags) {
    foundation::DestroyModuleBase(*value);
    if(flags&1u)GameGuiRuntimeServices::Required().foundation.ReleaseAnyMemory(value);
}
int AddGameGuiRendererLua(lua_State* lua) {return addRenderer(lua);}
int RemoveGameGuiRendererLua(lua_State* lua) {return removeRenderer(lua);}
void RegisterGameGuiRuntimeLua(lua_State* lua) {
    (void)GameGuiRuntimeServices::Required();
    lua_getglobal(lua,"gui");
    if(!lua_istable(lua,-1)){lua_pop(lua,1);throw std::logic_error("GUI Lua namespace is missing");}
    lua_pushliteral(lua,"addRenderer");lua_pushcfunction(lua,AddGameGuiRendererLua);lua_rawset(lua,-3);
    lua_pushliteral(lua,"removeRenderer");lua_pushcfunction(lua,RemoveGameGuiRendererLua);lua_rawset(lua,-3);
    lua_pop(lua,1);
}
}
