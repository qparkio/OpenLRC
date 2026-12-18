#pragma once

#include <windows.h>
#include <cstddef>
#include <cstdint>

namespace launcher {

// Original 16-byte output record at 004055a0.
struct HardwareCapabilities {
    std::uint8_t available;
    std::uint8_t padding[3];
    std::uint32_t textureMemoryMiB;
    std::uint32_t maxAnisotropy;
    std::uint16_t pixelShaderVersion;
    std::uint8_t defaultHdr;
    std::uint8_t supportsHdrFormat;
};
static_assert(sizeof(HardwareCapabilities) == 16);
static_assert(offsetof(HardwareCapabilities, textureMemoryMiB) == 4);
static_assert(offsetof(HardwareCapabilities, maxAnisotropy) == 8);
static_assert(offsetof(HardwareCapabilities, pixelShaderVersion) == 12);

class HardwareProbe final {
public:
    static bool Detect(HWND focusWindow, HardwareCapabilities& output); // 004055a0.
};

} // namespace launcher
