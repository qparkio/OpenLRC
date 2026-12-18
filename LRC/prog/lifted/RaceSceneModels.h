#pragma once
#include "integration/GameProcessCarModelVisual.h"
#include <new>

namespace {
namespace race_models {
using Scene = lrc::game::NativeCarModelScene;
using Model = lrc::game::NativeCarModelVisual;
static_assert(sizeof(Scene) == 0x38 && offsetof(Model, exclusions) == 0x40);

template<class T>
void drop(T*& slot) {
    auto* previous = slot;
    slot = nullptr;
    if (previous) releaseObject(previous);
}

template<class T>
void replace(T*& slot, T* value) {
    if (value) retainObject(value);
    auto* previous = slot;
    slot = value;
    if (previous) releaseObject(previous);
}

void __fastcall destroy(Scene* scene, void*, Word flags) {
    for (int i = 0; i < scene->auxiliary.count; ++i) drop(scene->auxiliary.entries[i]);
    scene->auxiliary.release();
    for (int i = 0; i < scene->groups.count; ++i) {
        auto& group = scene->groups.entries[i];
        for (auto* nodes : {&group.secondaryNodes, &group.nodes}) {
            for (int j = 0; j < nodes->count; ++j) drop(nodes->entries[j].node);
            nodes->release();
        }
    }
    scene->groups.release();
    for (int i = 2; i >= 0; --i) drop(scene->names[i]);
    unregisterObject(scene);
    if (flags & 1) lrc_score_host::releaseAnyMemory(scene);
}

Scene* makeScene(const Scene* original = nullptr) {
    auto* heap = mesh::storage();
    auto* address = heap->methods->allocate(heap, sizeof(Scene));
    if (!address) return nullptr;
    auto* scene = ::new(address) Scene{};
    if (original) scene->reference.flags = original->reference.flags;
    else {
        try { registerObject(scene); }
        catch (...) {
            heap->methods->release(heap, scene);
            throw;
        }
    }
    writeMember(scene, 0, lrcVt_009f9620);
    scene->groups.initialize(heap);
    scene->auxiliary.initialize(heap);
    return scene;
}

template<bool WithExclusions>
Scene* __fastcall load(Model* owner, void*, void* stream, void* materials,
    void* nodeNames, void* boneNames, void* names, Word flags, Word version) {
    auto* scene = makeScene();
    if (!scene) return nullptr;
    using Load = void (__thiscall*)(Scene*, void*, void*, void*, void*, void*, Word, Word,
                                    ScoreNativeTable<int>*);
    try {
        guiMethod<Load>(scene, 0x20)(scene, stream, materials, nodeNames, boneNames, names,
            flags, version, WithExclusions ? &owner->exclusions : nullptr);
    } catch (...) {
        destroy(scene, nullptr, 1);
        throw;
    }
    return scene;
}

template<unsigned Offset, class T>
void cloneEntry(T*& slot) {
    if (!slot) return;
    auto* value = guiMethod<T* (__thiscall*)(T*)>(slot, Offset)(slot);
    replace(slot, value);
}

void __fastcall cloneNodes(Scene* scene, void*) {
    for (int i = 0; i < scene->groups.count; ++i) {
        auto& group = scene->groups.entries[i];
        for (auto* nodes : {&group.nodes, &group.secondaryNodes})
            for (int j = 0; j < nodes->count; ++j) cloneEntry<0x20>(nodes->entries[j].node);
    }
    for (int i = 0; i < scene->auxiliary.count; ++i) cloneEntry<0x20>(scene->auxiliary.entries[i]);
}

template<class T>
void reserve(ScoreNativeTable<T>& out, const ScoreNativeTable<T>& input) {
    out.initialize(input.allocator);
    if (!input.count) return;
    if (input.count < 0 || unsigned(input.count) > UINT32_MAX / sizeof(T)) throw std::bad_alloc();
    auto* heap = input.allocator;
    out.entries = static_cast<T*>(heap->methods->allocate(heap, input.count * sizeof(T)));
    if (!out.entries) throw std::bad_alloc();
    out.capacity = heap->methods->blockSize(heap, out.entries) / sizeof(T);
}

void copyEntries(ScoreNativeTable<NativeGarageSceneEntry>& out, const ScoreNativeTable<NativeGarageSceneEntry>& input) {
    reserve(out, input);
    for (int i = 0; i < input.count; ++i) {
        const auto& row = input.entries[i];
        if (row.node) retainObject(row.node);
        ::new(&out.entries[out.count++]) NativeGarageSceneEntry(row);
    }
}

// Build the copy with shared references first. When each virtual clone
// succeeds, only that slot changes ownership. Every prefix can be destroyed.
Scene* __fastcall cloneScene(Scene* source, void*) {
    auto* result = makeScene(source);
    if (!result) return nullptr;
    try {
        for (int i = 0; i < 3; ++i) replace(result->names[i], source->names[i]);
        reserve(result->groups, source->groups);
        for (int i = 0; i < source->groups.count; ++i) {
            const auto& from = source->groups.entries[i];
            auto* to = ::new(&result->groups.entries[result->groups.count++]) NativeGarageSceneLod{};
            copyEntries(to->nodes, from.nodes);
            copyEntries(to->secondaryNodes, from.secondaryNodes);
            to->transformIndex = from.transformIndex;
            std::memcpy(to->unknown24, from.unknown24, sizeof(to->unknown24));
        }
        reserve(result->auxiliary, source->auxiliary);
        for (int i = 0; i < source->auxiliary.count; ++i) {
            auto* node = source->auxiliary.entries[i];
            if (node) retainObject(node);
            result->auxiliary.entries[result->auxiliary.count++] = node;
        }
        cloneNodes(result, nullptr);
        return result;
    } catch (...) {
        destroy(result, nullptr, 1);
        throw;
    }
}

void __fastcall cloneLevels(Model* model, void*) {
    for (int i = 0; i < model->lods.count; ++i) cloneEntry<0x34>(model->lods.entries[i].resource);
}

} // namespace race_models
NativeGarageSceneNode* __fastcall findRaceSceneNode(NativeGarageSceneResource* scene, void*, int id) {
    return lrc::game::GameGarageVisualServices::FindNode(*scene, id);
}

int __fastcall updateRaceMaterials(race_models::Model* model, void*, int id, const void* value) {
    bool changed = false;
    for (int i = 0; i < model->lods.count; ++i) {
        auto* scene = reinterpret_cast<race_models::Scene*>(model->lods.entries[i].resource);
        if (!scene) continue;
        for (int j = 0; j < scene->groups.count; ++j) {
            auto& group = scene->groups.entries[j];
            for (auto* nodes : {&group.nodes, &group.secondaryNodes}) {
                for (int k = 0; k < nodes->count; ++k) {
                    auto* resource = reinterpret_cast<mesh::Resource*>(nodes->entries[k].node);
                    if (resource && updateStaticMaterials(resource, nullptr, id, value)) changed = true;
                }
            }
        }
        for (int j = 0; j < scene->auxiliary.count; ++j) {
            auto* resource = reinterpret_cast<mesh::Resource*>(scene->auxiliary.entries[j]);
            if (resource && updateSkinMaterials(resource, nullptr, id, value)) changed = true;
        }
    }
    return changed;
}

int __fastcall setRacePaint(race_models::Model* model, void*, int id, NativeGaragePaintableTexture* paint) {
    race_models::replace(model->paint, paint);
    return paint && updateRaceMaterials(model, nullptr, id, reinterpret_cast<const void*>(paint->textureId));
}
} // namespace
