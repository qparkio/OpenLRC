#include "GameProcessSimplePhysicalResources.h"
#include "GameProcessFoundation.h"
#include <algorithm>
#include <new>
#include <unordered_map>
#include <vector>

namespace lrc::game {
namespace {
constexpr std::uint32_t simpleClass = 0x83a18609u; //00546e5c
struct InstanceContext {
    resources::GameResources* resources;
    GameSimplePhysicalVisualBindings visualOwner;
};
// Callback state remains outside the native0x18 ABI. No extra host pointer is
// stored in a definition, graphics member or resource acquisition counter.
std::unordered_map<NativeSimplePhysicalResource*, InstanceContext>& contexts() {
    static std::unordered_map<NativeSimplePhysicalResource*, InstanceContext> values;
    return values;
}
std::uint8_t __fastcall readDefinition(NativeSimplePhysicalDefinition* self, void*,
    foundation::ByteInput* input) {
    if (!input) throw resources::ResourceError("SimplePhysObject requires a real BLK input");
    if (!self->block) {
        self->block = CreateProfileBlock(GameFoundationBridge::Required().RequiredManager2Allocator());
        if (!self->block) throw std::bad_alloc(); //0054611a, actual009b6a28
    }
    ProfileObject(*self->block).LoadBinary(*input); //00682960, shipped BLK1.1
    return 1;
}
void __fastcall destroyDefinition(NativeSimplePhysicalDefinition* self, void*, std::uint32_t flags) {
    if (self->block) { DestroyProfileBlock(self->block); self->block = nullptr; }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self); //00545fd0
}
const NativeSimplePhysicalDefinitionMethods definitionMethods{
    reinterpret_cast<decltype(NativeSimplePhysicalDefinitionMethods::read)>(&readDefinition),
    reinterpret_cast<decltype(NativeSimplePhysicalDefinitionMethods::destroy)>(&destroyDefinition)};

void __fastcall initializeResource(NativeSimplePhysicalResource* self, void*,
    const std::int32_t* references, std::int32_t count) {
    if (count <= 0 || self->visual) return; //00547006/0054701e native guards
    if (!references) throw resources::ResourceError("SimplePhysObject reference array is absent");
    if (references[0] == -1) return; // optional DynModel slot
    const auto found = contexts().find(self);
    if (found == contexts().end() || !found->second.visualOwner.requireOwnedVisual)
        throw resources::ResourceError("SimplePhysObject requires the genuine DynModel visual owner");
    const auto context = found->second;
    const auto id = references[0]; //only original first slot is consumed
    const auto handle = context.resources->Acquire(id); //0054703c,006c03d8
    struct FactoryBorrow {
        resources::GameResources& resources;
        std::int32_t id;
        ~FactoryBorrow() { resources.ReleaseId(id); } //00547095,006c0620
    } acquired{*context.resources,id};
    if (!handle)
        throw resources::ResourceError("SimplePhysObject visual is unavailable: " + context.resources->ResourceName(id));
    auto& selected = context.visualOwner.requireOwnedVisual(context.visualOwner.context,handle);
    auto* object = &selected.reference;
    AddActorReference(object); //0054704a, temporary native Ptr
    struct Temporary {
        NativeActorReferenceObject* object;
        ~Temporary() { ReleaseActorReference(object); }
    } temporary{object};
    auto* previous = self->visual;
    self->visual = &selected;
    AddActorReference(object); //00547066, member assignment
    if (previous) ReleaseActorReference(&previous->reference);
    //Temporary destruction precedes factory ReleaseId. One real visual ref
    //remains in+14; the factory's reference count is no longer held here.
}
void __fastcall destroyResource(NativeSimplePhysicalResource*, void*, std::uint32_t);
NativeSimplePhysicalResource* __fastcall accessor(NativeSimplePhysicalResource* self, void*) {
    return self; //00546228 returns instance, not+14 visual
}
void __fastcall initializeBase(NativeSimplePhysicalResource*, void*, const std::int32_t*, std::int32_t) {
    //Original base009d91c8 initializer0070310c is literally RET08.
}
void __fastcall destroyBase(NativeSimplePhysicalResource*, void*, std::uint32_t);
const NativeSimplePhysicalResourceMethods baseMethods{
    reinterpret_cast<decltype(NativeSimplePhysicalResourceMethods::initialize)>(&initializeBase),
    reinterpret_cast<decltype(NativeSimplePhysicalResourceMethods::destroy)>(&destroyBase),
    reinterpret_cast<decltype(NativeSimplePhysicalResourceMethods::getResource)>(&accessor)};
const NativeSimplePhysicalResourceMethods resourceMethods{
    reinterpret_cast<decltype(NativeSimplePhysicalResourceMethods::initialize)>(&initializeResource),
    reinterpret_cast<decltype(NativeSimplePhysicalResourceMethods::destroy)>(&destroyResource),
    reinterpret_cast<decltype(NativeSimplePhysicalResourceMethods::getResource)>(&accessor)};
void __fastcall destroyResource(NativeSimplePhysicalResource* self, void*, std::uint32_t flags) {
    auto* visual = self->visual; self->visual = nullptr; //00546eb0
    if (visual) ReleaseActorReference(&visual->reference);
    self->methods = &baseMethods; //00546ed1, genuine base table identity
    if (flags & 1u) { contexts().erase(self); lrc_score_host::releaseAnyMemory(self); }
}
void __fastcall destroyBase(NativeSimplePhysicalResource* self, void*, std::uint32_t flags) {
    self->methods = &baseMethods; //00546008
    if (flags & 1u) { contexts().erase(self); lrc_score_host::releaseAnyMemory(self); }
}
struct DefinitionOwner {
    NativeSimplePhysicalDefinition* native;
    explicit DefinitionOwner(NativeSimplePhysicalDefinition* p) noexcept : native(p) {}
    ~DefinitionOwner() { if (native) native->methods->destroy(native,1); }
};
struct InstanceOwner {
    NativeSimplePhysicalResource* native;
    explicit InstanceOwner(NativeSimplePhysicalResource* p) noexcept : native(p) {}
    ~InstanceOwner() { if (native) native->methods->destroy(native,1); }
};
std::unique_ptr<DefinitionOwner> readData(NativeScoreAllocator& objects,
    std::int32_t canonical, resources::ResourcePackInput& input) {
    auto* native = static_cast<NativeSimplePhysicalDefinition*>(objects.methods->allocate(&objects,0x10));
    if (!native) throw std::bad_alloc(); //00546853, actual009b6a38
    *native = {&definitionMethods,canonical,0,nullptr};
    std::unique_ptr<DefinitionOwner> owner;
    try { owner = std::make_unique<DefinitionOwner>(native); }
    catch (...) { native->methods->destroy(native,1); throw; }
    if (!native->methods->read(native,&input))
        throw resources::ResourceError("Original SimplePhysObject definition decoder failed");
    std::uint32_t footer; input.Read(&footer,4);
    if (footer != simpleClass)
        throw resources::ResourceError("Original SimplePhysObject83A18609 class footer is invalid");
    return owner;
}
}

