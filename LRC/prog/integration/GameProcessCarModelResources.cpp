#include "GameProcessCarModelResources.h"
#include "GameProcessFoundation.h"
#include "GameActorEngine.h"
#include "recovery/foundation_datablock.h"
#include <algorithm>
#include <array>
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <unordered_map>

extern "C" void lrcFn_0055c9d4();

namespace lrc::game {
namespace {
struct Identity { std::uint32_t id; const char* name; };
constexpr Identity identities[]{{0xda136f7eu,"CarModel"},{0x8360e187u,"WheelModel"},
    {0x9fdf60fbu,"TrafficWheel"},{0x6f046ee6u,"TrafficModel"}};
const Identity& IdentityOf(std::uint32_t cls) {
    for (const auto& identity : identities) if (identity.id == cls) return identity;
    throw resources::ResourceError("Class is not an original car/wheel/traffic model");
}
NativeActorReferenceObject* Actor(NativeGarageVisualResource* visual) {
    //The backend contract is the actual native prefix, not a C++ DObject cast.
    return reinterpret_cast<NativeActorReferenceObject*>(visual);
}
void ValidateVisual(NativeGarageVisualResource* visual, const CarModelPreparedData& data) {
    if (!visual) throw resources::ResourceError("Original model backend returned no DynPaintResource");
    auto* actor = Actor(visual);
    const auto& objects = GameActorEngineServices::Required().state.objects;
    bool registered = false;
    for (std::int32_t at = 0; at < objects.count; ++at) if (objects.entries[at] == actor) { registered = true; break; }
    if (!registered || !actor->methods || !actor->methods->isClass || !actor->methods->className)
        throw resources::ResourceError("Model backend returned a visual outside the canonical native DObject registry");
    //Actual0041E721/0041B418 class cell00930570 = DYNP44594E50.
    const auto* className = actor->methods->className(actor);
    if (!actor->methods->isClass(actor, 0x44594e50u) || !className ||
        std::strcmp(className, "DynPaintResource"))
        throw resources::ResourceError("Model backend returned a different native visual class");
    if (actor->references != 0)
        throw resources::ResourceError("Fresh native model visual already has external references");
    const auto selected = data.scene.SelectedLods(data.loadFlags);
    if (visual->lodCount != static_cast<std::int32_t>(selected.size()) || !visual->lods ||
        !visual->nodeNames || !visual->names || !visual->unknown24)
        throw resources::ResourceError("Model backend omitted original LODs or referenced native NameMaps");
    const foundation::NameMap32* maps[]{visual->nodeNames, visual->names,
        reinterpret_cast<const foundation::NameMap32*>(static_cast<std::uintptr_t>(visual->unknown24))};
    for (std::size_t map = 0; map < 3; ++map) {
        const auto& expected = data.scene.nameMaps[map];
        if (maps[map]->count != static_cast<std::int32_t>(expected.size()))
            throw resources::ResourceError("Native visual NameMap has different serialized count");
        const auto* names = reinterpret_cast<const char* const*>(static_cast<std::uintptr_t>(maps[map]->names));
        for (std::size_t i = 0; i < expected.size(); ++i)
            if (!names || !names[i] || expected[i] != names[i])
                throw resources::ResourceError("Native visual NameMap did not preserve original names/indices");
    }
    for (std::size_t at = 0; at < selected.size(); ++at) {
        const auto& expected = data.scene.lods[selected[at]];
        const auto& choice = visual->lods[at];
        if (!choice.resource || choice.maximumDistance != data.scene.SelectedDistance(selected[at], data.loadFlags) ||
            choice.resource->lods.count != static_cast<std::int32_t>(expected.groups.size()))
            throw resources::ResourceError("Native model backend changed the original selected scene LOD graph");
        for (std::size_t group = 0; group < expected.groups.size(); ++group) {
            const auto& actual = choice.resource->lods.entries[group];
            const auto& source = expected.groups[group];
            if (actual.transformIndex != source.transformId || actual.nodes.count != static_cast<std::int32_t>(source.nodes.size()))
                throw resources::ResourceError("Native model node group does not match original DYNP");
            for (std::size_t node = 0; node < source.nodes.size(); ++node) {
                const auto& entry = actual.nodes.entries[node];
                if (!entry.node || entry.nameId != source.nodes[node].nameId)
                    throw resources::ResourceError("Native model backend omitted an original scene node");
                if (!(data.loadFlags & 1) && !entry.node->mesh)
                    throw resources::ResourceError("Original model GPU-build policy returned an unbuilt mesh");
            }
        }
    }
}
}

//Contexts are explicit owning host records. No context pointer is hidden in a
//native definition/instance field, and semantic ShaderMaterial/DObject classes
//are never reinterpreted as the native visual prefix.
struct CarModelFactoryContext {
    GameProcessCarModelResources& owner;
    resources::GameResources& resources;
    NativeScoreAllocator& objects;
    Identity identity;
    GameCarModelVisualBackend*& backend;
    CarModelFactoryContext(GameProcessCarModelResources& p, resources::GameResources& r,
        NativeScoreAllocator& a, Identity i, GameCarModelVisualBackend*& b)
        : owner(p),resources(r),objects(a),identity(i),backend(b) {}
    static void DisownProperties(CarModelPreparedData& data) noexcept { data.ownsProperties_ = false; }
};
namespace {
struct DefinitionOwner;
std::unordered_map<NativeCarModelDefinition*, DefinitionOwner*> definitions;
struct DefinitionOwner {
    CarModelFactoryContext& context;
    NativeCarModelDefinition* native;
    std::unique_ptr<CarModelPreparedData> data;
    DefinitionOwner(CarModelFactoryContext& c, NativeCarModelDefinition* n) : context(c),native(n) {
        definitions.emplace(n,this);
    }
    ~DefinitionOwner() {
        if (native) native->methods->destroy(native,1);
    }
};
void __fastcall DestroyDefinition(NativeCarModelDefinition* self, void*, std::uint32_t flags) {
    auto* visual = self->visual; self->visual = nullptr;
    if (visual) ReleaseActorReference(Actor(visual)); //0054BB3C: visual before BLK
    if (self->block) { DestroyProfileBlock(self->block); self->block = nullptr; }
    definitions.erase(self);
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
std::uint8_t __fastcall ReadDefinition(NativeCarModelDefinition* self, void*, resources::ResourcePackInput* input) {
    if (!input) throw resources::ResourceError("Original model definition requires actual GRP input");
    const auto found = definitions.find(self);
    if (found == definitions.end()) throw resources::ResourceError("Original model definition has no owner");
    auto& held = *found->second;
    if (!held.context.backend)
        throw resources::ResourceError(std::string("Original ") + held.context.identity.name +
            " requires a genuine DYNP native material/vertex/paint backend");
    auto data = held.context.owner.PrepareCpuData(held.context.identity.id, self->canonicalId, *input);
    auto* visual = held.context.backend->BuildVisual(*data);
    //The actual freshly constructed DObject has0refs; validation must not
    //leak it if a backend violates the concrete native graph contract.
    try { ValidateVisual(visual,*data); }
    catch (...) {
        if (visual) {
            const auto& objects = GameActorEngineServices::Required().state.objects;
            for (std::int32_t at=0;at<objects.count;++at) if(objects.entries[at]==Actor(visual)) {
                if (Actor(visual)->references == 0) Actor(visual)->methods->destroy(Actor(visual),1);
                break;
            }
        }
        throw;
    }
    AddActorReference(Actor(visual));
    self->visual = visual;
    self->block = data->properties;
    self->extraWord = data->extraWord;
    CarModelFactoryContext::DisownProperties(*data);
    held.data = std::move(data);
    return 1;
}
const NativeCarModelDefinitionMethods definitionMethods{
    reinterpret_cast<decltype(NativeCarModelDefinitionMethods::read)>(&ReadDefinition),
    reinterpret_cast<decltype(NativeCarModelDefinitionMethods::destroy)>(&DestroyDefinition)};

void __fastcall InitializeResource(NativeCarModelResource* self, void*, const std::int32_t* references, std::int32_t count) {
    if (self->visual) return; //0055BA28 native repeat guard
    if (count < 0 || (count && !references)) throw resources::ResourceError("Original model reference array is invalid");
    const auto found = definitions.find(self->definition);
    if (found == definitions.end() || !found->second->data || !found->second->context.backend)
        throw resources::ResourceError("Native model initializer requires its real loaded visual definition");
    auto& held = *found->second;
    if (held.context.identity.id == 0x9fdf60fbu) {
        //009DC384 uses the same definition reader0055B5F0 and factory lifetime
        //as WheelModel, but initializes its referenced textures with0055C9D4.
        //Keep that native initializer and its real GRP reference order.
        reinterpret_cast<void (__fastcall*)(NativeCarModelResource*, void*, const std::int32_t*, std::int32_t)>(
            &lrcFn_0055c9d4)(self, nullptr, references, count);
        return;
    }
    auto* visual = self->definition->visual;
    if (!visual) throw resources::ResourceError("Native model definition has no real DynPaintResource");
    AddActorReference(Actor(visual));
    self->visual = visual;
    held.context.backend->InitializeVisual(*visual, *held.data, held.context.resources, references, count);
}
void __fastcall DestroyResource(NativeCarModelResource* self, void*, std::uint32_t flags) {
    auto* visual = self->visual;self->visual = nullptr;
    if (visual) ReleaseActorReference(Actor(visual)); //0054BC00
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
NativeGarageVisualResource* __fastcall AccessResource(NativeCarModelResource* self, void*) {
    return self->visual; //004566D0 returns member+14, NOT factory instance
}
const NativeCarModelResourceMethods instanceMethods{
    reinterpret_cast<decltype(NativeCarModelResourceMethods::initialize)>(&InitializeResource),
    reinterpret_cast<decltype(NativeCarModelResourceMethods::destroy)>(&DestroyResource),
    reinterpret_cast<decltype(NativeCarModelResourceMethods::getResource)>(&AccessResource)};
struct InstanceOwner {
    NativeCarModelResource* native;
    explicit InstanceOwner(NativeCarModelResource* value) : native(value) {}
    ~InstanceOwner() { if (native) native->methods->destroy(native,1); }
};
class ModelFactory final : public resources::GameResourceFactory {
public:
    CarModelFactoryContext context;
    std::vector<std::unique_ptr<DefinitionOwner>> data;
    std::vector<std::unique_ptr<InstanceOwner>> instances;
    ModelFactory(GameProcessCarModelResources& p, resources::GameResources& r,
        NativeScoreAllocator& a, Identity i, GameCarModelVisualBackend*& b) : context(p,r,a,i,b) {}
    std::uint32_t ClassId() override {return context.identity.id;}
    const char* ClassName() override {return context.identity.name;}
    NativeCarModelDefinition* FindData(std::int32_t id) const {
        for (const auto& held:data) if(held->native->canonicalId==id)return held->native;return nullptr;
    }
    NativeCarModelResource* FindId(std::int32_t id) const {
        for (const auto& held:instances) if(held->native->resourceId==id)return held->native;return nullptr;
    }
    NativeCarModelResource* FindHandle(resources::ResourceHandle value) const {
        //00551E1C /0054E240 intentionally scan the first matching visual handle.
        for (const auto& held:instances)
            if(reinterpret_cast<resources::ResourceHandle>(held->native->methods->getResource(held->native))==value)return held->native;
        return nullptr;
    }
    resources::ResourceHandle Acquire(std::int32_t id) override { //0055BEF4
        if (!FindId(id)) context.resources.EnsureLoaded(id);

        auto* instance=FindId(id);
        if (!instance) return 0;
        const auto value=reinterpret_cast<resources::ResourceHandle>(instance->methods->getResource(instance));
        AddReference(value);return value;
    }
    void AddReference(resources::ResourceHandle value) override {if(auto* instance=FindHandle(value))++instance->references;}
    void Drop(NativeCarModelResource* instance) {
        if(!instance)return;
        if(instance->references)--instance->references;else(void)context.resources.ResourceName(instance->resourceId);
    }
    void Release(resources::ResourceHandle value) override {Drop(FindHandle(value));}
    void ReleaseId(std::int32_t id) override {Drop(FindId(id));}
    void FreeUnused() override { //0054E3C4: remove canonical before last instance
        for(auto count=instances.size();count;--count) {
            const auto at=count-1;auto* instance=instances[at]->native;
            if(instance->references)continue;
            auto* canonical=instance->definition;
            if(--canonical->instances==0) {
                const auto found=std::find_if(data.begin(),data.end(),[canonical](const auto& p){return p->native==canonical;});
                if(found!=data.end())data.erase(found);
            }
            auto owner=std::move(instances[at]);instances.erase(instances.begin()+at);owner.reset();
        }
    }
    void ReadResourceData(std::int32_t id, resources::ResourcePackInput& input) override {
        if(FindData(id))return;
        if(!context.backend)throw resources::ResourceError(std::string("Original ")+ClassName()+
            " cannot load before its native DYNP graphics/paint owner is bound");
        auto* native=static_cast<NativeCarModelDefinition*>(context.objects.methods->allocate(&context.objects,sizeof(NativeCarModelDefinition)));
        if(!native)throw std::bad_alloc();
        *native={&definitionMethods,id,0,nullptr,nullptr,0};
        std::unique_ptr<DefinitionOwner> held;
        try {held=std::make_unique<DefinitionOwner>(context,native);}
        catch(...){native->methods->destroy(native,1);throw;}
        if(!native->methods->read(native,&input))throw resources::ResourceError("Original model native definition reader failed");
        data.push_back(std::move(held));
    }
    void CreateResource(std::int32_t id,std::int32_t canonical,const std::int32_t* refs,std::int32_t count) override {
        if(FindId(id))return;
        if(!context.backend)throw resources::ResourceError(std::string("Original ")+ClassName()+
            " cannot create before its native material/texture/paint/tuner owner is bound");
        auto* source=FindData(canonical);
        if(!source)throw resources::ResourceError("Original model canonical visual definition is not loaded");
        auto* native=static_cast<NativeCarModelResource*>(context.objects.methods->allocate(&context.objects,sizeof(NativeCarModelResource)));
        if(!native)throw std::bad_alloc();
        *native={&instanceMethods,id,canonical,source,0,nullptr};
        std::unique_ptr<InstanceOwner> held;
        try{held=std::make_unique<InstanceOwner>(native);}catch(...){native->methods->destroy(native,1);throw;}
        // Register before initializing: the visual backend loads the same pack, whose physical car entry
        // acquires this model again and must find the (already bound) visual instead of recursing.
        instances.push_back(std::move(held));++source->instances;
        try{native->methods->initialize(native,refs,count);}
        catch(...){
            --source->instances;
            const auto at=std::find_if(instances.begin(),instances.end(),[native](const auto& p){return p->native==native;});
            if(at!=instances.end())instances.erase(at);
            throw;
        }
    }
    void Shutdown() {
        for(const auto& held:instances)if(held->native->references)
            throw resources::ResourceError("Model factory shutdown requires released resource borrowers");
        instances.clear();data.clear();
    }
};
}

struct GameProcessCarModelResources::State {
    GameProcessFoundation& foundation;
    resources::GameResources& resources;
    std::uint8_t& constructing;
    std::uint8_t& halfLods;
    GameCarModelVisualBackend* backend=nullptr;
    std::array<std::unique_ptr<ModelFactory>,std::size(identities)> factories;
    State(GameProcessCarModelResources& owner,GameProcessFoundation& f,resources::GameResources& r,std::uint8_t& c,std::uint8_t& h)
        :foundation(f),resources(r),constructing(c),halfLods(h) {
        auto* objects=f.Bridge().TemporaryAllocator();
        if(!objects)throw std::logic_error("Original model factories require the captured native object allocator");
        for(std::size_t i=0;i<std::size(identities);++i)factories[i]=std::make_unique<ModelFactory>(owner,r,*objects,identities[i],backend);
    }
};
CarModelPreparedData::~CarModelPreparedData() {if(ownsProperties_&&properties)DestroyProfileBlock(properties);}
const foundation::DataBlock& CarModelPreparedData::Properties() const {
    if(!properties)throw resources::ResourceError("Prepared original model properties are absent");
    return ProfileObject(*properties);
}
GameProcessCarModelResources::GameProcessCarModelResources(GameProcessFoundation& f,
    resources::GameResources& r,std::uint8_t& c,std::uint8_t& h) :state_(std::make_unique<State>(*this,f,r,c,h)) {}
GameProcessCarModelResources::~GameProcessCarModelResources() {
    try{Shutdown();}catch(...){(void)state_.release();} //retain live borrowers; never force refs to0
}
void GameProcessCarModelResources::BindVisualBackend(GameCarModelVisualBackend& backend) {
    if(state_->backend&&state_->backend!=&backend)throw resources::ResourceError("Native model visual backend cannot be replaced with live definitions");
    state_->backend=&backend;
}
bool GameProcessCarModelResources::GraphicsBound() const noexcept{return state_->backend!=nullptr;}
void GameProcessCarModelResources::Register() {
    if(!GraphicsBound())throw resources::ResourceError("Original CarModel/WheelModel require the genuine native DYNP material/vertex/paint backend before registration");
    for(const auto& factory:state_->factories)state_->resources.RegisterFactory(factory.get());
}
resources::GameResourceFactory& GameProcessCarModelResources::Factory(std::uint32_t cls) {
    (void)IdentityOf(cls);for(const auto& factory:state_->factories)if(factory->context.identity.id==cls)return *factory;
    throw resources::ResourceError("Original model factory identity mismatch");
}
std::unique_ptr<CarModelPreparedData> GameProcessCarModelResources::PrepareCpuData(std::uint32_t cls,
    std::int32_t canonical, resources::ResourcePackInput& input) {
    const auto& identity=IdentityOf(cls);
    auto& state=*state_;
    struct WheelFlags {
        std::uint8_t& cell;std::uint8_t previous;
        WheelFlags(std::uint8_t& c,bool wheel):cell(c),previous(c){if(wheel)cell=0;} //0055C774
        ~WheelFlags(){cell=previous;} //host exception guard also restores native cell
    } flags(state.constructing,cls==0x8360e187u || cls==0x9fdf60fbu);
    std::unique_ptr<CarModelPreparedData> result(new CarModelPreparedData);
    result->classId=cls;result->canonicalId=canonical;result->canonicalName=state.resources.ResourceName(canonical);
    result->loadFlags=(state.constructing?3u:2u)|(state.halfLods?0x00100000u:0u); //0055B789
    result->scene=ReadCarModelSceneData(input);
    result->properties=CreateProfileBlock(state.foundation.Bridge().RequiredDefaultAllocator()); //009B6A28
    if(!result->properties)throw std::bad_alloc();
    ProfileObject(*result->properties).LoadBinary(input); //00682960, real appended BLK1.1
    input.Read(&result->extraWord,4);
    std::uint32_t footer;input.Read(&footer,4);
    if(footer!=cls)throw resources::ResourceError(std::string("Invalid original ")+identity.name+" class footer after DYNP/BLK/extraWord");
    result->endPosition=input.Tell();
    return result;
}
const NativeCarModelResource& GameProcessCarModelResources::View(resources::ResourceHandle value) const {
    for(const auto& factory:state_->factories)if(const auto* instance=factory->FindHandle(value))return *instance;
    throw resources::ResourceError("Model visual handle is not owned by these native factories");
}
void GameProcessCarModelResources::FreeUnused(){for(const auto& factory:state_->factories)factory->FreeUnused();}
void GameProcessCarModelResources::Shutdown(){if(state_)for(const auto& factory:state_->factories)factory->Shutdown();}
}
