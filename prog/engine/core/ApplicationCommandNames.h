#pragma once
#include "ConsoleLifecycle.h"
#include "ConsoleRegistry.h"

namespace lrc::core {
// The main processor's +08 slot enumerates names; +0C is a distinct help
// callback. Its +10 command dispatcher is recovered separately.
struct CommandNameResize {
    void* context;
    std::uint32_t (*resizeInPlace)(void*, foundation::ContainerAllocator&, void*, std::uint32_t); // allocator +1C
};
struct InvalidCommandNameStorage { std::uint32_t address; };

void ConstructCommandName(console::ConsoleStoredString&, foundation::ContainerAllocator*&,
                          const char*); // shared String constructor 00569344
void AppendMainCommandNames(console::ConsoleStringArray&, foundation::ContainerAllocator*&,
                           CommandNameResize); // 006CC524
void DeleteMainConsoleProcessor(console::ProcessorRecord*, std::uint32_t flags,
                                foundation::ContainerAllocator&); // 006CBC90
}
