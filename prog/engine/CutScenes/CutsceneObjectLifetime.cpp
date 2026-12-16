#include "CutsceneObjectLifetime.h"

namespace lrc::cutscene {
namespace {

void releaseCachedOwner(foundation::DObject*& slot) {
    auto* previous = slot;
    slot = nullptr;
    if (previous != nullptr) {
        previous->Release();
    }
}

class NativeTrackAdapter final : public TrackOwnershipStorage {
public:
    NativeTrackAdapter(NativeTrackLifetimeStorage& storage, CutsceneLifetimeHost& host)
        : storage_(storage), host_(host) {}

    std::int32_t actionCount() const override {
        return storage_.actions.count;
    }

    void deleteAction(std::int32_t index) override {
        auto* action = storage_.actions.data[index];
        // Unlike shared DObject owner slots, these direct-delete slots remain
        // visible during the callback and are cleared only by Tab teardown.
        if (action != nullptr) {
            host_.deleteAction(host_.context, action);
        }
    }

    void releaseAndClearActionArray() override {
        releaseFinalActionArray();
        storage_.actions.data = nullptr;
        storage_.actions.count = 0;
        storage_.actions.capacity = 0;
    }

    void releaseCachedProperties() override {
        releaseCachedOwner(storage_.cachedProperties);
    }

    void releaseEndEvent() override {
        if (storage_.endEvent != -1) {
            host_.currentEventNames->Release(storage_.endEvent);
        }
    }

    void releaseStartEvent() override {
        if (storage_.startEvent != -1) {
            host_.currentEventNames->Release(storage_.startEvent);
        }
    }

    void releaseFinalActionArray() override {
        if (storage_.actions.data != nullptr) {
            auto* allocator = storage_.actions.allocator;
            allocator->release(allocator->context, storage_.actions.data);
        }
    }

private:
    NativeTrackLifetimeStorage& storage_;
    CutsceneLifetimeHost& host_;
};

class HostTrackAdapter final : public TrackOwnershipStorage {
public:
    HostTrackAdapter(Track& track, dagor::script::PropertyCache& properties)
        : track_(track), properties_(properties) {}

    std::int32_t actionCount() const override {
        return static_cast<std::int32_t>(track_.actions.size());
    }

    void deleteAction(std::int32_t index) override {
        auto* action = track_.actions[index].get();
        if (action != nullptr) {
            // The owning slot stays visible while the destructor runs, just
            // as the native direct virtual-delete slot does. A throwing or
            // reentrant ownership replacement requires a host policy.
            delete action;
            track_.actions[index].release();
        }
    }

    void releaseAndClearActionArray() override {
        std::vector<std::unique_ptr<SceneAction>>().swap(track_.actions);
    }

    void releaseCachedProperties() override {
        properties_.reset(nullptr, nullptr);
    }

    void releaseEndEvent() override {
        track_.endEvent.clear();
    }

    void releaseStartEvent() override {
        track_.startEvent.clear();
    }

    void releaseFinalActionArray() override {
        std::vector<std::unique_ptr<SceneAction>>().swap(track_.actions);
    }

private:
    Track& track_;
    dagor::script::PropertyCache& properties_;
};

template<class Target>
void initializeBinding(NativeCutscenePropertyBinding<Target>& binding, Target* target,
                       std::uint32_t dispatch, CutsceneLifetimeHost& host) {
    host.constructDObject(host.context, binding.object);
    binding.object.vtable = dispatch;
    binding.borrowedTarget = target;
    // Original DObject construction does not initialize the wrapper flag +0C.
}

} // namespace

void DestroyTrackOwnership(TrackOwnershipStorage& storage) {
    for (std::int32_t index = 0; index < storage.actionCount(); ++index) {
        storage.deleteAction(index);
    }
    storage.releaseAndClearActionArray();
    storage.releaseCachedProperties();
    storage.releaseEndEvent();
    storage.releaseStartEvent();
    storage.releaseFinalActionArray();
}

void DestroyHostTrack(Track& track, dagor::script::PropertyCache& properties) {
    HostTrackAdapter adapter(track, properties);
    DestroyTrackOwnership(adapter);
}

NativeActorLifetimeStorage& InitializeNativeActor(NativeActorLifetimeStorage& actor) {
    actor.dispatchToken = 0x00a13c98;
    actor.nameToken = 0;
    actor.preserved08 = 0;
    actor.cachedProperties = nullptr;
    return actor;
}

void DestroyNativeActor(NativeActorLifetimeStorage& actor) {
    actor.dispatchToken = 0x00a13c98;
    releaseCachedOwner(actor.cachedProperties);
}

void DestroyNativeTrack(NativeTrackLifetimeStorage& track, CutsceneLifetimeHost& host) {
    track.dispatchToken = 0x00a13c88;
    NativeTrackAdapter adapter(track, host);
    DestroyTrackOwnership(adapter);
}

void DeleteNativeTrack(NativeTrackLifetimeStorage& track, std::uint32_t flags,
                       CutsceneLifetimeHost& host) {
    DestroyNativeTrack(track, host);
    if ((flags & 1u) != 0) {
        host.releaseObjectStorage(host.context, &track);
    }
}

NativeActionPropertyBinding& InitializeActionProperties(NativeActionPropertyBinding& binding,
    SceneAction* action, CutsceneLifetimeHost& host) {
    initializeBinding(binding, action, 0x00a13e40, host);
    return binding;
}

NativePointPropertyBinding& InitializePointProperties(NativePointPropertyBinding& binding,
    PointKey* point, CutsceneLifetimeHost& host) {
    initializeBinding(binding, point, 0x00a13dc0, host);
    return binding;
}

NativeActionListPropertyBinding& InitializeActionListProperties(NativeActionListPropertyBinding& binding,
    dagor::animation::lifecycle::NativeTabStorage<SceneAction*>* actions,
    CutsceneLifetimeHost& host) {
    initializeBinding(binding, actions, 0x00a14000, host);
    return binding;
}

NativeTrackPropertyBinding& InitializeTrackProperties(NativeTrackPropertyBinding& binding,
                               NativeTrackLifetimeStorage* track, CutsceneLifetimeHost& host) {
    host.constructDObject(host.context, binding.base.object);
    binding.base.object.vtable = 0x009e7a40;
    binding.base.object.vtable = 0x00a13f80;
    binding.base.borrowedTarget = track;
    binding.cachedActionList = nullptr;
    return binding;
}

} // namespace lrc::cutscene
