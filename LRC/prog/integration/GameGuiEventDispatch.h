#pragma once

#include "core/RecoveredEvents.h"

namespace lrc::events {
struct EventHandlerNodeRecord;
}

namespace lrc::game {

//00701304: ECX=Hub, two stack arguments (event,sender), EAX=result, RET8.
//The native table token identifies the object; it is never a host code address.
using NativeGameGuiEventDispatch = std::int32_t (__thiscall *)(
    events::EventHubStorage*, events::EventRecord*, events::EventHandlerNodeRecord*);

std::int32_t DispatchGameGuiEvent(events::EventHubStorage&,
    events::EventRecord&, events::EventHandlerNodeRecord* incomingSender,
    events::EventHubRuntime&);

//EDX is unused so this host thunk also accepts the native thiscall boundary.
//The existing GUI controls owner supplies the runtime and live name-map cell.
std::int32_t __fastcall GameGuiEventDispatchThunk(events::EventHubStorage*,
    void* unusedEDX, events::EventRecord*,
    events::EventHandlerNodeRecord* incomingSender);

NativeGameGuiEventDispatch GameGuiEventDispatchEntry() noexcept;

}
