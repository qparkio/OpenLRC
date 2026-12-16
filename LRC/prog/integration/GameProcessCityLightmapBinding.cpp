#include "GameProcessCityLightmapBinding.h"
#include "GameProcessShaderMaterials.h"
#include "GameProcessCitySceneLoader.h"
#include "GameProcessCitySceneConstruction.h"
#include "include/native_shader_script.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace sh = dagor_native::shaders;
namespace dx = dagor_native::dx9;
namespace {
// Explicit views of the SAME original DX9 native prefix. Neither has a C++
// virtual table, and no substitute methods or wrapper texture are returned.
sh::ShaderScriptTexture* ScriptTextureView(dx::TextureResourceRecord* raw) noexcept {
    static_assert(offsetof(dx::TextureResourceRecord, methods) == 0);
    static_assert(offsetof(sh::ShaderScriptTexture, methods) == 0);
    static_assert(offsetof(dx::TextureResourceMethods, ResourceType) == 8);
    static_assert(offsetof(sh::ShaderScriptTextureMethods, Kind) == 8);
    static_assert(offsetof(sh::ShaderScriptTextureMethods, GetInformation) == 0x6c);
    return reinterpret_cast<sh::ShaderScriptTexture*>(raw);
}

struct SceneIdentity {
    const NativeCityShaderSceneMemberData* scene;
    const void* objects;
    const void* lightmaps;
    std::int32_t objectCount, lightmapCount;
    const void* methods;
    explicit SceneIdentity(const NativeCityShaderSceneMemberData& value) noexcept
        : scene(&value), objects(value.objects.entries), lightmaps(value.lightmaps.entries),
          objectCount(value.objects.count), lightmapCount(value.lightmaps.count),
          methods(value.unavailableMethods) {}
    void Validate(const NativeCityShaderSceneMemberData& current) const {
        if (&current != scene || current.objects.entries != objects ||
            current.lightmaps.entries != lightmaps || current.objects.count != objectCount ||
            current.lightmaps.count != lightmapCount || current.unavailableMethods != methods)
            throw std::logic_error("Native city lightmap binding's borrowed scene was replaced or changed");
    }
};
}

NativeCityLightmapTokenInfo InspectNativeCityLightmapToken(const NativeGameShaderElement& element) {
    static_assert(offsetof(sh::MaterialElementCode, flagsByteOffset) == 0x64);
    static_assert(offsetof(NativeGameShaderElement, code) == 0x0c);
    static_assert(offsetof(NativeGameShaderElement, staticValues) == 0x10);
    if (!element.code)
        throw std::logic_error("Inspect a genuine native shader element with its live material code");
    NativeCityLightmapTokenInfo result;
    result.code = element.code;
    result.byteOffset = element.code->flagsByteOffset;
    result.codeStaticByteCount = element.code->staticByteCount;
    result.staticByteCount = element.staticValues.count;
    if (result.codeStaticByteCount < 0 || result.staticByteCount < 0)
        throw std::logic_error("Native shader lightmap token has invalid static byte counts");
    if (result.byteOffset < 0) return result; // original class has no special texture slot
    if (!element.staticValues.entries || result.byteOffset > result.codeStaticByteCount - 2 ||
        result.byteOffset > result.staticByteCount - 2)
        throw std::out_of_range("Native shader lightmap WORD lies outside its genuine static values");
    std::int16_t token;
    std::memcpy(&token, element.staticValues.entries + result.byteOffset, sizeof(token));
    result.token = token; // original signed WORD, not an unsigned or managed ID
    result.present = true;
    return result;
}

struct ScopedNativeCityLightmaps::State : std::enable_shared_from_this<State> {
    struct ResolverPrefix {
        sh::ShaderTextureResolver native;
        State* owner;
    };
    static_assert(sizeof(ResolverPrefix) == 8);
    static_assert(offsetof(ResolverPrefix, native) == 0);
    static_assert(sizeof(sh::ShaderTextureResolverMethods) == 4);
    static_assert(sizeof(sh::ShaderTextureResolver) == 4);

    GameProcessShaderMaterials& materials;
    sh::ShaderScriptRuntime& script;
    GameProcessCitySceneLoader* loader;
    GameProcessCitySceneConstruction* construction;
    SceneIdentity identity;
    const NativeCitySceneLoadCallbackMemberData* loadCallback = nullptr;
    bool constructionViews = false;
    ResolverPrefix prefix;
    //0064CEBA captures this borrowed native prefix in queued row+60. The
    //enclosing lease must survive actual Flush/End/cancellation; this scope
    //does not silently draw or discard another owner's queued geometry.
    sh::ShaderTextureResolver* previous = nullptr;
    std::shared_ptr<State> predecessor;
    bool published = false;

