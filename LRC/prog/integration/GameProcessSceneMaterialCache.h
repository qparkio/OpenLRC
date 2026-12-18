#pragma once

#include "GameShaderMaterialBridge.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessShaderMaterials;
class GameProcessShaderLibrary;
class GameProcessActorEngine;

// Actual RSCN material-cache row. The inner Ptr Tab captures the current
// Score allocator; the outer row Tab009351f0..fc captures Manager2 at CRT.
struct NativeSceneMaterialCacheGroup {
    ScoreNativeTable<NativeGameShaderMaterial*> materials; //+00..0f, owned refs
    std::uint32_t tag; //+10, assigned after the native -1 default
};
using NativeSceneMaterialCacheTable = ScoreNativeTable<NativeSceneMaterialCacheGroup>;
static_assert(sizeof(NativeSceneMaterialCacheGroup) == 0x14);
static_assert(offsetof(NativeSceneMaterialCacheGroup, tag) == 0x10);
static_assert(sizeof(NativeSceneMaterialCacheTable) == 0x10);

// Sole process owner of006750b8/00675600/00675888. It borrows the real
// native0xc4 ShaderMaterial/Actor owners and the loaded shader-class reader.
// It does not own GlobalVertexData, shader elements, GPU state or a scene.
class GameProcessSceneMaterialCache final {
public:
    GameProcessSceneMaterialCache(GameProcessFoundation&, GameProcessShaderMaterials&,
        GameProcessShaderLibrary&, GameProcessActorEngine&);
    ~GameProcessSceneMaterialCache();
    GameProcessSceneMaterialCache(const GameProcessSceneMaterialCache&) = delete;
    GameProcessSceneMaterialCache& operator=(const GameProcessSceneMaterialCache&) = delete;

    //006759bc: cold storage/captured allocator/exit registration only.
    //Activate after Foundation memory, before any scene material is loaded.
    void Activate();
    void Shutdown(); //Clear, retire this host owner; external material refs survive
    bool Initialized() const noexcept;
    static GameProcessSceneMaterialCache& Required();

    // 0065136C creates a distinct mutable material for a dynamic model.
    // The returned object starts at zero references. The model loader retains it.
    NativeGameShaderMaterial* LoadUncached(dagor_native::shaders::MaterialInput&,
        dagor_native::shaders::MaterialTextureResolver&);

    //006750b8: the typed input and resolver explicitly adapt IGenLoad/custom
    //resolution; their C++ vtables are never cast to the old native tables.
    //A successful return is BORROWED with one cache reference. Retain with
    //AddGameShaderMaterialReference before keeping it across Collect/Clear.
    NativeGameShaderMaterial* Load(dagor_native::shaders::MaterialInput&,
        dagor_native::shaders::MaterialTextureResolver&, std::uint32_t groupTag);

    std::int32_t FindGroup(std::uint32_t groupTag, bool create); //0067537c
    void Collect(std::uint32_t groupTag, bool removeEmpty); //00675600
    void Clear(); //00675888; keeps captured allocator and permits subsequent Load

    //Borrowed canonical storage. Outer growth/removal invalidates row pointers;
    //only this owner mutates the arrays or their cache-held material references.
    const NativeSceneMaterialCacheTable& Storage() const;

private:
    struct State;
    std::unique_ptr<State> state_;
};

//Original argument placement. These endpoints consume the explicit typed
//stream adapters above, not an unadapted native IGenLoad pointer.
NativeGameShaderMaterial* __fastcall LoadGameCachedSceneMaterial(
    dagor_native::shaders::MaterialInput*, dagor_native::shaders::MaterialTextureResolver*,
    std::uint32_t groupTag); //ECX/EDX, RET04
std::int32_t __fastcall FindGameSceneMaterialGroup(std::uint32_t groupTag,
    std::uint8_t create); //ECX/DL, RET00
void __fastcall CollectGameSceneMaterials(std::uint32_t groupTag,
    std::uint8_t removeEmpty); //ECX/DL, RET00
void __cdecl ClearGameSceneMaterials(); //RET00
}
