#include "GameProcessPhysicalObjects.h"
#include "GameApplicationSceneLoadingCalls.h"
#include "GameProcessFoundation.h"
#include "GameProcessPhysics.h"
#include "game/GamePhysicalIniBindings.h"
#include "recovery/foundation_legacy_numeric.h"
#include "LrcLog.h"
#include <cstring>
#include <new>
#include <stdexcept>
#include <string_view>

namespace lrc::game {
namespace {
GameProcessPhysicalObjects* activePhysicalObjects;
const char* nativeText(const NativeScoreString& text) noexcept {
    return text.characters && text.count>0 ? text.characters : "";
}
void destroyDefinition(NativeSharedPhysicalObjectClass* value) {
    if(!value) return;
    //004ad3c0:div,cfg,name use their captured009b6a34 identities; allocation
    //itself was009b6a30/manager3 and uses the genuine any-memory deleter.
    for(auto* text : {&value->visualResource,&value->configuration,&value->className})
        if(text->characters) text->allocator->methods->release(text->allocator,text->characters);
    GameFoundationBridge::Required().ReleaseAnyMemory(value);
}
void __fastcall destroyClass(NativePlacementObjectClass* value,void*) { //004ad4a0,RET0
    destroyDefinition(static_cast<NativeSharedPhysicalObjectClass*>(value));
}
std::uint32_t __fastcall zeroClassQuery(NativePlacementObjectClass*,void*,void*,void*,void*) {
    return 0; //actual00492ed0; consumes exactly three stack arguments
}
PhysicalPlacement readPlacement(const NativeSharedPhysicalObjectClass& definition,
    const foundation::IniSection* section) {
    PhysicalPlacement p{nativeText(definition.configuration), definition.active != 0, definition.traceClip != 0,
        definition.subtype == 1, definition.minimumImpulse, definition.firstMinimumImpulse, definition.touchActivationRadius};
    if (!section) return p;
    p.active = PhysicalIniSectionBool(section, nullptr, "active", p.active) != 0;
    p.traceClip = PhysicalIniSectionBool(section, nullptr, "traceclip", p.traceClip) != 0;
    p.minimumImpulse = float(PhysicalIniSectionReal(section, nullptr, "min_imp", p.minimumImpulse));
    p.firstMinimumImpulse = float(PhysicalIniSectionReal(section, nullptr, "first_min_imp", p.firstMinimumImpulse));
    p.touchRadius = float(PhysicalIniSectionReal(section, nullptr, "touch_activate_radius", p.touchRadius));
    if (p.grenade) {
        foundation::Vector3 v{}, zero{};
        PhysicalIniSectionPoint3(section, nullptr, &v, "vel", &zero);
        p.velocity = {v.x, v.y, v.z};
    }
    return p;
}
NativeScoreVehicle* __fastcall instantiatePhysicalObject(NativePlacementObjectClass* instance, void*,
        const NativeScoreTransform* transform, const foundation::IniSection* section, const char* name, std::uint32_t) {
    if (!instance || !transform) return nullptr;
    const auto& definition = *static_cast<NativeSharedPhysicalObjectClass*>(instance);
    const auto placement = readPlacement(definition, section);
    return PlaceSimplePhysicalObject(nativeText(definition.visualResource), *transform, name, false, &placement);
}
std::uint32_t __fastcall unsupportedClassQuery(NativePlacementObjectClass*,void*,void*,void*,void*) {
    //0069a658 is a fatal operation, not a successful optional class callback.
    throw std::logic_error("Native object-class operation0069a658 is not supported by phys_shared");
}
const char* __fastcall definitionName(NativePlacementObjectClass* value,void*) { //004ad884
    return nativeText(static_cast<NativeSharedPhysicalObjectClass*>(value)->className);
}
void __fastcall releaseFactory(NativePlacementObjectFactory*,void*) {} //actual00453994
NativePlacementObjectClass* __fastcall queryFactory(NativePlacementObjectFactory*,void*,
    const char* type,const char* name,const foundation::IniSection* section) {
    if(!section) throw std::logic_error("Physical factory004ad898 requires an original INI section");
    return GameProcessPhysicalObjects::Required().Query(type,name,*section);
}
std::uint32_t __fastcall applyNamed(NativePlacementObjectFactory*,void*,
    const char* name,std::uintptr_t argument) { //004ade60
    if(!name) throw std::logic_error("Named physical factory operation004ade60 requires a name");
    auto& vehicles=GameProcessPhysics::Required().World().state.vehicles93130c;
    for(std::int32_t index=0;index<vehicles.count;++index) {
        auto* vehicle=vehicles.entries[index];
        if(!vehicle) continue;
        const auto& text=*reinterpret_cast<const NativeScoreString*>(
            reinterpret_cast<const unsigned char*>(vehicle)+0xf4);
        if(std::strcmp(nativeText(text),name)) continue;
        //Preserve the original unclassified word and literal slot+00 call.
        //This is NOT the deleting destructor (+10 of the physical tables).
        //The caller owns the argument's meaning; no fake vehicle is supplied.
        const auto* entries=reinterpret_cast<const std::uintptr_t*>(vehicle->methods);
        reinterpret_cast<void (__thiscall*)(NativeScoreVehicle*,std::uintptr_t)>(entries[0])(vehicle,argument);
        return 1;
    }
    return 0;
}
void __fastcall queueRegistered(NativePlacementObjectFactory*,void*,std::uint32_t flag) { //004adef8
    auto& vehicles=GameProcessPhysics::Required().World().state.vehicles93130c;
    for(std::int32_t index=0;index<vehicles.count;++index)
        if(!flag && vehicles.entries[index]) QueuePhysicalVehicleUpdate(vehicles.entries[index]);
}
const NativePlacementObjectClassMethods classMethods{
    reinterpret_cast<decltype(NativePlacementObjectClassMethods::destroy)>(&destroyClass),
    reinterpret_cast<decltype(NativePlacementObjectClassMethods::query04)>(&zeroClassQuery),
    reinterpret_cast<decltype(NativePlacementObjectClassMethods::instantiate)>(&instantiatePhysicalObject),
    reinterpret_cast<decltype(NativePlacementObjectClassMethods::query0c)>(&unsupportedClassQuery),
    reinterpret_cast<decltype(NativePlacementObjectClassMethods::name)>(&definitionName)};
const NativePlacementObjectFactoryMethods factoryMethods{
    reinterpret_cast<decltype(NativePlacementObjectFactoryMethods::release)>(&releaseFactory),
    reinterpret_cast<decltype(NativePlacementObjectFactoryMethods::query)>(&queryFactory),
    reinterpret_cast<decltype(NativePlacementObjectFactoryMethods::applyNamed)>(&applyNamed),
    reinterpret_cast<decltype(NativePlacementObjectFactoryMethods::queueRegistered)>(&queueRegistered)};

template<class T> void insertNativePointer(ScoreNativeTable<T*>& table,std::int32_t at,T* value) {
    if(lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),&table.capacity,
        &table.count,table.allocator,at,1,4,&value,16)<0) throw std::bad_alloc();
}
void appendClass(ScoreNativeTable<NativePlacementObjectClass*>& table,NativePlacementObjectClass* value) {
    if(table.count+1>table.capacity) {
        //00699d94 first tries captured allocator+20/realloc, then observes
        //the genuine usable size.00796d70 is only the failed realloc route.
        const auto bytes=static_cast<std::uint32_t>((table.count+16)/16)*16u*4u;
        auto* allocator=table.allocator;
        auto* block=static_cast<NativePlacementObjectClass**>(allocator->methods->reallocate(allocator,table.entries,bytes));
        const auto actual=allocator->methods->blockSize(allocator,block);
        if(!block) {insertNativePointer(table,table.count,value);return;}
        table.entries=block;table.capacity=static_cast<std::int32_t>(actual>>2);
    }
    table.entries[table.count++]=value;
}
void assignRequired(NativeScoreString& destination,const char* text) {
    lrc_score_host::assignString(&destination,text);
    //Original allocation failure can continue with null/old text. This host
    //failure domain is explicit; it never publishes a successful definition.
    if(text && (!destination.characters || destination.count!=static_cast<std::int32_t>(std::strlen(text)+1)))
        throw std::bad_alloc();
}
double definitionReal(const foundation::IniSection& section,const char* key,float fallback) {
    const auto* value=PhysicalIniSectionString(&section,nullptr,key,nullptr);
    if(!value) return fallback;
    //007994f8 keeps the legacy double conversion until the caller's FSTP.
    //Its decimal token accepts D exponents; host strtod also accepts forms
    //the original lexer does not, so it cannot supply this native endpoint.
    std::string_view text(value);
    std::size_t pos=0;
    while(pos<text.size() && (text[pos]==' ' || (text[pos]>='\t' && text[pos]<='\r'))) ++pos;
    const auto begin=pos;
    if(pos<text.size() && (text[pos]=='+' || text[pos]=='-')) ++pos;
    std::size_t digits=0;
    while(pos<text.size() && text[pos]>='0' && text[pos]<='9') {++pos;++digits;}
    if(pos<text.size() && text[pos]=='.') {
        ++pos;
        while(pos<text.size() && text[pos]>='0' && text[pos]<='9') {++pos;++digits;}
    }
    if(!digits) return 0.0;
    if(pos<text.size() && (text[pos]=='e' || text[pos]=='E' || text[pos]=='d' || text[pos]=='D')) {
        ++pos;
        if(pos<text.size() && (text[pos]=='+' || text[pos]=='-')) ++pos;
        while(pos<text.size() && text[pos]>='0' && text[pos]<='9') ++pos;
    }
    std::string token(text.substr(begin,pos-begin));
    for(auto& c:token) if(c=='d' || c=='D') c='e';
    return foundation::detail::LegacyScalarDouble(token);
}
}

