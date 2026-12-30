#include "GameShaderMeshPackingBindings.h"
#include "GameShaderMeshBridge.h"
#include "GameActorStorage.h"
#include "GameShaderStorage.h"
#include "Shaders/ShaderMeshFaceSort.h"
#include "Shaders/ShaderMeshTangentChannels.h"
#include <algorithm>
#include <list>
#include <vector>

namespace lrc::game {
namespace {
namespace sh = dagor_native::shaders;
using lrc_score_host::defaultAllocator;
using lrc_score_host::temporaryAllocator;
using Mesh = NativeGameMeshPacking;
using Extra = NativeGameMeshExtraChannel;
using RawHeader = ScoreNativeTable<std::uint8_t>;

// A scoped view owns no mesh memory. Native headers are published before an
// allocator callback and read back after it, including reentrant mutations.
class PackingView {
    struct Slot {
        RawHeader* native;
        foundation::RawStorage* semantic;
        foundation::ContainerAllocator** allocator;
    };
    struct Allocator {
        PackingView* owner;
        NativeScoreAllocator* native;
        foundation::ContainerAllocator semantic;
    };
    std::vector<Slot> slots;
    std::list<Allocator> allocators;
    NativeScoreAllocator** currentNative = nullptr;
    foundation::ContainerAllocator** currentSemantic = nullptr;

  public:
    ~PackingView() { Publish(); }
    foundation::ContainerAllocator& Resolve(NativeScoreAllocator* native) {
        for (auto& value : allocators)
            if (value.native == native) return value.semantic;
        allocators.push_back({this, native, {}});
        auto& value = allocators.back();
        value.semantic = {&value,
                          [](void* context, std::uint32_t bytes) -> void* {
                              auto& a = *static_cast<Allocator*>(context);
                              a.owner->Publish();
                              try {
                                  void* block = a.native->methods->allocate(a.native, bytes);
                                  a.owner->Refresh();
                                  return block;
                              } catch (...) {
                                  a.owner->Refresh();
                                  throw;
                              }
                          },
                          [](void* context, void* block) {
                              auto& a = *static_cast<Allocator*>(context);
                              a.owner->Publish();
                              try {
                                  auto bytes = a.native->methods->blockSize(a.native, block);
                                  a.owner->Refresh();
                                  return bytes;
                              } catch (...) {
                                  a.owner->Refresh();
                                  throw;
                              }
                          },
                          [](void* context, void* block, std::uint32_t bytes) -> void* {
                              auto& a = *static_cast<Allocator*>(context);
                              a.owner->Publish();
                              try {
                                  void* result = a.native->methods->reallocate(a.native, block, bytes);
                                  a.owner->Refresh();
                                  return result;
                              } catch (...) {
                                  a.owner->Refresh();
                                  throw;
                              }
                          },
                          [](void* context, void* block) {
                              auto& a = *static_cast<Allocator*>(context);
                              a.owner->Publish();
                              try {
                                  a.native->methods->release(a.native, block);
                                  a.owner->Refresh();
                              } catch (...) {
                                  a.owner->Refresh();
                                  throw;
                              }
                          }};
        return value.semantic;
    }
    template <class T> void Bind(ScoreNativeTable<T>& native, sh::ShaderValueTable<T>& semantic) {
        slots.push_back({reinterpret_cast<RawHeader*>(&native), &semantic.storage, &semantic.allocator});
        RefreshSlot(slots.back());
    }
    void BindVertices(ScoreNativeTable<sh::ShaderMeshPoint3>& native, foundation::RawStorage& storage,
                      foundation::ContainerAllocator*& allocator) {
        slots.push_back({reinterpret_cast<RawHeader*>(&native), &storage, &allocator});
        RefreshSlot(slots.back());
    }
    void Publish() noexcept {
        for (auto& slot : slots) {
            slot.native->capacity = slot.semantic->capacity;
            slot.native->count = slot.semantic->count;
            slot.native->entries = slot.semantic->data;
        }
    }
    void TrackCurrent(NativeScoreAllocator*& native, foundation::ContainerAllocator*& semantic) {
        currentNative = &native;
        currentSemantic = &semantic;
        semantic = &Resolve(native);
    }
    void Refresh() {
        for (auto& slot : slots)
            RefreshSlot(slot);
        if (currentNative) *currentSemantic = &Resolve(*currentNative);
    }

