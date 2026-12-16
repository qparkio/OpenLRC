#include "GameProcessCarComponentResources.h"
#include "GameProcessFoundation.h"
#include "GameProcessTunerResources.h"
#include <algorithm>
#include <new>
#include <unordered_map>
#include <vector>

namespace lrc::game {
namespace {
constexpr std::uint32_t engineClass = 0x36ddb891u; //0055b5d0,table009dc0e4
constexpr std::uint32_t tunerClass = 0x13bc4dbeu;
NativeScoreAllocator& requireObjects(GameProcessFoundation& foundation) {
    (void)foundation.Bridge().RequiredManager2Allocator();
    auto* objects = foundation.Bridge().TemporaryAllocator();
    if (!objects || !objects->methods || !objects->methods->allocate || !objects->methods->release)
        throw std::logic_error("CarEngine requires the real native object allocator");
    return *objects;
}
struct EngineContext { resources::GameResources* resources; GameProcessTunerResources* tuners; };
// Host callback ownership is separate from the genuine 0x1c native allocation.
// This live-identity map is removed by the deleting native destructor; no host
// pointer is written over a native data/reference/graphics field.
std::unordered_map<NativeCarEngineResource*, EngineContext>& contexts() {
    static std::unordered_map<NativeCarEngineResource*, EngineContext> live;
    return live;
}

std::uint8_t __fastcall readDefinition(NativeCarDataDefinition* self, void*, foundation::ByteInput* input) {
    if (!input) throw resources::ResourceError("CarEngine definition requires a real input stream");
    if (!self->block) {
        self->block = CreateProfileBlock(GameFoundationBridge::Required().RequiredManager2Allocator());
        if (!self->block) throw std::bad_alloc();
    }
    ProfileObject(*self->block).LoadBinary(*input); //shared005460a4, actual BLK1.1
    return 1;
}
void __fastcall destroyDefinition(NativeCarDataDefinition* self, void*, std::uint32_t flags) {
    if (self->block) { DestroyProfileBlock(self->block); self->block = nullptr; }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
const NativeCarDataDefinitionMethods definitionMethods{
    reinterpret_cast<decltype(NativeCarDataDefinitionMethods::read)>(&readDefinition),
    reinterpret_cast<decltype(NativeCarDataDefinitionMethods::destroy)>(&destroyDefinition)};

void assignReferenced(EngineContext context, NativeActorReferenceObject*& destination,
    std::int32_t id, bool primary) {
    if (primary && id != -1)
        throw resources::ResourceError("CarEngine primary graphics resource is not composed: " +
            context.resources->ResourceName(id));
    if (!primary && id != -1 && context.resources->ClassId(id) != tunerClass)
        throw resources::ResourceError("CarEngine secondary reference is not PaintModelTuner: " +
            context.resources->ResourceName(id));
    const auto acquired = context.resources->Acquire(id); //006c03d8, -1 is genuine null
    struct FactoryBorrow {
        resources::GameResources& resources;
        resources::ResourceHandle handle;
        ~FactoryBorrow() { resources.Release(handle); } //006c05e0, includes zero
    } borrow{*context.resources, acquired};
    if (id != -1 && !acquired)
        throw resources::ResourceError("CarEngine reference is unavailable: " + context.resources->ResourceName(id));
    NativeActorReferenceObject* selected = nullptr;
    if (acquired) {
        //Validate ownership and exact genuine DObject prefix, not an invented
        //generic IsClass identifier or the GUI's different semantic registry.
        selected = reinterpret_cast<NativeActorReferenceObject*>(
            const_cast<NativePaintModelTuner*>(&context.tuners->View(acquired)));
    }
    if (selected) AddActorReference(selected); //temporary Ptr,0055b50e/0055b577
    struct Temporary {
        NativeActorReferenceObject* pointer;
        ~Temporary() { if (pointer) ReleaseActorReference(pointer); }
    } temporary{selected};
    auto* previous = destination;
    destination = selected;
    if (selected) AddActorReference(selected); //real assignment retain
    if (previous) ReleaseActorReference(previous);
    //Temporary releases before FactoryBorrow: one genuine DObject reference
    //remains in the member and no factory acquisition is retained.
}
void __fastcall initializeResource(NativeCarEngineResource* self, void*,
    const std::int32_t* references, std::int32_t count) {
    if (self->primary) return; //0055b4db native guard, not a synthetic initialized bit
    if (!references || count < 2)
        throw resources::ResourceError("CarEngine requires its original two reference slots");
    const auto found = contexts().find(self);
    if (found == contexts().end())
        throw resources::ResourceError("CarEngine callback owner is unavailable");
    const auto context = found->second;
    assignReferenced(context, self->primary, references[0], true);
    assignReferenced(context, self->secondary, references[1], false);
}
void __fastcall destroyResource(NativeCarEngineResource*, void*, std::uint32_t);
NativeCarEngineResource* __fastcall resourceAccessor(NativeCarEngineResource* self, void*) {
    return self; //shared00546228
}
void __fastcall initializeBaseResource(NativeCarEngineResource*, void*, const std::int32_t*, std::int32_t) {
    //Original base vtable009d91c8 initializer0070310c is RET08.
}
void __fastcall destroyBaseResource(NativeCarEngineResource*, void*, std::uint32_t);
const NativeCarEngineResourceMethods baseMethods{
    reinterpret_cast<decltype(NativeCarEngineResourceMethods::initialize)>(&initializeBaseResource),
    reinterpret_cast<decltype(NativeCarEngineResourceMethods::destroy)>(&destroyBaseResource),
    reinterpret_cast<decltype(NativeCarEngineResourceMethods::getResource)>(&resourceAccessor)};
const NativeCarEngineResourceMethods engineMethods{
    reinterpret_cast<decltype(NativeCarEngineResourceMethods::initialize)>(&initializeResource),
    reinterpret_cast<decltype(NativeCarEngineResourceMethods::destroy)>(&destroyResource),
    reinterpret_cast<decltype(NativeCarEngineResourceMethods::getResource)>(&resourceAccessor)};
void __fastcall destroyResource(NativeCarEngineResource* self, void*, std::uint32_t flags) {
    //0055d100 clears and releases secondary before primary; canonical data
    //belongs to the factory, not to this resource's deleting destructor.
    auto* secondary = self->secondary; self->secondary = nullptr;
    if (secondary) ReleaseActorReference(secondary);
    auto* primary = self->primary; self->primary = nullptr;
    if (primary) ReleaseActorReference(primary);
    self->methods = &baseMethods; //0055d189 transitions to native base009d91c8
    if (flags & 1u) {
        contexts().erase(self);
        lrc_score_host::releaseAnyMemory(self);
    }
}
void __fastcall destroyBaseResource(NativeCarEngineResource* self, void*, std::uint32_t flags) {
    self->methods = &baseMethods; //shared00546008
    if (flags & 1u) {
        contexts().erase(self);
        lrc_score_host::releaseAnyMemory(self);
    }
}
struct DefinitionOwner {
    NativeCarDataDefinition* native;
    explicit DefinitionOwner(NativeCarDataDefinition* p) : native(p) {}
    ~DefinitionOwner() { native->methods->destroy(native, 1); }
};
struct InstanceOwner {
    NativeCarEngineResource* native;
    explicit InstanceOwner(NativeCarEngineResource* p) : native(p) {}
    ~InstanceOwner() { native->methods->destroy(native, 1); }
    resources::ResourceHandle Handle() const noexcept { return reinterpret_cast<resources::ResourceHandle>(native); }
};
}

struct GameProcessCarComponentResources::State final : resources::GameResourceFactory {
    resources::GameResources& resources;
    GameProcessTunerResources& tuners;
    NativeScoreAllocator& objects;
    std::vector<std::unique_ptr<DefinitionOwner>> data;
    std::vector<std::unique_ptr<InstanceOwner>> instances;
    State(GameProcessFoundation& foundation, resources::GameResources& r, GameProcessTunerResources& t)
        : resources(r), tuners(t), objects(requireObjects(foundation)) {}
    std::uint32_t ClassId() override { return engineClass; }
    const char* ClassName() override { return "CarEngine"; } //0055b5d8
    NativeCarDataDefinition* FindData(std::int32_t canonical) const {
        for (const auto& entry : data) if (entry->native->canonicalId == canonical) return entry->native;
        return nullptr;
    }
    NativeCarEngineResource* FindId(std::int32_t id) const {
        for (const auto& entry : instances) if (entry->native->resourceId == id) return entry->native;
        return nullptr;
    }
    NativeCarEngineResource* FindHandle(resources::ResourceHandle handle) const {
        for (const auto& entry : instances) if (entry->Handle() == handle) return entry->native;
        return nullptr;
    }
    resources::ResourceHandle Acquire(std::int32_t id) override {
        if (!FindId(id)) resources.EnsureLoaded(id);
        auto* native = FindId(id);
        if (!native) return 0;
        const auto handle = reinterpret_cast<resources::ResourceHandle>(native->methods->getResource(native));
        AddReference(handle); //shared0054ed08
        return reinterpret_cast<resources::ResourceHandle>(native->methods->getResource(native));
    }
    void AddReference(resources::ResourceHandle handle) override {
        if (auto* native = FindHandle(handle)) ++native->references; //00551e1c
    }
    void Drop(NativeCarEngineResource* native) {
        if (!native) return;
        if (native->references) --native->references;
        else (void)resources.ResourceName(native->resourceId);
    }
    void Release(resources::ResourceHandle handle) override { Drop(FindHandle(handle)); }
    void ReleaseId(std::int32_t id) override { Drop(FindId(id)); }
    void FreeUnused() override { //0054d7a4
        for (auto remaining = instances.size(); remaining; --remaining) {
            const auto index = remaining - 1;
            auto* native = instances[index]->native;
            if (native->references) continue;
            auto* source = native->definition;
            if (--source->instances == 0) {
                const auto found = std::find_if(data.begin(), data.end(),
                    [source](const auto& entry) { return entry->native == source; });
                if (found != data.end()) data.erase(found);
            }
            instances.erase(instances.begin() + index);
        }
    }
    void ReadResourceData(std::int32_t id, resources::ResourcePackInput& input) override { //0054da60
        if (FindData(id)) return;
        auto* native = static_cast<NativeCarDataDefinition*>(objects.methods->allocate(&objects, sizeof(NativeCarDataDefinition)));
        if (!native) throw std::bad_alloc();
        *native = {&definitionMethods, id, 0, nullptr};
        std::unique_ptr<DefinitionOwner> owner;
        try { owner = std::make_unique<DefinitionOwner>(native); }
        catch (...) { native->methods->destroy(native, 1); throw; }
        native->methods->read(native, &input);
        std::uint32_t footer; input.Read(&footer, sizeof footer);
        if (footer != engineClass)
            throw resources::ResourceError("Invalid CarEngine class footer: " + resources.ResourceName(id));
        data.push_back(std::move(owner));
    }
    void CreateResource(std::int32_t id, std::int32_t canonical,
        const std::int32_t* references, std::int32_t count) override { //0054dc94
        if (FindId(id)) return;
        auto* source = FindData(canonical);
        if (!source) { (void)resources.ResourceName(canonical); return; }
        auto* native = static_cast<NativeCarEngineResource*>(objects.methods->allocate(&objects, sizeof(NativeCarEngineResource)));
        if (!native) throw std::bad_alloc();
        *native = {&engineMethods, id, canonical, source, 0, nullptr, nullptr};
        std::unique_ptr<InstanceOwner> owner;
        try { owner = std::make_unique<InstanceOwner>(native); }
        catch (...) { native->methods->destroy(native, 1); throw; }
        contexts().emplace(native, EngineContext{&resources, &tuners});
        native->methods->initialize(native, references, count);
        instances.push_back(std::move(owner));
        ++source->instances;
    }
    void Shutdown() noexcept { instances.clear(); data.clear(); }
};
GameProcessCarComponentResources::GameProcessCarComponentResources(GameProcessFoundation& foundation,
    resources::GameResources& resources, GameProcessTunerResources& tuners)
    : state_(std::make_unique<State>(foundation, resources, tuners)) {}
GameProcessCarComponentResources::~GameProcessCarComponentResources() { Shutdown(); }
void GameProcessCarComponentResources::Register() { state_->resources.RegisterFactory(state_.get()); }
resources::GameResourceFactory& GameProcessCarComponentResources::Factory() noexcept { return *state_; }
const NativeCarEngineResource& GameProcessCarComponentResources::View(resources::ResourceHandle handle) const {
    if (const auto* native = state_->FindHandle(handle)) return *native;
    throw resources::ResourceError("CarEngine handle is not owned by this factory");
}
void GameProcessCarComponentResources::FreeUnused() { state_->FreeUnused(); }
void GameProcessCarComponentResources::Shutdown() noexcept { if (state_) state_->Shutdown(); }
}
