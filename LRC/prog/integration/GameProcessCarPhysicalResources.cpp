#include <windows.h>
#include <cstdio>
#include "GameProcessCarPhysicalResources.h"
#include "GameProcessFoundation.h"
#include <algorithm>
#include <array>
#include <new>
#include <unordered_map>
#include <vector>

namespace lrc::game {
namespace {
constexpr std::uint32_t carClass=0x0b801831u, shassiClass=0xc07ba322u;
constexpr std::uint32_t modelClass=0xda136f7eu, wheelClass=0x8360e187u;
constexpr std::array<std::uint32_t,6> componentClasses{
    0x30ab8cdbu,0xefb31867u,0x36ddb891u,0xa7f945e5u,0x9e4fd91du,shassiClass};
struct NativeResourceHeader {
    const NativeCarPhysicalResourceMethods* methods;
    std::int32_t resourceId, canonicalId;
    NativeCarDataDefinition* definition;
    std::uint32_t references;
};
static_assert(sizeof(NativeResourceHeader)==0x14);
NativeResourceHeader& header(void* value) {return *static_cast<NativeResourceHeader*>(value);}
struct Context {
    GameProcessCarPhysicalResources& owner;
    resources::GameResources& resources;
    GameProcessCarDataResources& data;
    GameProcessCarComponentResources& components;
    GameCarPhysicalVisualBindings visuals{};
    void RequireVisuals() const {
        if(!visuals.requireOwnedVisual)
            throw resources::ResourceError("Car/CarShassi cannot publish before genuine CarModel/WheelModel visual owners are bound");
    }
};
std::unordered_map<void*,Context*>& contexts() {
    static std::unordered_map<void*,Context*> live;
    return live;
}
Context& context(void* native) {
    const auto found=contexts().find(native);
    if(found==contexts().end()) throw resources::ResourceError("Native Car resource callback owner is unavailable");
    return *found->second;
}
NativeScoreAllocator& requireObjects(GameProcessFoundation& foundation) {
    (void)foundation.Bridge().RequiredManager2Allocator();
    auto* memory=foundation.Bridge().TemporaryAllocator(); //009b6a38, definitions/instances
    if(!memory || !memory->methods || !memory->methods->allocate || !memory->methods->release)
        throw resources::ResourceError("Car/CarShassi require the actual009b6a38 allocator");
    return *memory;
}
std::uint8_t __fastcall readDefinition(NativeCarDataDefinition* self,void*,foundation::ByteInput* input) {
    if(!input) throw resources::ResourceError("Car definition requires a real BLK input");
    if(!self->block) {
        self->block=CreateProfileBlock(GameFoundationBridge::Required().RequiredManager2Allocator());
        if(!self->block) throw std::bad_alloc();
    }
    ProfileObject(*self->block).LoadBinary(*input); //shared005460a4/00682960
    return 1;
}
void __fastcall destroyDefinition(NativeCarDataDefinition* self,void*,std::uint32_t flags) {
    if(self->block) {DestroyProfileBlock(self->block);self->block=nullptr;}
    if(flags&1u) lrc_score_host::releaseAnyMemory(self); //shared00545fd0
}
const NativeCarDataDefinitionMethods definitionMethods{
    reinterpret_cast<decltype(NativeCarDataDefinitionMethods::read)>(&readDefinition),
    reinterpret_cast<decltype(NativeCarDataDefinitionMethods::destroy)>(&destroyDefinition)};
struct DefinitionOwner {
    NativeCarDataDefinition* native;
    explicit DefinitionOwner(NativeCarDataDefinition* value) noexcept:native(value){}
    ~DefinitionOwner(){if(native) native->methods->destroy(native,1);}
};
std::unique_ptr<DefinitionOwner> readData(NativeScoreAllocator& allocator,std::uint32_t cls,
    std::int32_t canonical,resources::ResourcePackInput& input) {
    auto* native=static_cast<NativeCarDataDefinition*>(allocator.methods->allocate(&allocator,0x10));
    if(!native) throw std::bad_alloc();
    *native={&definitionMethods,canonical,0,nullptr};
    std::unique_ptr<DefinitionOwner> owner;
    try{owner=std::make_unique<DefinitionOwner>(native);}
    catch(...){native->methods->destroy(native,1);throw;}
    if(!native->methods->read(native,&input)) throw resources::ResourceError("Native Car BLK decoder failed");
    std::uint32_t footer;input.Read(&footer,4); //00552424 /005517b8: reader then class footer
    if(footer!=cls) throw resources::ResourceError("Native Car/CarShassi class footer is invalid");
    return owner;
}
void validateReferences(std::uint32_t cls,const std::int32_t* refs,std::int32_t count) {
    if(cls==carClass) {
        if(count!=8 || !refs) throw resources::ResourceError("Car0055e4c0 requires its original eight reference slots");
    } else if(cls==shassiClass) {
        if(count<2 || !refs) throw resources::ResourceError("CarShassi0055c620 requires its original two reference slots");
    } else throw resources::ResourceError("Class is not native Car/CarShassi");
}
std::uint32_t requireClass(Context& c,std::int32_t id,std::uint32_t expected) {
    const auto actual = c.resources.ClassId(id);
    //0055E515 acquires the actual descriptor's visual. TrafficModel and
    //TrafficWheel retain the same genuine DynPaintResource/native model ABI.
    const bool trafficVisual = (expected == modelClass && actual == 0x6f046ee6u) ||
        (expected == wheelClass && actual == 0x9fdf60fbu);
    if(id==-1 || (actual!=expected && !trafficVisual))
        throw resources::ResourceError("Native Car component class is unavailable/mismatched: "+c.resources.ResourceName(id));
    return actual;
}
struct FactoryBorrow {
    resources::GameResources& resources;
    resources::ResourceHandle handle;
    ~FactoryBorrow(){resources.Release(handle);} //006c05e0, including actual null
};
struct TemporaryReference {
    NativeActorReferenceObject* object;
    ~TemporaryReference(){if(object) ReleaseActorReference(object);}
};
NativeGarageVisualResource* assignVisual(Context& c,NativeGarageVisualResource*& member,
    std::int32_t id,std::uint32_t expected,bool optional) {
    const auto visualClass = id!=-1 ? requireClass(c,id,expected) : expected;
    if(id==-1 && !optional) throw resources::ResourceError("Native Car/Wheel primary visual reference is absent");
    const auto handle=c.resources.Acquire(id);
    FactoryBorrow acquired{c.resources,handle};
    if(id!=-1 && !handle) throw resources::ResourceError("Native visual resource is unavailable: "+c.resources.ResourceName(id));
    NativeGarageVisualResource* selected=handle?&c.visuals.requireOwnedVisual(c.visuals.context,handle,visualClass):nullptr;
    auto* reference=reinterpret_cast<NativeActorReferenceObject*>(selected);
    if(reference) AddActorReference(reference); //native temporary Ptr
    TemporaryReference temporary{reference};
    auto* previous=member;member=selected;
    if(reference) AddActorReference(reference); //native member assignment
    if(previous) ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(previous));
    return selected;
}
void* acquireComponent(Context& c,std::int32_t id,std::uint32_t cls) {
    requireClass(c,id,cls);
    const auto handle=c.resources.Acquire(id);
    if(!handle) throw resources::ResourceError("Native Car component acquisition failed: "+c.resources.ResourceName(id));
    //Unlike the visual Ptr, these six members hold resource-factory refs until
    //0054b8d8. Validate each existing typed owner before retaining its handle.
    try {
        if(cls==0x36ddb891u) return const_cast<NativeCarEngineResource*>(&c.components.View(handle));
        if(cls==shassiClass) return const_cast<NativeCarShassiResource*>(&c.owner.ShassiView(handle));
        return const_cast<NativeCarDataResource*>(&c.data.View(handle));
    }catch(...){c.resources.Release(handle);throw;}
}
void __fastcall initializeCar(void* address,void*,const std::int32_t* refs,std::int32_t count) {
    validateReferences(carClass,refs,count); //0055e4ea exact8; native diagnostic becomes explicit error
    auto* self=static_cast<NativeCarPhysicalResource*>(address);auto& c=context(self);c.RequireVisuals();
    //0055e4c0 keeps the visual acquisition through all six component calls.
    const auto visualClass = requireClass(c,refs[0],modelClass);
    const auto handle=c.resources.Acquire(refs[0]);FactoryBorrow acquired{c.resources,handle};
    if(!handle) throw resources::ResourceError("Native Car primary CarModel is unavailable: id="+std::to_string(refs[0])+
        " name='"+c.resources.ResourceName(refs[0])+"' class="+std::to_string(c.resources.ClassId(refs[0])));
    auto& visual=c.visuals.requireOwnedVisual(c.visuals.context,handle,visualClass);
    auto* selected=reinterpret_cast<NativeActorReferenceObject*>(&visual);
    {AddActorReference(selected);TemporaryReference temporary{selected};
        auto* previous=self->visual;self->visual=&visual;AddActorReference(selected);
        if(previous) ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(previous));}
    self->control=static_cast<NativeCarDataResource*>(acquireComponent(c,refs[2],componentClasses[0]));
    self->damage=static_cast<NativeCarDataResource*>(acquireComponent(c,refs[3],componentClasses[1]));
    self->engine=static_cast<NativeCarEngineResource*>(acquireComponent(c,refs[4],componentClasses[2]));
    self->gearbox=static_cast<NativeCarDataResource*>(acquireComponent(c,refs[5],componentClasses[3]));
    self->physics=static_cast<NativeCarDataResource*>(acquireComponent(c,refs[6],componentClasses[4]));
    self->shassi=static_cast<NativeCarShassiResource*>(acquireComponent(c,refs[7],componentClasses[5]));
    //Original ignores refs[1]; neither component+28 nor secondary visual is
    //created by this initializer. No substitute collision resource is added.
}
void __fastcall initializeShassi(void* address,void*,const std::int32_t* refs,std::int32_t count) {
    if(count<=0) return; //0055c64a native guard; factory checks the real descriptor first
    validateReferences(shassiClass,refs,count);
    auto* self=static_cast<NativeCarShassiResource*>(address);auto& c=context(self);c.RequireVisuals();
    assignVisual(c,self->primary,refs[0],wheelClass,false);
    assignVisual(c,self->secondary,refs[1],wheelClass,true); //native genuine optional null
}
void __fastcall initializeBase(void*,void*,const std::int32_t*,std::int32_t) {
    //Native base009d91c8 slot0070310c is literal RET08.
}
void* __fastcall accessor(void* self,void*){return self;} //00546228
void __fastcall destroyBase(void*,void*,std::uint32_t);
void __fastcall destroyCar(void*,void*,std::uint32_t);
void __fastcall destroyShassi(void*,void*,std::uint32_t);
const NativeCarPhysicalResourceMethods baseMethods{
    reinterpret_cast<decltype(NativeCarPhysicalResourceMethods::initialize)>(&initializeBase),
    reinterpret_cast<decltype(NativeCarPhysicalResourceMethods::destroy)>(&destroyBase),
    reinterpret_cast<decltype(NativeCarPhysicalResourceMethods::getResource)>(&accessor)};
