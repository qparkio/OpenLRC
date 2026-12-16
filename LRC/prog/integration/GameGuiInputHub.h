#pragma once
#include "GameFoundationBridge.h"
#include "core/RecoveredEvents.h"
#include "core/UserInputEvents.h"
#include "core/GuiInputSnapshots.h"
#include "gui/GuiWindowContainer.h"

namespace lrc::game {
// StdInputHub is distinct from GuiWindowContainer, although both allocate 5c.
// The first 38 bytes are the same recovered EventHub storage.
struct NativeGameGuiInputHub {
    events::EventHubStorage hub;
    union {std::uint32_t untouched38;struct {std::uint8_t luaOwned,preserved39[3];};};
    std::uint32_t buttonTimes[3]; //3c/40/44, timeGetTime at construction
    std::uint8_t doubleClick[3],preserved4b;
    float lastX,lastY; //4c/50
    std::int32_t doubleClickMilliseconds; //54,400
    float doubleClickDistance; //58,4
};
struct NativeGameGuiInputHubState {
    NativeGameGuiInputHub*& hub; //00933ba4
    foundation::RawStorage& windows; //00933ba8..bb0, shared input source registry
    std::int32_t& ownClass; //009a2258
    std::int32_t& baseClass; //009a2250
};
// The window dispatch provider is the canonical GuiWindowContainer owner. It
// accepts borrowed raw records, never interprets a host C++ object as 5c bytes.
struct GameGuiWindowDispatch {
    void* context;
    std::int32_t (*dispatch)(void*,gui::GuiWindowContainerRecord*,events::EventRecord&);
};
class GameGuiInputHubServices {
public:
    GameGuiInputHubServices(NativeGameGuiInputHubState,GameFoundationBridge&,
        foundation::GlobalNameMap*& eventNames,foundation::GlobalNameMap*& handlerNames,
        input::InputEventTypes&,events::EventHubRuntime&,GameGuiWindowDispatch);
    ~GameGuiInputHubServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiInputHubServices& Required();
    events::EventHubRuntime Runtime();
    NativeGameGuiInputHubState state;
    GameFoundationBridge& foundation;
    foundation::GlobalNameMap*& eventNames;
    foundation::GlobalNameMap*& handlerNames;
    input::InputEventTypes& eventTypes;
    events::EventHubRuntime& eventHub;
    GameGuiWindowDispatch windows;
};
NativeGameGuiInputHub* CreateGameGuiInputHub(); //005ca520 inline, allocation5c
void DestroyGameGuiInputHub(NativeGameGuiInputHub*,std::uint32_t); //005c9714
std::int32_t DispatchGameGuiInputHub(NativeGameGuiInputHub*,events::EventRecord&); //00701304
std::int32_t FallbackGameGuiInputHub(NativeGameGuiInputHub*,events::EventRecord&); //005cb5fc
std::uint32_t IsGameGuiInputHubClass(std::int32_t consumed); //005c9c98
std::int32_t* AcquireGameGuiInputHubClass(std::int32_t* output); //005c9dfc,hiddenout RET4
void PushGameGuiInputHub(lua_State*,NativeGameGuiInputHub*); //005c9e24
//005cb4bc takes ECX hub/EDX ClassId*. The remaining arguments are native
// borrowed timestamps/coordinates/class slots/flag, not independent state.
void ProcessGameGuiDoubleClick(NativeGameGuiInputHub*,std::int32_t*,std::uint32_t*,
    const input::GuiMouseCoordinates*,const std::int32_t* down,
    const std::int32_t* doubleDown,const std::int32_t* doubleUp,std::uint8_t*);
}
static_assert(sizeof(lrc::game::NativeGameGuiInputHub)==0x5c);
static_assert(offsetof(lrc::game::NativeGameGuiInputHub,buttonTimes)==0x3c);
static_assert(offsetof(lrc::game::NativeGameGuiInputHub,doubleClick)==0x48);
static_assert(offsetof(lrc::game::NativeGameGuiInputHub,lastX)==0x4c);
