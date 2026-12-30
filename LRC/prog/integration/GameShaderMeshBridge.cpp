#include "GameShaderMeshBridge.h"
#include "GameActorStorage.h"
#include "GameNativeVertexStreams.h"
#include "GameRenderCache.h"
#include "GameShaderElement.h"
#include "Shaders/ShaderMeshChannelCollector.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <utility>
#include <vector>

namespace lrc::game {
namespace {
namespace sh = dagor_native::shaders;
using lrc_score_host::defaultAllocator;
using lrc_score_host::scoreAllocator;
using Material = NativeGameShaderMaterial;
using Element = NativeGameShaderElement;
using Mesh = NativeGameMeshPacking;
using Entry = NativeGameShaderMeshDataEntry;
using Geometry = NativeGameShaderGeometry;
using Source = NativeGameGlobalVertexDataSource;
using Vertices = NativeGameGlobalVertexData;
using ColorTransform = NativeGameMeshColorTransform;
using Color = std::array<float, 4>;
using Factory = NativeGameMeshVertexFactory;
using Overrides = NativeGameMaterialOverrides;
using Progress = NativeGameMaterialElementProgress;
using Collector = sh::ShaderMeshChannelCollector;
using Receiver = material::ChannelReceiver;
template <class T> using Table = ScoreNativeTable<T>;

GameShaderMeshServices* activeShaderMeshes;
GameShaderMeshServices& meshServices() {
    return GameShaderMeshServices::Required();
}

template <class T> void release(T*& slot) {
    if (auto* object = std::exchange(slot, nullptr)) ReleaseActorReference(&object->reference);
}
template <class T> void assign(T*& slot, T* value) {
    if (value) AddActorReference(&value->reference);
    auto* previous = std::exchange(slot, value);
    release(previous);
}
void clear(Entry& entry) {
    release(entry.source);
    release(entry.material);
}
void clear(Geometry& row) {
    release(row.vertexData);
    release(row.material);
    release(row.element);
}
template <class T> void clearPass(Table<T>& pass) {
    for (int i = 0; i < pass.count; ++i)
        clear(pass.entries[i]);
    pass.release();
}

Color* __fastcall identity(ColorTransform*, void*, Color* result, Color value) {
    *result = value;
    return result;
}

class ColorAdapter final : public sh::ShaderMeshColorTransform {
    ColorTransform* transform;