struct GameProcessPhysicalObjects::State {
    GameProcessFoundation& foundation;
    GameProcessPhysics& physics;
    ScoreNativeTable<NativePlacementObjectClass*> classes{}; //009a1500
    ScoreNativeTable<NativePlacementObjectFactory*> factories{}; //009a1510
    NativePlacementObjectFactory factory{&factoryMethods}; //CRT004adf40,00931860
    bool active=false,storageReady=false,exitRegistered=false;
    State(GameProcessFoundation& memory,GameProcessPhysics& physical)
        :foundation(memory),physics(physical) {}
    void ClearClasses() {
        if(!storageReady) return;
        for(std::int32_t index=0;index<classes.count;++index) {
            auto* definition=classes.entries[index];
            if(definition) definition->methods->destroy(definition);
            classes.entries[index]=nullptr;
        }
        classes.release();
    }
    void ReleaseStorage() {
        if(!storageReady) return;
        ClearClasses(); factories.release(); storageReady=false;
        LrcLog("[PHYSICAL_OBJECTS] Native object class/factory registry released\n");
    }
};
GameProcessPhysicalObjects::GameProcessPhysicalObjects(GameProcessFoundation& foundation,GameProcessPhysics& physics)
    :state_(std::make_unique<State>(foundation,physics)) {}