    static const sh::ShaderTextureResolverMethods& Methods() noexcept {
        static const sh::ShaderTextureResolverMethods methods {
            reinterpret_cast<decltype(sh::ShaderTextureResolverMethods::Resolve)>(&Resolve)
        };
        return methods;
    }
    static const NativeCityShaderSceneMemberData& Scene(GameProcessCitySceneLoader& source) {
        if (!source.MembersPrepared() || !source.LightmapsLoaded())
            throw std::logic_error("Load the genuine city scene's embedded lightmaps before binding its shader resolver");
        return source.Members();
    }
    static const NativeCityShaderSceneMemberData& Scene(GameProcessCitySceneConstruction& source) {
        if (!source.ColdConstructed())
            throw std::logic_error("Construct the genuine native cold scene before borrowing its lightmap interface");
        source.ValidateBorrowedLifetimes();
        return source.ColdScene();
    }
    State(GameProcessShaderMaterials& owner, GameProcessCitySceneLoader& source)
        : materials(owner), script(owner.Materials().script), loader(&source), construction(nullptr),
          identity(Scene(source)), loadCallback(&source.LoadCallbackMembers()),
          prefix{{&Methods()}, this} {}
    State(GameProcessShaderMaterials& owner, GameProcessCitySceneConstruction& source)
        : materials(owner), script(owner.Materials().script), loader(nullptr), construction(&source),
          identity(Scene(source)), constructionViews(source.MemberViewsAttached()),
          prefix{{&Methods()}, this} {}

    void RequireMaterialOwner() const {
        if (&GameShaderMaterialServices::Required() != &materials.Materials() ||
            &materials.Materials().script != &script)
            throw std::logic_error("Native city lightmaps require the active sole material shader-script owner");
    }
    const NativeCityShaderSceneMemberData& ValidateSource() const {
        const auto& scene = loader ? Scene(*loader) : Scene(*construction);
        identity.Validate(scene);
        if (loader && &loader->LoadCallbackMembers() != loadCallback)
            throw std::logic_error("Native city lightmap binding's LoadCB owner was replaced");
        if (construction && construction->MemberViewsAttached() != constructionViews)
            throw std::logic_error("Native cold scene lightmap views were attached or detached during their borrow");
        return scene;
    }
    void Validate() const {
        RequireMaterialOwner();
        if (!published || script.textureResolver != &prefix.native)
            throw std::logic_error("Native city lightmap binding is no longer the current shader resolver");
        ValidateSource();
    }
    void Publish() {
        RequireMaterialOwner(); ValidateSource();
        previous = script.textureResolver;
        if (previous && previous->methods == &Methods()) {
            auto* previousPrefix = reinterpret_cast<ResolverPrefix*>(previous);
            auto* state = previousPrefix->owner;
            state->Validate();
            if (&state->script != &script)
                throw std::logic_error("Native city lightmap predecessor belongs to another shader-script runtime");
            predecessor = state->shared_from_this();
        }
        script.textureResolver = &prefix.native;
        published = true;
    }
    bool Restore() noexcept {
        const bool current = published && script.textureResolver == &prefix.native;
        published = false;
        if (!current) return false; // preserve an external replacement
        auto* restored = previous;
        // Keep predecessor storage alive, even if a caller destroys an outer
        // scope before an inner one. Do not restore an already detached lease.
        for (auto* state = predecessor.get(); state && !state->published;
             state = state->predecessor.get())
            restored = state->previous;
        script.textureResolver = restored;
        return true;
    }
    static sh::ShaderScriptTexture* __fastcall Resolve(
        sh::ShaderTextureResolver* resolver, void*, std::int32_t index) {
        if (!resolver || resolver->methods != &Methods())
            throw std::logic_error("Native city lightmap resolver has no genuine ONE-slot adapter prefix");
        auto* state = reinterpret_cast<ResolverPrefix*>(resolver)->owner;
        state->Validate(); // reject stale owner/replacement BEFORE the raw lookup
        const auto& scene = state->ValidateSource();
        return ScriptTextureView(GetNativeCitySceneLightmap(&scene, nullptr, index));
    }
};

ScopedNativeCityLightmaps::ScopedNativeCityLightmaps(GameProcessShaderMaterials& owner,
    GameProcessCitySceneLoader& source) : state_(std::make_shared<State>(owner, source)) {
    state_->Publish();
}
ScopedNativeCityLightmaps::ScopedNativeCityLightmaps(GameProcessShaderMaterials& owner,
    GameProcessCitySceneConstruction& source) : state_(std::make_shared<State>(owner, source)) {
    state_->Publish();
}
ScopedNativeCityLightmaps::~ScopedNativeCityLightmaps() { Restore(); }
bool ScopedNativeCityLightmaps::Bound() const noexcept {
    return state_->published && state_->script.textureResolver == &state_->prefix.native;
}
void ScopedNativeCityLightmaps::ValidateBound() const { state_->Validate(); }
void ScopedNativeCityLightmaps::ValidateCandidate(const GameProcessCitySceneLoader& source) const {
    if (state_->loader != &source)
        throw std::logic_error("Native lightmap binding does not belong to this city scene loader");
    state_->Validate();
}
void ScopedNativeCityLightmaps::ValidateCandidate(const GameProcessCitySceneConstruction& source) const {
    if (state_->construction != &source)
        throw std::logic_error("Native lightmap binding does not belong to this cold scene constructor");
    state_->Validate();
}
sh::ShaderTextureResolver& ScopedNativeCityLightmaps::NativeResolver() const {
    state_->Validate(); return state_->prefix.native;
}
bool ScopedNativeCityLightmaps::Restore() noexcept { return state_->Restore(); }
}
