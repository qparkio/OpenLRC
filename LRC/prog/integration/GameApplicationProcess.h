#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include "GameApplicationStartup.h"
#include "GameProcessFoundation.h"
#include "GameJoystickSetup.h"
#include "core/RecoveredInputClassModules.h"
#include "native_video_module.h"
#include <array>

namespace lrc::game {

// The exception thrown by00545e10 owns the complete original x86 record and
// context. ThreadException is a different transport used by Engine workers.
struct GameHardwareException {
    EXCEPTION_RECORD record;
    CONTEXT context;
};

struct GameProcessBootstrapState {
    std::uint8_t& accessibilitySaved; //009329a8
    std::array<std::uint32_t,6>& savedFilterKeys; //009329ac
    std::array<std::uint32_t,2>& savedStickyKeys; //009329c4
    std::array<std::uint32_t,2>& savedToggleKeys; //009329cc
    const char*& firstPositionalArgument; //009329dc
    const char*& splashFilename; //0092ad9c
    void*& loadedModule; //009a1298, same Engine work-cycle module owner
    NativeJoystickDeviceRegistry*& thirdInputClass; //009a226c, distinct009329a4
};

class GameProcessBootstrapServices final {
public:
    GameProcessBootstrapServices(GameProcessBootstrapState state,
        GameProcessFoundation& foundation, dagor_native::dx9::VideoDriverRuntime& video,
        input::InputClassGlobals& inputClasses, input::InputClassLifecycle& inputLifetime,
        input::SharedMouseState& sharedMouse) noexcept
        : state(state), foundation(foundation), video(video),
          inputClasses(inputClasses), inputLifetime(inputLifetime), sharedMouse(sharedMouse) {}
    ~GameProcessBootstrapServices();
    void Activate();
    void Deactivate() noexcept;
    static GameProcessBootstrapServices& Required();

    std::int32_t Bootstrap(void* instance, void* previousInstance, char* commandLine,
        std::int32_t showCommand, NativeLrcApplicationEntry); //005452a8
    void ReleaseInputClasses(); //00703094, shutdown all three before clearing
    const char* CurrentModuleName() const; //0068e7b0
    const char* CurrentModuleVersion() const; //0068e7d8

    GameProcessBootstrapState state;
    GameProcessFoundation& foundation;
    dagor_native::dx9::VideoDriverRuntime& video;
    input::InputClassGlobals& inputClasses;
    input::InputClassLifecycle& inputLifetime;
    input::SharedMouseState& sharedMouse; //009b8840..57,same hardware/GUI state
};

void __cdecl TranslateGameHardwareException(unsigned int, EXCEPTION_POINTERS*); //00545e10
//SimpleFontInput705184's mouseClass+1c/device+20 operation, using the same
//DirectInput mouse record and the existing native007ff3f8 limit setter.
void SetGameMouseBounds(std::int32_t minimumX,std::int32_t minimumY,
    std::int32_t maximumX,std::int32_t maximumY);
}

static_assert(sizeof(EXCEPTION_RECORD) == 0x50);
static_assert(sizeof(CONTEXT) == 0x2cc);
static_assert(sizeof(lrc::game::GameHardwareException) == 0x31c);
