#pragma once
#include "UserInputEvents.h"

namespace lrc::input {
struct GuiShortcutButton {std::int32_t device,code;};
struct GuiShortcutChord {std::array<GuiShortcutButton,3> buttons;};
struct GuiShortcutDefinition {
    std::int32_t references; // nonzero enables lookup, including negative values
    foundation::RawStorage chords;
    foundation::ContainerAllocator* allocator;
    std::uint32_t untouched14;
};
struct GuiShortcutSet {
    char* name;
    foundation::RawStorage classes; // ClassIds also index the definition array
    foundation::ContainerAllocator* allocator;
};
static_assert(sizeof(GuiShortcutChord)==24 && sizeof(GuiShortcutDefinition)==24);
static_assert(sizeof(GuiShortcutSet)==20 && offsetof(GuiShortcutSet,classes)==4);
struct GuiShortcutRegistry {
    foundation::RawStorage definitions; // 009A1B28/2C/30
    foundation::ContainerAllocator* definitionAllocator; // 009A1B34
    foundation::RawStorage sets; // 009A1B38/3C/40, GuiShortcutSet* elements
    foundation::ContainerAllocator* setAllocator; // 009A1B44
    foundation::RawStorage enabled; // 009A1B48/4C/50, priority increases with index
    foundation::ContainerAllocator* enabledAllocator; // 009A1B54
};
struct GuiShortcutRuntime {
    GuiShortcutRegistry& registry;
    foundation::GlobalNameMap*& names; // current 009A1E24
    foundation::ContainerAllocator*& nameAllocator; // current 009B6A30
    InputEventTypes& types;
    InputDeviceProviders& devices;
    void* deletionContext;
    void (*deleteObject)(void*,GuiShortcutSet*); // 007A792C, object allocator boundary
};
// Caller owns the returned ClassId reference; -1 carries no reference.
std::int32_t FindGuiShortcut(const InputEvent&,GuiShortcutRuntime&); // 006DBA60
bool IsGuiShortcutPressed(std::int32_t classId,GuiShortcutRuntime&); // 006DBCD4, class not consumed
void EnableGuiShortcutSet(GuiShortcutSet*,GuiShortcutRuntime&); // 006DB87C, raises priority, removes all duplicates
void DisableGuiShortcutSet(GuiShortcutSet*,GuiShortcutRegistry&); // 006DB9E0, removes all duplicates
void RemoveGuiShortcutSet(GuiShortcutSet*,GuiShortcutRuntime&); // 006DB798
void DestroyGuiShortcutSet(GuiShortcutSet&,std::uint32_t flags,GuiShortcutRuntime&); // 006D991C
std::int32_t GuiShortcutSetCount(const GuiShortcutRegistry&); // 006DBD9C
const char* GuiShortcutSetName(const GuiShortcutRegistry&,std::int32_t index); // 006DBDA4, index valid
std::int32_t GuiShortcutSetClassCount(const GuiShortcutRegistry&,std::int32_t index); // 006DBDB0, index valid
}
