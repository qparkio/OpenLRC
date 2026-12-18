#pragma once
// Shared ownership rules for the cutscene PropertiesAccess objects.
// These records live in the raceScene registry. Keep registration and release
// paired with that registry while other users still enter it from assembly.
#include "RaceCutscene.h"
#include "RaceObjects.h"
#include "integration/GameFoundationBridge.h"

namespace {
namespace film {
static_assert(sizeof(Access<Action>) == 0x14 && sizeof(PointAccess) == 0x2c);
static_assert(sizeof(TrackAccess) == 0x18 && offsetof(Track, properties) == 0x2c);
static_assert(offsetof(ActionMethods, properties) == 0x24);

template<class View>
void clearProperties(View*& slot) {
    auto* previous = slot;
    slot = nullptr;
    if (previous) releaseObject(previous);
}

template<class View, class Owner>
View* cachedProperties(View*& slot, Owner* owner, void** methods) {
    if (slot) return slot;
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    void* memory = heap->methods->allocate(heap, sizeof(View));
    if (!memory) return nullptr;

    auto* view = ::new(memory) View{};
    registerObject(view);
    auto& base = *reinterpret_cast<Access<Owner>*>(view);
    base.methods = methods;
    base.owner = owner;

    // Retain a temporary across assignment, which can release a previous
    // slot populated by a reentrant allocator or registry callback.
    retainObject(view);
    auto* previous = slot;
    slot = view;
    retainObject(view);
    if (previous) releaseObject(previous);
    releaseObject(view);
    return slot;
}

Access<Actor>* __fastcall actorProperties(Actor* actor) {
    return cachedProperties(actor->properties, actor, lrcVt_00a13ce0);
}
PointAccess* __fastcall pointProperties(Point* point) {
    return cachedProperties(point->properties, point, lrcVt_00a13dc0);
}
Access<Action>* __fastcall actionProperties(Action* action) {
    return cachedProperties(action->properties, action, lrcVt_00a13e40);
}
Access<Action>* __fastcall movingProperties(Action* action) {
    return cachedProperties(action->properties, action, lrcVt_00a13ec0);
}
TrackAccess* __fastcall trackProperties(Track* track) {
    return cachedProperties(track->properties, track, lrcVt_00a13f80);
}
Access<Channels>* __fastcall trackChannels(TrackAccess* view, void*, int i) {
    if (i != 2) return nullptr;
    return cachedProperties(view->channels, &view->base.owner->actions, lrcVt_00a14000);
}

void deleteStorage(void* memory, unsigned flags) {
    if (flags & 1u) lrc_score_host::releaseAnyMemory(memory);
}
void releaseString(NativeScoreString& name) {
    if (name.characters) name.allocator->methods->release(name.allocator, name.characters);
}
void __fastcall destroyProperties(void* view, void*, unsigned flags) {
    unregisterObject(view);
    deleteStorage(view, flags);
}
void __fastcall destroyTrackProperties(TrackAccess* view, void*, unsigned flags) {
    clearProperties(view->channels);
    destroyProperties(view, nullptr, flags);
}
void __fastcall destroyPoint(Point* point, void*, unsigned flags) {
    point->methods = reinterpret_cast<const PointMethods*>(lrcVt_00a13d60);
    releaseString(point->name);
    clearProperties(point->properties);
    deleteStorage(point, flags);
}
Action* __fastcall initializeAction(Action* action) {
    action->methods = reinterpret_cast<const ActionMethods*>(lrcVt_00a13c98);
    action->start = action->duration = 0;
    action->properties = nullptr;
    return action;
}
void __fastcall destroyAction(Action* action, void*, unsigned flags) {
    action->methods = reinterpret_cast<const ActionMethods*>(lrcVt_00a13c98);
    clearProperties(action->properties);
    deleteStorage(action, flags);
}
void __fastcall destroyMovingAction(Action* action, void*, unsigned flags) {
    action->methods = reinterpret_cast<const ActionMethods*>(lrcVt_00a13f40);
    releaseString(action->targetName);
    destroyAction(action, nullptr, flags);
}
void __fastcall destroyActorBase(Actor* actor, void*, unsigned flags) {
    actor->methods = reinterpret_cast<const ActorMethods*>(lrcVt_00a13208);
    deleteStorage(actor, flags);
}
void __fastcall destroySelection(NamedSelection* list, void*, unsigned flags) {
    list->methods = lrcVt_00a132e8;
    for (int i = 0; i < list->count; ++i) {
        const int id = list->names[i];
        if (id != -1) lrcGlobalNameRelease(classMap(), nullptr, id);
    }
    if (list->names) list->allocator->methods->release(list->allocator, list->names);
    list->methods = lrcVt_00a13208;
    deleteStorage(list, flags);
}
struct ActorList {
    void** methods;
    int capacity, count;
    Actor** entries;
};
Actor* __fastcall actorAt(const ActorList* list, void*, int index) {
    return index >= 0 && index < list->count ? list->entries[index] : nullptr;
}
const int* __fastcall listedActionClass(const void*, void*, int index) {
    if (index != 0) {
        auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(raceText_prog_engine_CutScenes_CutScenes_cpp, 0x5a1);
        diagnostics.FatalWithShutdown(raceText_req_class_number_d_while_action_num_d, index, 1);
        return nullptr;
    }
    return &raceEditor.get<int, 0x6350>();
}
Actor* __fastcall findSceneActor(const char* name) {
    auto& list = raceEditor.get<ActorList*, 0x638c>();
    if (!list) {
        auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(raceText_prog_engine_CutScenes_CutSceneActorList_cpp, 69);
        diagnostics.FatalWithShutdown(raceText_no_actor_list);
        if (!list) return nullptr;
    }
    using Find = int (__thiscall*)(ActorList*, const char*);
    // Name lookup can replace the active registry.
    const int index = reinterpret_cast<Find>(list->methods[7])(list, name);
    return list ? actorAt(list, nullptr, index) : nullptr;
}
} // namespace film
} // namespace
