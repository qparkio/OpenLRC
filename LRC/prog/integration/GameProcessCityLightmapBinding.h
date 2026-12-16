#pragma once
#include <cstdint>
#include <memory>

namespace dagor_native::shaders {
struct MaterialElementCode;
struct ShaderTextureResolver;
}

namespace lrc::game {
class GameProcessShaderMaterials;
class GameProcessCitySceneLoader;
class GameProcessCitySceneConstruction;
struct NativeGameShaderElement;

// The original GET_TEXTURE special branch reads a signed WORD from the
// genuine element's static bytes at MaterialElementCode+64. This inspection
// neither assigns that offset nor converts a managed texture ID into a token.
struct NativeCityLightmapTokenInfo {
    const dagor_native::shaders::MaterialElementCode* code = nullptr;
    std::int32_t byteOffset = -1;
    std::int32_t codeStaticByteCount = 0;
    std::int32_t staticByteCount = 0;
    std::int32_t token = -1;
    bool present = false;
};
NativeCityLightmapTokenInfo InspectNativeCityLightmapToken(
    const NativeGameShaderElement&);

// A temporary host binding of the EXISTING script.textureResolver (00934fc4).
// The published native prefix implements its COMPLETE ONE-slot RET4 interface
// and borrows the actual scene+14 raw lightmaps. No texture/COM/managed refs,
// shader globals, special offsets or complete ShaderScene are fabricated.
class ScopedNativeCityLightmaps final {
public:
    ScopedNativeCityLightmaps(GameProcessShaderMaterials&, GameProcessCitySceneLoader&);
    // This genuine constructor's empty lightmap range also permits a finite
    // CPU ABI check; its original bit1/decal policy is never modified here.
    ScopedNativeCityLightmaps(GameProcessShaderMaterials&, GameProcessCitySceneConstruction&);
    ~ScopedNativeCityLightmaps();
    ScopedNativeCityLightmaps(const ScopedNativeCityLightmaps&) = delete;
    ScopedNativeCityLightmaps& operator=(const ScopedNativeCityLightmaps&) = delete;
    ScopedNativeCityLightmaps(ScopedNativeCityLightmaps&&) = delete;
    ScopedNativeCityLightmaps& operator=(ScopedNativeCityLightmaps&&) = delete;

    bool Bound() const noexcept;
    // Validate the current resolver, canonical material owner and borrowed
    // scene identity BEFORE invoking original0065d044 or a shader script.
    void ValidateBound() const;
    void ValidateCandidate(const GameProcessCitySceneLoader&) const;
    void ValidateCandidate(const GameProcessCitySceneConstruction&) const;
    dagor_native::shaders::ShaderTextureResolver& NativeResolver() const;

    // Normal nested scopes restore the exact previous resolver. External
    // replacement is preserved: false means this scope was not current.
    // Detached buried scopes are skipped during later nested restoration,
    // so their native prefix cannot become a dangling restored pointer.
    bool Restore() noexcept;

    // Native queued cache row+60 borrows this resolver prefix. Keep the lease
    // alive through actual Flush/End (or genuine queued cancellation), including
    // failure cleanup, BEFORE Restore/destruction. Submission alone is not a
    // completed draw. All borrowed owners must outlive every scope. Do NOT clear, reload,
    // attach/detach, or destroy a source during its binding. Cleared/replaced
    // identities are rejected before lookup; the frozen source API has no
    // generation counter, so clear/reload address reuse is not a valid borrow.
    // Use on the sole shader/render thread and end scopes before owner cleanup.
private:
    struct State;
    std::shared_ptr<State> state_;
};
}