struct GameProcessSimplePhysicalResources::State final : resources::GameResourceFactory {
    resources::GameResources& resources;
    NativeScoreAllocator& objects;
    GameSimplePhysicalVisualBindings visualOwner{};
    std::vector<std::unique_ptr<DefinitionOwner>> data;
    std::vector<std::unique_ptr<InstanceOwner>> instances;
    static NativeScoreAllocator& RequireObjects(GameProcessFoundation& foundation) {
        (void)foundation.Bridge().RequiredManager2Allocator();
        auto* value = foundation.Bridge().TemporaryAllocator();
        if (!value || !value->methods || !value->methods->allocate || !value->methods->release)
            throw resources::ResourceError("SimplePhysObject requires the actual native009b6a38 object allocator");
        return *value;
    }
    State(GameProcessFoundation& f,resources::GameResources& r) : resources(r),objects(RequireObjects(f)) {}
    std::uint32_t ClassId() override { return simpleClass; }
    const char* ClassName() override { return "SimplePhysObject"; } //00546e64,009d9374
    NativeSimplePhysicalDefinition* FindData(std::int32_t id) const {
        for (const auto& entry:data) if (entry->native->canonicalId==id) return entry->native;
        return nullptr;
    }
    NativeSimplePhysicalResource* FindId(std::int32_t id) const {
        for (const auto& entry:instances) if (entry->native->resourceId==id) return entry->native;
        return nullptr;
    }
    NativeSimplePhysicalResource* FindHandle(resources::ResourceHandle h) const {
        for (const auto& entry:instances)
            if (reinterpret_cast<resources::ResourceHandle>(entry->native)==h) return entry->native;
        return nullptr;
    }
    void RequireVisualOwner() const {
        if (!visualOwner.requireOwnedVisual)
            throw resources::ResourceError("SimplePhysObject83A18609 cannot publish before the genuine DynModelB4B7D9C4 visual owner is bound");
    }
    resources::ResourceHandle Acquire(std::int32_t id) override {
        if (!FindId(id)) resources.EnsureLoaded(id);
        auto* native=FindId(id);
        if (!native) return 0;
        const auto handle=reinterpret_cast<resources::ResourceHandle>(native->methods->getResource(native));
        AddReference(handle); //shared0054ed08
        return reinterpret_cast<resources::ResourceHandle>(native->methods->getResource(native));
    }
    void AddReference(resources::ResourceHandle h) override {
        if (auto* native=FindHandle(h)) ++native->references; //00551e1c
    }
    void Drop(NativeSimplePhysicalResource* native) {
        if (!native) return;
        if (native->references) --native->references;
        else (void)resources.ResourceName(native->resourceId);
    }
    void Release(resources::ResourceHandle h) override { Drop(FindHandle(h)); }
    void ReleaseId(std::int32_t id) override { Drop(FindId(id)); }
    void FreeUnused() override { //0054652c, canonical before instance
        for (auto remaining=instances.size();remaining;--remaining) {
            const auto index=remaining-1;
            auto* native=instances[index]->native;
            if (native->references) continue;
            auto* source=native->definition;
            if (--source->instances==0) {
                const auto found=std::find_if(data.begin(),data.end(),
                    [source](const auto& entry){return entry->native==source;});
                if (found!=data.end()) data.erase(found);
            }
            instances.erase(instances.begin()+index);
        }
    }
    void ReadResourceData(std::int32_t canonical,resources::ResourcePackInput& input) override {
        if (!FindData(canonical)) data.push_back(readData(objects,canonical,input)); //005467e8
    }
    void CreateResource(std::int32_t id,std::int32_t canonical,
        const std::int32_t* refs,std::int32_t count) override {
        if (FindId(id)) return;
        if (count < 0 || (count > 0 && (!refs || refs[0] < -1)))
            throw resources::ResourceError("SimplePhysObject invalid reference table");
        const bool hasVisual = count > 0 && refs[0] >= 0;
        if (hasVisual) RequireVisualOwner();
        auto* source=FindData(canonical);
        if (!source) throw resources::ResourceError("SimplePhysObject canonical definition is not loaded");
        auto* native=static_cast<NativeSimplePhysicalResource*>(objects.methods->allocate(&objects,0x18));
        if (!native) throw std::bad_alloc(); //00546ad9, actual009b6a38
        *native={&resourceMethods,id,canonical,source,0,nullptr};
        std::unique_ptr<InstanceOwner> owner;
        try { owner=std::make_unique<InstanceOwner>(native); }
        catch (...) { native->methods->destroy(native,1);throw; }
        contexts().emplace(native,InstanceContext{&resources,visualOwner});
        native->methods->initialize(native,refs,count);
        if (hasVisual && !native->visual) throw resources::ResourceError("SimplePhysObject native primary visual was not constructed");
        instances.push_back(std::move(owner));
        ++source->instances; //exception-safe equivalent of original pre-increment
    }
    void Shutdown() {
        for (const auto& entry:instances) if (entry->native->references)
            throw resources::ResourceError("SimplePhysObject shutdown requires released resource borrowers");
        instances.clear();data.clear();
    }
};