const NativeCarPhysicalResourceMethods carMethods{
    reinterpret_cast<decltype(NativeCarPhysicalResourceMethods::initialize)>(&initializeCar),
    reinterpret_cast<decltype(NativeCarPhysicalResourceMethods::destroy)>(&destroyCar),
    reinterpret_cast<decltype(NativeCarPhysicalResourceMethods::getResource)>(&accessor)};
const NativeCarPhysicalResourceMethods shassiMethods{
    reinterpret_cast<decltype(NativeCarPhysicalResourceMethods::initialize)>(&initializeShassi),
    reinterpret_cast<decltype(NativeCarPhysicalResourceMethods::destroy)>(&destroyShassi),
    reinterpret_cast<decltype(NativeCarPhysicalResourceMethods::getResource)>(&accessor)};
void __fastcall destroyBase(void* self,void*,std::uint32_t flags) {
    header(self).methods=&baseMethods;
    if(flags&1u){contexts().erase(self);lrc_score_host::releaseAnyMemory(self);}
}
void __fastcall destroyCar(void* address,void*,std::uint32_t flags) {
    auto* self=static_cast<NativeCarPhysicalResource*>(address);auto& c=context(self);
    //0054b8d8 order is reserved28,control,damage,engine,gearbox,physics,shassi,
    //secondary visual,primary visual. Component fields are never DObject Ptrs.
    c.resources.Release(self->reservedResource28);
    c.resources.Release(reinterpret_cast<resources::ResourceHandle>(self->control));
    c.resources.Release(reinterpret_cast<resources::ResourceHandle>(self->damage));
    c.resources.Release(reinterpret_cast<resources::ResourceHandle>(self->engine));
    c.resources.Release(reinterpret_cast<resources::ResourceHandle>(self->gearbox));
    c.resources.Release(reinterpret_cast<resources::ResourceHandle>(self->physics));
    c.resources.Release(reinterpret_cast<resources::ResourceHandle>(self->shassi));
    auto* secondary=self->secondaryVisual;self->secondaryVisual=nullptr;if(secondary) ReleaseActorReference(secondary);
    auto* visual=self->visual;self->visual=nullptr;if(visual) ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(visual));
    destroyBase(self,nullptr,flags);
}
void __fastcall destroyShassi(void* address,void*,std::uint32_t flags) {
    auto* self=static_cast<NativeCarShassiResource*>(address);
    auto* secondary=self->secondary;self->secondary=nullptr;if(secondary) ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(secondary));
    auto* primary=self->primary;self->primary=nullptr;if(primary) ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(primary));
    destroyBase(self,nullptr,flags); //0055d7e8
}
struct InstanceOwner {
    void* native;
    explicit InstanceOwner(void* value)noexcept:native(value){}
    ~InstanceOwner(){if(native)header(native).methods->destroy(native,1);}
};
struct ResourceFactory final:resources::GameResourceFactory {
    Context& c;NativeScoreAllocator& objects;std::uint32_t cls;
    std::vector<std::unique_ptr<DefinitionOwner>> data;
    std::vector<std::unique_ptr<InstanceOwner>> instances;
    ResourceFactory(Context& context,NativeScoreAllocator& allocator,std::uint32_t identity):c(context),objects(allocator),cls(identity){}
    std::uint32_t ClassId()override{return cls;}
    const char* ClassName()override{return cls==carClass?"Car":"CarShassi";}
    NativeCarDataDefinition* FindData(std::int32_t id)const {
        for(const auto& entry:data)if(entry->native->canonicalId==id)return entry->native;return nullptr;
    }
    void* FindId(std::int32_t id)const {
        for(const auto& entry:instances)if(header(entry->native).resourceId==id)return entry->native;return nullptr;
    }
    void* FindHandle(resources::ResourceHandle h)const {
        for(const auto& entry:instances)if(reinterpret_cast<resources::ResourceHandle>(entry->native)==h)return entry->native;return nullptr;
    }
    resources::ResourceHandle Acquire(std::int32_t id)override {
        c.RequireVisuals();if(!FindId(id))c.resources.EnsureLoaded(id);auto* native=FindId(id);if(!native)return 0;
        const auto handle=reinterpret_cast<resources::ResourceHandle>(header(native).methods->getResource(native));
        AddReference(handle);return reinterpret_cast<resources::ResourceHandle>(header(native).methods->getResource(native)); //0054ed08
    }
    void AddReference(resources::ResourceHandle h)override{if(auto* native=FindHandle(h))++header(native).references;} //00551e1c
    void Drop(void* native){if(native){auto& h=header(native);if(h.references)--h.references;else(void)c.resources.ResourceName(h.resourceId);}}
    void Release(resources::ResourceHandle h)override{Drop(FindHandle(h));}
    void ReleaseId(std::int32_t id)override{Drop(FindId(id));}
    void FreeUnused()override{
        for(auto remaining=instances.size();remaining;--remaining){const auto index=remaining-1;auto* native=instances[index]->native;
            if(header(native).references)continue;auto* source=header(native).definition;
            if(--source->instances==0){const auto found=std::find_if(data.begin(),data.end(),[source](const auto& item){return item->native==source;});if(found!=data.end())data.erase(found);}
            // Destroy after the vector no longer holds the owner: destroyCar() releases handles through the
            // factories, which scan `instances` again.
            auto owner=std::move(instances[index]);instances.erase(instances.begin()+index);owner.reset(); //native canonical released before instance
        }
    }
    void ReadResourceData(std::int32_t id,resources::ResourcePackInput& input)override{
        if(!FindData(id))data.push_back(readData(objects,cls,id,input)); //00552424 /005517b8
    }
    void CreateResource(std::int32_t id,std::int32_t canonical,const std::int32_t* refs,std::int32_t count)override{
        if(FindId(id))return;c.RequireVisuals();validateReferences(cls,refs,count);
        auto* source=FindData(canonical);if(!source){(void)c.resources.ResourceName(canonical);return;}
        void* native=objects.methods->allocate(&objects,cls==carClass?0x38:0x1c);if(!native)throw std::bad_alloc();
        //Actual constructors initialize visual14/18. Null-initialize the
        //unpublished component/reserved cells as well, so host exceptions can
        //unwind before all mandatory native acquisitions have completed.
        if(cls==carClass)*static_cast<NativeCarPhysicalResource*>(native)={&carMethods,id,canonical,source,0,nullptr,nullptr,nullptr,nullptr,nullptr,0,nullptr,nullptr,nullptr};
        else *static_cast<NativeCarShassiResource*>(native)={&shassiMethods,id,canonical,source,0,nullptr,nullptr};
        std::unique_ptr<InstanceOwner> owner;
        try{contexts().emplace(native,&c);owner=std::make_unique<InstanceOwner>(native);}
        catch(...){contexts().erase(native);objects.methods->release(&objects,native);throw;}
        // The original factory appends its instance before virtual load
        // (shared template0054EB06 ->0054EB1F). A TrafficWheel paint request
        // can load the same pack and acquire its parent CarShassi recursively.
        instances.push_back(std::move(owner));++source->instances;
        try { header(native).methods->initialize(native,refs,count); } //0055e4c0 /0055c620
        catch (...) {
            --source->instances;
            const auto found=std::find_if(instances.begin(),instances.end(),
                [native](const auto& entry){return entry->native==native;});
            if(found!=instances.end())instances.erase(found);
            throw;
        }
    }
    void RequireReleased()const{for(const auto& entry:instances)if(header(entry->native).references)
        throw resources::ResourceError(std::string("Native ")+(cls==carClass?"Car":"CarShassi")+" shutdown: resource="+
            std::to_string(header(entry->native).resourceId)+" refs="+
            std::to_string(header(entry->native).references)+" still has factory borrowers");}
    void Shutdown(){RequireReleased();instances.clear();data.clear();}
};
}

