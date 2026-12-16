#pragma once

#include "GameProcessCitySceneData.h"
#include "GameShaderSceneGeometry.h"
#include "include/native_dx9_texture_objects.h"
#include "recovery/resource_loading.h"
#include <memory>

namespace lrc::game {
struct NativeCityDbldBlock {
    std::uint32_t tag;
    std::int32_t payloadOffset,payloadBytes;
};
struct NativeCityDbldEnvelope {
    std::int32_t beginPosition,endPosition;
    std::uint32_t resourceReferences; //serialized header, not acquired resources
    std::vector<std::uint32_t> textureIndices; //actual sTXP -> DTBP pack indices
    std::vector<NativeCityDbldBlock> blocks; //including original0SCN/SCNH ranges
};
//Finite006bd3e0 DBLD1113 envelope metadata. Uses the original length+tag
//blocks; unknown blocks retain exact ranges. No streaming/resource provider is
//created. Entry bounds come from the EXISTING LevelPackDirectoryView. Success
//leaves the input at entry end; errors restore its starting cursor.
NativeCityDbldEnvelope ReadNativeCityDbldEnvelope(resources::ResourcePackInput&,
    std::int32_t entryBytes);

//00896628's actual0x4c SceneObject. This is native storage, not an Actor DObject.
struct NativeCitySceneObjectData {
    NativeGameShaderMesh* mesh; //+00
    std::array<float,3> center; //+04
    float radius, radiusSquared; //+10/+14
    std::array<float,6> bounds; //+18
    void* collisionShadowMesh; //+30,006ab8f0 not composed by this DATA stage
    float shadowRadius; //+34, serialized value retained until shadow policy
    std::uint8_t lod, flags, padding[2]; //+38/+39
    char* name; //+3c, captured score allocator
    NativeGameShaderMaterial* primaryMaterial; //+40, only original "efield" prefix
    NativeActorSceneRenderOwner* renderer; //+44,00660b3c not composed
    std::uint32_t renderFlags; //+48,008979b2..00897b05 after BuildMeshes
};

//The actual0xdc MEMBER DATA layout from0065c884. It deliberately has no
//ShaderScene vtable: the full ctor's REQUIRED decal00663f68 has not run.
//It cannot be cast/published as a complete NativeGameShaderScene or World.
struct NativeCityShaderSceneMemberData {
    const void* unavailableMethods; //+00,nullptr; not table009f4d0c
    ScoreNativeTable<NativeCitySceneObjectData> objects; //+04
    ScoreNativeTable<dagor_native::dx9::TextureResourceRecord*> lightmaps; //+14,RAW refs
    ScoreNativeTable<void*> decalObjects; //+24,untouched pending00663f68
    std::uint8_t byte34, padding35[3];
    NativeGameMaterialElementProgress* progress; //+38,borrowed original callback
    NativeGameSceneShadowRenderer* shadowRenderer; //+3c,pending0066a8a4
    ScoreNativeTable<NativeGameSceneShadowGroup*> shadowGroups; //+40,default allocator
    ScoreNativeTable<void*> shadowData50; //+50,score allocator; no invented rows
    ScoreNativeTable<NativeGameSceneShadowGeometryCache*> shadowGeometry; //+60
    std::uint8_t hasReflectionOrRefraction, padding71[3]; //+70
    NativeGameSceneShadowTree* shadowTree; //+74
    std::int32_t shadowTreeDepth; //+78
    NativeGameShaderMaterial* decalMaterial; //+7c,pending00663f68
    NativeGameShaderElement* decalElement; //+80,pending00663f68
    std::uint32_t decalWords84[2];
    std::int32_t decalIndices8C[2]; //original member prefix=-1
    std::uint32_t decalWords94[4];
    std::uint32_t unavailableDecalA4[2]; //not initialized by the original prefix
    ScoreNativeTable<std::int32_t> dataAC; //+ac,not produced by this stage
    ScoreNativeTable<std::int32_t> objectIndicesFlags05; //+bc,00897419..008974d3
    ScoreNativeTable<float> objectOpacity; //+cc,00897799..0089784e
};

class GameProcessShaderLibrary;
class GameProcessShaderMaterials;

//Finite LRC adapter for genuine scene member DATA, GPU meshes and embedded
//DDS. Reuses the sole material/vertex/mesh services and their SAME driver cell.
//This does not run full_ctor0065c884, RSCN cache, shadows or warmup00660b7c;
//no native feature flag is changed and no Complete/WorldReady API is provided.
class GameProcessCityShaderScene final {
public:
    GameProcessCityShaderScene(GameProcessFoundation&,GameProcessShaderLibrary&,
        GameProcessShaderMaterials&,GameProcessCitySceneData&,
        GameNativeVertexDataServices&,GameShaderMeshServices&,
        resources::ResourceLoadingRuntime&,NativeGameMaterialElementProgress* = nullptr);
    ~GameProcessCityShaderScene();
    GameProcessCityShaderScene(const GameProcessCityShaderScene&)=delete;
    GameProcessCityShaderScene& operator=(const GameProcessCityShaderScene&)=delete;

