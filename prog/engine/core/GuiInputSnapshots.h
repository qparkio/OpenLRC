#pragma once
#include "UserInputDrivers.h"
#include <array>

namespace lrc::input {
struct GuiSnapshotHeader {std::uint32_t virtualTable;};
struct GuiKeyboardSnapshot {
    GuiSnapshotHeader header;
    std::array<std::uint32_t, 8> keys;
    std::uint32_t flags;
    void* driver;
};
struct GuiMousePayload {
    std::uint32_t buttons;
    float x, y;
    std::array<std::uint32_t, 3> additional;
};
struct GuiMouseSnapshot {GuiSnapshotHeader header; GuiMousePayload state; void* driver;};
struct GuiMouseCoordinates {float x, y;};
static_assert(sizeof(GuiKeyboardSnapshot) == 44);
static_assert(offsetof(GuiKeyboardSnapshot, flags) == 36);
static_assert(sizeof(GuiMousePayload) == 24 && sizeof(GuiMouseSnapshot) == 32);

GuiKeyboardSnapshot* ReadGuiKeyboardSnapshot(foundation::ByteInput&, void* driver,
    foundation::ContainerAllocator&); // 00761944
GuiMouseSnapshot* ReadGuiMouseSnapshot(foundation::ByteInput&, void* driver,
    foundation::ContainerAllocator&); // 00761E40
std::uint32_t GuiKeyboardSnapshotButton(const GuiKeyboardSnapshot&, std::int32_t); // 00761848
std::uint32_t GuiMouseSnapshotButton(const GuiMouseSnapshot&, std::int32_t); // 00761DD4
GuiMouseCoordinates& GuiMouseSnapshotPosition(const GuiMouseSnapshot&, GuiMouseCoordinates&); // 00761DF0
void DeleteGuiSnapshot(GuiSnapshotHeader&, std::uint32_t flags, foundation::ContainerAllocator&); // 007617C4

// Semantic ownership adapters used by the recovered input-event dispatcher.
// The raw records above keep native layout; the host virtual interfaces never
// pretend their C++ vtables are callable pointers from the original executable.
ButtonState* OwnGuiKeyboardSnapshot(GuiKeyboardSnapshot*, foundation::ContainerAllocator& globalDelete);
ButtonState* OwnGuiMouseSnapshot(GuiMouseSnapshot*, foundation::ContainerAllocator& globalDelete);
// Typed host endpoints for aggregate +08 event state. They read the complete
// original payload instead of synthesizing modifier/button bits from Button().
// A foreign or live driver is rejected; its own typed driver adapter is used.
std::uint32_t GetGuiKeyboardSnapshotFlags(ButtonState&);
std::uint32_t GetGuiMouseSnapshotButtons(ButtonState&);
} // namespace lrc::input
