#pragma once
#include "ConsoleRegistry.h"

namespace lrc::console {

// Console buffer and formatted output are separate native implementations.
// These adapters preserve their call order without assuming a graphics driver.
struct Output {
    void* context;
    void (*print)(void*, const char*);                  // 0067C0F0
    void (*formatString)(void*, const char*, const char*); // 0067C9CC
};

class CommandDispatcher {
public:
    CommandDispatcher(ProcessorRegistry& processors,
                      foundation::ContainerAllocator*& temporaryAllocator,
                      Output output) noexcept;
    std::uint32_t Execute(const char* command); // 0067D8C8

private:
    ProcessorRegistry& processors_;
    foundation::ContainerAllocator*& temporaryAllocator_;
    Output output_;
};

} // namespace lrc::console
