#pragma once
#include "ConsoleDisplay.h"
#include "CommandDispatcher.h"

namespace lrc::console {
// Keeps the callback context alive while command execution uses the recovered
// display functions. It is an integration adapter, not another native body.
struct ConsoleOutputAdapter {
    ConsoleDisplayState& display;
    ConsoleFormatApi formatter;
    Output Callbacks() noexcept;
};
} // namespace lrc::console