  private:
    void RefreshSlot(Slot& slot) {
        *slot.semantic = {slot.native->capacity, slot.native->count, slot.native->entries};
        *slot.allocator = &Resolve(slot.native->allocator);
    }
};

template <class T> void resizeOptional(ScoreNativeTable<T>& table, int count, T value = {}) {
    const int old = table.count;
    if (!old || old == count) return;
    ResizeGameShaderTable(table, count);
    if (count > old) std::fill(table.entries + old, table.entries + count, value);
}

void bindNormals(PackingView& view, Mesh& mesh, sh::ShaderMeshTangentChannelsInput& input) {
    view.Bind(mesh.vertices, input.vertices);
    view.Bind(mesh.faces, input.faces);
    view.Bind(mesh.faceWords, input.faceWords);
    view.Bind(mesh.groupOffsets, input.groupOffsets);
    view.Bind(mesh.groupCorners, input.groupCorners);
    view.Bind(mesh.faceNormals, input.faceNormals);
    view.Bind(mesh.groupNormals, input.groupNormals);
}

void bindChannel(PackingView& view, Extra& channel, sh::ShaderMeshExtraChannel& output) {
    view.Bind(channel.corners, output.corners);
    view.Bind(channel.values, output.values);
    output.type = channel.type;
    output.stride = channel.stride;
    output.usage = channel.usage;
    output.index = channel.index;
}

bool permute(Mesh& mesh, const int* order, int first, int count, sh::ShaderMeshFaceOrderRuntime* sort) {
    if (first < 0 || first > mesh.faces.count || count > mesh.faces.count - first) return false;
    if (count < 0) count = mesh.faces.count - first;
    if (!sort) {
        if (count && !order) return false;
        for (int i = 0; i < count; ++i)
            if (order[i] < 0 || order[i] >= count) return false;
    }
    sh::ShaderMeshPermutationInput input{};
    std::vector<sh::ShaderMeshPermutationChannel> channels(mesh.extraChannels.count);
    PackingView view;
    view.Bind(mesh.faces, input.faces);
    for (int i = 0; i < 10; ++i)
        view.Bind(mesh.texCorners[i], input.channelCorners[i]);
    view.Bind(mesh.normalCorners, input.normalCorners);
    view.Bind(mesh.faceWords, input.groupFaceWords);
    view.Bind(mesh.groupOffsets, input.groupWordOffsets);
    view.Bind(mesh.groupCorners, input.otherCorners);
    view.Bind(mesh.faceFlags, input.faceFlags);
    for (int i = 0; i < mesh.extraChannels.count; ++i)
        view.Bind(mesh.extraChannels.entries[i].corners, channels[i].corners);
    input.extraChannels.storage = {mesh.extraChannels.count, mesh.extraChannels.count,
                                   reinterpret_cast<unsigned char*>(channels.data())};
    input.property1b4 = mesh.faceNormals.count;
    auto* objects = &view.Resolve(temporaryAllocator);
    auto* scratch = &view.Resolve(defaultAllocator);
    sh::ShaderMeshPermutationRuntime runtime{objects, scratch, nullptr, [](void*, void* p) {
                                                 GameFoundationBridge::Required().ReleaseAnyMemory(p);
                                             }};
    const bool ok = sort ? sh::SortShaderMeshFaces(runtime, *sort, input)
                         : sh::PermuteShaderMeshFaces(runtime, input, order, first, count);
    mesh.faceNormals.count = input.property1b4;
    return ok;
}
} // namespace

Mesh* __fastcall ConstructGameMeshPacking(Mesh* mesh) {
    const auto init = [](auto& table) {
        table.initialize(GameFoundationBridge::Required().RequiredDefaultAllocator());
    };
    init(mesh->vertices);
    init(mesh->faces);
    for (auto& table : mesh->texCoords)
        init(table);
    for (auto& table : mesh->texCorners)
        init(table);
    init(mesh->colors);
    init(mesh->normalCorners);
    init(mesh->faceWords);
    init(mesh->groupOffsets);
    init(mesh->groupCorners);
    init(mesh->faceNormals);
    init(mesh->groupNormals);
    init(mesh->faceFlags);
    init(mesh->extraChannels);
    return mesh;
}

void __fastcall DestroyGameMeshPacking(Mesh* mesh) {
    for (int i = 0; i < mesh->extraChannels.count; ++i) {
        auto& channel = mesh->extraChannels.entries[i];
        channel.values.release();
        channel.corners.release();
    }
    mesh->extraChannels.release();
    mesh->faceFlags.release();
    mesh->groupNormals.release();
    mesh->faceNormals.release();
    mesh->groupCorners.release();
    mesh->groupOffsets.release();
    mesh->faceWords.release();
    mesh->normalCorners.release();
    mesh->colors.release();
    for (int i = 9; i >= 0; --i)
        mesh->texCorners[i].release();
    for (int i = 9; i >= 0; --i)
        mesh->texCoords[i].release();
    mesh->faces.release();
    mesh->vertices.release();
}

std::uint8_t __fastcall ResizeGameMeshFaces(Mesh* mesh, void*, int count) {
    if (count < 0) return 0;
    if (count == mesh->faces.count) return 1;
    try {
        ResizeGameShaderTable(mesh->faces, count);
        resizeOptional(mesh->faceFlags, count, std::uint8_t(7));
        resizeOptional(mesh->normalCorners, count);
        resizeOptional(mesh->groupCorners, count);
        for (auto& table : mesh->texCorners)
            resizeOptional(table, count);
        for (int i = 0; i < mesh->extraChannels.count; ++i)
            resizeOptional(mesh->extraChannels.entries[i].corners, count);
        return 1;
    } catch (const std::bad_alloc&) {
        return 0;
    }
}

std::uint32_t __fastcall ReorderGameMeshFaces(Mesh* mesh, void*, const int* order, int first, int count) {
    return permute(*mesh, order, first, count, nullptr);
}

bool SortGameMeshFaces(Mesh& mesh) {
    sh::ShaderMeshFaceOrderRuntime sort{GameShaderMeshServices::Required().sortFaces};
    return permute(mesh, nullptr, 0, -1, &sort);
}

std::uint32_t __fastcall BuildGameMeshVertexFaceMap(Mesh* mesh, void*, NativeGameVertexFaceMap* map,
                                                    int first, int count) {
    if (first < 0 || first > mesh->faces.count || count > mesh->faces.count - first) return 0;
    // A negative count gives the original absolute end, including for nonzero first.
    const int end = count < 0 ? mesh->faces.count - first : first + count;
    const int vertices = mesh->vertices.count;
    const int previous = map->count;
    try {
        ResizeGameShaderTable(*map, vertices);
        for (int i = previous; i < vertices; ++i)
            map->entries[i].initialize(defaultAllocator);
        for (int i = vertices; i < previous; ++i)
            map->entries[i].release();
        for (int i = 0; i < vertices; ++i)
            map->entries[i].count = 0;
        for (int i = first; i < end; ++i)
            for (auto v : mesh->faces.entries[i].vertices)
                if (v >= unsigned(vertices) || map->entries[v].append(i) < 0) return 0;
        return 1;
    } catch (const std::bad_alloc&) {
        return 0;
    }
}

void __fastcall DestroyGameMeshVertexFaceMap(NativeGameVertexFaceMap* map) {
    for (int i = 0; i < map->count; ++i)
        map->entries[i].release();
    map->release();
}

std::uint8_t __fastcall BuildGameMeshNormals(Mesh* mesh) {
    sh::ShaderMeshTangentChannelsInput input{};
    PackingView view;
    bindNormals(view, *mesh, input);
    return sh::BuildShaderMeshGroupNormals(input);
}

std::uint8_t __fastcall BuildGameMeshNormalGroups(NativeGameMeshPacking* mesh) {
    sh::ShaderMeshNormalGroupsInput input;
    PackingView view;
    view.BindVertices(mesh->vertices, input.vertices, input.vertexAllocator);
    view.Bind(mesh->faces, input.faces);
    view.Bind(mesh->faceWords, input.faceWords);
    view.Bind(mesh->groupOffsets, input.groupOffsets);
    view.Bind(mesh->groupCorners, input.corners);
    view.Bind(mesh->faceNormals, input.faceNormals);
    view.Bind(mesh->groupNormals, input.groupNormals);
    auto* temporary = &view.Resolve(lrc_score_host::defaultAllocator);
    view.TrackCurrent(lrc_score_host::defaultAllocator, temporary);
    return sh::BuildShaderMeshNormalGroups(input, temporary);
}

int FindGameMeshChannel(const Mesh& mesh, int usage, int index) {
    for (int i = 0; i < mesh.extraChannels.count; ++i) {
        const auto& channel = mesh.extraChannels.entries[i];
        if (channel.usage == usage && channel.index == index) return i;
    }
    return -1;
}

bool ResizeGameMeshChannel(Extra& channel, int samples, int type) {
    if (samples < 0 || samples > INT32_MAX / 16) return false;
    sh::ShaderMeshExtraChannel value{};
    PackingView view;
    bindChannel(view, channel, value);
    const bool resized = sh::ResizeShaderMeshExtraChannelValues(value, samples, type);
    channel.type = value.type;
    channel.stride = value.stride;
    return resized;
}

int CreateGameMeshChannel(Mesh& mesh, int type, int usage, int index) {
    if (FindGameMeshChannel(mesh, usage, index) >= 0) return -1;
    auto& channels = mesh.extraChannels;
    const int previous = channels.count;
    try {
        const int position = AppendActorSlot(channels, 8);
        auto& channel = channels.entries[position];
        channel = {};
        channel.corners.initialize(defaultAllocator);
        channel.values.initialize(defaultAllocator);
        channel.usage = static_cast<std::uint8_t>(usage);
        channel.index = static_cast<std::uint8_t>(index);
        ResizeGameMeshChannel(channel, 0, type);
        ResizeGameShaderTable(channel.corners, mesh.faces.count);
        return position;
    } catch (const std::bad_alloc&) {
        if (channels.count > previous) {
            channels.entries[previous].values.release();
            channels.entries[previous].corners.release();
            channels.count = previous;
        }
        return -1;
    }
}

bool BuildGameMeshTangents(Mesh& mesh, int usage, int tangentIndex, int bitangentIndex) {
    if (mesh.texCorners[0].count != mesh.faces.count || FindGameMeshChannel(mesh, usage, tangentIndex) >= 0 ||
        FindGameMeshChannel(mesh, usage, bitangentIndex) >= 0)
        return false;
    const int t = CreateGameMeshChannel(mesh, 3, usage, tangentIndex);
    if (t < 0) return false;
    const int b = CreateGameMeshChannel(mesh, 3, usage, bitangentIndex);
    if (b < 0) return false;
    sh::ShaderMeshTangentChannelsInput input{};
    sh::ShaderMeshExtraChannel tangent{}, bitangent{};
    PackingView view;
    bindNormals(view, mesh, input);
    view.Bind(mesh.texCoords[0], input.texCoords[0]);
    view.Bind(mesh.texCorners[0], input.texCorners[0]);
    bindChannel(view, mesh.extraChannels.entries[t], tangent);
    bindChannel(view, mesh.extraChannels.entries[b], bitangent);
    auto* scratch = &view.Resolve(defaultAllocator);
    view.TrackCurrent(defaultAllocator, scratch);
    return sh::FillShaderMeshTangents(input, tangent, bitangent, scratch);
}
} // namespace lrc::game
