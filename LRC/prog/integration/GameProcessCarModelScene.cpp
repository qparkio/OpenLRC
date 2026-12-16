#include "GameProcessCarModelScene.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>

namespace lrc::game {
namespace {
constexpr std::uint32_t dynp = 0x44594e50u;
constexpr std::uint32_t lod0 = 0x30646f4cu;
constexpr std::uint32_t drs0 = 0x30737264u, drs1 = 0x31737264u, drs2 = 0x32737264u;
constexpr std::uint32_t meshTag = 0x4853454du;

class Decoder {
public:
    explicit Decoder(resources::ResourcePackInput& source) : input(source) {}
    template<class T> T Word() { T value; Read(&value, sizeof value); return value; }
    void Read(void* destination, std::size_t bytes) {
        if (bytes > std::size_t(std::numeric_limits<std::int32_t>::max()))
            Fail("serialized array exceeds the native 32-bit read size");
        if (!ends.empty() && (std::int64_t(input.Tell()) + bytes > ends.back()))
            Fail("serialized record crosses its original block boundary");
        input.Read(destination, static_cast<std::int32_t>(bytes));
        if (capture && bytes) {
            const auto* start = static_cast<const std::uint8_t*>(destination);
            capture->insert(capture->end(), start, start + bytes);
        }
    }
    std::size_t Count(const char* label, std::size_t maximum) {
        const auto value = Word<std::int32_t>();
        if (value < 0 || std::uint32_t(value) > maximum) Fail(label);
        return static_cast<std::size_t>(value);
    }
    template<class T> void Array(std::vector<T>& result, const char* label,
        std::size_t maximum = 0x04000000u) {
        const auto count = Count(label, maximum / sizeof(T));
        result.resize(count);
        Read(result.data(), result.size() * sizeof(T));
    }
    std::string Text(std::uint32_t bytes) {
        std::string result(bytes, '\0');
        Read(result.data(), bytes);
        //The original readers append a terminator, so embedded NUL ends the
        //name for native lookup. Bytes are nevertheless retained in capture.
        const auto end = result.find('\0');
        if (end != std::string::npos) result.resize(end);
        return result;
    }
    void Begin() {
        const auto length = input.BeginBlock();
        const auto end = std::int64_t(input.Tell()) + length;
        if (length < 0 || end > std::numeric_limits<std::int32_t>::max() ||
            (!ends.empty() && end > ends.back())) {
            input.EndBlock();
            Fail("invalid nested DYNP block length");
        }
        ends.push_back(static_cast<std::int32_t>(end));
    }
    void End() {
        if (ends.empty()) Fail("unpaired model block");
        //Native EndBlock seeks to the end, preserving future tagged fields.
        if (input.Tell() > ends.back()) Fail("model reader crossed a block");
        input.EndBlock();
        ends.pop_back();
    }
    [[noreturn]] void Fail(const char* reason) const {
        throw resources::ResourceError(std::string("Original DYNP at ") +
            std::to_string(input.Tell()) + ": " + reason);
    }
    resources::ResourcePackInput& input;
    std::vector<std::int32_t> ends;
    std::vector<std::uint8_t>* capture = nullptr;
};
struct Capture {
    Decoder& reader;
    explicit Capture(Decoder& value, std::vector<std::uint8_t>& bytes) : reader(value) {
        if (reader.capture) reader.Fail("nested source capture");
        reader.capture = &bytes;
    }
    ~Capture() { reader.capture = nullptr; }
};
class MaterialBytes final : public dagor_native::shaders::MaterialInput {
public:
    explicit MaterialBytes(const std::vector<std::uint8_t>& value) : bytes(value) {}
    void Read(void* output, std::int32_t count) override {
        if (count < 0 || std::size_t(count) > bytes.size() - position)
            throw resources::ResourceError("Captured model source read exceeds its exact record");
        if (count) std::memcpy(output, bytes.data() + position, count);
        position += count;
    }
    std::int32_t Position() override { return static_cast<std::int32_t>(position); }
    const std::vector<std::uint8_t>& bytes;
    std::size_t position = 0;
};
CarModelMeshData ReadMesh(Decoder& reader) {
    CarModelMeshData result;
    Capture capture(reader, result.serialized);
    for (auto* table : {&result.opaque, &result.transparent}) {
        const auto count = reader.Count("invalid mesh row count", 0x10000);
        table->resize(count);
        for (auto& row : *table) reader.Read(&row, sizeof row); //0064B2F4
    }
    return result;
}
CarModelSkinnedNodeData ReadSkinnedNode(Decoder& reader) {
    CarModelSkinnedNodeData result;
    const auto count=reader.Count("invalid skinned capability-variant count",0x1000);
    std::vector<std::int32_t> limits(count);
    reader.Read(limits.data(),limits.size()*4);
    for(const auto limit:limits) {
        reader.Begin();
        CarModelSkinVariant variant;
        variant.vertexConstantLimit=limit;
        reader.Array(variant.bones,"invalid skinned bind-matrix count",0x100000);
        variant.palettes.resize(reader.Count("invalid skinned material-palette count",0x10000));
        for(auto& palette:variant.palettes) {
            reader.Array(palette.bones,"invalid skinned byte-palette count",0x10000);
            palette.materialIndex=reader.Word<std::uint32_t>();
        }
        variant.flags=reader.Word<std::uint32_t>();
        variant.mesh=ReadMesh(reader);
        reader.End();
        result.variants.push_back(std::move(variant));
    }
    return result;
}
CarModelLodData ReadLod(Decoder& reader) {
    CarModelLodData result;
    result.maximumDistance = reader.Word<float>();
    result.format = reader.Word<std::uint32_t>();
    if (result.format != drs0 && result.format != drs1 && result.format != drs2)
        reader.Fail("DynamicRenderableSceneResource requires drs0/drs1/drs2");
    result.groups.resize(reader.Count("invalid scene node-group count", 0x10000));
    for (auto& group : result.groups) {
        group.transformId = reader.Word<std::uint16_t>();
        group.nodes.resize(reader.Word<std::uint16_t>());
        for (auto& node : group.nodes) {
            const auto id = reader.Word<std::uint16_t>();
            node.nameId = id == 0xffff ? -1 : id;
            if (result.format == drs2) {
                reader.Begin();
                const auto tag = reader.Word<std::uint32_t>();
                if (tag != meshTag) reader.Fail("primary node has unsupported non-MESH tagged data");
                node.mesh = ReadMesh(reader);
                reader.End();
            } else node.mesh = ReadMesh(reader);
        }
        if (result.format != drs0 && reader.Word<std::uint16_t>() != 0)
            reader.Fail("secondary skinned node requires its original native skin reader00894B34");
    }
    result.auxiliary.resize(reader.Count("invalid auxiliary skinned-node count",0x10000));
    for(auto& node:result.auxiliary) {
        //0068B918/00893234 always construct the skinned resource and invoke
        //its+28 reader008946E0 directly, includingdrs2. Only primary nodes
        //use the separate tagged class dispatcher0068D548.
        node=ReadSkinnedNode(reader);
    }
    return result;
}
std::int32_t ChannelBytes(std::uint32_t type) {
    //00664CD0/0068D548 channel storage sizes. Other type bits are not guessed.
    switch (type) {
    case 0: return 4;
    case 0x10000: return 8;
    case 0x20000: return 12;
    case 0x30000: return 16;
    case 0x40000: case 0x50000: case 0x60000: return 4;
    case 0x70000: return 8;
    default: throw resources::ResourceError("Original model source contains an unknown vertex channel type");
    }
}
}

CarModelSceneData ReadCarModelSceneData(resources::ResourcePackInput& input) {
    return ReadNativeLodSceneData(input,dynp);
}
CarModelSceneData ReadNativeLodSceneData(resources::ResourcePackInput& input,
    std::uint32_t expectedOuterTag) {
    Decoder reader(input);
    CarModelSceneData result;
    result.beginPosition = input.Tell();
    if (reader.Word<std::uint32_t>() != expectedOuterTag)
        reader.Fail("native LOD resource has a different original outer class/tag");
    //0068BAE8 also accepts older payloads without Lod0 by seeking back4.
    if (reader.Word<std::uint32_t>() != lod0) input.SeekRelative(-4);
    result.textureNames.resize(reader.Count("invalid original texture-name count", 0x10000));
    for (auto& name : result.textureNames) name = reader.Text(reader.Word<std::uint8_t>());
    result.materials.resize(reader.Count("invalid original material count", 0x10000));
    for (auto& material : result.materials) {
        Capture capture(reader, material.serialized);
        material.shaderClass = reader.Text(reader.Word<std::uint8_t>());
        reader.Read(material.parameterWords.data(), 0x44);
        reader.Read(material.textureIndices.data(), 0x20);
        reader.Read(material.textureOptions.data(), 0x20);
        material.descriptorFlags = reader.Word<std::uint16_t>();
        reader.Read(material.options.data(), 3);
        material.property90 = reader.Word<std::uint32_t>();
        reader.Array(material.staticValues, "invalid material static-value count", 0x00100000);
    }
    result.vertices.resize(reader.Count("invalid original vertex-source count", 0x10000));
    for (auto& source : result.vertices) {
        Capture capture(reader, source.serialized);
        reader.Array(source.vertices, "invalid source vertex-byte count");
        reader.Array(source.indices16, "invalid source 16-bit index count");
        source.vertexCount = reader.Word<std::int32_t>();
        source.property40 = reader.Word<std::int32_t>();
        source.property58 = reader.Word<std::int32_t>();
        source.property44 = reader.Word<std::int32_t>();
        reader.Array(source.channels, "invalid source channel count", 0x1000);
        if (source.indices16.empty() && source.vertexCount >= 0xffff)
            reader.Array(source.indices32, "invalid source 32-bit index count");
    }
    for (auto& names : result.nameMaps) {
        names.resize(reader.Count("invalid native NameMap count", 0x10000));
        for (auto& name : names) name = reader.Text(reader.Word<std::uint16_t>());
    }
    const auto lods = reader.Count("invalid original LOD count", 0x1000);
    if (!lods) reader.Fail("original visual has no LOD");
    result.lods.reserve(lods);
    for (std::size_t at = 0; at < lods; ++at) {
        reader.Begin();
        result.lods.push_back(ReadLod(reader));
        reader.End();
    }
    result.endPosition = input.Tell();
    result.Validate();
    return result;
}
bool CarModelMaterialData::ReadDescription(dagor_native::shaders::MaterialLoadRuntime& runtime,
    dagor_native::shaders::MaterialTextureResolver& textures,
    dagor_native::shaders::MaterialDescription& description) const {
    MaterialBytes reader(serialized);
    return dagor_native::shaders::LoadMaterialDescription(runtime, description, reader, textures);
}
std::unique_ptr<dagor_native::shaders::GlobalVertexDataSrc>
CarModelVertexData::CreateSource(dagor_native::shaders::ShaderVertexDataRuntime& runtime) const {
    auto result = std::make_unique<dagor_native::shaders::GlobalVertexDataSrc>(runtime);
    MaterialBytes reader(serialized);
    result->Load(reader); //the existing real00647B9C typed implementation
    if (reader.position != serialized.size())
        throw resources::ResourceError("Native vertex-source reader did not consume its original record");
    return result;
}
std::vector<std::size_t> CarModelSceneData::SelectedLods(std::uint32_t flags) const {
    if (lods.empty()) throw resources::ResourceError("Cannot select LOD of an empty original model");
    if (flags & 0x40000000u) return {0};
    auto skip = std::size_t((flags & 0x07000000u) >> 24);
    if (skip >= lods.size()) skip = lods.size() - 1;
    std::vector<std::size_t> result;
    for (auto at = skip; at < lods.size(); ++at) {
        if ((flags & 0x00100000u) && (at & 1) && at != lods.size() - 1) continue;
        result.push_back(at);
    }
    return result;
}
float CarModelSceneData::SelectedDistance(std::size_t at, std::uint32_t flags) const {
    if (at >= lods.size()) throw resources::ResourceError("Original model LOD index is invalid");
    return flags & 0x40000000u ? 3000.0f : lods[at].maximumDistance;
}
std::size_t CarModelSceneData::NodeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& lod : lods) {
        count += lod.auxiliary.size();
        for (const auto& group : lod.groups) count += group.nodes.size();
    }
    return count;
}
std::size_t CarModelSceneData::MeshRowCount() const noexcept {
    std::size_t count = 0;
    for (const auto& lod : lods) for (const auto& group : lod.groups)
        for (const auto& node : group.nodes) count += node.mesh.opaque.size() + node.mesh.transparent.size();
    for (const auto& lod : lods) for (const auto& node : lod.auxiliary)
        for (const auto& variant : node.variants)
            count += variant.mesh.opaque.size() + variant.mesh.transparent.size();
    return count;
}
void CarModelSceneData::Validate() const {
    if (lods.empty()) throw resources::ResourceError("Original DYNP contains no scene LOD");
    for (const auto& material : materials) {
        if (material.shaderClass.empty()) throw resources::ResourceError("Original material shader class is empty");
        for (const auto id : material.textureIndices)
            if (id < -1 || (id >= 0 && std::size_t(id) >= textureNames.size()))
                throw resources::ResourceError("Original material texture index exceeds its native source list");
    }
    for (const auto& source : vertices) {
        if (source.vertexCount < 0 || source.property58 < 0 || source.property40 < 0)
            throw resources::ResourceError("Original vertex-source counts are negative");
        std::int64_t stride = 0;
        for (const auto& channel : source.channels) stride += ChannelBytes(channel.words[0]);
        if (stride != source.property58 || stride * source.vertexCount != std::int64_t(source.vertices.size()))
            throw resources::ResourceError("Original vertex bytes disagree with the native channel declaration/stride");
        if (!source.indices16.empty() && !source.indices32.empty())
            throw resources::ResourceError("Original source contains both native index formats");
        const auto count = source.indices16.empty() ? source.indices32.size() : source.indices16.size();
        if (std::int64_t(source.property40) * 3 != std::int64_t(count))
            throw resources::ResourceError("Original source face count disagrees with the exact index buffer");
    }
    const auto validateMesh = [&](const CarModelMeshData& mesh) {
        for (const auto* table : {&mesh.opaque, &mesh.transparent}) for (const auto& row : *table) {
            if (row.materialIndex >= materials.size() || row.vertexSourceIndex < 0 ||
                std::size_t(row.vertexSourceIndex) >= vertices.size())
                throw resources::ResourceError("Original mesh row references an absent material or vertex source");
            const auto& source = vertices[row.vertexSourceIndex];
            const auto indexCount = source.indices16.empty() ? source.indices32.size() : source.indices16.size();
            if (row.sourcePart < 0 || row.sourcePart >= source.property44 || row.firstVertex < 0 || row.vertexCount < 0 ||
                std::int64_t(row.firstVertex) + row.vertexCount > source.vertexCount ||
                row.firstIndex < 0 || row.faceCount < 0 ||
                std::int64_t(row.firstIndex) + std::int64_t(row.faceCount) * 3 > std::int64_t(indexCount))
                throw resources::ResourceError("Original mesh row exceeds its actual source geometry");
            //The source buffers contain absolute source vertex indices.
            //Native GPU part creation rebases them later.
            for (std::int64_t at = row.firstIndex; at < std::int64_t(row.firstIndex) + std::int64_t(row.faceCount) * 3; ++at) {
                const auto index = source.indices16.empty() ? source.indices32[std::size_t(at)] : source.indices16[std::size_t(at)];
                if (index < std::uint32_t(row.firstVertex) ||
                    index >= std::uint32_t(std::int64_t(row.firstVertex) + row.vertexCount))
                    throw resources::ResourceError("Original mesh index exceeds its native part vertex span");
            }
        }
    };
    for (const auto& lod : lods) {
        if (!std::isfinite(lod.maximumDistance) || lod.maximumDistance < 0)
            throw resources::ResourceError("Original LOD distance is invalid");
        for (const auto& group : lod.groups) {
            if (group.transformId < 0 || std::size_t(group.transformId) >= nameMaps[0].size())
                throw resources::ResourceError("Original scene group references an absent native transform name");
            for (const auto& node : group.nodes) {
                if (node.nameId < -1 || (node.nameId >= 0 && std::size_t(node.nameId) >= nameMaps[1].size()))
                    throw resources::ResourceError("Original scene node references an absent native mesh name");
                validateMesh(node.mesh);
            }
        }
        for (const auto& node : lod.auxiliary) for (const auto& variant : node.variants) {
            validateMesh(variant.mesh);
            for (const auto& palette : variant.palettes) {
                if (palette.materialIndex >= materials.size())
                    throw resources::ResourceError("Original skinned palette references an absent material");
                for (const auto bone : palette.bones) if (std::size_t(bone) >= variant.bones.size())
                    throw resources::ResourceError("Original skinned palette references an absent bind matrix");
            }
            //Bone transform IDs may be missing or negative:0068D09C returns
            //the original identity fallback for them. Palette indices may not.
        }
    }
}
}
