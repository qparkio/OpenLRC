#pragma once

#include "recovery/foundation_ini.h"
#include <cstddef>
#include <cstdint>

namespace lrc::game {

// The eight floats at 00931e1c, constructed by 004dfbc4. This is an
// observed native object, rather than a collection of invented reset rules.
struct GamePlayerParameters {
    float maxResetSpeed;                // +00, reset.max_speed
    float resetTime;                    // +04, reset.time
    float minimumResetAngle;            // +08, abs(radians(reset.min_angle))
    float timeUntilNextReset;           // +0c, reset.time_next_reset
    float minimumAiDistanceSquared;     // +10, reset.min_dist_ai squared
    float autoResetRadiusSquared;       // +14, reset.autoreset_radius squared
    float lastPlaceRatingDistance;      // +18, game.lastPlaceRatingDistance
    float reflectionNormalSmoothing;    // +1c, reflect.normal_smooth

    // The original ignores SelectSection's result and supplies constant
    // defaults for every read. Missing sections do not retain old values.
    void Load(foundation::IniReader&); // 004dfbc4
};

static_assert(sizeof(GamePlayerParameters) == 0x20);
static_assert(offsetof(GamePlayerParameters, lastPlaceRatingDistance) == 0x18);
static_assert(offsetof(GamePlayerParameters, reflectionNormalSmoothing) == 0x1c);

// 004dfb9c: the guard belongs to the same owner used by the score/physical
// context. Its bit is set before the INI constructor, including an exception.
GamePlayerParameters* GetGamePlayerParameters();

}
