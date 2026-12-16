#pragma once
#include <cstdint>

namespace lrc::game {
//Diagnostic count for the explicit unavailable editor branch. These bindings
//are outside the native factory/placement path and must remain uncalled there.
std::uint32_t GameEditorEnvironmentUnavailableCallCount() noexcept;
}
