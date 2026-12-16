#pragma once
#include "UserInputEvents.h"
#include <memory>

namespace lrc::input {
struct InputNameAllocators {
    void* context;
    foundation::ContainerAllocator& (*objectAllocator)(void*); // GetMemoryManager2, 007A7E38
    foundation::ContainerAllocator& (*stringAllocator)(void*); // current 009B6A34
};
// Owns the actual 36-byte global map record. The C++ wrapper supplies typed
// operations over that record; it is not a second, unused native allocation.
class InputEventNameMap {
public:
    InputEventNameMap(InputNameAllocators, foundation::GlobalNameCallbacks);
    ~InputEventNameMap(); // host process-owner cleanup; not a native entry claim
    InputEventNameMap(const InputEventNameMap&) = delete;
    InputEventNameMap& operator=(const InputEventNameMap&) = delete;
    foundation::GlobalNameMap& Require();
    foundation::GlobalNameMap* TryRequire(); // nullable lazy construction used by Event hierarchy's first-call retry
    foundation::GlobalNameMap* Get() const {return map_.get();}
    foundation::GlobalNameStorage* Storage() const {return storage_;} // 009A1E24
private:
    InputNameAllocators allocators_;
    foundation::GlobalNameCallbacks diagnostics_;
    foundation::GlobalNameStorage* storage_ = nullptr;
    foundation::ContainerAllocator* recordOwner_ = nullptr;
    std::unique_ptr<foundation::GlobalNameMap> map_;
};

struct InputRegistrationState {
    std::uint32_t initializationWords[2]{}; // 009A1968 / 009A196C, initialized to 0 / 1
    InputEventTypes& types;
    MessageBufferRuntime& messages;
    InputEventNameMap& names;
    DriverExitRegistration exitRegistration;
    struct ExitBinding {InputRegistrationState* state; InputEventName name;};
    std::array<ExitBinding, static_cast<unsigned>(InputEventName::Count)> exits{};
};
void InitializeInputEventTypes(InputRegistrationState&); // 006CAA50
// Native static destructors 006CB884..006CBA7C, in InputEventName order.
void ReleaseInputEventType(InputRegistrationState&, InputEventName);
const char* InputEventTypeName(InputEventName);
} // namespace lrc::input
