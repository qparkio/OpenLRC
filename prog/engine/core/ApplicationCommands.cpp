#include "ApplicationCommands.h"
#include "../include/NumericConversion.h"
#include <cmath>
#include "ConsoleValues.h"
#include <cstdarg>
#include <cstring>
#include <limits>

namespace lrc::core {
namespace {
constexpr const char* sourceFile = "../..\\prog/engine/core\\misc.cpp";
bool Equal(const char* a, const char* b) {
    for (;;) {
        unsigned char left = *a++, right = *b++;
        if (left >= 'A' && left <= 'Z') left += 'a' - 'A';
        if (right >= 'A' && right <= 'Z') right += 'a' - 'A';
        if (left != right) return false;
        if (!left) return true;
    }
}
const dagor_native::dx9::DriverMethods& Methods(dagor_native::dx9::InitializingDriver* driver) {
    return *reinterpret_cast<const dagor_native::dx9::DriverMethods*>(driver->methods);
}
std::uint16_t RampWord(float value) {
    return static_cast<std::uint16_t>(TruncateToInt(std::nearbyint(value)));
}
double FloatingDivideByZero() {
    // The floatdbz console command intentionally raises the FP exception.
    volatile double zero = 0.0;
    return 1.0 / zero;
}
}

ApplicationCommandOutput ApplicationCommandDisplay::Callbacks() noexcept {
    return {this,
        [](void* p, const char* text) {
            console::WriteConsoleText(static_cast<ApplicationCommandDisplay*>(p)->state, text);
        },
        [](void* p, const char* text, foundation::FormatArguments32 args) {
            auto& display = *static_cast<ApplicationCommandDisplay*>(p);
            console::VPrintConsole(display.state, display.formatter, text, args);
        }};
}
void ApplicationCommands::Text(const char* text) { output_.text(output_.context, text); }
void ApplicationCommands::Print(const char* format, ...) {
    va_list args;
    va_start(args, format);
    output_.format(output_.context, format, {reinterpret_cast<const unsigned char*>(args)});
    va_end(args);
}
MainCommandHandler ApplicationCommands::Callbacks() noexcept {
    return {this, [](void* p, char* const* args, std::int32_t count) {
        return static_cast<ApplicationCommands*>(p)->Execute(args, count);
    }};
}

void ApplicationCommands::MemoryInfo(bool print) {
    auto* allocator = state_.strings;
    if (!allocator) allocator = &services_.DefaultStrings();
    console::ConsoleStoredString text{{}, allocator};
    auto* data = static_cast<unsigned char*>(allocator->reallocate(allocator->context, nullptr, 10000));
    const auto capacity = allocator->getSize(allocator->context, data);
    if (data) { text.bytes.data = data; text.bytes.capacity = static_cast<std::int32_t>(capacity); }
    services_.MemoryStatistics(text);
    if (print) {
        Text("\nMemory info:\n");
        Text(text.bytes.data && text.bytes.count > 0 ? reinterpret_cast<const char*>(text.bytes.data) : "");
    }
    if (text.bytes.data) text.allocator->release(text.allocator->context, text.bytes.data);
}

void ApplicationCommands::SetGamma(const char* text) {
    volatile float gamma = static_cast<float>(console::ParseReal(text));
    state_.gamma = gamma;
    if (state_.driver) {
        if (!(gamma > 0)) gamma = 1;
        volatile float exponent = static_cast<float>(1.0 / static_cast<double>(gamma));
        std::uint16_t red[256], green[256], blue[256];
        for (std::int32_t i = 0; i < 256; ++i) {
            volatile float base = static_cast<float>(static_cast<double>(i) / 255.0);
            const float power = services_.Power(base, exponent);
            volatile float scaled = static_cast<float>(static_cast<double>(power) * 65535.0);
            red[i] = green[i] = blue[i] = RampWord(scaled);
        }
        // Driver and configured gamma can change during callbacks. Native
        // reloads both instead of retaining their initial values.
        auto* driver = state_.driver;
        Methods(driver).SetGammaRamp(driver, red, green, blue);
    }
}

void ApplicationCommands::DebugTexture(char* const* args) {
    void* texture = nullptr;
    const char* requested = args[1]; // The original reads the sentinel even with argc==1.
    if (requested) {
        const auto names = textures_.Names();
        requested = args[1];
        for (std::int32_t i = 0; i < names.count; ++i) {
            const auto* value = names.values[i];
            if (!value) continue;
            const char* name = value->bytes.data && value->bytes.count > 0
                ? reinterpret_cast<const char*>(value->bytes.data) : "";
            if (!std::strstr(name, requested)) continue;
            const auto id = textures_.Find(name, sourceFile, 754);
            if (id == -1) Print("\nthere's no texture named \"%s\"", name);
            else {
                texture = textures_.Acquire(id, 0, sourceFile, 758);
                textures_.Release(id, sourceFile, 759);
                Print("\ndebug-draw set for texture \"%s\"", name);
            }
            requested = args[1];
            break;
        }
    }
    if (!requested) {
        state_.debugAllTextures = !state_.debugAllTextures;
        Print("\ndebug ALL textures %s", state_.debugAllTextures ? "enabled" : "disabled");
    } else if (texture) {
        auto* driver = state_.driver;
        Methods(driver).ExecuteDriverCommand(driver, 7, texture, nullptr, nullptr);
        state_.debugAllTextures = 0;
        Text("\ndebug textures enabled");
    }
}

std::uint32_t ApplicationCommands::Execute(char* const* args, std::int32_t count) {
    if (count <= 0) return 0;
    const char* name = args[0];
    if (Equal(name, "texinfo")) services_.TextureInfo();
    else if (Equal(name, "quit")) services_.Quit(0);
    else if (Equal(name, "fatality")) {
        services_.FatalContext(sourceFile, 613);
        services_.Fatal("FATALITY");
    } else if (Equal(name, "gpfault")) services_.Fault(CommandFault::InvalidRead);
    else if (Equal(name, "stkoverflow")) {
        ++state_.stackFaults;
        services_.Fault(CommandFault::StackOverflow);
    } else if (Equal(name, "intdbz")) services_.Fault(CommandFault::IntegerDivideByZero);
    else if (Equal(name, "floatdbz")) Print("%.4f", FloatingDivideByZero());
    else if (Equal(name, "reloadui")) services_.ReloadUi();
    else if (Equal(name, "screenshot")) state_.screenshot = 1;
    else if (Equal(name, "screenshotfmt")) {
        if (count > 1) {
            const auto quality = console::ParseInteger(args[1]);
            if (quality > 0) state_.jpegQuality = quality;
        }
        if (state_.jpegQuality > 100) Text("\nScreen shot format: targa");
        else Print("\nScreen shot format: jpeg quality %d", state_.jpegQuality);
    } else if (Equal(name, "screenmovie"))
        state_.screenMovie = count > 1 ? console::ParseInteger(args[1]) != 0 : !state_.screenMovie;
    else if (Equal(name, "cubeshot")) state_.cubeScreenshot = 1;
    else if (Equal(name, "logwarn")) services_.SetLogSetting(2);
    else if (Equal(name, "logerr")) services_.SetLogSetting(1);
    else if (Equal(name, "startlog")) Text("\nLog started");
    else if (Equal(name, "closelog")) Text("\nLog closed");
    else if (Equal(name, "restart")) {
        std::uint32_t mask = count < 2 ? 0xffffffdf : 0x80000000;
        for (std::int32_t i = 1; i < count; ++i) {
            const char* option = args[i];
            if (Equal(option, "video")) mask |= 1;
            else if (Equal(option, "audio")) mask |= 2;
            else if (Equal(option, "input")) mask |= 4;
            else if (Equal(option, "ale")) mask |= 8;
            else if (Equal(option, "ui")) mask |= 16;
            else if (Equal(option, "game")) mask |= 32;
            else if (Equal(option, "other")) mask |= 0x40000000;
            else if (Equal(option, "all")) mask |= 0x7fffffff;
            else if (Equal(option, "later")) mask &= 0x7fffffff;
            else Print("\nUnknown restart directive: %s", option);
        }
        services_.Restart(mask);
    } else if (Equal(name, "drawfps"))
        state_.drawFrameRate = count > 1 ? console::ParseBoolean(args[1]) : !state_.drawFrameRate;
    else if (Equal(name, "markmem")) { if (count > 1) console::ParseInteger(args[1]); }
    else if (Equal(name, "unmarkmem") || Equal(name, "memspoil")) {}
    else if (Equal(name, "memleaks")) { if (count > 1) console::ParseBoolean(args[1]); }
    // These four native commands call the shared return-zero body 007EF7E8.
    else if (Equal(name, "meminfo")) MemoryInfo(true);
    else if (Equal(name, "logmeminfo")) MemoryInfo(false);
    else if (Equal(name, "d3dinfo")) {
        if (!state_.driver) Print("\nDriver3d: not loaded");
        else {
            auto* driver = state_.driver;
            const char* driverName = Methods(driver).GetDriverName(driver);
            driver = state_.driver;
            const char* device = Methods(driver).GetDriverAdapterName(driver);
            Print("\nDriver3d: %s\nDevice: %s", driverName, device);
        }
    } else if (Equal(name, "debugmark")) Text("\nDebug mark written");
    else if (Equal(name, "logcharmap")) {
        const auto codePage = count > 1 ? console::ParseInteger(args[1]) : 3;
        for (unsigned i = 0; i < 256; ++i) services_.ConvertCharacter(codePage, static_cast<std::uint8_t>(i));
    } else if (Equal(name, "resettex")) {
        Text("\nDiscarding all managed textures...");
        if (auto* driver = state_.driver) Methods(driver).EvictManagedTextures(driver, 0);
        Text("done");
    } else if (Equal(name, "gamma")) {
        if (count > 1) SetGamma(args[1]);
        Print("\ngamma %g", static_cast<double>(state_.gamma));
    } else if (Equal(name, "shadows"))
        state_.shadows = count > 1 ? console::ParseBoolean(args[1]) : !state_.shadows;
    else if (Equal(name, "debugtex")) DebugTexture(args);
    else if (Equal(name, "nodebugtex")) {
        auto* driver = state_.driver;
        Methods(driver).ExecuteDriverCommand(driver, 8, nullptr, nullptr, nullptr);
        state_.debugAllTextures = 0;
        Text("\ndebug textured disabled");
    } else return 0;
    return 1;
}
}
