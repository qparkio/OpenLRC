#pragma once
#include "ConsoleEvents.h"
#include "../ScriptSys/GameLuaRuntime.h"

namespace lrc::gui {
// Calls beyond the recovered initializer remain explicit. This is a host
// composition interface, not the native GUI singleton or its vtable layout.
struct ConsoleStartupBindings {
    void* context;
    ConsoleWidgetRecord* (*guiRoot)(void*); // 006FA724 singleton +4C
    void (*clearRootLuaLifetime)(void*,ConsoleWidgetRecord*); // byte +1A0
    void (*registerConsoleLua)(void*,lua_State*); // 0060FF50
    ConsoleWidgetRecord* (*findWidget)(void*,ConsoleWidgetRecord*,std::int32_t); // root +50
    ConsoleListRecord* (*findNode)(void*,ConsoleWidgetRecord*,std::int32_t); // root +48
    bool (*isListClass)(void*,ConsoleListRecord*,std::int32_t consumedClass); // node +0C
    events::EventHubStorage& (*eventHub)(void*,ConsoleWidgetRecord*); // widget +18 equivalent at 00701900
    ConsoleWidgetRecord* (*focusedWidget)(void*); // 005EAB24
    void (*dispatchWidgetEvent)(void*,ConsoleWidgetRecord*,events::EventRecord&,ConsoleWidgetRecord*);
    void (*hideRenderer)(void*,ConsoleRendererRecord&); // renderer virtual +14
    void* (*createShortcut)(void*,const char*,const std::int32_t*,std::int32_t classIdCount); // 006DAFF8
    void (*enableShortcut)(void*,void*); // 006DB87C
    void (*setDiagnosticContext)(void*,const char*,std::int32_t); // 0079455C
    void (*diagnostic)(void*,const char* format,const char* filename); // 0079429C
    events::EventCallback slideHandler; // 005CC580 typed adapter
    events::EventCallback forwardHandler; // 005CC094 -> handler virtual +04
};
struct ConsoleStartupContext {
    dagor::script::GameLuaRuntime& lua;
    dagor::script::GameLuaRegistrars registrars;
    foundation::ContainerAllocator*& strings; // 009B6A34, captured by temporary String
    foundation::GlobalNameMap*& widgetNames; // 009A1E2C
    foundation::GlobalNameMap*& eventNames; // 009A1E24
    foundation::GlobalNameMap*& nodeTypes; // 009A1E28
    std::int32_t& listClass; // 00934468
    std::int32_t& timeStepClass; // 009A1E18
    std::int32_t& handlerInputClass; // 009A1DFC
    std::int32_t& editorInputClass; // 009A1E00
    std::int32_t& rootInputClass; // 009A1DF0
    std::int32_t& coordinateClass; // 009A1DDC
    events::EventHubRuntime& hubRuntime;
    ConsoleStartupBindings bindings;
};
// Shared native callback 0042E3B0 is mov eax,1; ret 8. Arguments unread.
std::int32_t ConsumeConsoleEvent(void*,events::EventRecord&,events::EventHubStorage&);
void InitializeConsoleRenderer(ConsoleRendererRecord&,const char* configurationFile,ConsoleStartupContext&); // 005CC7C0
}