SimplePhysicalPreparedData::SimplePhysicalPreparedData(NativeSimplePhysicalDefinition* native) noexcept
    : resourceId(-1),canonicalId(native->canonicalId),endPosition(0),definition_(native) {}
SimplePhysicalPreparedData::~SimplePhysicalPreparedData() {
    if (definition_) definition_->methods->destroy(definition_,1);
}
const NativeSimplePhysicalDefinition& SimplePhysicalPreparedData::Definition() const noexcept {return *definition_;}
const foundation::DataBlock& SimplePhysicalPreparedData::Properties() const {return ProfileObject(*definition_->block);}
GameProcessSimplePhysicalResources::GameProcessSimplePhysicalResources(GameProcessFoundation& f,
    resources::GameResources& r) : state_(std::make_unique<State>(f,r)) {}
GameProcessSimplePhysicalResources::~GameProcessSimplePhysicalResources() {
    try {Shutdown();} catch (...) {(void)state_.release();} //never force live refs to0
}
void GameProcessSimplePhysicalResources::BindVisualOwner(GameSimplePhysicalVisualBindings value) {
    if (!value.requireOwnedVisual) throw resources::ResourceError("SimplePhysObject visual ownership callback is mandatory");
    auto& current=state_->visualOwner;
    if (current.requireOwnedVisual && (current.requireOwnedVisual!=value.requireOwnedVisual || current.context!=value.context))
        throw resources::ResourceError("SimplePhysObject visual owner cannot be replaced while the factory exists");
    current=value;
}
bool GameProcessSimplePhysicalResources::VisualOwnerBound() const noexcept {return state_->visualOwner.requireOwnedVisual!=nullptr;}
void GameProcessSimplePhysicalResources::Register() {state_->resources.RegisterFactory(state_.get());}
resources::GameResourceFactory& GameProcessSimplePhysicalResources::Factory() noexcept {return *state_;}
std::unique_ptr<SimplePhysicalPreparedData> GameProcessSimplePhysicalResources::PrepareCpuData(
    std::int32_t id,std::int32_t canonical,resources::ResourcePackInput& input,
    const std::int32_t* refs,std::int32_t count) {
    if (count<0 || (count>0 && !refs)) throw resources::ResourceError("SimplePhysObject CPU reference bounds are invalid");
    auto& state=*state_;
    if (state.resources.ClassId(id)!=simpleClass || state.resources.CanonicalId(id)!=canonical)
        throw resources::ResourceError("SimplePhysObject CPU preparation requires its actual native catalog identity");
    auto definition=readData(state.objects,canonical,input);
    std::unique_ptr<SimplePhysicalPreparedData> result(new SimplePhysicalPreparedData(definition->native));
    definition->native=nullptr;
    result->resourceId=id;result->endPosition=input.Tell();
    result->references.reserve(static_cast<std::size_t>(count));
    for (std::int32_t i=0;i<count;++i)
        result->references.push_back({refs[i],state.resources.ClassId(refs[i]),state.resources.ResourceName(refs[i])});
    return result;
}
const NativeSimplePhysicalDefinition& GameProcessSimplePhysicalResources::Definition(std::int32_t canonical) const {
    if (const auto* value=state_->FindData(canonical)) return *value;
    throw resources::ResourceError("SimplePhysObject canonical definition is not owned by this factory");
}
const NativeSimplePhysicalResource& GameProcessSimplePhysicalResources::View(resources::ResourceHandle h) const {
    if (const auto* value=state_->FindHandle(h)) return *value;
    throw resources::ResourceError("SimplePhysObject handle is not owned by this factory");
}
std::size_t GameProcessSimplePhysicalResources::DefinitionCount() const noexcept {return state_->data.size();}
std::size_t GameProcessSimplePhysicalResources::InstanceCount() const noexcept {return state_->instances.size();}
void GameProcessSimplePhysicalResources::FreeUnused() {state_->FreeUnused();}
void GameProcessSimplePhysicalResources::Shutdown() {if(state_)state_->Shutdown();}
}
