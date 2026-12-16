#pragma once

#include "ScoreGameplayNative.h"
#include "ScorePresentation.h"
#include "ScoreParameters.h"
#include "GamePlayerParameters.h"
#include "ScoreRoadGeometry.h"
#include "gui/ScreenLog.h"
#include "integration/GameLocalizationBridge.h"

struct ScoreModifier;

namespace lrc::game {

using ScoreDebugCallback = std::uint32_t (__fastcall*)(std::uint32_t, gui::ScreenLogEntry*);

struct ScoreAwardScratch {
    float performance; // 00931bc4
    float channels[3]; // 00931bc8..00931bd0
};

// Actual game telemetry services at 0050c9c8/0050c9f4. They are required for
// the modifier owner; a missing writer is not an always-success fallback.
struct ScoreTelemetryServices {
    virtual ~ScoreTelemetryServices() = default;
    virtual std::int32_t VehicleIndex(NativeScoreVehicle*) const = 0;
    virtual bool RecordingEnabled() const = 0; // 0050c9a0
    virtual void Emit(std::uint32_t tag, const void* bytes, std::int32_t byteCount) = 0;
    virtual NativeScoreVector* VehiclePosition(NativeScoreVehicle*, NativeScoreVector*) = 0;
};

struct ScoreCollisionServices {
    virtual ~ScoreCollisionServices() = default;
    virtual bool NetworkActive() const = 0; // 0053ea18
    virtual void ResetVehicle(NativeScoreVehicle* target, NativeScoreVehicle* attacker) = 0; // 004a8e6c
    virtual void NetworkReset(std::int32_t targetId, std::int32_t attackerId) = 0; // 0054039c
};

class ScoreGameplayContext {
public:
    ScoreGameplayContext(ScoreParameters&, GamePlayerParameters&, std::uint8_t& playerParametersInitialized,
                         NativeScoreRaceRegistry&,
                         ScoreScriptBridge&, ScoreHudTable&, ScoreTelemetryServices&,
                         ScoreCollisionServices&, ScoreRoadGeometry&, gui::ScreenLog&,
                         GameLocalizationBridge&, ScoreAwardScratch&) noexcept;
    ~ScoreGameplayContext();
    ScoreGameplayContext(const ScoreGameplayContext&) = delete;
    ScoreGameplayContext& operator=(const ScoreGameplayContext&) = delete;

    void Activate();
    void Deactivate() noexcept;
    static ScoreGameplayContext& Required();

    bool Suppressed(const ScoreModifier&) const;
    void RecordTrick(const ScoreModifier&, std::int32_t trick); // 004d2118
    void ShowTrick(const ScoreModifier&, std::int32_t channel, float raw,
                  std::int32_t count = -1, ScoreHudCallback = nullptr, void* context = nullptr);
    void InitializePresentation(ScoreModifier&, const char* name, bool selectSpecialRace = false);
    void InitializeToken(ScoreModifier&, const char* name);
    void SelectSpecialRace(ScoreModifier&); // 004d24f0
    void AddDebugText(const char*, ScoreDebugCallback, void*, std::uint32_t color = 0xffffffffu);
    void __cdecl FormatDebugText(gui::ScreenLogEntry&, const char*, ...);
    void __cdecl AddFormattedDebug(std::int32_t maximum, const char*, ...);

    ScoreParameters& parameters;
    GamePlayerParameters& playerParameters;
    std::uint8_t& playerParametersInitialized; //00931e18, same lazy owner00931e1c
    NativeScoreRaceRegistry& races;
    ScoreScriptBridge& scripts;
    ScoreHudTable& hud;
    ScoreTelemetryServices& telemetry;
    ScoreCollisionServices& collisions;
    ScoreRoadGeometry& roads;
    gui::ScreenLog& screenLog;
    GameLocalizationBridge& localization;
    ScoreAwardScratch& awardScratch; // shared native scratch, including reentrant callbacks
    float bestLap = -1.0f; // 0092a834, reset by each fastest-lap constructor
    std::int32_t previousAccuracyRoadId = -999; // 0092a808, diagnostic context
};

}
