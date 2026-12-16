#pragma once
#include "RecoveredAccelerators.h"

namespace lrc::input {
// Native localization tokens are reference-counted handles. These adapters
// preserve scope/acquire/read/release ordering without claiming that the
// separate 006DCB6C..006DE4BC catalog implementation is recovered here.
struct AcceleratorLocalization {
    void* context;
    void (*selectScope)(void*, const char*, bool create);
    std::uint32_t (*acquire)(void*, const char*, bool create);
    const char* (*text)(void*, std::uint32_t token);
    void (*release)(void*, std::uint32_t token);
};
void SelectAcceleratorLocalizationScope(AcceleratorRuntime&, AcceleratorGroupRecord&, AcceleratorLocalization&); // 0073FF5C
void CopyAcceleratorGroupTitle(AcceleratorLocalization&, foundation::StringBuffer&); // 0073FF84
bool CopyAcceleratorCommandTitle(AcceleratorRuntime&, AcceleratorGroupRecord&, std::uint32_t command,
    AcceleratorLocalization&, foundation::StringBuffer&); // 007400B4
bool CopyAcceleratorCommandShortTitle(AcceleratorRuntime&, AcceleratorGroupRecord&, std::uint32_t command,
    AcceleratorLocalization&, foundation::StringBuffer&); // 0074020C

struct AcceleratorHintRecord { std::uint32_t virtualTable; AcceleratorEventId event; };
static_assert(sizeof(AcceleratorHintRecord) == 8);
AcceleratorHintRecord* ConstructAcceleratorHint(AcceleratorHintRecord&, AcceleratorEventId); // 0074039C
bool IsAcceleratorHintType(std::uint32_t type); // 00740630
struct AcceleratorHintDisplay {
    void* context;
    void (*selectGroupScope)(void*, AcceleratorGroupRecord&); // dynamic group +04
    std::uint32_t (*copyShortTitle)(void*, AcceleratorGroupRecord&, std::int32_t command, foundation::StringBuffer&); // +0C, only low result byte used
    void (*setPosition)(void*, float x, float y); // 00693560
    void (*setLineStart)(void*, float x); // 00693530
    void (*setColor)(void*, std::uint32_t); // 00693810
    void (*drawText)(void*, const char*); // 006957F4
};
void DrawAcceleratorHint(const AcceleratorHintRecord&, AcceleratorRuntime&, foundation::ContainerAllocator& strings,
    AcceleratorHintDisplay&, float x, float y); // 007403B0

enum class AcceleratorExitOperation { ReleaseGroups, ReleaseBindings };
struct AcceleratorStartupBindings {
    void* context;
    foundation::ContainerAllocator& (*defaultAllocator)(void*); // 007A7E38
    void (*registerExit)(void*, AcceleratorExitOperation); // 007BE280
};
struct AcceleratorStartupState {
    std::uint32_t state; // 009B27D0
    std::array<std::uint32_t, 29> commandValues; // 009B27D4..009B2844
};
void InitializeAccelerators(AcceleratorRuntime&, AcceleratorStartupState&, AcceleratorStartupBindings&); // 00740648
void ReleaseAcceleratorGroupsAtExit(AcceleratorRuntime&); // 007407C8; leaves raw words unchanged
void ReleaseAcceleratorBindingsAtExit(AcceleratorRuntime&); // 007407E0; leaves raw words unchanged
}