struct GameProcessCarPhysicalResources::State {
    Context context;NativeScoreAllocator& objects;
    ResourceFactory cars,shassi;
    State(GameProcessCarPhysicalResources& owner,GameProcessFoundation& foundation,resources::GameResources& resources,
        GameProcessCarDataResources& data,GameProcessCarComponentResources& components)
        :context{owner,resources,data,components},objects(requireObjects(foundation)),cars(context,objects,carClass),shassi(context,objects,shassiClass){}
    ResourceFactory& Find(std::uint32_t cls){if(cls==carClass)return cars;if(cls==shassiClass)return shassi;throw resources::ResourceError("Class is not native Car/CarShassi");}
};
struct CarPhysicalComponentLease::State {
    resources::GameResources& resources;
    GameProcessCarDataResources& data;
    GameProcessCarComponentResources& components;
    std::array<resources::ResourceHandle,5> handles{};
    explicit State(Context& c):resources(c.resources),data(c.data),components(c.components){}
    ~State(){for(auto h:handles)resources.Release(h);}
};
CarPhysicalPreparedData::CarPhysicalPreparedData(NativeCarDataDefinition* value)noexcept:definition_(value){}
CarPhysicalPreparedData::~CarPhysicalPreparedData(){if(definition_)definition_->methods->destroy(definition_,1);}
const NativeCarDataDefinition& CarPhysicalPreparedData::Definition()const noexcept{return *definition_;}
const foundation::DataBlock& CarPhysicalPreparedData::Properties()const{return ProfileObject(*definition_->block);}
CarPhysicalComponentLease::CarPhysicalComponentLease(std::unique_ptr<State> state)noexcept:state_(std::move(state)){}
CarPhysicalComponentLease::~CarPhysicalComponentLease()=default;
const NativeCarDataResource& CarPhysicalComponentLease::Control()const{return state_->data.View(state_->handles[0]);}
const NativeCarDataResource& CarPhysicalComponentLease::Damage()const{return state_->data.View(state_->handles[1]);}
const NativeCarEngineResource& CarPhysicalComponentLease::Engine()const{return state_->components.View(state_->handles[2]);}
const NativeCarDataResource& CarPhysicalComponentLease::Gearbox()const{return state_->data.View(state_->handles[3]);}
const NativeCarDataResource& CarPhysicalComponentLease::Physics()const{return state_->data.View(state_->handles[4]);}
GameProcessCarPhysicalResources::GameProcessCarPhysicalResources(GameProcessFoundation& foundation,resources::GameResources& resources,
    GameProcessCarDataResources& data,GameProcessCarComponentResources& components):state_(std::make_unique<State>(*this,foundation,resources,data,components)){}
