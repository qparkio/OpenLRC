#pragma once
#include "RaceMeshResources.h"
#include <climits>
#include <type_traits>
#include <new>
#include <stdexcept>

namespace {
namespace mesh {
// The same stream slot transfers one field in each direction. Material and
// vertex handles are file-local indices, never pointers from the live scene.
struct Reader {
    void* stream;
    void* resolver;

    void bytes(void* dst, int size) const {
        using Read = void (__thiscall*)(void*, void*, int);
        guiMethod<Read>(stream, 4)(stream, dst, size);
    }
    template<class T> void field(T& value) const {
        static_assert(sizeof(T) == 4);
        bytes(&value, sizeof(value));
    }
    int number() const {
        int value;
        field(value);
        return value;
    }
    template<class T> void resolve(T*& slot, int method, int index) const {
        using Resolve = T* (__thiscall*)(void*, int);
        auto* next = guiMethod<Resolve>(resolver, method)(resolver, index);
        // Keep the resolver's temporary reference alive through assignment.
        if (next) retainObject(next);
        auto* previous = slot;
        slot = next;
        if (next) retainObject(next);
        if (previous) releaseObject(previous);
        if (next) releaseObject(next);
    }
};

struct Writer {
    void* stream;
    void* resolver;

    void number(int n) const { writeSkinData(stream, &n, sizeof(n)); }
    void object(int method, void* value) const {
        using Index = int (__thiscall*)(void*, void*);
        number(guiMethod<Index>(resolver, method)(resolver, value));
    }
};

template<class T>
int tableBytes(int count) {
    if (count < 0 || count > int(INT_MAX / sizeof(T)))
        throw std::length_error("Invalid mesh table size");
    return count * int(sizeof(T));
}

inline void dropRow(Input& row) {
    auto* data = row.data;
    row.data = nullptr;
    if (data) releaseObject(data);
    clearReference(row.material);
}
inline void dropRow(BoneBinding& row) {
    row.ids.release();
    clearReference(row.material);
}

// Shrinking releases references, but retains capacity for the next load.
template<class T>
void resizeRows(Table<T>& rows, int count) {
    const auto bytes = tableBytes<T>(count);
    if (count > rows.capacity) {
        auto* heap = rows.allocator;
        auto* data = static_cast<T*>(heap->methods->reallocate(heap, rows.entries, bytes));
        if (!data) throw std::bad_alloc();
        rows.entries = data;
        rows.capacity = heap->methods->blockSize(heap, data) / sizeof(T);
    }
    if constexpr (std::is_same_v<T, Input> || std::is_same_v<T, BoneBinding>) {
        for (int i = count; i < rows.count; ++i) dropRow(rows.entries[i]);
        for (int i = rows.count; i < count; ++i) {
            if constexpr (std::is_same_v<T, Input>)
                new (rows.entries + i) Input{nullptr, 0, nullptr, {-1, 0}, -1, 0, -1, 0};
            else
                new (rows.entries + i) BoneBinding{nullptr, {0, 0, nullptr, storage()}};
        }
    }
    rows.count = count;
}

void readPasses(Table<Input> (&passes)[2], Reader in) {
    for (auto& pass : passes) {
        const auto count = in.number();
        resizeRows(pass, count);
        for (int i = 0; i < count; ++i) {
            auto& row = pass.entries[i];
            in.resolve(row.material, 0, in.number());
            in.field(row.properties[0]);
            in.resolve(row.data, 4, row.properties[0]);
            in.field(row.properties[1]);
            in.field(row.firstVertex);
            in.field(row.vertexCount);
            in.field(row.firstIndex);
            in.field(row.faceCount);
        }
    }
}

void writePasses(const Table<Input> (&passes)[2], Writer out) {
    for (const auto& pass : passes) {
        const int count = pass.count;
        out.number(count);
        for (int i = 0; i < count; ++i) {
            const auto& row = pass.entries[i];
            out.object(0, row.material);
            out.object(8, row.data);
            out.number(row.properties[1]);
            out.number(row.firstVertex);
            out.number(row.vertexCount);
            out.number(row.firstIndex);
            out.number(row.faceCount);
        }
    }
}

Word __fastcall readSkin(SkinSource* skin, void*, void* stream, void* resolver) {
    Reader in{stream, resolver};
    resizeRows(skin->bones, in.number());
    for (int i = 0; i < skin->bones.count; ++i) {
        auto& bone = skin->bones.entries[i];
        in.bytes(bone.transform, sizeof(bone.transform));
        in.field(bone.id);
    }
    resizeRows(skin->bindings, in.number());
    for (int i = 0; i < skin->bindings.count; ++i) {
        auto& binding = skin->bindings.entries[i];
        resizeRows(binding.ids, in.number());
        if (binding.ids.count) in.bytes(binding.ids.entries, binding.ids.count);
        in.resolve(binding.material, 0, in.number());
    }
    in.field(skin->flags);
    readPasses(skin->mesh.groups, in);
    return 1;
}

Word __fastcall writeSkin(SkinSource* skin, void*, void* stream, void* resolver) {
    Writer out{stream, resolver};
    out.number(skin->bones.count);
    for (int i = 0; i < skin->bones.count; ++i)
        writeMeshBone(reinterpret_cast<const Byte*>(&skin->bones.entries[i]), nullptr, stream);
    out.number(skin->bindings.count);
    for (int i = 0; i < skin->bindings.count; ++i)
        writeMeshBinding(&skin->bindings.entries[i], nullptr, stream, resolver);
    writeSkinData(stream, &skin->flags, sizeof(skin->flags));
    writePasses(skin->mesh.groups, out);
    return 1;
}

using StaticInput = Passes<Input>;
void readSource(StaticInput& data, Reader in) {
    for (auto& pass : data.groups) pass.initialize(lrc_score_host::defaultAllocator);
    readPasses(data.groups, in);
}
void readSource(DynamicInput& data, Reader in) {
    initDynamicInput(&data);
    resizeRows(data.indices, in.number());
    in.bytes(data.indices.entries, tableBytes<Word>(data.indices.count));
    in.field(data.scale[0]);
    in.field(data.scale[1]);
    readPasses(data.mesh.groups, in);
}
inline void releaseSource(StaticInput& data) { destroyInput(&data); }
inline void releaseSource(DynamicInput& data) { destroyDynamic(&data); }

template<class T>
void discardSource(Resource* owner) {
    if (auto* data = static_cast<T*>(owner->source)) {
        releaseSource(*data);
        lrc_score_host::releaseAnyMemory(data);
        owner->source = nullptr;
    }
}

template<class T> T* allocateMesh(NativeScoreAllocator* heap) {
    auto* data = heap->methods->allocate(heap, sizeof(T));
    if (!data) throw std::bad_alloc();
    return new (data) T;
}

template<class T>
void __fastcall loadSource(Resource* owner, void*, void* stream, void* resolver, Word flags, void* factory) {
    if (flags & 1) {
        discardSource<T>(owner);
        auto* data = allocateMesh<T>(std::is_same_v<T, DynamicInput> ? storage() : temporary());
        owner->source = data;
        try {
            readSource(*data, {stream, resolver});
        } catch (...) {
            discardSource<T>(owner);
            throw;
        }
    } else {
        T data;
        struct Cleanup {
            T& data;
            ~Cleanup() { releaseSource(data); }
        } cleanup{data};
        readSource(data, {stream, resolver});
        using Build = void (__thiscall*)(Resource*, T*, void*);
        guiMethod<Build>(owner, 0x24)(owner, &data, factory);
    }
}

void buildGeometry(void* dst, const void* src, void* factory) {
    using namespace lrc::game;
    BuildGameShaderMeshWithFactory(static_cast<NativeGameShaderMesh*>(dst), nullptr,
        static_cast<const NativeGameShaderMeshData*>(src), nullptr, nullptr,
        static_cast<NativeGameMeshVertexFactory*>(factory), nullptr);
}

void __fastcall buildStatic(Resource* owner, void*, StaticInput* source, void* factory) {
    if (owner->compiled) {
        destroyGeometry(owner->compiled);
        lrc_score_host::releaseAnyMemory(owner->compiled);
        owner->compiled = nullptr;
    }
    auto* dst = allocateMesh<StaticMesh>(storage());
    for (auto& pass : dst->mesh.groups) pass.initialize(lrc_score_host::scoreAllocator);
    owner->compiled = dst;
    if (source) {
        buildGeometry(dst, source, factory);
    } else {
        if (!owner->source) throw std::logic_error("Static mesh has no source geometry");
        buildGeometry(dst, owner->source, factory);
        discardSource<StaticInput>(owner);
    }
}

void __fastcall buildDynamic(Resource* owner, void*, DynamicInput* source, void* factory) {
    deleteDynamic<DynamicMesh>(owner->compiled);
    auto* dst = initDynamicMesh(allocateMesh<DynamicMesh>(storage()));
    owner->compiled = dst;
    resizeRows(dst->indices, source->indices.count);
    if (dst->indices.count)
        std::memcpy(dst->indices.entries, source->indices.entries, tableBytes<Word>(dst->indices.count));
    std::memcpy(dst->scale, source->scale, sizeof(dst->scale));
    resizeRows(dst->parameters, dst->indices.count);
    if (dst->parameters.count)
        std::memset(dst->parameters.entries, 0, tableBytes<Word[4]>(dst->parameters.count));
    buildGeometry(dst, source, factory);
    discardSource<DynamicInput>(owner);
}
} // namespace mesh
} // namespace