  public:
    explicit ColorAdapter(ColorTransform* fn) : transform(fn) {}
    Color Transform(Color color) override {
        Color result;
        return *transform->methods->transform(transform, &result, color);
    }
};

struct ChannelSink : Receiver {
    Collector& collector;
    static void __fastcall add(Receiver* receiver, void*, int source, int index, int type, int usage,
                               int usageIndex, int modifier) {
        static_cast<ChannelSink*>(receiver)->collector.Add(source, index, type, usage, usageIndex, modifier);
    }
    explicit ChannelSink(Collector& collector) : collector(collector) {
        static const Methods table{reinterpret_cast<decltype(Methods::add)>(&add)};
        methods = &table;
    }
    bool collect(Material* mat, const Overrides* options, std::uint32_t& flags) {
        using Enumerate = std::uint8_t(__thiscall*)(Material*, Receiver*, const Overrides*, std::uint32_t*);
        collector.ResetCounts();
        return mat && material::dispatch<Enumerate>(mat, 22)(mat, this, options, &flags);
    }
};

void reportMeshFailure(int line, const char* expression) {
    constexpr auto file = "../../prog/engine/Shaders/ShaderMesh.cpp";
    auto& diagnostics = meshServices().foundation.Diagnostics();
    diagnostics.SetContext(file, line);
    diagnostics.FatalWithShutdown("verify failed in %s:%i,ShaderMeshData::build() :\n\"%s\"\n", file, line,
                                  expression);
}
void reportChannel(void*, int line, const sh::MaterialMeshChannel& channel) {
    const auto& w = channel.words;
    auto& diagnostics = meshServices().foundation.Diagnostics();
    diagnostics.SetContext("../../prog/engine/Shaders/ShaderMesh.cpp", line);
    switch (line) {
    case 0x246:
        diagnostics.FatalWithShutdown("unknown pos channel %d", w[1]);
        break;
    case 0x24a:
        diagnostics.FatalWithShutdown("unknown norm channel %d", w[1]);
        break;
    case 0x24b:
        diagnostics.FatalWithShutdown("no normals in mesh");
        break;
    case 0x250:
        diagnostics.FatalWithShutdown("unknown vcol channel %d", w[1]);
        break;
    case 0x256:
        diagnostics.FatalWithShutdown("unknown tc channel %d", w[1]);
        break;
    case 0x2f9:
        diagnostics.FatalWithShutdown("unknown shader channel #%d (vbu=%d vbui=%d t=%d)", w[0], w[3], w[4],
                                      w[2]);
        break;
    case 0x33f:
        diagnostics.FatalWithShutdown("unknown shader channel type #%d (u=%d vbu=%d vbui=%d)", w[2], w[0],
                                      w[3], w[4]);
        break;
    default:
        diagnostics.FatalWithShutdown("unknown shader channel #%d", w[0]);
        break;
    }
}

// Read-only mesh tables stay with their native owners. The inner extra-channel
// tables have different allocator fields, so give each one a separate view.
template <class T> sh::ShaderValueTable<T> borrowed(const Table<T>& native) {
    return {{native.capacity, native.count, reinterpret_cast<unsigned char*>(native.entries)}, nullptr};
}
struct PackingInput {
    sh::ShaderMeshPackingInput input{};
    std::vector<sh::ShaderMeshExtraChannel> extra;
    explicit PackingInput(const Mesh& mesh) : extra(mesh.extraChannels.count) {
        input.vertices = borrowed(mesh.vertices);
        input.faces = borrowed(mesh.faces);
        for (int i = 0; i < 10; ++i) {
            input.texCoords[i] = borrowed(mesh.texCoords[i]);
            input.texCorners[i] = borrowed(mesh.texCorners[i]);
        }
        input.colors = borrowed(mesh.colors);
        input.normalCorners = borrowed(mesh.normalCorners);
        input.groupCorners = borrowed(mesh.groupCorners);
        input.groupNormals = borrowed(mesh.groupNormals);
        for (int i = 0; i < mesh.extraChannels.count; ++i) {
            const auto& c = mesh.extraChannels.entries[i];
            extra[i] = {borrowed(c.corners), borrowed(c.values), c.type, c.stride, c.usage, c.index};
        }
        input.extraChannels.storage = {mesh.extraChannels.count, mesh.extraChannels.count,
                                       reinterpret_cast<unsigned char*>(extra.data())};
    }
};

class VertexLinks {
    foundation::ContainerAllocator faceStorage, offsetStorage;
    static void reset(sh::ShaderValueTable<int>& table) {
        if (table.storage.data) table.allocator->release(table.allocator->context, table.storage.data);
    }

