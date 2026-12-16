#pragma once
#include "ApplicationConsole.h"
#include "ConsoleDisplay.h"
#include "ConsoleLifecycle.h"
#include "../include/native_dx9_driver_dispatch.h"

namespace lrc::core {
struct ApplicationCommandState {
    std::uint8_t& screenshot;       // 009A1248
    std::uint8_t& cubeScreenshot;   // 009A124C
    std::uint8_t& screenMovie;      // 009A1250
    std::uint8_t& drawFrameRate;    // 009A1350
    std::uint8_t& shadows;         // 00934848
    std::uint8_t& debugAllTextures;// 009A123C
    std::int32_t& jpegQuality;     // 0092D1BC; >100 selects TGA
    float& gamma;                 // 0092D2E4
    std::uint32_t& stackFaults;    // 009A19DC
    foundation::ContainerAllocator*& strings; // 009B6A34
    dagor_native::dx9::InitializingDriver*& driver; // 009B560C
};

struct ApplicationCommandOutput {
    void* context;
    void (*text)(void*, const char*);
    void (*format)(void*, const char*, foundation::FormatArguments32);
};
struct ApplicationCommandDisplay {
    console::ConsoleDisplayState& state;
    console::ConsoleFormatApi formatter;
    ApplicationCommandOutput Callbacks() noexcept;
};

enum class CommandFault { InvalidRead, StackOverflow, IntegerDivideByZero };
// Explicit dependencies of 006CF4FC. Neither a substitute implementation of
// these services nor the process-global layout is inferred from this interface.
class ApplicationCommandServices {
public:
    virtual ~ApplicationCommandServices() = default;
    virtual void TextureInfo() = 0;                         // 0071A180
    virtual void ReloadUi() = 0;                            // 00742508
    virtual void SetLogSetting(std::uint32_t) = 0;           // 007A3474
    virtual void Restart(std::uint32_t) = 0;                 // 007A2FD4
    virtual foundation::ContainerAllocator& DefaultStrings() = 0; // 007A7E50
    virtual void MemoryStatistics(console::ConsoleStoredString&) = 0; // 007A7EBC
    virtual float Power(float, float) = 0;                  // 007ABF20, legacy CRT
    virtual void ConvertCharacter(std::uint32_t codePage, std::uint8_t) = 0;
    virtual void FatalContext(const char* source, std::int32_t line) = 0;
    virtual void Fatal(const char*) = 0;                     // 0079429C
    virtual void Quit(std::int32_t) = 0;                     // 00794574
    // Nonreturning native faults are observable boundaries, not successful
    // command results. A host can report/throw here without corrupting itself.
    virtual void Fault(CommandFault) = 0;
};
struct CommandTextureNames {
    std::int32_t count;
    const console::ConsoleStoredString* const* values;
};
class ApplicationCommandTextures {
public:
    virtual ~ApplicationCommandTextures() = default;
    virtual CommandTextureNames Names() = 0;                // 0071A190
    virtual std::int32_t Find(const char*, const char* source, std::int32_t line) = 0; // 0068E010
    virtual void* Acquire(std::int32_t, std::uint32_t, const char*, std::int32_t) = 0; // 0068E138
    virtual void Release(std::int32_t, const char*, std::int32_t) = 0; // 0068E124
};

class ApplicationCommands {
public:
    ApplicationCommands(ApplicationCommandState state, ApplicationCommandOutput output,
                        ApplicationCommandServices& services, ApplicationCommandTextures& textures)
        : state_(state), output_(output), services_(services), textures_(textures) {}
    std::uint32_t Execute(char* const* arguments, std::int32_t count); // 006CF4FC
    MainCommandHandler Callbacks() noexcept;
private:
    void Text(const char*);
    void Print(const char*, ...);
    void MemoryInfo(bool print);
    void SetGamma(const char*);
    void DebugTexture(char* const*);
    ApplicationCommandState state_;
    ApplicationCommandOutput output_;
    ApplicationCommandServices& services_;
    ApplicationCommandTextures& textures_;
};
}