GameProcessCarPhysicalResources::~GameProcessCarPhysicalResources(){try{Shutdown();}catch(...){(void)state_.release();}}
void GameProcessCarPhysicalResources::BindVisualOwner(GameCarPhysicalVisualBindings bindings){
    if(!bindings.requireOwnedVisual)throw resources::ResourceError("Car/CarShassi require the actual visual owner callback");
    if(!state_->cars.instances.empty()||!state_->shassi.instances.empty())throw resources::ResourceError("Native Car visual owner cannot change with live resource instances");
    state_->context.visuals=bindings;
}
bool GameProcessCarPhysicalResources::VisualOwnerBound()const noexcept{return state_->context.visuals.requireOwnedVisual!=nullptr;}
void GameProcessCarPhysicalResources::Register(){state_->context.RequireVisuals();state_->context.resources.RegisterFactory(&state_->cars);state_->context.resources.RegisterFactory(&state_->shassi);}
resources::GameResourceFactory& GameProcessCarPhysicalResources::Factory(std::uint32_t cls){return state_->Find(cls);}
std::unique_ptr<CarPhysicalPreparedData> GameProcessCarPhysicalResources::PrepareCpuData(std::uint32_t cls,std::int32_t id,
    std::int32_t canonical,resources::ResourcePackInput& input,const std::int32_t* refs,std::int32_t count){
    validateReferences(cls,refs,count);auto definition=readData(state_->objects,cls,canonical,input);
    auto result=std::unique_ptr<CarPhysicalPreparedData>(new CarPhysicalPreparedData(definition->native));definition->native=nullptr;
    result->classId=cls;result->resourceId=id;result->canonicalId=canonical;result->endPosition=input.Tell();
    for(std::int32_t at=0;at<count;++at){const auto ref=refs[at];result->references.push_back({ref,ref==-1?0:state_->context.resources.ClassId(ref),ref==-1?std::string():state_->context.resources.ResourceName(ref)});}
    return result;
}
std::unique_ptr<CarPhysicalComponentLease> GameProcessCarPhysicalResources::PrepareAvailableComponents(const CarPhysicalPreparedData& descriptor){
    if(descriptor.classId!=carClass||descriptor.references.size()!=8)throw resources::ResourceError("Available component preparation requires an actual eight-reference Car descriptor");
    auto lease=std::make_unique<CarPhysicalComponentLease::State>(state_->context);
    for(std::size_t at=0;at<lease->handles.size();++at)lease->handles[at]=reinterpret_cast<resources::ResourceHandle>(acquireComponent(state_->context,descriptor.references[at+2].resourceId,componentClasses[at]));
    return std::unique_ptr<CarPhysicalComponentLease>(new CarPhysicalComponentLease(std::move(lease)));
}
const NativeCarPhysicalResource& GameProcessCarPhysicalResources::CarView(resources::ResourceHandle handle)const{
    if(auto* native=state_->cars.FindHandle(handle))return *static_cast<NativeCarPhysicalResource*>(native);throw resources::ResourceError("Car handle is not owned by this live factory");
}
const NativeCarShassiResource& GameProcessCarPhysicalResources::ShassiView(resources::ResourceHandle handle)const{
    if(auto* native=state_->shassi.FindHandle(handle))return *static_cast<NativeCarShassiResource*>(native);throw resources::ResourceError("CarShassi handle is not owned by this live factory");
}
std::size_t GameProcessCarPhysicalResources::DefinitionCount(std::uint32_t cls)const{return state_->Find(cls).data.size();}
std::size_t GameProcessCarPhysicalResources::InstanceCount(std::uint32_t cls)const{return state_->Find(cls).instances.size();}
void GameProcessCarPhysicalResources::FreeUnused(){state_->cars.FreeUnused();state_->shassi.FreeUnused();}
void GameProcessCarPhysicalResources::Shutdown(){if(state_){state_->cars.RequireReleased();state_->cars.Shutdown();state_->shassi.Shutdown();}}
}
