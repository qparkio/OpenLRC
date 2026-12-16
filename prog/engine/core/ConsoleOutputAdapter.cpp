#include "ConsoleOutputAdapter.h"

namespace lrc::console {
Output ConsoleOutputAdapter::Callbacks() noexcept {
    return {this,
        [](void* context, const char* text) {
            auto& adapter = *static_cast<ConsoleOutputAdapter*>(context);
            WriteConsoleText(adapter.display, text);
        },
        [](void* context, const char* format, const char* argument) {
            auto& adapter = *static_cast<ConsoleOutputAdapter*>(context);
            PrintConsole(adapter.display, adapter.formatter, format, argument);
        }};
}
} // namespace lrc::console
