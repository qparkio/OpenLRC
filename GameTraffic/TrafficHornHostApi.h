#pragma once

#include <cstdint>

namespace lrc::traffic {
// Win32 C ABI. The car handle is borrowed from the currently active host.
// State is 0 (stop) or 1 (start), and a nonzero result means handled.
using SetHornV1 = std::int32_t (__cdecl*)(void*, std::int32_t);
inline constexpr char SetHornV1Export[] = "LrcSetTrafficHornV1";
}
