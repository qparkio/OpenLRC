#pragma once
#include "../recovery/foundation_ini.h"
#include <array>

namespace lrc::core {
struct CpuRegisters { std::uint32_t eax, ebx, ecx, edx; };
class CpuInstructions {
public:
    virtual ~CpuInstructions() = default;
    virtual bool HasCpuId() = 0; // ability to toggle EFLAGS.ID
    virtual CpuRegisters CpuId(std::uint32_t leaf) = 0;
};
class X86CpuInstructions final : public CpuInstructions {
public:
    bool HasCpuId() override;
    CpuRegisters CpuId(std::uint32_t) override;
};
struct CpuStartupState {
    std::array<char, 128>& description; // string at 009A1160, before HWND 009A11E0
    std::uint8_t& sseEnabled; // 009A1208
    std::uint8_t& highPriority; // 009A2260, shared with application window policy
    std::int32_t& argumentCount; // 009B6F84
    const char* const*& arguments; // 009B6F88, executable argument at index zero
};
void InitializeCpuCapabilities(CpuStartupState&, foundation::IniFileReader&, CpuInstructions&); // 00702D14
void RefreshCpuCapabilities(CpuStartupState&, foundation::IniFileReader&, CpuInstructions&); // 00702FD4 tail alias
} // namespace lrc::core
