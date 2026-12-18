#include "GameProcessSceneMaterialCache.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderMaterials.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessActorEngine.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace sh = dagor_native::shaders;
namespace {
GameProcessSceneMaterialCache* activeCache = nullptr;

struct TemporaryDescription {
    sh::MaterialLoadRuntime& runtime;
    sh::MaterialDescription value{};
    ~TemporaryDescription() { sh::DestroyMaterialDescription(runtime, value); }
};
struct UncachedMaterial {
    NativeGameShaderMaterial* value;
    ~UncachedMaterial() {
        //The genuine00650ef4 new object starts at refs0. Calling Release on
        //refs0 would invoke the original fatal diagnostic. The failed owning
        //new-expression instead uses its real deleting destructor directly.
        if(value)value->reference.methods->destroy(&value->reference, 1);
    }
};

std::int32_t appendGroupStorage(NativeSceneMaterialCacheTable& table) {
    const auto at=table.count;
    if(at<0 || at==std::numeric_limits<std::int32_t>::max())
        throw std::overflow_error("Native scene material group count exceeds its Tab range");
    const auto required=at+1;
    if(required<=table.capacity) {
        table.count=required;
        return at;
    }
    const std::int64_t requested=std::max<std::int64_t>(required,
        static_cast<std::int64_t>(table.capacity)+16);
    if(requested>std::numeric_limits<std::int32_t>::max()/sizeof(NativeSceneMaterialCacheGroup))
        throw std::overflow_error("Native scene material group storage exceeds its byte range");
    auto* allocator=table.allocator;
    auto* previous=table.entries;
    const bool fits=allocator->methods->hasCapacity(allocator,previous,
        static_cast<std::uint32_t>(requested*sizeof(NativeSceneMaterialCacheGroup)));
    const auto bytes=allocator->methods->blockSize(allocator,previous);
    if(fits) {
        //0067542b..65 literally stores AL(1) as a pointer in a dead native
        //allocator branch. Host correctness requires retaining the allocation;
        //this is a bounded guard, not a claim that the original wrote previous.
        if(!previous || bytes/sizeof(NativeSceneMaterialCacheGroup)<static_cast<std::uint32_t>(required))
            throw std::logic_error("Native scene material allocator reported inconsistent capacity");
        table.entries=previous;
        table.capacity=bytes/sizeof(NativeSceneMaterialCacheGroup);
        table.count=required;
        return at;
    }
    //The actual00796d70 fallback keeps the old array on allocation failure,
    //copies owned POD rows without duplicating their material references, and
    //grows in16-row quanta using the outer captured Manager2 allocator.
    const auto inserted=lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
        &table.capacity,&table.count,allocator,at,1,sizeof(NativeSceneMaterialCacheGroup),nullptr,16);
    if(inserted<0)throw std::bad_alloc();
    return inserted;
}
}

struct GameProcessSceneMaterialCache::State {
    struct ExitTicket { State* owner; };
    GameProcessSceneMaterialCache& host;
    GameProcessFoundation& foundation;
    GameProcessShaderMaterials& materials;
    GameProcessShaderLibrary& library;
    GameProcessActorEngine& actors;
    NativeSceneMaterialCacheTable groups{}; //009351f0/f4/f8/fc
    bool initialized=false, retired=false;
    ExitTicket* ticket=nullptr; //owned by the process exit queue

