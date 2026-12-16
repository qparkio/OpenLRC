#include "GamePlayerParameters.h"
#include "integration/GameIniFiles.h"
#include "ScoreGameplayContext.h"
#include "integration/GameFoundationBridge.h"

namespace lrc::game {
namespace {
constexpr float degreesToRadians = 0.01745329238474369f; // 008fbe88

float squared32(double value) {
    float result;
    __asm {
        fld value
        fmul st(0), st(0)
        fstp result
    }
    return result;
}

float absoluteRadians32(double value) {
    float result;
    __asm {
        fld value
        fmul degreesToRadians
        fabs
        fstp result
    }
    return result;
}
}

void GamePlayerParameters::Load(foundation::IniReader& reader) {
    reader.SelectSection("reset");
    maxResetSpeed = reader.GetReal("max_speed", 0.0f);
    resetTime = reader.GetReal("time", -1.0f);
    minimumResetAngle = absoluteRadians32(ScoreIniReal(reader, "min_angle", 0.0f));
    timeUntilNextReset = reader.GetReal("time_next_reset", 0.0f);
    minimumAiDistanceSquared = squared32(ScoreIniReal(reader, "min_dist_ai", 0.0f));
    autoResetRadiusSquared = squared32(ScoreIniReal(reader, "autoreset_radius", 4.0f));
    reader.SelectSection("game");
    lastPlaceRatingDistance = reader.GetReal("lastPlaceRatingDistance", 500.0f);
    reader.SelectSection("reflect");
    reflectionNormalSmoothing = reader.GetReal("normal_smooth", 1.0f);
}

GamePlayerParameters* GetGamePlayerParameters() {
    auto& context = ScoreGameplayContext::Required();
    auto& initialized = context.playerParametersInitialized;
    if (!(initialized & 1)) {
        initialized |= 1;
        GameFoundationBridge::Required().LoadGamePlayerParameters(context.playerParameters);
    }
    return &context.playerParameters;
}

}
