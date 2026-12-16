#include "ApplicationConsole.h"

namespace lrc::core {
ConsoleExecution ApplicationConsoleExecution::Callbacks() noexcept {
    return {this,
        [](void* context, const char* command) {
            static_cast<ApplicationConsoleExecution*>(context)->commands.Execute(command);
        },
        [](void* context, const char* filename) {
            auto& self = *static_cast<ApplicationConsoleExecution*>(context);
            console::ExecuteCommandFile(filename, self.commands, self.files, self.temporaryAllocator, self.output);
        }};
}

ApplicationConsole::ApplicationConsole(ApplicationConsoleState state,
    foundation::ContainerAllocator*& allocator, console::ProcessorRegistry& processors,
    foundation::IniFileReader& files, ConsoleExecution execution, MainCommandHandler handler)
    : state_(state), allocator_(allocator), processors_(processors), configurationFiles_(files),
      execution_(execution), handler_(handler) {}

console::Processor* ApplicationConsole::Binding(console::ProcessorRecord* record) {
    if (!record) return nullptr;
    for (auto& binding : bindings_) if (&binding->record == record) return binding.get();
    auto binding = std::make_unique<console::Processor>(console::Processor{*record, this,
        [](console::Processor&) {}, // original shared RET entry 00453994
        [](console::Processor& processor, char* const* args, std::int32_t count) {
            auto& self = *static_cast<ApplicationConsole*>(processor.context);
            return self.handler_.execute(self.handler_.context, args, count);
        }});
    auto* result = binding.get();
    bindings_.push_back(std::move(binding));
    return result;
}

void ApplicationConsole::Initialize() {
    auto* processor = state_.mainProcessor;
    if (!processor) {
        auto& allocator = *allocator_;
        processor = static_cast<console::ProcessorRecord*>(allocator.allocate(allocator.context, 8));
        if (processor) {
            console::ConstructProcessor(*processor, 1000);
            processor->virtualTable = 0x009fe9e0;
        }
        state_.mainProcessor = processor;
    }
    processors_.Register(Binding(processor));
    auto count = state_.argumentCount;
    for (std::int32_t index = 1; index < count; ++index) {
        const char* argument = state_.arguments[index];
        if (*argument == '+') {
            execution_.command(execution_.context, argument + 1);
            count = state_.argumentCount;
        }
    }
    if (state_.autoexec) {
        execution_.file(execution_.context, state_.autoexec);
    } else {
        foundation::IniReader configuration;
        configuration.LoadFileAndSelect("game.cfg", "console", configurationFiles_);
        const char* script = configuration.GetString("autoexec", nullptr);
        execution_.file(execution_.context, script ? script : "autoexec.con");
    }
}

bool ApplicationConsole::Shutdown() {
    return processors_.RemoveAndNotify(Binding(state_.mainProcessor));
}

MainModuleCallbacks ApplicationConsole::Callbacks() noexcept {
    return {this,
        [](void* context) { static_cast<ApplicationConsole*>(context)->Initialize(); },
        [](void* context) { static_cast<ApplicationConsole*>(context)->Shutdown(); }};
}
} // namespace lrc::core
