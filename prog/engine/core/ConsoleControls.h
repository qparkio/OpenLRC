#pragma once
#include "ConsoleHistory.h"
#include "../recovery/foundation_ini_writer.h"

namespace lrc::console {
struct ConsoleVisibilityApi {
    void* context;
    std::uint32_t (*show)(void*,ConsoleDisplayTarget*); // renderer +10
    std::uint32_t (*hide)(void*,ConsoleDisplayTarget*); // renderer +14
    std::uint32_t (*visible)(void*,ConsoleDisplayTarget*); // renderer +18
};
struct ConsoleControlsContext {
    ConsoleDisplayState& display;
    ConsoleHistoryContext& history;
    float& slideSpeed; // 0092CFE0
    foundation::IniWriterFiles& files;
    foundation::FormatWorkspace& formatting;
    ConsoleVisibilityApi renderer;
};
std::uint32_t ShowConsole(ConsoleControlsContext&); // 0067DB90
std::uint32_t SaveHistoryAndHideConsole(ConsoleControlsContext&); // 0067DB9C
std::uint32_t IsConsoleVisible(ConsoleControlsContext&); // 0067DD98
float ConsoleSlideSpeed(const ConsoleControlsContext&); // 0067DDA4
}
