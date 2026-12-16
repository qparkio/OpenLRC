#pragma once
#include "../core/ConsoleLifecycle.h"
#include <array>
#include <cstddef>

namespace lrc::gui {
// Observed widget prefix, not a claim that the entire GUI object is recovered.
// Coordinate words retain offset names until their common widget definitions
// are recovered. The original renderer reads/writes these exact fields.
struct ConsoleWidgetRecord {
    std::uint32_t virtualTable;
    std::array<std::uint8_t,0x44> opaque04;
    std::uint32_t field48;
    std::uint32_t opaque4C;
    float field50;
    std::array<std::uint8_t,0x30> opaque54;
    float field84;
    std::array<std::uint8_t,0x5c> opaque88;
    float fieldE4;
    std::array<std::uint8_t,0x10> opaqueE8;
    std::uint32_t flagsF8;
    ConsoleWidgetRecord* parentFC;
};
struct ConsoleListRecord {
    ConsoleWidgetRecord widget;
    std::array<std::uint8_t,0xb0> opaque100;
    console::ConsoleStringArray lines;
};
struct ConsoleRendererRecord {
    std::uint32_t handlerVirtualTable,handlerLuaWord;
    std::uint32_t rendererVirtualTable;
    void* luaState;
    ConsoleWidgetRecord* root;
    ConsoleWidgetRecord* handler;
    ConsoleWidgetRecord* editor;
    ConsoleWidgetRecord* previousFocus;
    ConsoleListRecord* list;
    std::int32_t toggleEventClass;
    void* shortcut;
    std::int32_t slideDirection;
    std::uint32_t slidePositionBits;
};
static_assert(sizeof(void*)==4,"Observed GUI prefixes are Win32 records");
static_assert(sizeof(ConsoleWidgetRecord)==0x100 && offsetof(ConsoleWidgetRecord,field84)==0x84);
static_assert(offsetof(ConsoleWidgetRecord,fieldE4)==0xe4 && offsetof(ConsoleWidgetRecord,parentFC)==0xfc);
static_assert(offsetof(ConsoleListRecord,lines)==0x1b0);
static_assert(sizeof(ConsoleRendererRecord)==52 && offsetof(ConsoleRendererRecord,list)==0x20);

// Explicit calls into the independently recoverable widget, focus, shortcut,
// and Lua lifetime systems. None is a fake successful GUI operation.
struct ConsoleRendererBindings {
    void* context;
    void (*removeShortcut)(void*,void*); // 006DB798
    void (*closeLua)(void*,void*); // 0061BFF0
    void (*appendListText)(void*,ConsoleListRecord*,const char*); // 00610F24
    void (*removeFirstListLine)(void*,ConsoleListRecord*); // 00611544
    void (*replaceListLines)(void*,ConsoleListRecord*,console::ConsoleStringArray&); // 00610BA0
    std::uint32_t (*visibility)(void*,ConsoleRendererRecord&); // renderer +18
    void (*activateChild)(void*,ConsoleWidgetRecord* parent,ConsoleWidgetRecord* child); // parent +28
    void (*setWidgetVisible)(void*,ConsoleWidgetRecord*,std::uint32_t); // 005DD9CC
    ConsoleWidgetRecord* (*focusedWidget)(void*); // 005EAB24
    void (*setFocusedWidget)(void*,ConsoleWidgetRecord*); // 005EA90C
    // Low byte is significant. This is allocator virtual +1C, a capacity
    // predicate; no pointer is manufactured from its return value.
    std::uint32_t (*allocationHasCapacity)(void*,foundation::ContainerAllocator&,void*,std::uint32_t);
};
ConsoleRendererRecord* ConstructConsoleRenderer(ConsoleRendererRecord&); // 005CC70C
void ShutdownConsoleRenderer(ConsoleRendererRecord&,const ConsoleRendererBindings&); // 005CC09C
void AppendConsoleRendererText(ConsoleRendererRecord&,const char*,const ConsoleRendererBindings&); // 005CC0BC
void ShowConsoleRenderer(ConsoleRendererRecord&,const ConsoleRendererBindings&); // 005CC0F0
void HideConsoleRenderer(ConsoleRendererRecord&,const ConsoleRendererBindings&); // 005CC154
bool IsConsoleRendererVisible(const ConsoleRendererRecord&); // 005CC184
float ConsoleRendererHeight(const ConsoleRendererRecord&); // 005CC1A8
void ExportConsoleRendererLines(ConsoleRendererRecord&,console::ConsoleStringArray&,const ConsoleRendererBindings&); // 005CC278
void ImportConsoleRendererLines(ConsoleRendererRecord&,console::ConsoleStringArray&,const ConsoleRendererBindings&); // 005CC488
}
