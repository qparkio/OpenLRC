#pragma once
#include "GameCameraSelection.h"
#include "GameTrackCamera.h"
#include "GameState.h"
#include "recovery/foundation_sort.h"
#include <cstring>
#include <new>

namespace lrc::game {
namespace track_catalog {
using Controller = NativePreviewCameraController;
using Catalog = NativeNewGamePreviewObject;
using Position = NativeNewGamePreviewPosition;

inline bool contains(const NativePreviewCameraRecord& record, const NativeScoreVector& point) {
    if (record.type == 2) return true;
    if (record.type == 1) {
        float sphere[5];
        std::memcpy(sphere, record.untouched10, sizeof(sphere));
        const double x = double(point.x) - sphere[0], y = double(point.y) - sphere[1],
                     z = double(point.z) - sphere[2];
        return x*x + y*y + z*z <= sphere[4];
    }
    if (record.type != 0) return false;
    struct Box { NativeScoreTransform inverse; float radius[3]; };
    static_assert(sizeof(Box) == sizeof(record.untouched10));
    Box box;
    std::memcpy(&box, record.untouched10, sizeof(box));
    const auto* m = box.inverse.columns;
    for (int axis = 0; axis < 3; ++axis) {
        double local = double(m[axis]) * point.x + double(m[axis+3]) * point.y +
            double(m[axis+6]) * point.z + m[axis+9];
        if (axis) local = float(local);
        if (local < -box.radius[axis] || local > box.radius[axis]) return false;
    }
    return true;
}
inline int priority(void*, const void* left, const void* right) {
    auto* a = *static_cast<Controller* const*>(left);
    auto* b = *static_cast<Controller* const*>(right);
    const auto second = static_cast<unsigned>(b->methods->priority(b));
    return int(second - a->methods->priority(a));
}
inline void collect(const Catalog& catalog, const NativeScoreVector& reference, Position& position) {
    auto& out = position.controllers;
    out.count = 0;
    for (int i = 0; i < catalog.count; ++i) {
        const auto& record = catalog.entries[i];
        const auto& group = record.controllers;
        if (!contains(record, reference) || group.count <= 0 || !group.entries) continue;
        if (group.count > INT_MAX / int(sizeof(Controller*)) - 15 - out.count) throw std::bad_alloc();
        const int needed = out.count + group.count;
        if (out.capacity < needed) {
            const int slots = (needed + 15) & ~15;
            auto* heap = out.allocator;
            auto* data = heap->methods->reallocate(heap, out.entries, slots * sizeof(Controller*));
            if (!data) throw std::bad_alloc();
            out.entries = static_cast<Controller**>(data);
            out.capacity = heap->methods->blockSize(heap, data) / sizeof(Controller*);
        }
        std::memcpy(out.entries + out.count, group.entries, group.count * sizeof(Controller*));
        out.count = needed;
    }
    if (out.count > 1)
        foundation::SortRecords(out.entries, out.count, sizeof(Controller*), priority);
}
inline Controller* choose(Position& position) {
    const auto& list = position.controllers;
    if (!list.count) return nullptr;
    auto* first = list.entries[0];
    auto* old = position.selected;
    if ((!old || first->methods->priority(first) > old->methods->priority(old))
        && first->methods->available(first)) return first;
    // Keep an available controller on ties, even if the sort moved it.
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == old && old && old->methods->available(old)) return old;
    for (int i = 0; i < list.count; ++i) {
        auto* candidate = list.entries[i];
        if (candidate->methods->available(candidate)) return candidate;
    }
    return nullptr;
}
inline void activate(Position& position, Controller* next) {
    if (next && position.selected != next) next->methods->reset(next);
    position.selected = next;
}
inline int __fastcall cameraIdentifier(Catalog* catalog, void*, Position* position,
                                       const NativeScoreVector* reference, unsigned char commit) {
    auto& active = raceFrame.get<Position*, 0x30>();
    active = position;
    collect(*catalog, *reference, *position);
    active = position;
    auto* next = choose(*position);
    if (commit) activate(*position, next);
    if (!next) return -1;
    using Identify = int (__thiscall*)(Controller*);
    return reinterpret_cast<Identify>(next->methods->unknown08)(next);
}
inline unsigned char __fastcall sampleCatalogCamera(Catalog* catalog, void*, Position* position,
        float time, const NativeScoreVector* reference, NativeScoreVector* eye, float* rotation, float* lens) {
    auto* controller = reinterpret_cast<Controller*>(static_cast<NativeTrackCameraCatalog*>(catalog)->word44);
    if (!controller) {
        collect(*catalog, *reference, *position);
        auto& active = raceFrame.get<Position*, 0x30>();
        active = position;
        controller = choose(*position);
        active = position;
        activate(*position, controller);
        if (!controller) return 0;
    }
    controller->methods->evaluate(controller, time, reference, eye, rotation, lens);
    return 1;
}
inline void __fastcall catalogTransform(const NativeScoreVector* eye, const float* rotation,
                                        NativeScoreTransform* result) {
    const double x = rotation[0], y = rotation[1], z = rotation[2], w = rotation[3];
    *result = {{float(2*(x*x - .5 + w*w)), float(2*(x*y + z*w)), float(2*(x*z - y*w)),
                float(2*(x*y - z*w)), float(2*(y*y - .5 + w*w)), float(2*(y*z + x*w)),
                float(2*(x*z + y*w)), float(2*(y*z - x*w)), float(2*(z*z - .5 + w*w)),
                eye->x, eye->y, eye->z}};
}
inline int __fastcall sampleTrackCamera(Catalog* catalog, void*, Position* position,
        float time, const NativeScoreVector* reference, NativeScoreTransform* output, float* lens) {
    raceFrame.get<Position*, 0x30>() = position;
    NativeScoreVector eye;
    float rotation[4];
    if (!sampleCatalogCamera(catalog, nullptr, position, time, reference, &eye, rotation, lens)) return 0;
    catalogTransform(&eye, rotation, output);
    return 1;
}

inline NativeReplaySceneGroup* findGroup(NativeReplaySceneGate* gate, const void* controller) {
    if (!gate || !controller) return nullptr;
    for (int i = 0; i < gate->groupCount; ++i) {
        auto* group = gate->groups[i];
        if (group && QueryGameCameraController(group) == controller) return group;
    }
    return nullptr;
}
inline int enabledStages(const NativeReplaySceneGroup& group) {
    int count = 0;
    for (int i = 0; i < group.count; ++i)
        if (group.entries[i] && group.entries[i]->flags) ++count;
    return count;
}
inline const char* text(const NativeScoreString& name) {
    return name.characters && name.count > 0 ? name.characters : "";
}
inline void __fastcall bindTrackCameraPlayer(Catalog* base, void*, const void* player) {
    auto& catalog = *static_cast<NativeTrackCameraCatalog*>(base);
    if (!catalog.word40) return;
    for (int i = 0; i < catalog.pools.count; ++i) {
        auto* pool = catalog.pools.entries[i];
        pool->selected = nullptr;
        auto* group = findGroup(static_cast<NativeReplaySceneGate*>(pool->object), player);
        if (!group) continue;
        const int limit = enabledStages(*group);
        for (int j = 0; j < limit; ++j) {
            auto* stage = GameCameraStageAt(group, nullptr, j);
            if (stage && !::_stricmp(text(pool->name), text(stage->name))) {
                pool->selected = reinterpret_cast<NativeTrackCameraAnimation*>(stage);
                break;
            }
        }
    }
}
} // namespace track_catalog
} // namespace lrc::game
