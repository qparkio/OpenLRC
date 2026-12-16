#include "GameProcessCarDataResources.h"
#include "GameProcessFoundation.h"
#include "recovery/foundation_datablock.h"
#include <algorithm>
#include <array>
#include <new>
#include <vector>

namespace lrc::game {
namespace {
struct ClassIdentity { std::uint32_t id; const char* name; };
constexpr std::array<ClassIdentity, 4> identities{{
    {0x30ab8cdbu, "CarControl"}, //00552a98/00552aa0,table009dbee4
    {0xefb31867u, "CarDamage"}, //00552aa8/00552ab0,table009dbf08
    {0xa7f945e5u, "CarGearbox"}, //0055b5e0/0055b5e8,table009dc108
    {0x9e4fd91du, "CarPhysics"} //0055c610/0055c618,table009dc294
}};

std::uint8_t __fastcall readDefinition(NativeCarDataDefinition* self, void*, foundation::ByteInput* source) {
    if (!source) throw resources::ResourceError("Car data definition requires a real input stream");
    if (!self->block) {
        //0054611a captures the existing009b6a28 manager2 allocator. Its actual
        //DataBlock32 handle is resolved through the existing ProfileObject
        //bridge, never through an overlay on semantic foundation::DataBlock.
        self->block = CreateProfileBlock(GameFoundationBridge::Required().RequiredManager2Allocator());
        if (!self->block) throw std::bad_alloc();
    }
    ProfileObject(*self->block).LoadBinary(*source); //actual shipped BLK1.1
    return 1;
}
void __fastcall destroyDefinition(NativeCarDataDefinition* self, void*, std::uint32_t flags) {
    if (self->block) { DestroyProfileBlock(self->block); self->block = nullptr; } //00545fd0
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
const NativeCarDataDefinitionMethods definitionMethods{
    reinterpret_cast<decltype(NativeCarDataDefinitionMethods::read)>(&readDefinition),
    reinterpret_cast<decltype(NativeCarDataDefinitionMethods::destroy)>(&destroyDefinition)};
void __fastcall initializeResource(NativeCarDataResource*, void*, const std::int32_t*, std::int32_t) {
    //0070310c is literally RET08. These four families have no reference
    //construction stage; retain that intended native no-op with its real ABI.
}
void __fastcall destroyResource(NativeCarDataResource*, void*, std::uint32_t flags);
NativeCarDataResource* __fastcall resourceAccessor(NativeCarDataResource* self, void*) {
    return self; //00546228 MOV EAX,ECX;RET
}
const NativeCarDataResourceMethods resourceMethods{
    reinterpret_cast<decltype(NativeCarDataResourceMethods::initialize)>(&initializeResource),
    reinterpret_cast<decltype(NativeCarDataResourceMethods::destroy)>(&destroyResource),
    reinterpret_cast<decltype(NativeCarDataResourceMethods::getResource)>(&resourceAccessor)};
void __fastcall destroyResource(NativeCarDataResource* self, void*, std::uint32_t flags) {
    self->methods = &resourceMethods; //00546008
    //Canonical data lifetime belongs to FreeUnused, not to this destructor.
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
struct DefinitionOwner {
    NativeCarDataDefinition* native;
    explicit DefinitionOwner(NativeCarDataDefinition* value) : native(value) {}
    ~DefinitionOwner() { if (native) native->methods->destroy(native, 1); }
};
struct InstanceOwner {
    NativeCarDataResource* native;
    explicit InstanceOwner(NativeCarDataResource* value) : native(value) {}
    ~InstanceOwner() { if (native) native->methods->destroy(native, 1); }
    resources::ResourceHandle Handle() const noexcept {
        return reinterpret_cast<resources::ResourceHandle>(native);
    }
};

class DataFactory final : public resources::GameResourceFactory {
public:
    resources::GameResources& resources;
    NativeScoreAllocator& objects;
    const ClassIdentity identity;
    std::vector<std::unique_ptr<DefinitionOwner>> data;
    std::vector<std::unique_ptr<InstanceOwner>> instances;
    DataFactory(resources::GameResources& r, NativeScoreAllocator& memory, ClassIdentity cls)
        : resources(r), objects(memory), identity(cls) {
        if (!memory.methods || !memory.methods->allocate || !memory.methods->release)
            throw std::logic_error("Car data factory requires the real native object allocator");
    }
    std::uint32_t ClassId() override { return identity.id; }
    const char* ClassName() override { return identity.name; }
    NativeCarDataDefinition* FindData(std::int32_t canonical) const {
        for (const auto& entry : data) if (entry->native->canonicalId == canonical) return entry->native;
        return nullptr;
    }
    NativeCarDataResource* FindId(std::int32_t id) const {
        for (const auto& entry : instances) if (entry->native->resourceId == id) return entry->native;
        return nullptr;
    }
    NativeCarDataResource* FindHandle(resources::ResourceHandle handle) const {
        for (const auto& entry : instances) if (entry->Handle() == handle) return entry->native;
        return nullptr;
    }
    resources::ResourceHandle Acquire(std::int32_t id) override { //0054ed08
        if (!FindId(id)) resources.EnsureLoaded(id);
        auto* result = FindId(id);
        if (!result) return 0;
        auto* handle = result->methods->getResource(result);
        AddReference(reinterpret_cast<resources::ResourceHandle>(handle));
        return reinterpret_cast<resources::ResourceHandle>(result->methods->getResource(result));
    }
    void AddReference(resources::ResourceHandle handle) override {
        if (auto* entry = FindHandle(handle)) ++entry->references; //00551e1c
    }
    void Drop(NativeCarDataResource* entry) {
        if (!entry) return;
        if (entry->references) --entry->references;
        else (void)resources.ResourceName(entry->resourceId); //native diagnostic
    }
    void Release(resources::ResourceHandle handle) override { Drop(FindHandle(handle)); }
    void ReleaseId(std::int32_t id) override { Drop(FindId(id)); }
    void FreeUnused() override { //0054bf88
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
    void ReadResourceData(std::int32_t id, resources::ResourcePackInput& input) override {
        if (FindData(id)) return;
        auto* header = static_cast<NativeCarDataDefinition*>(objects.methods->allocate(&objects, sizeof(NativeCarDataDefinition)));
        if (!header) throw std::bad_alloc();
        *header = {&definitionMethods, id, 0, nullptr};
        std::unique_ptr<DefinitionOwner> source;
        try { source = std::make_unique<DefinitionOwner>(header); }
        catch (...) { header->methods->destroy(header, 1); throw; }
        //0054c244 invokes the class data read before consuming its footer.
        if (!header->methods->read(header, &input))
            throw resources::ResourceError(std::string(identity.name) + " resource decoder failed");
        std::uint32_t footer; input.Read(&footer, sizeof footer);
        if (footer != identity.id)
            throw resources::ResourceError(std::string("Invalid ") + identity.name + " resource " +
                resources.ResourceName(id) + " class footer");
        data.push_back(std::move(source));
    }
    void CreateResource(std::int32_t id, std::int32_t canonical,
        const std::int32_t* references, std::int32_t referenceCount) override {
        if (FindId(id)) return;
        auto* source = FindData(canonical);
        if (!source) { (void)resources.ResourceName(canonical); return; }
        auto* native = static_cast<NativeCarDataResource*>(objects.methods->allocate(&objects, sizeof(NativeCarDataResource)));
        if (!native) throw std::bad_alloc();
        *native = {&resourceMethods, id, canonical, source, 0};
        std::unique_ptr<InstanceOwner> instance;
        try { instance = std::make_unique<InstanceOwner>(native); }
        catch (...) { native->methods->destroy(native, 1); throw; }
        //The real native RET08 initializer accepts and ignores this array.
        native->methods->initialize(native, references, referenceCount);
        instances.push_back(std::move(instance));
        ++source->instances; //canonical lifetime is independent of acquisition refs
    }
    void Shutdown() noexcept { instances.clear(); data.clear(); }
};
}

struct GameProcessCarDataResources::State {
    std::array<std::unique_ptr<DataFactory>, 4> factories;
    State(GameProcessFoundation& foundation, resources::GameResources& resources) {
        //Validate the actual BLK/profile owner before publishing any factory.
        (void)foundation.Bridge().RequiredManager2Allocator();
        auto* objects = foundation.Bridge().TemporaryAllocator();
        if (!objects) throw std::logic_error("Car data native object allocator is not active");
        for (std::size_t i = 0; i < identities.size(); ++i)
            factories[i] = std::make_unique<DataFactory>(resources, *objects, identities[i]);
    }
};
GameProcessCarDataResources::GameProcessCarDataResources(GameProcessFoundation& foundation,
    resources::GameResources& resources) : state_(std::make_unique<State>(foundation, resources)) {}
GameProcessCarDataResources::~GameProcessCarDataResources() { Shutdown(); }
void GameProcessCarDataResources::Register() {
    for (const auto& factory : state_->factories) factory->resources.RegisterFactory(factory.get());
}
resources::GameResourceFactory& GameProcessCarDataResources::Factory(std::uint32_t id) {
    for (const auto& factory : state_->factories) if (factory->identity.id == id) return *factory;
    throw resources::ResourceError("Class is not one of the four native Car data families");
}
const NativeCarDataResource& GameProcessCarDataResources::View(resources::ResourceHandle handle) const {
    for (const auto& factory : state_->factories) if (const auto* result = factory->FindHandle(handle)) return *result;
    throw resources::ResourceError("Car data handle is not owned by these factories");
}
void GameProcessCarDataResources::FreeUnused() { for (const auto& factory : state_->factories) factory->FreeUnused(); }
void GameProcessCarDataResources::Shutdown() noexcept {
    if (state_) for (const auto& factory : state_->factories) factory->Shutdown();
}
}
