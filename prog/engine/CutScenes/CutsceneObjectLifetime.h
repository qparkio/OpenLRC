#pragma once

#include "RecoveredTracks.h"
#include "../include/anim_v20/AnimStateNativeStorage.h"
#include "../recovery/foundation_global_names.h"

namespace lrc::cutscene {

// Native storage is an allocator/ABI view, rather than the owning host Track.
struct NativeActorLifetimeStorage {
    std::uint32_t dispatchToken;
    std::uint32_t nameToken;
    std::uint32_t preserved08;
    foundation::DObject* cachedProperties;
};

struct NativeTrackLifetimeStorage {
    std::uint32_t dispatchToken;
    float currentTime;
    dagor::animation::lifecycle::NativeTabStorage<SceneAction*> actions;
    float duration;
    std::int32_t startEvent;
    std::int32_t endEvent;
    std::uint8_t looping;
    std::uint8_t active;
    std::uint16_t preserved26;
    NativeActorLifetimeStorage* borrowedActor;
    foundation::DObject* cachedProperties;
};

template<class Target>
struct NativeCutscenePropertyBinding {
    foundation::DObject32 object;
    std::uint32_t preservedLuaWrapperFlag;
    Target* borrowedTarget;
};

using NativeActionPropertyBinding = NativeCutscenePropertyBinding<SceneAction>;
using NativePointPropertyBinding = NativeCutscenePropertyBinding<PointKey>;
using NativeActionListPropertyBinding = NativeCutscenePropertyBinding<
    dagor::animation::lifecycle::NativeTabStorage<SceneAction*>>;

struct NativeTrackPropertyBinding {
    NativeCutscenePropertyBinding<NativeTrackLifetimeStorage> base;
    foundation::DObject* cachedActionList;
};

struct CutsceneLifetimeHost {
    void* context;
    void (*constructDObject)(void*, foundation::DObject32&);
    void (*deleteAction)(void*, SceneAction*);
    void (*releaseObjectStorage)(void*, void*);
    foundation::GlobalNameMap*& currentEventNames;
};

// Both native and host containers expose this single forward teardown order.
class TrackOwnershipStorage {
public:
    virtual ~TrackOwnershipStorage() = default;
    virtual std::int32_t actionCount() const = 0;
    virtual void deleteAction(std::int32_t index) = 0;
    virtual void releaseAndClearActionArray() = 0;
    virtual void releaseCachedProperties() = 0;
    virtual void releaseEndEvent() = 0;
    virtual void releaseStartEvent() = 0;
    virtual void releaseFinalActionArray() = 0;
};

void DestroyTrackOwnership(TrackOwnershipStorage&);
void DestroyHostTrack(Track&, dagor::script::PropertyCache&);
NativeActorLifetimeStorage& InitializeNativeActor(NativeActorLifetimeStorage&); // 00808900
void DestroyNativeActor(NativeActorLifetimeStorage&); // 00803D14
void DestroyNativeTrack(NativeTrackLifetimeStorage&, CutsceneLifetimeHost&); // 00804354
void DeleteNativeTrack(NativeTrackLifetimeStorage&, std::uint32_t flags,
                       CutsceneLifetimeHost&); // 0080C390
NativeActionPropertyBinding& InitializeActionProperties(NativeActionPropertyBinding&, SceneAction*,
                                                       CutsceneLifetimeHost&); // 00804298
NativePointPropertyBinding& InitializePointProperties(NativePointPropertyBinding&, PointKey*,
                                                     CutsceneLifetimeHost&); // 00807448
NativeActionListPropertyBinding& InitializeActionListProperties(NativeActionListPropertyBinding&,
    dagor::animation::lifecycle::NativeTabStorage<SceneAction*>*,
    CutsceneLifetimeHost&); // 00809438
NativeTrackPropertyBinding& InitializeTrackProperties(NativeTrackPropertyBinding&,
    NativeTrackLifetimeStorage*, CutsceneLifetimeHost&); // 0080457C

#if INTPTR_MAX == INT32_MAX
static_assert(sizeof(NativeActorLifetimeStorage) == 16);
static_assert(sizeof(NativeTrackLifetimeStorage) == 0x30);
static_assert(offsetof(NativeTrackLifetimeStorage, actions) == 8);
static_assert(offsetof(NativeTrackLifetimeStorage, cachedProperties) == 0x2c);
static_assert(sizeof(NativeActionPropertyBinding) == 0x14);
static_assert(sizeof(NativeTrackPropertyBinding) == 0x18);
#endif

} // namespace lrc::cutscene