    //Retains actual native sources/materials/input rows, owns names/opacity/
    //bounds and a COPY of serialized lightmap+shadow DATA. The source CityDATA
    //may be cleared/reprepared afterward. Strong replacement on failure.
    void PrepareNativeGraphData();
    //Actual0064c4c4 +00647254 +native material/element refs. Uses a finite
    //per-graph source-index factory, not the still-missing GLOBAL RSCN cache.
    //Requires the live native device before mutation. All meshes are committed
    //together; partial GPU geometry unwinds using its captured owners.
    void BuildMeshes();
    //00660468 DDS/HDR20051221 leaf: driver+4c flags0x4f0,levels1,skip0,
    //PreLoad+0c and HDR SetFilter+28(2); RAW type0 pointers stored at+14.
    //No managed texture alias is synthesized. Strong replacement on failure.
    void LoadEmbeddedLightmaps();
    //Call before borrowed services, driver, shader library and native exits.
    void Clear();

    bool Prepared() const noexcept;
    bool MeshesBuilt() const noexcept;
    bool LightmapsLoaded() const noexcept;
    const NativeCityShaderSceneMemberData& Data() const;
    const NativeCitySceneObjectData& Object(std::size_t) const;
    NativeGameShaderMeshData& MeshInput(std::size_t) const;
    dagor_native::dx9::TextureResourceRecord* Lightmap(std::size_t) const;
    const std::vector<std::uint8_t>& ShadowSerialized() const;
    std::size_t RetainedVertexSources() const noexcept;
    std::size_t BuiltVertexData() const noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeCitySceneObjectData)==0x4c);
static_assert(offsetof(NativeCitySceneObjectData,radiusSquared)==0x14);
static_assert(offsetof(NativeCitySceneObjectData,name)==0x3c);
static_assert(offsetof(NativeCitySceneObjectData,primaryMaterial)==0x40);
static_assert(offsetof(NativeCitySceneObjectData,renderer)==0x44);
static_assert(offsetof(NativeCitySceneObjectData,renderFlags)==0x48);
static_assert(sizeof(NativeCitySceneObjectData)==sizeof(NativeGameShaderSceneObject));
static_assert(sizeof(NativeCityShaderSceneMemberData)==0xdc);
static_assert(offsetof(NativeCityShaderSceneMemberData,objects)==0x04);
static_assert(offsetof(NativeCityShaderSceneMemberData,lightmaps)==0x14);
static_assert(offsetof(NativeCityShaderSceneMemberData,progress)==0x38);
static_assert(offsetof(NativeCityShaderSceneMemberData,shadowGroups)==0x40);
static_assert(offsetof(NativeCityShaderSceneMemberData,hasReflectionOrRefraction)==0x70);
static_assert(offsetof(NativeCityShaderSceneMemberData,decalMaterial)==0x7c);
static_assert(offsetof(NativeCityShaderSceneMemberData,objectIndicesFlags05)==0xbc);
static_assert(offsetof(NativeCityShaderSceneMemberData,objectOpacity)==0xcc);
}
