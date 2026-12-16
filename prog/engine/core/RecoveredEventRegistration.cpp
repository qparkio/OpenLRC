#include "RecoveredEventRegistration.h"

namespace lrc::events {
namespace {
constexpr const char* kNames[] = {
    "RECALC_GUI_RECT_EVENT", "RENDER_GUI_NODE_EVENT", "GUI_HIDE_EVENT", "GUI_UNHIDE_EVENT",
    "GUI_MOUSE_EVENT", "GUI_PROCESS_MOUSE_EVENT", "SET_MOUSE_CAPTURE_EVENT", "RELEASE_MOUSE_CAPTURE_EVENT",
    "GUI_KEYBOARD_EVENT", "GUI_PROCESS_KEYBOARD_EVENT", "GUI_JOYSTICK_EVENT", "SET_KEYBOARD_FOCUS_EVENT",
    "RELEASE_KEYBOARD_FOCUS_EVENT", "GUI_HILITE_ON_EVENT", "GUI_HILITE_OFF_EVENT", "TIMESTEP_EVENT",
    "EVENT_HUB_PRE_LIST", "EVENT_HUB_OTHER_LIST"
};
static_assert(sizeof(kNames) / sizeof(kNames[0]) == static_cast<unsigned>(HierarchyEventName::Count));
void AtExit(void* parameter) {
    auto& binding = *static_cast<EventHierarchyState::ExitBinding*>(parameter);
    ReleaseHierarchyEventType(*binding.state, binding.name);
}
}
const char* HierarchyEventClassName(HierarchyEventName name) {return kNames[static_cast<unsigned>(name)];}
void InitializeEventHierarchy(EventHierarchyState& state) {
    state.initializationWords[0] = 0;
    state.initializationWords[1] = 1;
    if (!state.guiNames) {
        auto& allocator = state.allocators.objectAllocator(state.allocators.context);
        auto* record = static_cast<foundation::GlobalNameStorage*>(allocator.allocate(allocator.context, sizeof(foundation::GlobalNameStorage)));
        if (record) {
            auto& records = state.allocators.objectAllocator(state.allocators.context);
            foundation::ConstructGlobalNameStorage(*record, "GuiGlobalNameMap", records);
        }
        state.guiNames = record;
        state.guiRecordOwner = &allocator;
        // A failed auxiliary map allocation does not stop class registration.
    }
    // The first class has two native consecutive null checks. The first failed
    // allocation is retried once; subsequent Require calls have one attempt.
    if (!state.eventNames.Get()) state.eventNames.TryRequire();
    for (unsigned index = 0; index < static_cast<unsigned>(HierarchyEventName::Count); ++index) {
        const auto name = static_cast<HierarchyEventName>(index);
        state.ids[index] = state.eventNames.Require().Acquire(HierarchyEventClassName(name));
        auto& binding = state.exits[index];
        binding = {&state, name};
        if (state.exitRegistration.add)
            state.exitRegistration.add(state.exitRegistration.context, AtExit, &binding);
    }
}
void ReleaseHierarchyEventType(EventHierarchyState& state, HierarchyEventName name) {
    const auto id = state.ids[static_cast<unsigned>(name)];
    if (id == -1) return;
    auto* map = state.eventNames.Get();
    if (!map) throw foundation::StreamError("native Event hierarchy exit requires the name singleton");
    map->Release(id); // native leaves the stored global ID unchanged
}
void DestroyHierarchyGuiNames(EventHierarchyState& state) {
    if (!state.guiNames) return;
    auto& storage = *state.guiNames;
    for (std::int32_t i = 0; i < storage.entries.count; ++i)
        foundation::DestroyGlobalNameEntry(reinterpret_cast<foundation::GlobalNameEntry*>(storage.entries.data)[i]);
    if (storage.entries.data) storage.entryAllocator->release(storage.entryAllocator->context, storage.entries.data);
    if (storage.freeIds.data) storage.freeIdAllocator->release(storage.freeIdAllocator->context, storage.freeIds.data);
    state.guiRecordOwner->release(state.guiRecordOwner->context, state.guiNames);
    state.guiNames = nullptr;
}
} // namespace lrc::events