  public:
    sh::ShaderMeshVertexFaceLinks links;
    VertexLinks()
        : faceStorage(BorrowGameNativeAllocator(meshServices().foundation.RequiredDefaultAllocator())),
          offsetStorage(BorrowGameNativeAllocator(meshServices().foundation.RequiredDefaultAllocator())),
          links{{{}, &faceStorage}, {{}, &offsetStorage}} {}
    ~VertexLinks() {
        reset(links.offsets);
        reset(links.faces);
    }
    void build(const sh::ShaderMeshPackingInput& mesh) {
        sh::ShaderMeshInputTopology topology{};
        topology.vertices = mesh.vertices.storage;
        topology.faces = mesh.faces;
        if (!sh::BuildShaderMeshVertexFaceLinks(topology, links, 0, -1))
            reportMeshFailure(0x1c6, "m.get_vert2facemap_fast(f2vmap)");
    }
};

bool needsTangents(Material* const* materials, int count, foundation::ContainerAllocator*& scratch) {
    for (int i = 0; i < count; ++i) {
        Collector channels(scratch);
        std::uint32_t flags = 0;
        if (!ChannelSink(channels).collect(materials[i], nullptr, flags)) continue;
        for (int j = 0; j < channels.channels.storage.count; ++j) {
            const auto& words = channels.channels[j].words;
            if (words[0] == 5 && (words[1] == 50 || words[1] == 51)) return true;
        }
    }
    return false;
}

Source* selectSource(std::vector<Source*>& pool,
                     const sh::ShaderValueTable<sh::ShaderVertexChannel>& channels, int faces, bool large) {
    const auto corners = std::int64_t(faces) * 3;
    const auto limit = large ? INT32_MAX : 0xfffe;
    for (auto* src : pool) {
        if (src->channels.count != channels.storage.count) continue;
        if (src->channels.count && std::memcmp(src->channels.entries, channels.storage.data,
                                               src->channels.count * sizeof(sh::ShaderVertexChannel)))
            continue;
        if (src->vertexCount + corners <= limit && std::int64_t(src->property40) * 3 + corners <= limit)
            return src;
    }

    pool.push_back(nullptr);
    auto* source =
        static_cast<Source*>(defaultAllocator->methods->allocate(defaultAllocator, sizeof(Source)));
    if (!source) throw std::bad_alloc();
    try {
        ConstructGameGlobalVertexDataSourceWithChannels(
            source, nullptr, reinterpret_cast<const sh::ShaderVertexChannel*>(channels.storage.data),
            channels.storage.count);
    } catch (...) {
        lrc_score_host::releaseAnyMemory(source);
        throw;
    }
    pool.back() = source;
    return source;
}

void buildPass(NativeGameShaderMesh& output, Table<Geometry>& pass, const Table<Entry>& source,
               const Overrides* options, const void* argument, Factory* factory, Progress* progress) {
    const int old = pass.count;
    ResizeGameShaderTable(pass, source.count);
    for (int i = old; i < pass.count; ++i)
        pass.entries[i] = {};
    for (int i = pass.count; i < old; ++i)
        clear(pass.entries[i]);
    using Acquire = Element*(__thiscall*)(Material*, const Overrides*, const void*, Progress*);
    for (int i = 0; i < pass.count; ++i) {
        const auto& row = source.entries[i];
        auto& dst = pass.entries[i];
        if (!row.material) throw std::invalid_argument("Mesh row without material");
        assign(dst.material, row.material);
        auto acquire = material::dispatch<Acquire>(dst.material, 23);
        assign(dst.element, acquire(dst.material, options, argument, progress));
        dst.firstVertex = row.firstVertex;
        dst.vertexCount = row.vertexCount;
        dst.firstFace = row.firstFace;
        dst.faceCount = row.faceCount;
        dst.sequence = row.sequence;
        output.totalFaces += dst.faceCount;
        assign(dst.vertexData, factory->methods->acquire(factory, row.source, row.sourceIndex));
    }
}
} // namespace

GameShaderMeshServices::~GameShaderMeshServices() {
    Deactivate();
}
void GameShaderMeshServices::Activate() {
    if (activeShaderMeshes && activeShaderMeshes != this)
        throw std::logic_error("A different game shader mesh bridge is active");
    activeShaderMeshes = this;
}
void GameShaderMeshServices::Deactivate() noexcept {
    if (activeShaderMeshes == this) {
        activeShaderMeshes = nullptr;
    }
}
GameShaderMeshServices& GameShaderMeshServices::Required() {
    if (!activeShaderMeshes) throw std::logic_error("Canonical game shader mesh owners are required");
    return *activeShaderMeshes;
}
void __fastcall SubmitFirstGameShaderMesh(NativeGameShaderMesh* mesh) {
    SubmitGameShaderGeometryRows(&mesh->first);
}
void __fastcall SubmitSecondGameShaderMesh(NativeGameShaderMesh* mesh) {
    SubmitGameShaderGeometryRows(&mesh->second);
}

void InitializeGameShaderMeshClassState() {
    static const NativeGameMeshColorTransformMethods identityMethods{
        reinterpret_cast<decltype(NativeGameMeshColorTransformMethods::transform)>(&identity)};
    auto& owner = meshServices();
    owner.classWords[0] = 0;
    owner.classWords[1] = 1;
    owner.defaultColorTransform.methods = &identityMethods;
}

NativeGameShaderMeshData* __fastcall ConstructGameShaderMeshData(NativeGameShaderMeshData* mesh) {
    mesh->first.initialize(defaultAllocator);
    mesh->second.initialize(defaultAllocator);
    return mesh;
}
void __fastcall DestroyGameShaderMeshData(NativeGameShaderMeshData* mesh) {
    clearPass(mesh->second);
    clearPass(mesh->first);
}
void __fastcall DestroyGameShaderMesh(NativeGameShaderMesh* mesh) {
    clearPass(mesh->second);
    clearPass(mesh->first);
}

void __fastcall BuildGameShaderMeshData(NativeGameShaderMeshData* output, void*, Mesh* mesh,
                                        Material* const* materials, int count, const Overrides* options,
                                        ColorTransform* transform, std::uint8_t allowLargeIndices) {
    if (!mesh || !materials || count <= 0 || !mesh->faces.count) return;
    if (mesh->vertices.count < 0 || mesh->faces.count < 0) throw std::invalid_argument("Invalid mesh size");
    auto& owner = meshServices();
    auto allocator = BorrowGameNativeAllocator(defaultAllocator);
    auto* scratch = &allocator;
    if ((FindGameMeshChannel(*mesh, 5, 50) < 0 || FindGameMeshChannel(*mesh, 5, 51) < 0) &&
        needsTangents(materials, count, scratch) && !BuildGameMeshTangents(*mesh, 5, 50, 51))
        reportMeshFailure(0x1b3, "m.createTextureSpaceData(SCUSAGE_EXTRA, 50, 51)");

    auto& faces = mesh->faces;
    bool sorted = true;
    for (int i = 0; i < faces.count; ++i) {
        auto& id = faces.entries[i].material;
        if (id >= count) id = static_cast<std::uint16_t>(count - 1);
        if (i && faces.entries[i - 1].material > id) sorted = false;
    }
    if (!sorted && !SortGameMeshFaces(*mesh)) reportMeshFailure(0x1c0, "m.sort_faces_by_mat()");

    Collector channels(scratch);
    ChannelSink sink(channels);
    PackingInput input(*mesh);
    VertexLinks links;
    links.build(input.input);
    std::vector<unsigned char> used(mesh->vertices.count);
    // Sources are retained by the output rows. The pool only indexes matching layouts.
    std::vector<Source*> pool;
    ColorAdapter color(transform ? transform : &owner.defaultColorTransform);
    sh::ShaderMeshPackingRuntime runtime{scratch, owner.packingValues, nullptr, reportChannel};
    for (int first = 0; first < faces.count;) {
        const auto id = faces.entries[first].material;
        int end = first + 1;
        while (end < faces.count && faces.entries[end].material == id) {
            if (!allowLargeIndices && (end - first + 1) * 3 >= 0xfffe) break;
            ++end;
        }
        auto* mat = materials[id];
        std::uint32_t flags = 0;
        if (sink.collect(mat, options, flags)) {
            auto& pass = (flags & 1) ? output->second : output->first;
            const int index = AppendActorSlot(pass, 8);
            auto& row = pass.entries[index];
            row = {nullptr, flags & 1, nullptr, -1, 0, -1, 0, -1, 0};
            try {
                auto* source =
                    selectSource(pool, channels.vertexChannels, end - first, allowLargeIndices != 0);
                assign(row.source, source);
                row.sequence = source->property44++;
                assign(row.material, mat);
                const auto range = sh::PackShaderMeshStreams(
                    runtime, input.input, first, end - first, links.links, used.data(),
                    reinterpret_cast<const sh::MaterialMeshChannel*>(channels.channels.storage.data),
                    GameNativeVertexStreams(*source).view(), &color);
                row.firstVertex = range.firstVertex;
                row.vertexCount = range.vertexCount;
                row.firstFace = range.firstIndex;
                row.faceCount = range.faceCount;
            } catch (...) {
                clear(row);
                --pass.count;
                throw;
            }
        }
        first = end;
    }
}

Vertices* __fastcall AcquireGameMeshVertices(Factory* factory, void*, Source* source, int) {
    auto& cache = reinterpret_cast<GameMeshVertexCache*>(factory)->cache;
    for (int i = 0; i < cache.count; ++i)
        if (cache.entries[i].source == source) return cache.entries[i].vertices;

    if (!source) throw std::invalid_argument("Mesh row without vertex data");
    const int index = cache.append({nullptr, source});
    if (index < 0) throw std::bad_alloc();
    Vertices* data = nullptr;
    try {
        auto* memory =
            static_cast<Vertices*>(scoreAllocator->methods->allocate(scoreAllocator, sizeof(Vertices)));
        if (!memory) throw std::bad_alloc();
        try {
            data = ConstructGameGlobalVertexData(memory);
        } catch (...) {
            lrc_score_host::releaseAnyMemory(memory);
            throw;
        }
        UploadGameGlobalVertexData(data, nullptr, source, nullptr);
        cache.entries[index].vertices = data;
        return data;
    } catch (...) {
        --cache.count;
        if (data) DestroyGameGlobalVertexData(data, nullptr, 1);
        throw;
    }
}

void __fastcall BuildGameShaderMeshWithFactory(NativeGameShaderMesh* output, void*,
                                               const NativeGameShaderMeshData* data, const Overrides* options,
                                               const void* argument, Factory* factory, Progress* progress) {
    static const NativeGameMeshVertexFactoryMethods methods{
        reinterpret_cast<decltype(NativeGameMeshVertexFactoryMethods::acquire)>(&AcquireGameMeshVertices)};
    GameMeshVertexCache local{};
    if (!factory) {
        local.factory.methods = &methods;
        local.cache.initialize(defaultAllocator);
        factory = &local.factory;
    }
    output->totalFaces = 0;
    buildPass(*output, output->first, data->first, options, argument, factory, progress);
    buildPass(*output, output->second, data->second, options, argument, factory, progress);
}

void __fastcall BuildGameShaderMesh(NativeGameShaderMesh* mesh, void*, const NativeGameShaderMeshData* source,
                                    const Overrides* overrides, const void* argument, Progress* progress) {
    BuildGameShaderMeshWithFactory(mesh, nullptr, source, overrides, argument, nullptr, progress);
}
} // namespace lrc::game
