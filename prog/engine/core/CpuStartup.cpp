#include "CpuStartup.h"
#include <cstdio>
#include <cstring>
#include <intrin.h>

namespace lrc::core {
bool X86CpuInstructions::HasCpuId() {
    std::uint32_t changed;
    // Restore all incoming EFLAGS; the original tests only whether ID changes.
    __asm {
        pushfd
        pushfd
        pop eax
        mov ecx, eax
        xor eax, 00200000h
        push eax
        popfd
        pushfd
        pop eax
        popfd
        xor eax, ecx
        and eax, 00200000h
        mov changed, eax
    }
    return changed != 0;
}
CpuRegisters X86CpuInstructions::CpuId(std::uint32_t leaf) {
    int values[4]; __cpuid(values, static_cast<int>(leaf));
    return {static_cast<std::uint32_t>(values[0]), static_cast<std::uint32_t>(values[1]),
        static_cast<std::uint32_t>(values[2]), static_cast<std::uint32_t>(values[3])};
}
void InitializeCpuCapabilities(CpuStartupState& state, foundation::IniFileReader& files, CpuInstructions& cpu) {
    foundation::IniReader config;
    config.LoadFileAndSelect("game.cfg", "cpu", files);
    // This early return intentionally skips priority and command-line options.
    if (config.GetBool("nocpuid", false)) return;
    char vendor[13]{};
    std::uint32_t version = 0, features = 0;
    if (cpu.HasCpuId()) {
        const auto identity = cpu.CpuId(0);
        std::memcpy(vendor, &identity.ebx, 4);
        std::memcpy(vendor + 4, &identity.edx, 4);
        std::memcpy(vendor + 8, &identity.ecx, 4);
        const auto capabilities = cpu.CpuId(1);
        version = capabilities.eax;
        features = capabilities.edx;
    } else std::memcpy(vendor, "386/486", 8);
    // Exactly the base family/model fields: extended family/model bits are not
    // used by this executable. The fixed format fits the original buffer.
    std::sprintf(state.description.data(), "\"%.12s\" Family:%d Model:%d Stepping:%d", vendor,
        (version >> 8) & 15, (version >> 4) & 15, version & 15);
    if (features & (1u << 23)) std::strcat(state.description.data(), "  MMX");
    if (features & (1u << 25)) {
        std::strcat(state.description.data(), "  SSE");
        state.sseEnabled = 1;
    }
    if (features & (1u << 26)) std::strcat(state.description.data(), "  SSE2");
    bool allowSse = !config.GetBool("nosse", false);
    state.highPriority = config.GetBool("highpr", state.highPriority != 0) ? 1 : 0;
    for (std::int32_t i = 1; i < state.argumentCount; ++i) {
        const auto* option = state.arguments[i];
        if (*option != '/' && *option != '-') continue;
        ++option;
        if (::_stricmp(option, "sse") == 0) allowSse = true;
        else if (::_stricmp(option, "nosse") == 0) allowSse = false;
        else if (::_stricmp(option, "lowp") == 0) state.highPriority = 0;
        else if (::_stricmp(option, "highp") == 0) state.highPriority = 1;
    }
    // No SSE feature does not clear an existing enabled byte. Only disabling
    // the policy clears it; this matters for repeated initialization.
    if (!allowSse) state.sseEnabled = 0;
}
void RefreshCpuCapabilities(CpuStartupState& state, foundation::IniFileReader& files, CpuInstructions& cpu) {
    InitializeCpuCapabilities(state, files, cpu);
}
} // namespace lrc::core
