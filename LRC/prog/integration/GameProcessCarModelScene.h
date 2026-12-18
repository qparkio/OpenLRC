#pragma once

#include "recovery/game_resources.h"
#include "Shaders/MaterialDescription.h"
#include "Shaders/ShaderMeshVertexData.h"
#include <array>
#include <memory>
#include <string>
#include <vector>

namespace lrc::game {

inline std::vector<std::size_t> SelectCarModelLods(std::size_t count, std::uint32_t flags) {
    if (!count) throw resources::ResourceError("Cannot select LOD of an empty original model");
    if (flags & 0x40000000u) return {0};
    auto skip = std::size_t((flags & 0x07000000u) >> 24);
    if (skip >= count) skip = count - 1;
    std::vector<std::size_t> result;
    for (auto at = skip; at < count; ++at) {
        if ((flags & 0x00100000u) && (at & 1) && at != count - 1) continue;
        result.push_back(at);
    }
    return result;
}

// Owning serialized data, not overlays of the native DObject/ShaderMaterial
// layouts. The original shared CarModel/WheelModel reader consumes these
// records in 0068BAE8, 008933CC, 008937C8 and 006890D8. The native visual and
// graphics objects must subsequently be built by their respective owners.
struct CarModelMaterialData {
    std::string shaderClass;
    std::array<std::uint32_t, 17> parameterWords;
    std::array<std::int32_t, 8> textureIndices;
    std::array<std::uint32_t, 8> textureOptions;
    std::uint16_t descriptorFlags;
    std::array<std::uint8_t, 3> options;
    std::uint32_t property90;
    std::vector<dagor_native::shaders::MaterialStaticValue> staticValues;
    std::vector<std::uint8_t> serialized; //exact006514A4 input for the typed reader

    // Calls the existing real material reader, including native class lookup,
    // parameter clamping and static-count validation. Output owns staticValues
    // in runtime.arrays; caller uses DestroyMaterialDescription, even on error.
    bool ReadDescription(dagor_native::shaders::MaterialLoadRuntime&,
        dagor_native::shaders::MaterialTextureResolver&,
        dagor_native::shaders::MaterialDescription&) const;
};
struct CarModelVertexData {
    std::vector<std::uint8_t> vertices;
    std::vector<std::uint16_t> indices16;
    std::vector<std::uint32_t> indices32;
    std::int32_t vertexCount, property40, property58, property44;
    std::vector<dagor_native::shaders::ShaderVertexChannel> channels;
    std::vector<std::uint8_t> serialized; //exact00647B9C input

    // Semantic ShaderVertexDataRuntime ownership remains explicit: no casts
    // from this source object into a native scene node or native DObject.
    std::unique_ptr<dagor_native::shaders::GlobalVertexDataSrc>
        CreateSource(dagor_native::shaders::ShaderVertexDataRuntime&) const;
};
struct CarModelMeshRow {
    std::uint32_t materialIndex;
    std::int32_t vertexSourceIndex;
    std::int32_t sourcePart; //0064B2F4 property+10; not an added material ID
    std::int32_t firstVertex, vertexCount;
    std::int32_t firstIndex, faceCount; //serialized firstIndex counts indices
};
struct CarModelMeshData {
    std::vector<CarModelMeshRow> opaque, transparent;
    std::vector<std::uint8_t> serialized; //exact0064B2F4 input, after MESH tag
};
struct CarModelNodeData {
    std::int32_t nameId;
    CarModelMeshData mesh;
};
struct CarModelNodeGroup {
    std::int32_t transformId;
    std::vector<CarModelNodeData> nodes;
};
struct CarModelSkinBone {
    std::array<std::uint32_t,12> bindMatrix;
    std::int32_t transformId;
};
struct CarModelSkinPalette {
    std::vector<std::uint8_t> bones;
    std::uint32_t materialIndex;
};
struct CarModelSkinVariant {
    //008946E0 selects the last supported prefix of these original limits.
    std::int32_t vertexConstantLimit;
    std::vector<CarModelSkinBone> bones; //00899BE8, exact52-byte records
    std::vector<CarModelSkinPalette> palettes; //00899C64, byte indices then material reference
    std::uint32_t flags;
    CarModelMeshData mesh; //0089CE5E/0064B2F4
};
struct CarModelSkinnedNodeData {
    std::vector<CarModelSkinVariant> variants;
};
struct CarModelLodData {
    float maximumDistance;
    std::uint32_t format; //drs0, drs1, drs2:006890D8
    std::vector<CarModelNodeGroup> groups;
    std::vector<CarModelSkinnedNodeData> auxiliary;
};
struct CarModelSceneData {
    std::vector<std::string> textureNames; //including actual '#n' factory refs
    std::vector<CarModelMaterialData> materials;
    std::vector<CarModelVertexData> vertices;
    //Native+1c/+20/+24 respectively. Order and duplicate strings are retained.
    std::array<std::vector<std::string>, 3> nameMaps;
    std::vector<CarModelLodData> lods;
    std::int32_t beginPosition = 0, endPosition = 0;

    //Native0068BF70 skip/half/first policies. No invented default LOD.
    std::vector<std::size_t> SelectedLods(std::uint32_t flags) const;
    float SelectedDistance(std::size_t lodIndex, std::uint32_t flags) const;
    std::size_t NodeCount() const noexcept;
    std::size_t MeshRowCount() const noexcept;
    void Validate() const;
};

//Reads the genuine DYNP/Lod0 payload and leaves the stream exactly at the
//appended BLK. This is an explicit CPU decode stage, not successful model
//CreateResource/render. Auxiliary skin variants retain their exact input;
//secondary morph nodes still require their separate original reader.
CarModelSceneData ReadCarModelSceneData(resources::ResourcePackInput&);

//The same0068BAE8 body also belongs to the genuine C03E9CC2 LOD resource.
//The expected outer class/tag is checked as stored; it is never rewritten to
//DYNP. This remains serialized CPU data, not an acquired graphics resource.
CarModelSceneData ReadNativeLodSceneData(resources::ResourcePackInput&,
    std::uint32_t expectedOuterTag);

static_assert(sizeof(CarModelMeshRow) == 28);
static_assert(sizeof(CarModelSkinBone) == 52);
}