    State(GameProcessSceneMaterialCache& owner,GameProcessFoundation& memory,
        GameProcessShaderMaterials& shaderMaterials,GameProcessShaderLibrary& shaderLibrary,
        GameProcessActorEngine& actorOwner)
        :host(owner),foundation(memory),materials(shaderMaterials),library(shaderLibrary),actors(actorOwner) {}
    ~State() {
        Destroy();
        //The original atexit queue cannot unregister an entry. A destroyed
        //wrapper invalidates its bounded ticket before its State is freed.
        if(ticket)ticket->owner=nullptr;
    }
    static void Exit(void* context) { //006759fc, before borrowed native owners die
        std::unique_ptr<ExitTicket> entry(static_cast<ExitTicket*>(context));
        if(entry->owner) {
            auto& owner=*entry->owner;
            owner.ticket=nullptr;
            owner.Destroy();
        }
    }
    void Initialize() {
        if(retired)throw std::logic_error("Native scene material cache has been retired");
        if(initialized)return;
        //006759d0 is007a7e38, not007a7e44: the outer CRT Tab captures Manager2.
        groups.initialize(foundation.Bridge().RequiredManager2Allocator());
        auto entry=std::make_unique<ExitTicket>();
        entry->owner=this;
        const auto exits=foundation.Exits();
        exits.add(exits.context,&State::Exit,entry.get());
        ticket=entry.release();
        initialized=true;
    }
    void RequireActive() const {
        if(!initialized || retired || activeCache!=&host)
            throw std::logic_error("Native scene material cache is unavailable before activation or after shutdown");
    }
    void RequireServices() const {
        if(&GameFoundationBridge::Required()!=&foundation.Bridge() ||
           &GameActorEngineServices::Required()!=&actors.Services() ||
           &GameShaderMaterialServices::Required()!=&materials.Materials() ||
           &GameMaterialDescriptionServices::Required()!=&materials.Descriptions() ||
           &materials.Materials().foundation!=&foundation.Bridge() ||
           &materials.Descriptions().classes!=&library.Classes())
            throw std::logic_error("Native scene material cache requires its canonical material, Actor and shader owners");
    }
    std::int32_t Find(std::uint32_t tag,bool create) {
        for(std::int32_t index=0;index<groups.count;++index)
            if(groups.entries[index].tag==tag)return index;
        if(!create)return -1;
        //0067548f reads the current009b6a30, without a lazy getter. Capture
        //that existing native cell; it can differ from the outer allocator.
        auto* allocator=lrc_score_host::scoreAllocator;
        if(!allocator)throw std::logic_error("Current Score allocator is missing for a native scene material group");
        const auto index=appendGroupStorage(groups);
        auto& group=groups.entries[index];
        group.materials.initialize(allocator);
        group.tag=0xffffffffu;
        group.tag=tag;
        return index;
    }
    NativeGameShaderMaterial* Load(sh::MaterialInput& input,
        sh::MaterialTextureResolver& resolver,std::uint32_t tag) {
        RequireActive();RequireServices();
        if(!library.Loaded())
            throw std::logic_error("Native cached material loading requires the genuine shader-class library");
        TemporaryDescription description{library.MaterialReader()};
        if(!sh::LoadMaterialDescription(description.runtime,description.value,input,resolver))
            return nullptr; //original reader failure creates no group
        const auto groupIndex=Find(tag,true); //Find may reallocate the outer array
        auto& group=groups.entries[groupIndex];
        for(std::int32_t index=group.materials.count-1;index>=0;--index) {
            auto* candidate=group.materials.entries[index];
            if(!candidate)throw std::logic_error("Native scene material cache contains a null owned material");
            if(sh::EqualMaterialDescriptions(candidate->description,description.value))
                return candidate; //backward lookup, no extra caller reference
        }
        UncachedMaterial material{materials.Construct(description.value)};
        const auto index=group.materials.append(material.value); //original8-pointer rounding
        if(index<0)throw std::bad_alloc();
        AddGameShaderMaterialReference(group.materials.entries[index]); //cache's one Ptr reference
        auto* result=material.value;
        material.value=nullptr;
        return result;
    }
    void Collect(std::uint32_t tag,bool removeEmpty) {
        RequireActive();RequireServices();
        const auto index=Find(tag,false);
        if(index<0)return;
        auto& group=groups.entries[index];
        for(std::int32_t at=group.materials.count-1;at>=0;--at) {
            auto*& slot=group.materials.entries[at];
            if(!slot)throw std::logic_error("Native scene material cache contains a null owned material");
            if(slot->reference.references<=1) {
                auto* material=slot;
                slot=nullptr; //006756a8: clear Ptr before its actual release
                ReleaseGameShaderMaterial(material);
                group.materials.erase(at); //memmove only; no new Ptr references
            }
        }
        if(removeEmpty && group.materials.count==0) {
            group.materials.release(); //its own captured Score allocator
            groups.erase(index); //20-byte POD rows; no capacity shrink
        }
    }
    void Clear() {
        if(!initialized || retired)return;
        //00675888 releases one cache reference unconditionally, preserving
        //materials held by callers. The forward order matches its Ptr dtor.
        for(std::int32_t index=0;index<groups.count;++index) {
            auto& group=groups.entries[index];
            for(std::int32_t at=0;at<group.materials.count;++at) {
                auto* material=group.materials.entries[at];
                group.materials.entries[at]=nullptr;
                if(material)ReleaseGameShaderMaterial(material);
            }
            group.materials.release();
        }
        groups.release(); //zero f0/f4/f8, preserve captured fc
    }
    void Destroy() {
        if(retired)return;
        Clear();
        //006759fc has the same owned release sequence, but leaves dead native
        //headers untouched. This host clears them and retires explicitly so
        //Shutdown/queued exit/destructor cannot release the same arrays twice.
        retired=true;
        if(activeCache==&host)activeCache=nullptr;
    }
};

