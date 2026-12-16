#pragma once
#include "ApplicationStartup.h"
#include "CommandFiles.h"
#include "../recovery/foundation_ini.h"

namespace lrc::core {

struct ApplicationConsoleState {
    console::ProcessorRecord*& mainProcessor; // 009A19E0
    std::int32_t& argumentCount;              // 009B6F84
    const char* const*& arguments;            // 009B6F88
    const char*& autoexec;                    // 009A19F0, null selects game.cfg
};
struct ConsoleExecution {
    void* context;
    void (*command)(void*, const char*); // 0067D8C8
    void (*file)(void*, const char*);    // 0067D79C
};
struct MainCommandHandler {
    void* context;
    std::uint32_t (*execute)(void*, char* const*, std::int32_t); // 006CF4FC
};

// Explicit composition of the two recovered console execution bodies.
struct ApplicationConsoleExecution {
    console::CommandDispatcher& commands;
    console::CommandFileAccess files;
    foundation::ContainerAllocator*& temporaryAllocator;
    console::Output output;
    ConsoleExecution Callbacks() noexcept;
};

class ApplicationConsole {
public:
    ApplicationConsole(ApplicationConsoleState, foundation::ContainerAllocator*&,
        console::ProcessorRegistry&, foundation::IniFileReader&, ConsoleExecution, MainCommandHandler);
    void Initialize(); // 006D024C
    bool Shutdown();  // 006D0364: removes processor, preserves global pointer
    MainModuleCallbacks Callbacks() noexcept;
    console::Processor* Binding(console::ProcessorRecord*);
private:
    ApplicationConsoleState state_;
    foundation::ContainerAllocator*& allocator_;
    console::ProcessorRegistry& processors_;
    foundation::IniFileReader& configurationFiles_;
    ConsoleExecution execution_;
    MainCommandHandler handler_;
    std::vector<std::unique_ptr<console::Processor>> bindings_;
};
} // namespace lrc::core
