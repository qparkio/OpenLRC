#pragma once
#include "GameNativeConsoleProcessors.h"
#include "core/ConsoleControls.h"
#include "core/ConsoleHelp.h"

namespace lrc::game {
//The native0097999c singleton,0067c158's six commands and0067e0a4 startup.
//No second dispatcher, history, renderer or command-name registry is created.
class GameConsoleBuiltins final {
public:
    GameConsoleBuiltins(GameProcessFoundation&,GameNativeConsoleProcessorBindings&,
        console::ConsoleControlsContext&,console::ConsoleFormatApi,foundation::ContainerAllocator*& temporary);
    ~GameConsoleBuiltins();
    void Initialize(); //0067e0a4: register then restore32 console_UI.cfg slots
    void Shutdown();
    static GameConsoleBuiltins& Required();
    NativeGameConsoleProcessor& Processor() noexcept;
    void CollectCommands(console::ConsoleStringArray&); //0067b248, native order
    std::uint32_t Help(char* const*,std::int32_t); //0067c014
    std::uint32_t Dispatch(char* const*,std::int32_t); //0067c158
private:
    GameProcessFoundation& foundation_;
    GameNativeConsoleProcessorBindings& bindings_;
    console::ConsoleControlsContext& controls_;
    console::ConsoleFormatApi formatter_;
    NativeGameConsoleProcessor& record_;
    console::ConsoleHelpContext help_;
    bool registered_=false;
    void Text(const char*);
    void Clear();
    void Height(float);
    void Save(const char*); //native renderer+24; original GUI implementation is RET4
    void List(const char*);
    static std::uint32_t QueryHelp(void*,console::Processor&,char* const*,std::int32_t);
    static void Exit(void*);
};
}
