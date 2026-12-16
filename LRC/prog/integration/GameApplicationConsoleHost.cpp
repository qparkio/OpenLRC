#include "GameApplicationConsoleHost.h"

#include "GameApplicationFrame.h"
#include "GameNativeInverseMath.h"
#include "GameState.h"
#include "GameProcessGui.h"
#include "GameProcessGuiDrawing.h"
#include "GameProcessMovies.h"
#include "core/ApplicationCommands.h"
#include "native_dx9_device_creation.h"
#include "native_dx9_driver_commands.h"
#include "native_dx9_texture_dispatch.h"

#include <cstring>
#include <stdexcept>
#include <unordered_set>
#include <windows.h>

namespace lrc::game {
namespace dx = dagor_native::dx9;

namespace {
struct TextureList {
    dx::DriverTextureList list;

    explicit TextureList(foundation::ContainerAllocator& allocator) : list{{}, allocator} {}
    ~TextureList() {
        if (list.storage.data) list.allocator.release(list.allocator.context, list.storage.data);
    }
};

const dx::TextureBaseMethods& TextureMethods(dx::TextureResourceRecord& texture) {
    return *reinterpret_cast<const dx::TextureBaseMethods*>(texture.methods);
}

std::int32_t RoundedTextureKilobytes(std::uint32_t bytes) {
    return static_cast<std::int32_t>(bytes + 0x200u) >> 10;
}

[[noreturn]] void UnboundTextureDebug() {
    throw std::logic_error("The managed mip-debug texture lifetime is not composed");
}
}

struct GameApplicationConsoleHost::State final : core::ApplicationCommandServices,
    core::ApplicationCommandTextures {
    GameProcessFoundation& foundation;
    GameProcessVideo& video;
    GameProcessMovies& movies;
    void (*quit)(std::int32_t);
    foundation::ContainerAllocator* processorAllocator;
    core::ApplicationCommandDisplay display;
    core::ApplicationCommands commands;
    core::ApplicationConsoleExecution execution;
    core::ApplicationConsole processor;
    bool initialized = false;

    State(GameProcessFoundation& process, GameProcessVideo& renderer,
        GameApplicationFrameServices& frame, GameProcessMovies& media, std::uint8_t& sceneShadows,
        console::ProcessorRegistry& registry, console::CommandDispatcher& dispatcher,
        foundation::ContainerAllocator*& temporaryAllocator, console::ConsoleFormatApi formatter,
        void (*exitGame)(std::int32_t))
        : foundation(process), video(renderer), movies(media), quit(exitGame),
          processorAllocator(&process.Manager2Backend()), display{frame.console, formatter},
          commands(core::ApplicationCommandState{
              frame.state.screenshot, frame.state.cubeScreenshot,
              raceScene.get<std::uint8_t, 0x170>(), frame.state.statistics, sceneShadows,
              raceScene.get<std::uint8_t, 0x15c>(), frame.state.screenshotJpegQuality,
              renderer.Globals().gamma, raceControllers.get<std::uint32_t, 0x1c>(),
              process.StringBackendCell(), renderer.Driver().current},
              display.Callbacks(), *this, *this),
          execution{dispatcher, console::MakeCommandFileAccess(process.Files()), temporaryAllocator,
              {this,
                  [](void* owner, const char* text) {
                      console::WriteConsoleText(static_cast<State*>(owner)->display.state, text);
                  },
                  [](void* owner, const char* format, const char* text) {
                      auto& target = static_cast<State*>(owner)->display;
                      console::PrintConsole(target.state, target.formatter, format, text);
                  }}},
          processor({raceControllers.get<console::ProcessorRecord*, 0x20>(),
              process.ArgumentCount(), process.Arguments(), raceControllers.get<const char*, 0x30>()},
              processorAllocator, registry, process.IniFiles(), execution.Callbacks(),
              {this, [](void* owner, char* const* arguments, std::int32_t count) {
                  return static_cast<State*>(owner)->Dispatch(arguments, count);
              }}) {
        if (!exitGame || &frame.foundation != &process || &frame.video != &renderer)
            throw std::invalid_argument("Application console requires the live frame, video and exit owners");
    }

    std::uint32_t Unavailable(const char* command, const char* reason) {
        console::PrintConsole(display.state, display.formatter, "\n%s unavailable: %s", command, reason);
        return 1;
    }

    std::uint32_t Dispatch(char* const* arguments, std::int32_t count) {
        if (count <= 0) return 0;
        const auto* name = arguments[0];
        const auto is = [name](const char* command) {return ::_stricmp(name, command) == 0;};
        if (is("screenmovie")) return Unavailable(name, "frame movie capture is not composed");
        if (is("resettex") && !video.Driver().current)
            return Unavailable(name, "managed texture eviction requires the DX9 device");
        if (is("debugtex") || is("nodebugtex"))
            return Unavailable(name, "the managed mip-debug texture lifetime is not composed");
        if (is("fatality") || is("gpfault") || is("stkoverflow") || is("intdbz") || is("floatdbz"))
            return Unavailable(name, "intentional failure tests are disabled in the game host");
        return commands.Execute(arguments, count);
    }

    void TextureInfo() override {
        auto* driver = video.Driver().current;
        if (!driver) {
            Unavailable("texinfo", "Driver3d is not loaded");
            return;
        }

        std::unordered_set<dx::TextureResourceRecord*> managed;
        std::uint32_t managedBytes = 0;
        for (const auto& record : movies.Textures().Records()) {
            if (!record) continue;
            auto* primary = reinterpret_cast<dx::TextureResourceRecord*>(record->variants[0].texture);
            auto* secondary = reinterpret_cast<dx::TextureResourceRecord*>(record->variants[1].texture);
            // The original counts a shared variant only once per managed record.
            for (auto* texture : {primary, secondary == primary ? nullptr : secondary}) {
                if (!texture) continue;
                managed.insert(texture);
                managedBytes += TextureMethods(*texture).SizeBytes(texture);
            }
        }
        console::PrintConsole(display.state, display.formatter, "\n%9dK total texmanager textures",
            RoundedTextureKilobytes(managedBytes));

        TextureList textures(foundation.DefaultBackend());
        dx::Methods(*driver).ExecuteDriverCommand(driver,
            static_cast<std::uint32_t>(dx::DriverCommand::EnumerateTextures), &textures.list, nullptr, nullptr);
        const auto& storage = textures.list.storage;
        const auto* entries = reinterpret_cast<dx::TextureResourceRecord* const*>(storage.data);
        std::uint32_t unmanagedBytes = 0;
        for (std::int32_t index = 0; index < storage.count; ++index) {
            auto* texture = entries[index];
            if (!texture || managed.find(texture) != managed.end()) continue;
            const auto& methods = TextureMethods(*texture);
            unmanagedBytes += methods.SizeBytes(texture);
            if (!methods.ResourceType(texture) && static_cast<dx::Texture2DRecord*>(texture)->texture) {
                dx::TextureLevelInfo info{};
                reinterpret_cast<const dx::CompleteTexture2DMethods*>(texture->methods)
                    ->GetLevelInfo(texture, &info, 0);
            }
        }
        console::PrintConsole(display.state, display.formatter, "\n%9dK total non-texmanager textures",
            RoundedTextureKilobytes(unmanagedBytes));
    }

    void ReloadUi() override {
        const auto report = GameProcessGui::Required().Drawing().ReloadFileImages();
        console::PrintConsole(display.state, display.formatter,
            "\nreloadui: %u reloaded, %u size changes retained, %u failed",
            static_cast<unsigned>(report.reloaded), static_cast<unsigned>(report.resized),
            static_cast<unsigned>(report.failed));
    }

    void SetLogSetting(std::uint32_t value) override {foundation.Diagnostics().SetLogSetting(value);}

    void Restart(std::uint32_t mask) override {
        // The main-module shutdown retires process owners, including this host.
        if (mask & 0x40000000u) {
            Unavailable("restart", "whole-application restart is not composed");
            return;
        }
        foundation.Modules().Request(mask);
    }

    foundation::ContainerAllocator& DefaultStrings() override {return foundation.StringBackend();}

    void MemoryStatistics(console::ConsoleStoredString& output) override {
        foundation::StringBuffer statistics(*output.allocator);
        memory::FormatMemoryStatistics(foundation.MemoryState(), foundation.MoreCoreState(),
            statistics, foundation.Bridge().FormatWorkspace());
        foundation::AssignStringStorage(output.bytes, *output.allocator, statistics.CStr());
    }

    float Power(float base, float exponent) override {return NativeGamePowFloat007abf20(base, exponent);}

    void ConvertCharacter(std::uint32_t codePage, std::uint8_t byte) override {
        const auto input = static_cast<char>(byte);
        wchar_t output = 0;
        ::MultiByteToWideChar(codePage, MB_PRECOMPOSED, &input, 1, &output, 1);
    }

    void FatalContext(const char* source, std::int32_t line) override {
        foundation.Diagnostics().SetContext(source, line);
    }
    void Fatal(const char*) override {Unavailable("fatality", "intentional failure tests are disabled");}
    void Quit(std::int32_t code) override {quit(code);}
    void Fault(core::CommandFault) override {Unavailable("fault", "intentional failure tests are disabled");}

    core::CommandTextureNames Names() override {UnboundTextureDebug();}
    std::int32_t Find(const char*, const char*, std::int32_t) override {UnboundTextureDebug();}
    void* Acquire(std::int32_t, std::uint32_t, const char*, std::int32_t) override {UnboundTextureDebug();}
    void Release(std::int32_t, const char*, std::int32_t) override {UnboundTextureDebug();}
};

GameApplicationConsoleHost::GameApplicationConsoleHost(GameProcessFoundation& foundation,
    GameProcessVideo& video, GameApplicationFrameServices& frame, GameProcessMovies& movies,
    std::uint8_t& sceneShadows, console::ProcessorRegistry& registry,
    console::CommandDispatcher& dispatcher, foundation::ContainerAllocator*& temporaryAllocator,
    console::ConsoleFormatApi format, void (*quit)(std::int32_t))
    : state_(std::make_unique<State>(foundation, video, frame, movies, sceneShadows,
          registry, dispatcher, temporaryAllocator, format, quit)) {}

GameApplicationConsoleHost::~GameApplicationConsoleHost() = default;

void GameApplicationConsoleHost::Initialize() {
    state_->initialized = true;
    state_->processor.Initialize();
}

void GameApplicationConsoleHost::Shutdown() {
    if (!state_->initialized) return;
    state_->processor.Shutdown();
    state_->initialized = false;
}
}
