#pragma once
#include "ConsoleRegistry.h"
#include "ConsoleDisplay.h"

namespace lrc::console {
struct ConsoleHelpContext {
    ProcessorRegistry& processors;
    foundation::ContainerAllocator*& temporaryAllocator;
    void* callbackContext;
    std::uint32_t (*help)(void*,Processor&,char* const*,std::int32_t); // native +0C
    ConsoleDisplayState& display;
    ConsoleFormatApi formatter;
};
// The low byte consumes the request; the complete last callback word returns.
std::uint32_t QueryConsoleHelp(ConsoleHelpContext&,const char* command); // 0067CA4C
}
