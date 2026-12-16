#pragma once

#include <cstdint>
#include <memory>

namespace lrc::console {
class CommandDispatcher;
class ProcessorRegistry;
struct ConsoleFormatApi;
}
namespace lrc::foundation {struct ContainerAllocator;}

namespace lrc::game {
class GameApplicationFrameServices;
class GameProcessFoundation;
class GameProcessMovies;
class GameProcessVideo;

class GameApplicationConsoleHost final {
public:
    GameApplicationConsoleHost(GameProcessFoundation&, GameProcessVideo&,
        GameApplicationFrameServices&, GameProcessMovies&, std::uint8_t& sceneShadows,
        console::ProcessorRegistry&, console::CommandDispatcher&,
        foundation::ContainerAllocator*& temporaryAllocator, console::ConsoleFormatApi,
        void (*quit)(std::int32_t));
    ~GameApplicationConsoleHost();
    void Initialize();
    void Shutdown();

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
