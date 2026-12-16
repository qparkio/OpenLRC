#pragma once
#include "GuiShortcuts.h"
#include <stdexcept>

namespace lrc::input {
// Original allocator failure paths can write at address 1 or beyond the old
// definition allocation. This exception identifies that unsafe native domain;
// it is not an invented successful native failure return.
class UnsafeGuiShortcutStorage final:public std::runtime_error {
public:explicit UnsafeGuiShortcutStorage(const char* path):std::runtime_error(path){}
};
struct GuiShortcutCreationBindings {
    void* context;
    foundation::ContainerAllocator* (*classAllocator)(void*); // 007A7E44
    bool (*allocationHasCapacity)(void*,foundation::ContainerAllocator&,void*,std::uint32_t); // allocator +1C
    void (*resizeInPlace)(void*,foundation::ContainerAllocator&,void*,std::uint32_t); // allocator +18; return ignored
    void (*setDiagnosticContext)(void*,const char*,std::int32_t); // 0079455C
    void (*diagnostic)(void*,const char* format,const char* group); // 0079429C
};
struct GuiShortcutCreationContext {
    GuiShortcutRuntime& runtime;
    foundation::ContainerAllocator*& objects; // current 009B6A30
    GuiShortcutCreationBindings bindings;
};
void RetainGuiShortcutDefinition(std::int32_t classId,GuiShortcutCreationContext&); // 006DB4C0
GuiShortcutSet* CreateGuiShortcutSet(const char* name,const std::int32_t* classes,std::int32_t classIdCount,GuiShortcutCreationContext&); // 006DAFF8
}
