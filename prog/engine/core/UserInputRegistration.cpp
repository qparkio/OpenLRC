#include "UserInputRegistration.h"

namespace lrc::input {
namespace {
constexpr const char* kEventNames[] = {
    "STD_PC_INPUT_EVENT", "MOUSE_MOVE_EVENT", "MOUSE_LBDOWN_EVENT", "MOUSE_RBDOWN_EVENT", "MOUSE_MBDOWN_EVENT",
    "MOUSE_LBUP_EVENT", "MOUSE_RBUP_EVENT", "MOUSE_MBUP_EVENT", "MOUSE_WHEEL_UP_EVENT", "MOUSE_WHEEL_DOWN_EVENT",
    "MOUSE_LB_DBLDOWN_EVENT", "MOUSE_RB_DBLDOWN_EVENT", "MOUSE_MB_DBLDOWN_EVENT",
    "MOUSE_LB_DBLUP_EVENT", "MOUSE_RB_DBLUP_EVENT", "MOUSE_MB_DBLUP_EVENT",
    "KEYBOARD_UP_EVENT", "KEYBOARD_DOWN_EVENT", "KEYBOARD_REPEAT_EVENT",
    "JOYSTICK_BUTTON_DOWN_EVENT", "JOYSTICK_BUTTON_UP_EVENT", "JOYSTICK_INPUT_EVENT"
};
static_assert(sizeof(kEventNames) / sizeof(kEventNames[0]) == static_cast<unsigned>(InputEventName::Count));
void ReleaseAtExit(void* parameter) {
    auto& binding = *static_cast<InputRegistrationState::ExitBinding*>(parameter);
    ReleaseInputEventType(*binding.state, binding.name);
}
}
InputEventNameMap::InputEventNameMap(InputNameAllocators allocators, foundation::GlobalNameCallbacks diagnostics)
    : allocators_(allocators), diagnostics_(diagnostics) {}
InputEventNameMap::~InputEventNameMap() {
    map_.reset();
    if (storage_) recordOwner_->release(recordOwner_->context, storage_);
}
foundation::GlobalNameMap& InputEventNameMap::Require() {
    auto* map = TryRequire();
    if (!map) throw foundation::StreamError("native event-name singleton allocation failed before Acquire");
    return *map;
}
foundation::GlobalNameMap* InputEventNameMap::TryRequire() {
    if (!storage_) {
        auto& allocator = allocators_.objectAllocator(allocators_.context);
        auto* record = static_cast<foundation::GlobalNameStorage*>(allocator.allocate(allocator.context, sizeof(foundation::GlobalNameStorage)));
        if (record) {
            // The allocator provider is looked up again after allocation,
            // matching the original constructor's captured Tab allocator.
            auto& records = allocators_.objectAllocator(allocators_.context);
            foundation::ConstructGlobalNameStorage(*record, "EventClassGlobalNameMap", records);
        }
        storage_ = record;
        recordOwner_ = &allocator;
        if (!record) return nullptr;
        map_ = std::make_unique<foundation::GlobalNameMap>(*record,
            allocators_.stringAllocator(allocators_.context), diagnostics_);
    }
    map_->SetStringAllocator(allocators_.stringAllocator(allocators_.context));
    return map_.get();
}
const char* InputEventTypeName(InputEventName name) {return kEventNames[static_cast<unsigned>(name)];}
void InitializeInputEventTypes(InputRegistrationState& state) {
    state.initializationWords[0] = 0;
    state.initializationWords[1] = 1;
    state.messages.registeredMouseMoveType = &state.types.ids[static_cast<unsigned>(InputEventName::MouseMove)];
    for (unsigned index = 0; index < static_cast<unsigned>(InputEventName::Count); ++index) {
        const auto name = static_cast<InputEventName>(index);
        const auto id = state.names.Require().Acquire(InputEventTypeName(name));
        state.types.ids[index] = id;
        if (name == InputEventName::MouseMove) state.messages.mouseMoveType = id;
        auto& binding = state.exits[index];
        binding = {&state, name};
        if (state.exitRegistration.add)
            state.exitRegistration.add(state.exitRegistration.context, ReleaseAtExit, &binding);
    }
    // Original startup overwrites these globals without deleting old objects.
    state.messages.buffer = nullptr;
    state.messages.lockCell = nullptr;
}
void ReleaseInputEventType(InputRegistrationState& state, InputEventName name) {
    const auto id = state.types[name];
    if (id == -1) return;
    auto* map = state.names.Get();
    if (!map) throw foundation::StreamError("native event-name exit requires an initialized singleton");
    map->Release(id);
}
} // namespace lrc::input