GameProcessSceneMaterialCache::GameProcessSceneMaterialCache(GameProcessFoundation& foundation,
    GameProcessShaderMaterials& materials,GameProcessShaderLibrary& library,GameProcessActorEngine& actors)
    :state_(std::make_unique<State>(*this,foundation,materials,library,actors)) {}
GameProcessSceneMaterialCache::~GameProcessSceneMaterialCache()=default;
void GameProcessSceneMaterialCache::Activate() {
    if(activeCache && activeCache!=this)
        throw std::logic_error("Another canonical RSCN material cache is already active");
    state_->Initialize();activeCache=this;
}
void GameProcessSceneMaterialCache::Shutdown() { state_->Destroy(); }
bool GameProcessSceneMaterialCache::Initialized() const noexcept {
    return state_->initialized && !state_->retired;
}
GameProcessSceneMaterialCache& GameProcessSceneMaterialCache::Required() {
    if(!activeCache)throw std::logic_error("Native RSCN material cache is not active");
    activeCache->state_->RequireActive();return *activeCache;
}
NativeGameShaderMaterial* GameProcessSceneMaterialCache::LoadUncached(
    sh::MaterialInput& input, sh::MaterialTextureResolver& resolver) {
    auto& owner = *state_;
    owner.RequireActive();
    owner.RequireServices();
    if (!owner.library.Loaded()) throw std::logic_error("Model material requires a loaded shader library");
    TemporaryDescription description{owner.library.MaterialReader()};
    if (!sh::LoadMaterialDescription(description.runtime, description.value, input, resolver)) return nullptr;
    return owner.materials.Construct(description.value);
}
NativeGameShaderMaterial* GameProcessSceneMaterialCache::Load(sh::MaterialInput& input,
    sh::MaterialTextureResolver& resolver,std::uint32_t tag) { return state_->Load(input,resolver,tag); }
std::int32_t GameProcessSceneMaterialCache::FindGroup(std::uint32_t tag,bool create) {
    state_->RequireActive();return state_->Find(tag,create);
}
void GameProcessSceneMaterialCache::Collect(std::uint32_t tag,bool removeEmpty) { state_->Collect(tag,removeEmpty); }
void GameProcessSceneMaterialCache::Clear() { state_->Clear(); }
const NativeSceneMaterialCacheTable& GameProcessSceneMaterialCache::Storage() const {
    state_->RequireActive();return state_->groups;
}
NativeGameShaderMaterial* __fastcall LoadGameCachedSceneMaterial(sh::MaterialInput* input,
    sh::MaterialTextureResolver* resolver,std::uint32_t tag) {
    if(!input || !resolver)throw std::invalid_argument("Cached native material requires typed input and texture resolution");
    return GameProcessSceneMaterialCache::Required().Load(*input,*resolver,tag);
}
std::int32_t __fastcall FindGameSceneMaterialGroup(std::uint32_t tag,std::uint8_t create) {
    return GameProcessSceneMaterialCache::Required().FindGroup(tag,create!=0);
}
void __fastcall CollectGameSceneMaterials(std::uint32_t tag,std::uint8_t removeEmpty) {
    GameProcessSceneMaterialCache::Required().Collect(tag,removeEmpty!=0);
}
void __cdecl ClearGameSceneMaterials() { GameProcessSceneMaterialCache::Required().Clear(); }
}
