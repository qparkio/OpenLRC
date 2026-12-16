#pragma once

#include "GameProcessCarModelScene.h"
#include "GameNativeVertexData.h"
#include "GameShaderMeshBridge.h"
#include "recovery/foundation_zlib.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessShaderLibrary;
class GameProcessShaderMaterials;

// Serialized city object from00896628. Its name, sphere, box, shadow data and
// mesh input are owning DATA, not overlays of actor nodes or ShaderScene0xdc.
struct CitySceneObjectData {
    std::string name;
    std::array<float,3> center;
    float radius;
    std::array<float,6> bounds;
    float shadowRadius;
    std::uint8_t lod, flags;
    std::uint32_t shadowFlag;
    std::vector<std::array<float,3>> shadowVertices;
    std::vector<std::array<std::uint32_t,3>> shadowTriangles;
    CarModelMeshData mesh; //same genuine0064B2F4 input, not a model scene
};
struct CitySceneLightmapData {
    std::uint32_t relativeOffset; //relative to the original offset-table start
    std::uint32_t decodedBytes, compressedBytes;
    std::vector<std::uint8_t> compressed, dds; //00660468 DDS DATA, no GPU texture
};
struct CityShaderSceneData {
    std::uint32_t inputVersion, version, lightmapFormat, reservedWord;
    bool legacyLayout; //version<0x20051221 (water, version 0): no lightmap-count word, raw vertex sources, no lightmaps
    std::vector<std::uint32_t> textureIndices; //indices into DBLD's sTXP table
    std::vector<CarModelMaterialData> materials; //exact006514A4 bytes
    std::vector<CarModelVertexData> vertices; //exact inflated00647B9C bytes
    std::vector<CitySceneObjectData> objects;
    std::vector<CitySceneLightmapData> lightmaps;
    //0066A8A4/0066A9B0 must own these before a ShaderScene can be published.
    //Preserving its exact bytes is not successful shadow initialization.
    std::vector<std::uint8_t> shadowSerialized, trailer;
    std::uint32_t vertexCompressedOffset, vertexCompressedBytes;
    std::uint32_t objectTailOffset;
    std::int32_t beginPosition, endPosition;
    void Validate() const;
    std::size_t MeshRows() const noexcept;
    std::uint64_t FaceCount() const noexcept;
};

//Actual binary scene format used by DBLD0SCN/SCNH, not0065D060's filename
//scn1 loader. This finite stage admits the shipped20051221 DDS/HDR branches.
//Unsupported versions/formats throw. All bytes remain inside the supplied
//payload. The same workspace must be borrowed by sequential city readers.
CityShaderSceneData ReadNativeCityShaderSceneData(resources::ResourcePackInput&,
    std::int32_t payloadBytes,foundation::ZlibWorkspace&);

//Single DATA owner. It reuses the existing real shader-library/material,
//native vertex and mesh services. Native prepared objects retain their real
//DObject refs and allocators. It creates no ShaderScene, GPU mesh, resource
//handle, streaming worker or World, and does not claim RSCN global-cache reuse.
class GameProcessCitySceneData final {
public:
    GameProcessCitySceneData(GameProcessFoundation&,GameProcessShaderLibrary&,
        GameProcessShaderMaterials&,GameNativeVertexDataServices&,GameShaderMeshServices&);
    ~GameProcessCitySceneData();
    GameProcessCitySceneData(const GameProcessCitySceneData&)=delete;
    GameProcessCitySceneData& operator=(const GameProcessCitySceneData&)=delete;

    //The resolver maps a DBLD sTXP index to its genuine managed texture ID.
    //This owner first maps each material's LOCAL serialized index through the
    //payload's textureIndices, as00896628 does before006514A4.
    //The complete prepared DATA replaces old data only after every input has
    //been constructed. It must be cleared before its borrowed owners/exits.
    void Prepare(resources::ResourcePackInput&,std::int32_t payloadBytes,
        dagor_native::shaders::MaterialTextureResolver&);
    void Clear();
    bool Prepared() const noexcept;
    const CityShaderSceneData& Data() const;
    //Borrowed true native objects. Mesh input rows retain material/source refs;
    //they remain DATA until the genuine city GPU/lightmap/shadow/render stages.
    NativeGameShaderMaterial& Material(std::size_t) const;
    NativeGameGlobalVertexDataSource& VertexSource(std::size_t) const;
    NativeGameShaderMeshData& MeshInput(std::size_t objectIndex) const;
    foundation::ZlibWorkspace& Workspace() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
