#pragma once
#include "GameNewGamePreview.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "memory/MathCpuDispatch.h"
#include "gui/ScreenLog.h"

namespace lrc::game {
inline constexpr float carViewerPi = 3.1415927410125732421875f;
inline double CarViewerRadians(double degrees) { return degrees * carViewerPi / 180.0; }

struct NativeCarViewerState {
    NativeCarViewerOrbit*& owner; //009325e0, same cell as new-game preview
    float& psiMinimumSentinel; //009325e8, actual BSS cell
    float& psiMaximumSentinel; //009325ec
    float& perspectiveScale; //0092d358
    float& projectionHalfFov; //009a1f84
    std::uint32_t& staticWord; //009325e4
    std::uint8_t& debugEnabled; //009325f0
    std::uint32_t (&initializationWords)[27]; //009325f4..0093265c
};
class GameCarViewerServices {
public:
    GameCarViewerServices(NativeCarViewerState, GameFoundationBridge&, GameIniFiles&,
        math::MathDispatchProvider&, gui::ScreenLog&) noexcept;
    ~GameCarViewerServices();
    void Activate();
    void Deactivate() noexcept;
    static GameCarViewerServices& Required();
    NativeCarViewerState state;
    GameFoundationBridge& foundation;
    GameIniFiles& files;
    math::MathDispatchProvider& math;
    gui::ScreenLog& screenLog;
};
void CreateCarViewer(); //00534eec, 0x108 allocation and native INI/math initializer
void DestroyCarViewer(); //005358f8
void SetCarViewerDestination(const NativeScoreVector*); //00535a80
void SetCarViewerPsiLimits(const float*); //00535a9c
void SetCarViewerTetaLimits(const float*); //00535ab4
void SetCarViewerFovLimits(const float*); //00535acc
void ChangeCarViewerAngles(const NativeScoreVector*); //00535ae8
void SetCarViewerLookTo(const NativeScoreVector*); //00535ce4
void JumpCarViewerAngles(); //00535d2c, distinct from00535d0c
void GetCarViewerTransform(NativeScoreTransform*); //00535d48
void AdvanceCarViewer(float); //00536300
void SetCarViewerVelocityFromTime(float); //00536700
void SetCarViewerRadius(float); //00536c5c
void SetCarViewerOffset(const NativeScoreVector*, std::uint8_t immediate); //00536c78
void InitializeCarViewerStatics(); //00536d1c
void ToggleCarViewerDebug(); //00536cd4
std::uint32_t __fastcall CarViewerScreenLogCallback(std::uint32_t, gui::ScreenLogEntry*); //00535914
}
