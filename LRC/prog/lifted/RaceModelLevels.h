#pragma once
#include "RaceSceneModels.h"
#include "RaceStreams.h"
#include "game/GamePlayerActors.h"
#include "integration/GameProcessCarModelScene.h"
#include <memory>

namespace {
namespace race_models {
using LodModel = lrc::game::NativeCarModelLodResource;
using Names = lrc::foundation::NameMap32;
using PartNames = ScoreNativeTable<NativeScoreString>;
struct ExclusionGroup {
    NativeScoreString resource;
    PartNames parts;
};
static_assert(sizeof(ExclusionGroup) == 0x20);

auto& exclusionGroups() {
    return raceGameAudio.get<ScoreNativeTable<ExclusionGroup*>, 0x30c>();
}
const char* nameText(const NativeScoreString& name) {
    return name.characters && name.count > 0 ? name.characters : "";
}
ExclusionGroup* exclusionsFor(const NativeScoreString& name) {
    const auto& groups = exclusionGroups();
    for (int i = 0; i < groups.count; ++i) {
        auto* group = groups.entries[i];
        if (group && !std::strcmp(nameText(group->resource), nameText(name))) return group;
    }
    return nullptr;
}

void releaseName(NativeScoreString& name) {
    if (name.characters) name.allocator->methods->release(name.allocator, name.characters);
    name = {0, 0, nullptr, name.allocator};
}
void clearParts(PartNames& parts) {
    for (int i = 0; i < parts.count; ++i) releaseName(parts.entries[i]);
    parts.release();
}
void __fastcall destroyExclusions(ExclusionGroup* group, void*, unsigned flags) {
    clearParts(group->parts);
    releaseName(group->resource);
    if (flags & 1) lrc_score_host::releaseAnyMemory(group);
}

void __cdecl clearExclusions() {
    auto& groups = exclusionGroups();
    for (int i = 0; i < groups.count; ++i) {
        auto* previous = groups.entries[i];
        groups.entries[i] = nullptr;
        if (previous) destroyExclusions(previous, nullptr, 1);
    }
    groups.count = 0;
    if (groups.capacity < 0) groups.release();
}

NativeScoreString copyName(const NativeScoreString& value) {
    NativeScoreString copy{0, 0, nullptr, value.allocator};
    if (value.count <= 0) return copy;
    auto* heap = copy.allocator;
    copy.characters = static_cast<char*>(heap->methods->allocate(heap, value.count));
    if (!copy.characters) throw std::bad_alloc();
    copy.capacity = heap->methods->blockSize(heap, copy.characters);
    copy.count = value.count;
    std::memcpy(copy.characters, value.characters, value.count);
    return copy;
}

// A part may be omitted from a shared model only when every instance skips it.
// Preserve the incoming order and all matches, including repeated names.
void __fastcall intersectExclusions(const NativeScoreString* name, const PartNames* requested) {
    auto* existing = exclusionsFor(*name);
    PartNames common{};
    common.initialize(existing ? existing->parts.allocator : requested->allocator);
    try {
        auto append = [&](const NativeScoreString& item) {
            const int index = common.append(NativeScoreString{});
            if (index < 0) throw std::bad_alloc();
            common.entries[index] = copyName(item);
        };
        for (int i = 0; i < requested->count; ++i) {
            const auto& part = requested->entries[i];
            if (!existing) append(part);
            else for (int j = 0; j < existing->parts.count; ++j) {
                if (!std::strcmp(nameText(part), nameText(existing->parts.entries[j]))) append(part);
            }
        }
        if (existing) {
            clearParts(existing->parts);
            existing->parts = common;
            return;
        }
        auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
        auto* storage = heap->methods->allocate(heap, sizeof(ExclusionGroup));
        if (!storage) throw std::bad_alloc();
        auto destroy = [](ExclusionGroup* group) { destroyExclusions(group, nullptr, 1); };
        std::unique_ptr<ExclusionGroup, decltype(destroy)> group(new(storage) ExclusionGroup{}, destroy);
        group->resource = copyName(*name);
        if (exclusionGroups().append(group.get()) < 0) throw std::bad_alloc();
        group.release()->parts = common;
    } catch (...) {
        clearParts(common);
        throw;
    }
}

template<class Resource>
void releaseLevels(Resource* model) {
    for (int i = 0; i < model->lods.count; ++i) drop(model->lods.entries[i].resource);
    model->lods.release();
}
template<class Resource>
void finishModel(Resource* model, unsigned flags) {
    for (int i = 2; i >= 0; --i) drop(model->names[i]);
    releaseLevels(model);
    unregisterObject(model);
    if (flags & 1) lrc_score_host::releaseAnyMemory(model);
}

void __fastcall destroyLodModel(LodModel* model, void*, unsigned flags) {
    finishModel(model, flags);
}
void __fastcall destroyPaintModel(Model* model, void*, unsigned flags) {
    writeMember(model, 0, lrcVt_009bed20);
    if (auto* controller = model->controller) {
        using Bind = void (__thiscall*)(NativeGarageMaterialController*, NativeGarageVisualResource*);
        guiMethod<Bind>(controller, 0x1c)(controller, nullptr);
    }
    releaseLevels(model);
    clearExclusions();
    releaseName(model->resourceName);
    model->exclusions.release();
    model->parameters.release();
    drop(model->paint);
    drop(model->controller);
    finishModel(model, flags);
}

template<class Resource>
void readLevels(Resource* model, RaceInput* stream, void* materials,
                Names* nodes, Names* meshes, Names* bones, Word flags, void* resolver) {
    replace(model->names[0], nodes);
    replace(model->names[1], meshes);
    replace(model->names[2], bones);
    int count = 0;
    stream->methods->read(stream, &count, sizeof(count));
    if (count <= 0) failRaceRead();
    const auto selected = lrc::game::SelectCarModelLods(count, flags);
    const int needed = static_cast<int>(selected.size());
    auto& levels = model->lods;
    while (levels.count > needed) drop(levels.entries[--levels.count].resource);
    while (levels.count < needed)
        if (levels.append(NativeGarageLodChoice{}) < 0) throw std::bad_alloc();

    using Begin = int (__thiscall*)(RaceInput*);
    using End = void (__thiscall*)(RaceInput*);
    using Load = NativeGarageSceneResource* (__thiscall*)(Resource*, RaceInput*, void*,
                                                         Names*, Names*, Names*, Word, void*);
    int output = 0;
    for (int i = 0; i < count; ++i) {
        guiMethod<Begin>(stream, 0x18)(stream);
        if (output < needed && selected[output] == static_cast<std::size_t>(i)) {
            auto& level = levels.entries[output++];
            stream->methods->read(stream, &level.maximumDistance, sizeof(float));
            if (flags & 0x40000000u) level.maximumDistance = 3000.f;
            auto* scene = guiMethod<Load>(model, 0x20)(model, stream, materials,
                                                       nodes, meshes, bones, flags, resolver);
            replace(level.resource, scene);
        }
        guiMethod<End>(stream, 0x20)(stream);
    }
}

void __fastcall readPaintLevels(Model* model, void*, RaceInput* stream, void* materials,
                                Names* nodes, Names* meshes, Names* bones, Word flags, void* resolver) {
    auto& excluded = model->exclusions;
    struct Reset {
        ScoreNativeTable<int>& ids;
        ~Reset() { ids.count = 0; }
    } reset{excluded};
    if (auto* group = exclusionsFor(model->resourceName)) {
        for (int i = 0; i < group->parts.count; ++i) {
            const char* part = nameText(group->parts.entries[i]);
            const int id = lrc::game::FindNativeGameName(*meshes, part);
            if (id >= 0 && excluded.append(id) < 0) throw std::bad_alloc();
        }
    }
    readLevels(model, stream, materials, nodes, meshes, bones, flags | 0x20000000u, resolver);
}

void __fastcall readLodLevels(LodModel* model, void*, RaceInput* stream, void* materials,
                             Names* nodes, Names* meshes, Names* bones, Word flags, void* resolver) {
    readLevels(model, stream, materials, nodes, meshes, bones, flags, resolver);
}
} // namespace race_models
using race_models::intersectExclusions;
using race_models::clearExclusions;
} // namespace
