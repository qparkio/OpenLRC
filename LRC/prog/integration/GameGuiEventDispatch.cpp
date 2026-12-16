#include "GameGuiEventDispatch.h"
#include "GameGuiControlNodes.h"

namespace lrc::game {

std::int32_t DispatchGameGuiEvent(events::EventHubStorage& hub,
    events::EventRecord& event, events::EventHandlerNodeRecord* incomingSender,
    events::EventHubRuntime& runtime) {
    (void)incomingSender; //00701304 passes the current hub to every listener.

    //The verified core preserves reverse before/class/after traversal, captured
    //counts with live arrays, first canonical-name match, and the class pin
    //taken after before. Its normal/unwind cleanup rereads runtime.currentNames.
    //Listener result2 becomes0; the dynamic fallback result remains unchanged.
    //Invocation uses the typed delegate/fallback endpoints, never table tokens.
    return events::DispatchEvent(hub,event,runtime);
}

std::int32_t __fastcall GameGuiEventDispatchThunk(events::EventHubStorage* hub,
    void*, events::EventRecord* event,
    events::EventHandlerNodeRecord* incomingSender) {
    auto runtime=GameGuiControlNodeServices::Required().Runtime();
    return DispatchGameGuiEvent(*hub,*event,incomingSender,runtime);
}

NativeGameGuiEventDispatch GameGuiEventDispatchEntry() noexcept {
    //Both ABIs use ECX for hub and callee-clean the same two stack words. Only
    //the address of this compiled host thunk is converted, not native00701304.
    return reinterpret_cast<NativeGameGuiEventDispatch>(&GameGuiEventDispatchThunk);
}

}
