#pragma once
#include "GameEditorEnvironmentCameraBodies.h"
#include "GameNativeConsoleProcessors.h"
#include "core/RecoveredAccelerators.h"
#include "core/RecoveredAcceleratorDisplay.h"
#include "core/ConsoleLifecycle.h"
#include <array>
#include <memory>

namespace lrc::game {
class GameProcessEditorEnvironment;
class GameProcessInput;
class GameProcessVideo;
using NativeEditorPositionFilter=void (__fastcall*)(NativeScoreVector* current,
    const NativeScoreVector* previous); //009a1f80,ECX/EDX,006f58a9..af

//The original editor's own cells. They are not a contiguous PE overlay. The
//nonzero member defaults are copied from the pinned mapped image; Activate
//does not reset them. Camera/projection, input and applied fog words below
//remain borrowed from their sole process owners.
struct NativeEditorEnvironmentSettings {
    float fogStartFactor=0.2f; //0092d000
    float fogDistance=1600.0f; //0092d004
    float pointRadius=0.5f; //0092d310
    float flyInertia=0.95f; //0092d320
    float superZoom=20.0f; //0092d324
    float maximumZoom=5.0f; //0092d328
    float stopInertia=0.1f; //0092d32c
    float flySpeed=0.04f; //0092d330
    float angularStopInertiaX=0.15f; //0092d334
    float angularStopInertiaY=0.15f; //0092d338
    float turboSpeed=0.5f; //0092d33c
    float angularInertiaX=0.5f; //0092d340
    float angularInertiaY=0.5f; //0092d344
    float pointPeriodStep=0.025f; //0092d34c
    float handlePointSize=0.01f; //0092d350
    float viewportOriginX=0; //009a1f88,BSS
    float viewportOriginY=0; //009a1f8c,BSS
    std::uint32_t pointColors[2]{}; //009a1ed8/dc,BSS
    std::uint32_t backgroundColor=0; //009a1ee0,BSS
    std::uint32_t gridColors[2]{}; //009a1ef0/f4,BSS
    std::uint32_t hiddenGridColors[2]{}; //009a1ef8/fc,BSS
    float gridStep=0; //009a1f00,BSS
    std::uint8_t drawHiddenGrid=0; //009a1f04,BSS
    std::uint32_t handlePointColors[2]{}; //009a1f08/0c,BSS
    NativeEditorPositionFilter positionFilter=nullptr; //009a1f80,BSS
    NativeScoreVector lightDirection{}; //00979a48..50
    NativeScoreVector sunColor{}; //00979a54..5c
    NativeScoreVector ambientColor{}; //00979a60..68
    float appliedLinearFogStart=0; //00979a38
    float appliedLinearFogEnd=0; //00979a3c
    std::int32_t viewportCount=0; //009b2de4,BSS;foreign viewport family unresolved
    void* viewportData=nullptr; //009b2de8,BSS,originalstride0x8c
    void* stereoContext=nullptr; //009b8860,BSS;00800a20 tests this DWORD
    std::uint8_t stereoSuppressed=0; //009b8864,BSS;00800a94 bypasses actual stereo
};
struct NativeEditorEnvironmentRuntimeBindings {
    GameProcessVideo& video;
    GameProcessInput& input;
    GameEditorEnvironmentCameraServices& camera;
    GameNativeConsoleProcessorBindings& consoleBindings;
    console::ConsoleDisplayState& console;
    console::ConsoleFormatApi consoleFormat;
    std::uint8_t& savesDisabled; //009a1228,SAME original GUI input-enabled word
    std::uint8_t& useFog; //0092d17c,SAME SimpleFont/Scene word
    std::uint32_t& fogColor; //00979a2c,SAME Batch
    std::uint32_t& fogPipeline; //00979a30,SAME Batch
    std::uint32_t& appliedFogMode; //00979a34
    float& appliedFogDensity; //00979a40
    float& projectionHalfFov; //009a1f84,SAME CarViewer
    //Borrow the real catalog adapter when key-title UI is composed. Ordinary
    //registration/collect/frame paths do not request localized titles. Those
    //four native methods reject a missing catalog rather than invent text.
    input::AcceleratorLocalization* localization=nullptr;
};

//Full ordinary EditorEnvironment lifecycle and7-slot painter, composed over
//the sole DATA/default-cell owner. The separate stereo/multiple-viewport
//families are named unresolved branches, not successful fallback callbacks.
class GameEditorEnvironmentRuntime final {
public:
    GameEditorEnvironmentRuntime(GameProcessEditorEnvironment&,
        NativeEditorEnvironmentRuntimeBindings);
    ~GameEditorEnvironmentRuntime();
    GameEditorEnvironmentRuntime(const GameEditorEnvironmentRuntime&)=delete;
    GameEditorEnvironmentRuntime& operator=(const GameEditorEnvironmentRuntime&)=delete;
    void Initialize(); //006f8958,actual land/editor INI and registration order
    void Release(); //006f4b60
    void Shutdown(); //Release before captured process-exit storage retirement
    void Begin(NativeGameEditorEnvironment&); //006f4bdc,real Act then camera/input
    void Draw(NativeGameEditorEnvironment&); //006f7138
    void SetAngles(float,float); //006f48c4
    void SetPosition(float,float,float); //006f7c1c,position-only setter
    void SetPositionAndInverse(float,float,float); //006f48e0
    bool Initialized() const noexcept;
    NativeEditorEnvironmentSettings& Settings() noexcept;
    input::AcceleratorRuntime& Accelerators() noexcept; //sole009b2848/58
    std::array<std::uint8_t,256>& AcceleratorPressedKeys() noexcept; //009b28a0
    void CollectCommands(console::ConsoleStringArray&); //006f2e40
    std::uint32_t Help(char* const*,std::int32_t); //006f2cdc
    std::uint32_t Command(char* const*,std::int32_t); //006f3ddc
    const NativeEditorEnvironmentRuntimeBindings& Bindings() const noexcept;
    static GameEditorEnvironmentRuntime& Required();
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