GameProcessPhysicalObjects::~GameProcessPhysicalObjects() {
    if(activePhysicalObjects==this) activePhysicalObjects=nullptr;
}
void GameProcessPhysicalObjects::Activate() {
    auto& state=*state_;
    if(state.active) return;
    if(activePhysicalObjects && activePhysicalObjects!=this)
        throw std::logic_error("The canonical process object-class registry is already active");
    if(&GameProcessPhysics::Required()!=&state.physics)
        throw std::logic_error("Physical objects must borrow the canonical process physics owner");
    auto* allocator=state.foundation.Bridge().RequiredScoreAllocator(); //CRT0069a68c
    state.classes.initialize(allocator); state.factories.initialize(allocator);
    state.storageReady=true;
    if(!state.exitRegistered) {
        const auto exits=state.foundation.Exits();
        exits.add(exits.context,[](void* context){static_cast<State*>(context)->ReleaseStorage();},&state);
        state.exitRegistered=true;
    }
    activePhysicalObjects=this; state.active=true;
    LrcLog("[PHYSICAL_OBJECTS] Canonical registries classes=%p factories=%p physicalFactory=%p (definitions only)\n",
        &state.classes,&state.factories,&state.factory);
}
void GameProcessPhysicalObjects::Shutdown() { state_->ReleaseStorage(); }
GameProcessPhysicalObjects& GameProcessPhysicalObjects::Required() {
    if(!activePhysicalObjects) throw std::logic_error("The canonical process physical object registry is not active");
    return *activePhysicalObjects;
}
NativePlacementObjectRegistryState GameProcessPhysicalObjects::Registry() noexcept {return {state_->classes,state_->factories};}
NativePlacementObjectFactory& GameProcessPhysicalObjects::Factory() noexcept {return state_->factory;}
void GameProcessPhysicalObjects::RegisterFactory(NativePlacementObjectFactory* factory) {
    auto& state=*state_;
    if(!state.active || !state.storageReady) throw std::logic_error("Native object registry storage is not active");
    if(!factory) return;
    for(std::int32_t index=0;index<state.factories.count;++index)
        if(state.factories.entries[index]==factory) return;
    insertNativePointer(state.factories,0,factory); //00699ba0,first dispatch wins
}
void GameProcessPhysicalObjects::RegisterPhysicalFactory() {RegisterFactory(&state_->factory);}
NativePlacementObjectClass* GameProcessPhysicalObjects::FindClass(const char* name) noexcept {
    if(!name) return nullptr;
    auto& classes=state_->classes;
    for(std::int32_t index=0;index<classes.count;++index) {
        auto* definition=classes.entries[index];
        if(definition && !std::strcmp(definition->methods->name(definition),name)) return definition;
    }
    return nullptr;
}
bool GameProcessPhysicalObjects::AddClass(const foundation::IniSection& section) {
    auto& state=*state_;
    if(!state.active || !state.storageReady) throw std::logic_error("Native object registry storage is not active");
    if(section.name.empty() || FindClass(section.name.c_str())) return false;
    const auto* type=PhysicalIniSectionString(&section,nullptr,"type",nullptr);
    if(!type) return false;
    NativePlacementObjectClass* value=nullptr;
    for(std::int32_t index=0;index<state.factories.count;++index) {
        auto* factory=state.factories.entries[index];
        if(factory) value=factory->methods->query(factory,type,section.name.c_str(),&section);
        if(value) break;
    }
    if(!value) return false;
    try {appendClass(state.classes,value);}
    catch(...) {value->methods->destroy(value); throw;}
    return true;
}
void GameProcessPhysicalObjects::AddClasses(foundation::IniReader& reader) {
    for(const auto& section:reader.Sections()) (void)AddClass(section);
}
NativeSharedPhysicalObjectClass* GameProcessPhysicalObjects::Query(const char* type,const char* name,
    const foundation::IniSection& section) {
    auto& state=*state_;
    if(!state.active || !state.storageReady) throw std::logic_error("Native physical factory storage is not active");
    if(!type) throw std::logic_error("Physical factory004ad898 requires a type string");
    if(!std::strcmp(type,"phys_unique"))
        throw std::logic_error("Original physical factory004ad898 rejects phys_unique: Not supported (place.cpp:152)");
    if(std::strcmp(type,"phys_shared")) return nullptr;
    auto* objectAllocator=state.foundation.Bridge().ScoreAllocator(); //actual009b6a30,not009b6a38
    auto* memory=objectAllocator->methods->allocate(objectAllocator,0x48);
    if(!memory) throw std::bad_alloc();
    auto* value=static_cast<NativeSharedPhysicalObjectClass*>(memory);
    value->methods=&classMethods;
    auto* strings=state.foundation.Bridge().StringAllocator(); //009b6a34
    value->className={0,0,nullptr,strings};
    value->configuration={0,0,nullptr,strings ? strings : state.foundation.Bridge().RequiredStringAllocator()};
    value->visualResource={0,0,nullptr,strings ? strings : state.foundation.Bridge().RequiredStringAllocator()};
    std::unique_ptr<NativeSharedPhysicalObjectClass,decltype(&destroyDefinition)> owner(value,&destroyDefinition);
    if(name) assignRequired(value->className,name); //null name preserves original empty header
    const auto* cfg=PhysicalIniSectionString(&section,nullptr,"cfg",nullptr);
    if(!cfg) return nullptr;
    assignRequired(value->configuration,cfg);
    const auto* div=PhysicalIniSectionString(&section,nullptr,"div",nullptr);
    if (div && *div) assignRequired(value->visualResource, div);
    else if (!*cfg) return nullptr;
    value->active=PhysicalIniSectionBool(&section,nullptr,"active",1) ? 1 : 0;
    value->traceClip=PhysicalIniSectionBool(&section,nullptr,"traceclip",0) ? 1 : 0;
    value->minimumImpulse=static_cast<float>(definitionReal(section,"min_imp",0));
    value->firstMinimumImpulse=static_cast<float>(definitionReal(section,"first_min_imp",value->minimumImpulse));
    value->touchActivationRadius=static_cast<float>(definitionReal(section,"touch_activate_radius",0));
    const auto* subtype=PhysicalIniSectionString(&section,nullptr,"subtype",nullptr);
    value->subtype=subtype && !std::strcmp(subtype,"bpo") ? 0 :
        subtype && !std::strcmp(subtype,"grenade") ? 1 : -1;
    if(value->subtype==-1) return nullptr;
    return owner.release();
}
void GameProcessPhysicalObjects::ClearClasses() {state_->ClearClasses();}
const NativePlacementObjectClassMethods& SharedPhysicalObjectClassMethods() noexcept {return classMethods;}
const NativePlacementObjectFactoryMethods& PhysicalObjectFactoryMethods() noexcept {return factoryMethods;}
}
