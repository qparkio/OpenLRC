#pragma once
#include "RecoveredAccelerators.h"
#include "../recovery/foundation_ini.h"
#include "../recovery/foundation_ini_writer.h"

namespace lrc::input {
struct AcceleratorConfiguration {
    foundation::IniFileReader& reader;
    foundation::IniWriterFiles& writer;
    foundation::ContainerAllocator*& temporaryAllocator; // current 009B6A28, captured for each list
    std::uint8_t& savesDisabled; // original 009A1228
    // Native allocator virtual +18 shrinks the same block; the returned value
    // is ignored and +08 getSize is called with the original pointer.
    void (*resizeInPlace)(void* allocatorContext, void* block, std::uint32_t bytes);
};
void RegisterAcceleratorGroup(AcceleratorRuntime&, AcceleratorConfiguration&, AcceleratorGroupRecord*); // 0073EAF8
void LoadAcceleratorGroup(AcceleratorRuntime&, AcceleratorConfiguration&, AcceleratorGroupRecord&); // 0073ECF8
void UnregisterAcceleratorGroups(AcceleratorRuntime&, AcceleratorConfiguration&, AcceleratorEventId, bool save); // 0073F384
void UnregisterAcceleratorGroup(AcceleratorRuntime&, AcceleratorConfiguration&, AcceleratorGroupRecord*, bool save); // 0073F3F0
void SaveDirtyAcceleratorGroups(AcceleratorRuntime&, AcceleratorConfiguration&); // 0073FB40
void SaveAcceleratorGroup(AcceleratorRuntime&, AcceleratorConfiguration&, AcceleratorGroupRecord&); // 0073FB7C
}
