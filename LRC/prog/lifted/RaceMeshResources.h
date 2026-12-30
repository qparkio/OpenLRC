#pragma once
#include "RaceMeshCache.h"
#include "integration/GameRenderCache.h"
#include "integration/GameShaderMeshBridge.h"
#include <climits>
#include <new>
#include <stdexcept>
#include <type_traits>

// Native mesh resources use two independent passes. Input elements are 36
// bytes, while compiled geometry has a different material slot and stride.
namespace {
namespace mesh {
template<class T> using Table = ScoreNativeTable<T>;
using Input = race_mesh::Element;
using Geometry = lrc::game::NativeGameShaderGeometry;
template<class T> struct Passes { Table<T> groups[2]; };
struct Resource {
    RaceReference reference;
    void* compiled;
    void* source;
};
struct StaticMesh {
    Passes<Geometry> mesh;
    Word faces;
};
static_assert(sizeof(StaticMesh) == 0x24);
struct DynamicInput {
    Passes<Input> mesh;
    Table<Word> indices;
    float scale[2];
    Table<Table<NativeScoreVector>> partitions;
    Table<Word[24]> transforms;
    Table<NativeScoreVector> extra[2];
};
struct DynamicMesh {
    Passes<Geometry> mesh;
    Word state;
    Table<Word> indices;
    Word scale[2];
    Table<Word[4]> parameters;
};
struct BoneBinding {
    void* material;
    Table<Byte> ids;
};
struct Bone {
    float transform[12];
    int id;
};
static_assert(sizeof(Bone) == 0x34);
struct SkinSource {
    race_mesh::Skin mesh;
    Table<Bone> bones;
    Table<BoneBinding> bindings;
    int primary, secondary;
    Word flags;
};
Table<Input>* __fastcall skinPasses(SkinSource* self) { return self->mesh.groups; }
Word __fastcall skinFlags(const SkinSource* self) { return self->flags; }
struct Palette {
    void* material;
    Table<Word> transforms;
    Table<Word> indices;
};
struct SkinGeometry {
    void** methods;
    Table<Word> bones;
    Table<Palette> palettes;
    Passes<Geometry> mesh;
    Word state;
};
static_assert(sizeof(Resource) == 0x14 && sizeof(Geometry) == 0x20);
static_assert(sizeof(DynamicInput) == 0x78 && sizeof(DynamicMesh) == 0x4c);
static_assert(sizeof(SkinSource) == 0x50 && sizeof(SkinGeometry) == 0x48);
static_assert(sizeof(Palette) == 0x24 && sizeof(BoneBinding) == 0x14);

inline auto* temporary() { return raceEditor.get<NativeScoreAllocator*, 0x4428>(); }
inline auto* storage() { return raceEditor.get<NativeScoreAllocator*, 0x4430>(); }
template<class T> T* allocate() {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    auto* memory = heap->methods->allocate(heap, sizeof(T));
    return memory ? new (memory) T : nullptr;
}
inline void clearReference(void*& field) {
    auto* previous = field;
    field = nullptr;
    if (previous) releaseObject(previous);
}
inline void dispose(void*& field) {
    if (field) {
        guiMethod<void (__thiscall*)(void*, unsigned)>(field, 0)(field, 1);
        field = nullptr;
    }
}
inline void destroyInput(void* input) {
    lrc::game::DestroyGameShaderMeshData(static_cast<lrc::game::NativeGameShaderMeshData*>(input));
}
inline void destroyGeometry(void* geometry) {
    lrc::game::DestroyGameShaderMesh(static_cast<lrc::game::NativeGameShaderMesh*>(geometry));
}
template<class T>
bool updateMaterials(Passes<T>& mesh, int id, const void* value) {
    bool changed = false;
    for (const auto& pass : mesh.groups) {
        for (int i = 0; i < pass.count; ++i) {
            auto* m = pass.entries[i].material;
            if (!m) continue;
            using Update = Byte (__thiscall*)(void*, int, const void*);
            if (guiMethod<Update>(m, 0x70)(m, id, value)) changed = true;
        }
    }
    return changed;
}

template<bool skinned>
int update(Resource* resource, int id, const void* value) {
    bool changed = false;
    if (void* source = resource->source) {
        if constexpr (skinned) source = guiMethod<void* (__thiscall*)(void*)>(source, 0x20)(source);
        if (source) changed = updateMaterials(*static_cast<Passes<Input>*>(source), id, value);
    }
    if (void* compiled = resource->compiled) {
        if constexpr (skinned) compiled = guiMethod<void* (__thiscall*)(void*)>(compiled, 0x1c)(compiled);
        if (compiled && updateMaterials(*static_cast<Passes<Geometry>*>(compiled), id, value)) changed = true;
    }
    return changed;
}

template<void** Methods>
Resource* makeResource() {
    auto* result = allocate<Resource>();
    if (!result) return nullptr;
    registerObject(result);
    result->reference.methods = reinterpret_cast<const NativeActorReferenceMethods*>(Methods);
    result->source = result->compiled = nullptr;
    return result;
}

template<void** Methods>
Resource* __fastcall load(void*, void*, void* stream, void* materials, Word a, Word b) {
    auto* result = makeResource<Methods>();
    if (result) {
        using Load = void (__thiscall*)(Resource*, void*, void*, Word, Word);
        guiMethod<Load>(result, 0x28)(result, stream, materials, a, b);
    }
    return result;
}

template<class T> void destroyDynamic(T* p);
template<> inline void destroyDynamic(DynamicInput* p) {
    for (int i = 1; i >= 0; --i) p->extra[i].release();
    p->transforms.release();
    for (int i = 0; i < p->partitions.count; ++i) p->partitions.entries[i].release();
    p->partitions.release();
    p->indices.release();
    destroyInput(&p->mesh);
}
template<> inline void destroyDynamic(DynamicMesh* p) {
    p->parameters.release();
    p->indices.release();
    destroyGeometry(&p->mesh);
}
template<class T>
void deleteDynamic(void*& field) {
    if (!field) return;
    destroyDynamic(static_cast<T*>(field));
    lrc_score_host::releaseAnyMemory(field);
    field = nullptr;
}

template<void** Methods>
void __fastcall destroyResource(Resource* owner, void*, unsigned flags) {
    owner->reference.methods = reinterpret_cast<const NativeActorReferenceMethods*>(Methods);
    if constexpr (Methods == lrcVt_00a21e60) {
        if (owner->compiled) {
            destroyGeometry(owner->compiled);
            lrc_score_host::releaseAnyMemory(owner->compiled);
            owner->compiled = nullptr;
        }
        if (owner->source) {
            destroyInput(owner->source);
            lrc_score_host::releaseAnyMemory(owner->source);
            owner->source = nullptr;
        }
    } else if constexpr (Methods == lrcVt_00a21e8c) {
        dispose(owner->compiled);
        dispose(owner->source);
    } else {
        deleteDynamic<DynamicMesh>(owner->compiled);
        deleteDynamic<DynamicInput>(owner->source);
    }
    unregisterObject(owner);
    if (flags & 1) lrc_score_host::releaseAnyMemory(owner);
}

// Tables are individually owned, but material, shader and vertex objects
// are shared between instances. Keep the allocator captured by each table.
template<class T>
void copyTable(Table<T>& dst, const Table<T>& src) {
    dst.initialize(src.allocator);
    if (!src.count) return;
    if (src.count < 0 || src.count > int(UINT_MAX / sizeof(T)))
        throw std::length_error("Invalid source mesh size");
    const auto bytes = src.count * sizeof(T);
    auto* heap = dst.allocator;
    auto* data = static_cast<T*>(heap->methods->allocate(heap, bytes));
    if (!data) throw std::bad_alloc();
    dst.entries = data;
    dst.capacity = heap->methods->blockSize(heap, data) / sizeof(T);
    if constexpr (std::is_same_v<T, Table<NativeScoreVector>>) {
        for (; dst.count < src.count; ++dst.count)
            copyTable(data[dst.count], src.entries[dst.count]);
    } else {
        std::memcpy(data, src.entries, bytes);
        dst.count = src.count;
    }
}

template<class T>
void copyPasses(Passes<T>& dst, const Passes<T>& src) {
    for (int pass = 0; pass < 2; ++pass) {
        auto& table = dst.groups[pass];
        copyTable(table, src.groups[pass]);
        for (int i = 0; i < table.count; ++i) {
            auto& row = table.entries[i];
            if constexpr (std::is_same_v<T, Geometry>) {
                if (row.element) retainObject(row.element);
                if (row.material) retainObject(row.material);
                if (row.vertexData) retainObject(row.vertexData);
            } else {
                if (row.material) retainObject(row.material);
                if (row.data) retainObject(row.data);
            }
        }
    }
}

template<class T>
T& newCopy(void*& field, NativeScoreAllocator* heap) {
    field = heap->methods->allocate(heap, sizeof(T));
    if (!field) throw std::bad_alloc();
    return *new (field) T{};
}

void copyDynamicInput(void*& field, const DynamicInput& src) {
    auto& dst = newCopy<DynamicInput>(field, storage());
    copyPasses(dst.mesh, src.mesh);
    copyTable(dst.indices, src.indices);
    std::memcpy(dst.scale, src.scale, sizeof(dst.scale));
    copyTable(dst.partitions, src.partitions);
    copyTable(dst.transforms, src.transforms);
    copyTable(dst.extra[0], src.extra[0]);
    copyTable(dst.extra[1], src.extra[1]);
}
void copyDynamicMesh(void*& field, const DynamicMesh& src) {
    auto& dst = newCopy<DynamicMesh>(field, storage());
    copyPasses(dst.mesh, src.mesh);
    dst.state = src.state;
    copyTable(dst.indices, src.indices);
    std::memcpy(dst.scale, src.scale, sizeof(dst.scale));
    copyTable(dst.parameters, src.parameters);
}

template<void** Methods>
Resource* __fastcall clone(Resource* source) {
    auto* result = makeResource<Methods>();
    if (!result) return nullptr;
    try {
        if constexpr (Methods == lrcVt_00a21e60) {
            if (source->source) {
                auto& input = newCopy<Passes<Input>>(result->source, temporary());
                copyPasses(input, *static_cast<Passes<Input>*>(source->source));
            }
            if (source->compiled) {
                auto& mesh = newCopy<StaticMesh>(result->compiled, storage());
                const auto& original = *static_cast<StaticMesh*>(source->compiled);
                copyPasses(mesh.mesh, original.mesh);
                mesh.faces = original.faces;
            }
        } else if constexpr (Methods == lrcVt_00a21e8c) {
            using Copy = void* (__thiscall*)(void*);
            if (auto* src = source->source) result->source = guiMethod<Copy>(src, 4)(src);
            if (auto* src = source->compiled) result->compiled = guiMethod<Copy>(src, 4)(src);
        } else {
            if (source->source)
                copyDynamicInput(result->source, *static_cast<DynamicInput*>(source->source));
            if (source->compiled)
                copyDynamicMesh(result->compiled, *static_cast<DynamicMesh*>(source->compiled));
        }
    } catch (...) {
        destroyResource<Methods>(result, nullptr, 1);
        throw;
    }
    return result;
}

void __fastcall destroyFactory(void*** factory, void*, unsigned flags) {
    void* memory = factory;
    if (flags & 2) {
        auto* count = reinterpret_cast<unsigned*>(factory) - 1;
        for (auto i = *count; i > 0; --i) initializeShaderFactory(factory + i - 1);
        memory = count;
    } else initializeShaderFactory(factory);
    if (flags & 1) lrc_score_host::releaseAnyMemory(memory);
}

void __fastcall loadSkinGeometry(Resource* owner, void*, void* stream, void* materials) {
    dispose(owner->compiled);
    auto* skin = allocate<SkinGeometry>();
    if (!skin) throw std::bad_alloc();
    skin->methods = lrcVt_00a22840;
    skin->bones.initialize(storage());
    skin->palettes.initialize(storage());
    for (auto& pass : skin->mesh.groups) pass.initialize(storage());
    owner->compiled = skin;
    using Read = void (__thiscall*)(SkinGeometry*, void*, void*);
    guiMethod<Read>(skin, 8)(skin, stream, materials);
    dispose(owner->source);
}
void __fastcall destroySkinGeometry(SkinGeometry* skin, void*, unsigned flags) {
    skin->methods = lrcVt_00a22840;
    destroyGeometry(&skin->mesh);
    for (int i = 0; i < skin->palettes.count; ++i) {
        auto& palette = skin->palettes.entries[i];
        palette.indices.release();
        palette.transforms.release();
        clearReference(palette.material);
    }
    skin->palettes.release();
    skin->bones.release();
    skin->methods = lrcVt_00a22820;
    if (flags & 1) lrc_score_host::releaseAnyMemory(skin);
}
void __fastcall destroySkinSource(SkinSource* skin, void*, unsigned flags) {
    skin->mesh.methods = lrcVt_00a22bb8;
    for (int i = 0; i < skin->bindings.count; ++i) {
        auto& binding = skin->bindings.entries[i];
        binding.ids.release();
        clearReference(binding.material);
    }
    skin->bindings.release();
    skin->bones.release();
    destroyInput(skin->mesh.groups);
    skin->mesh.methods = lrcVt_00a21ee4;
    if (flags & 1) lrc_score_host::releaseAnyMemory(skin);
}
void __fastcall visitVertices(race_mesh::Skin* mesh, void*, void* visitor) {
    using Visit = void (__thiscall*)(void*, race_mesh::VertexData*);
    for (const auto& group : mesh->groups)
        for (int i = 0; i < group.count; ++i)
            guiMethod<Visit>(visitor, 4)(visitor, group.entries[i].data);
}
inline void submit(Table<Geometry>& pass) {
    lrc::game::SubmitGameShaderGeometryRows(&pass);
}
template<int pass>
void __fastcall renderSkin(SkinGeometry* skin) {
    for (int i = 0; i < skin->palettes.count; ++i) {
        auto& p = skin->palettes.entries[i];
        using Set = void (__thiscall*)(void*, void*);
        guiMethod<Set>(p.material, 0x78)(p.material, &p.transforms);
    }
    submit(skin->mesh.groups[pass]);
}
template<int pass>
void renderDynamic(DynamicMesh* mesh) {
    auto& group = mesh->mesh.groups[pass];
    for (int i = 0; i < group.count; ++i) {
        auto* m = group.entries[i].material;
        guiMethod<void (__thiscall*)(void*, void*)>(m, 0x78)(m, &mesh->parameters);
    }
    submit(group);
}

struct Loader {
    void** methods;
    Table<Word> materials;
    Table<void*> vertices;
};
template<Word missing>
Word __fastcall materialAt(Loader* loader, void*, int index) {
    auto& table = loader->materials;
    return index >= 0 && index < table.count ? table.entries[index] : missing;
}
void* __fastcall verticesAt(Loader* loader, void*, int index) {
    auto& table = loader->vertices;
    if (index < 0 || index >= table.count)
        throw std::out_of_range("Shader vertex data index outside loader table");
    return table.entries[index];
}

struct Selection {
    void** methods;
    void* list;
    int current;
};
int __fastcall countItems(Selection* self) {
    return self->list ? guiMethod<int (__thiscall*)(void*)>(self->list, 4)(self->list) : 0;
}
int __fastcall isSelected(Selection* self, void*, int item) {
    return item >= 0 && item == self->current;
}
void __fastcall selectItem(Selection* self, void*, int item, Byte enable) {
    if (enable) self->current = item >= 0 && item < countItems(self) ? item : -1;
    else if (self->current == item) self->current = -1;
}
int __fastcall hasSelection(Selection* self) { return self->current >= 0; }
template<int slot, Word missing>
Word __fastcall queryItem(Selection* self, void*, Word arg) {
    using Query = Word (__thiscall*)(void*, Word);
    return self->list ? guiMethod<Query>(self->list, slot)(self->list, arg) : missing;
}
} // namespace mesh

mesh::DynamicInput* __fastcall initDynamicInput(mesh::DynamicInput* self) {
    for (auto& pass : self->mesh.groups) pass.initialize(mesh::temporary());
    self->indices.initialize(mesh::storage());
    self->scale[0] = self->scale[1] = 1.0f;
    self->partitions.initialize(mesh::temporary());
    self->transforms.initialize(mesh::temporary());
    for (auto& array : self->extra) array.initialize(mesh::temporary());
    return self;
}
mesh::DynamicMesh* __fastcall initDynamicMesh(mesh::DynamicMesh* self) {
    for (auto& pass : self->mesh.groups) pass.initialize(mesh::storage());
    self->indices.initialize(mesh::storage());
    self->parameters.initialize(mesh::storage());
    return self;
}
int __fastcall updateStaticMaterials(mesh::Resource* self, void*, int id, const void* value) {
    return mesh::update<false>(self, id, value);
}
int __fastcall updateSkinMaterials(mesh::Resource* self, void*, int id, const void* value) {
    return mesh::update<true>(self, id, value);
}
void __fastcall renderFirstPass(mesh::Passes<mesh::Geometry>* mesh) { mesh::submit(mesh->groups[0]); }
void __fastcall renderSecondPass(mesh::Passes<mesh::Geometry>* mesh) { mesh::submit(mesh->groups[1]); }
void __fastcall renderDynamicFirst(mesh::DynamicMesh* self) { mesh::renderDynamic<0>(self); }
void __fastcall renderDynamicSecond(mesh::DynamicMesh* self) { mesh::renderDynamic<1>(self); }

void __fastcall updateDynamicParameters(mesh::DynamicMesh* self, void*, void* provider) {
    using Evaluate = float (__thiscall*)(void*, Word);
    for (int i = 0; i < self->parameters.count; ++i) {
        guiMethod<Evaluate>(provider, 0x1c)(provider, self->indices.entries[i]);
        auto& row = self->parameters.entries[i];
        row[0] = self->scale[0];
        row[2] = self->scale[1];
        row[1] = row[3] = 0;
    }
}
mesh::Loader* __fastcall initMaterialLoader(mesh::Loader* self) {
    self->methods = lrcVt_00a21f1c;
    self->materials.initialize(mesh::temporary());
    return self;
}
mesh::Loader* __fastcall initVertexLoader(mesh::Loader* self) {
    self->methods = lrcVt_00a21f20;
    self->materials.initialize(mesh::temporary());
    self->vertices.initialize(mesh::temporary());
    return self;
}
mesh::SkinSource* __fastcall createSkinSource() {
    auto* self = mesh::allocate<mesh::SkinSource>();
    if (!self) return nullptr;
    self->mesh.methods = lrcVt_00a22bb8;
    for (auto& pass : self->mesh.groups) pass.initialize(mesh::temporary());
    self->bones.initialize(mesh::storage());
    self->bindings.initialize(mesh::storage());
    self->primary = self->secondary = -1;
    self->flags = 0;
    return self;
}

using BoneTable = ScoreNativeTable<Byte>;
void __fastcall releaseBoneTable(BoneTable** owner) {
    if (*owner) {
        (*owner)->release();
        lrc_score_host::releaseAnyMemory(*owner);
        *owner = nullptr;
    }
}
BoneTable** __fastcall assignBoneTable(BoneTable** owner, void*, BoneTable* value) {
    if (*owner != value) {
        releaseBoneTable(owner);
        *owner = value;
    }
    return owner;
}
mesh::Palette* __fastcall initBonePalette(mesh::Palette* self) {
    self->material = nullptr;
    self->transforms.initialize(mesh::storage());
    self->indices.initialize(mesh::storage());
    return self;
}
void writeSkinData(void* output, const void* data, int bytes) {
    using Write = void (__thiscall*)(void*, const void*, int);
    guiMethod<Write>(output, 4)(output, data, bytes);
}
void __fastcall writeMeshBone(const Byte* self, void*, void* output) {
    writeSkinData(output, self, 0x30);
    writeSkinData(output, self + 0x30, 4);
}
void __fastcall writeMeshBinding(mesh::BoneBinding* self, void*, void* output, void* resolver) {
    const int count = self->ids.count;
    writeSkinData(output, &count, sizeof(count));
    writeSkinData(output, self->ids.entries, count);
    const auto id = guiMethod<int (__thiscall*)(void*, void*)>(resolver, 0)(resolver, self->material);
    writeSkinData(output, &id, sizeof(id));
}
} // namespace
