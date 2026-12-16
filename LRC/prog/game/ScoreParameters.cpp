#include "ScoreParameters.h"
#include "integration/GameIniFiles.h"
#include <cmath>
#include <cstdio>

namespace lrc::game {
namespace {
constexpr float toKmh = 3.5999999046325684f;       // 008fbc20/28/38/44/54
constexpr float fromKmh = 0.2777777910232544f;    // 008fbc24/2c/3c/48/58
constexpr float toDegrees = 57.2957763671875f;    // 008fbc30
constexpr float fromDegrees = 0.01745329238474369f; // 008fbc34/40

// Native callers multiply in x87 and only then store a float. Keeping these
// frontiers explicit also avoids compiler reassociation of unit conversions.
float product32(float value, float scale) {
    float result;
    __asm {
        fld value
        fmul scale
        fstp result
    }
    return result;
}

float product32(double value, float scale) {
    float result;
    __asm {
        fld value
        fmul scale
        fstp result
    }
    return result;
}

float readScaled(const foundation::IniReader& reader, const char* key,
                 float fallback, float scale) {
    return product32(ScoreIniReal(reader, key, fallback), scale);
}
}

ScoreParameters::ScoreParameters(NativeScoreAllocator& allocator) {
    speedThresholds.initialize(&allocator);
    speedRewards.initialize(&allocator);
}

ScoreParameters::~ScoreParameters() {
    speedRewards.release();
    speedThresholds.release();
}

// 004d23d0. The file reader is owned by the caller, corresponding to the
// native stack IniReader. Missing sections preserve all previous values.
void ScoreParameters::Load(foundation::IniReader& reader) {
    if (reader.SelectSection("common"))
        check_for_player_went_back = reader.GetBool("check_for_player_went_back", check_for_player_went_back);
    LoadSpeed(reader);
    LoadFastestLap(reader);
    LoadAccuracy(reader);
    LoadKnockdown(reader);
    LoadKnockout(reader);
    LoadDamage(reader);
    LoadSkid(reader);
    LoadPoliceTurn(reader);
    LoadJump(reader);
    LoadOverturn(reader);
    LoadOvertake(reader);
    LoadBlocking(reader);
    LoadTwoWheel(reader);
    LoadCleanTurn(reader);
    LoadPressure(reader);
    LoadCleanLanding(reader);
    LoadCombo(reader);
}

// 004da578. v1..vN and r1..rN are paired native Tabs. A missing/negative
// threshold terminates the sequence; a missing reward remains -1. Both arrays
// are cleared only when the speed section exists, including on a reload.
void ScoreParameters::LoadSpeed(foundation::IniReader& reader) {
    if (!reader.SelectSection("speed")) return;
    speed.C = reader.GetReal("C", speed.C);
    speed.C_perf = reader.GetReal("C_perf", speed.C_perf);
    speedThresholds.release();
    speedRewards.release();
    char key[32];
    for (std::int32_t index = 1;; ++index) {
        std::sprintf(key, "v%d", index);
        const auto threshold = ScoreIniReal(reader, key, -1.0f);
        if (threshold < 0.0) break;
        speedThresholds.append(static_cast<float>(threshold));
        std::sprintf(key, "r%d", index);
        speedRewards.append(reader.GetReal(key, -1.0f));
    }
}

// 004da9a4. The fallback for min_speed really comes from the current
// quantum_len return in ST0, not from the previous min_speed global.
void ScoreParameters::LoadAccuracy(foundation::IniReader& reader) {
    if (!reader.SelectSection("accuracy")) return;
    auto& v = accuracy;
    v.C = reader.GetReal("C", v.C);
    v.C_perf = reader.GetReal("C_perf", v.C_perf);
    v.C_speed = reader.GetReal("C_speed", v.C_speed);
    v.C_wholelap = reader.GetReal("C_wholelap", v.C_wholelap);
    v.C_lap_perf = reader.GetReal("C_lap_perf", v.C_lap_perf);
    const auto length = ScoreIniReal(reader, "quantum_len", v.quantum_len);
    v.quantum_len = static_cast<float>(length);
    v.min_speed = readScaled(reader, "min_speed", product32(length, toKmh), fromKmh);
    v.max_allowed_impulse = reader.GetReal("max_allowed_impulse", v.max_allowed_impulse);
    v.max_allowed_damage = reader.GetReal("max_allowed_damage", v.max_allowed_damage);
    v.max_fly_time = reader.GetReal("max_fly_time", v.max_fly_time);
    v.debug = reader.GetBool("debug", v.debug);
}

// 004da440
void ScoreParameters::LoadSkid(foundation::IniReader& reader) {
    if (!reader.SelectSection("skid")) return;
    auto& v = skid;
    v.C = reader.GetReal("C", v.C);
    v.C_perf = reader.GetReal("C_perf", v.C_perf);
    v.skid_threshold = reader.GetReal("skid_threshold", v.skid_threshold);
    v.time_threshold = reader.GetReal("time_threshold", v.time_threshold);
    v.time_fallspeed = reader.GetReal("time_fallspeed", v.time_fallspeed);
    v.time_maxlimit = reader.GetReal("time_maxlimit", v.time_maxlimit);
    v.skid_length = reader.GetReal("skid_length", v.skid_length);
    v.min_speed = readScaled(reader, "min_speed", product32(v.min_speed, toKmh), fromKmh);
    v.point_take_rate = reader.GetReal("point_take_rate", v.point_take_rate);
    v.world_dist_low = reader.GetReal("world_dist_low", v.world_dist_low);
    v.world_dist_high = reader.GetReal("world_dist_high", v.world_dist_high);
}

// 004da2c8. The final cosine call is a float CRT boundary (007abc50),
// with a float argument and a final float store at 00931cb0.
void ScoreParameters::LoadPoliceTurn(foundation::IniReader& reader) {
    if (!reader.SelectSection("policeturn")) return;
    auto& v = policeturn;
    v.C_score = reader.GetReal("C_score", v.C_score);
    v.C_perf = reader.GetReal("C_perf", v.C_perf);
    v.C_back_score = reader.GetReal("C_back_score", v.C_back_score);
    v.C_back_perf = reader.GetReal("C_back_perf", v.C_back_perf);
    v.done_ang_threshold = reader.GetReal("done_ang_threshold", v.done_ang_threshold);
    v.min_speed = readScaled(reader, "min_speed", product32(v.min_speed, toKmh), fromKmh);
    v.min_start_speed = readScaled(reader, "min_start_speed", product32(v.min_start_speed, toKmh), fromKmh);
    v.side_speed_reset = reader.GetReal("side_speed_reset", v.side_speed_reset);
    v.max_allowed_damage = reader.GetReal("max_allowed_damage", v.max_allowed_damage);
    v.max_fly_time = reader.GetReal("max_fly_time", v.max_fly_time);
    v.debug = reader.GetBool("debug", v.debug);
    policeTurnCosine = std::cos(product32(v.done_ang_threshold, fromDegrees));
}

// 004da1f8
void ScoreParameters::LoadOverturn(foundation::IniReader& reader) {
    if (!reader.SelectSection("overturn2")) return;
    const char* scoreNames[3] = {"C_turnover_x", "C_turnover_y", "C_turnover_z"};
    const char* perfNames[3] = {"C_perf_x", "C_perf_y", "C_perf_z"};
    for (std::int32_t axis = 0; axis < 3; ++axis) {
        overturn2.C_turnover[axis] = reader.GetReal(scoreNames[axis], overturn2.C_turnover[axis]);
        overturn2.C_perf[axis] = reader.GetReal(perfNames[axis], overturn2.C_perf[axis]);
    }
    overturn2.full_turn_tr = readScaled(reader, "full_turn_tr",
        product32(overturn2.full_turn_tr, toDegrees), fromDegrees);
}

// 004d9da4
void ScoreParameters::LoadDamage(foundation::IniReader& reader) {
    if (!reader.SelectSection("damage2")) return;
    char key[32];
    for (std::int32_t index = 0; index < 3; ++index) {
        std::sprintf(key, "C_damage_score_%d", index + 1);
        damage2.C_damage_score[index] = reader.GetReal(key, damage2.C_damage_score[index]);
        std::sprintf(key, "damage_level_%d", index + 1);
        damage2.damage_level[index] = reader.GetReal(key, damage2.damage_level[index]);
    }
    damage2.brutal_dmg_level = reader.GetReal("brutal_dmg_level", damage2.brutal_dmg_level);
    damage2.brutal_dmg_score = reader.GetReal("brutal_dmg_score", damage2.brutal_dmg_score);
    damage2.C_perf = reader.GetReal("C_perf", damage2.C_perf);
    damage2.reset_opp_on_max_damage = reader.GetBool("reset_opp_on_max_damage", damage2.reset_opp_on_max_damage);
}

// 004d99d0
void ScoreParameters::LoadTwoWheel(foundation::IniReader& reader) {
    if (!reader.SelectSection("two_wheel_riding")) return;
    auto& v = two_wheel_riding;
    v.C = reader.GetReal("C", v.C);
    v.C_perf = reader.GetReal("C_perf", v.C_perf);
    v.time_fallspeed = reader.GetReal("time_fallspeed", v.time_fallspeed);
    v.time_threshold = reader.GetReal("time_threshold", v.time_threshold);
    v.time_maxlimit = reader.GetReal("time_maxlimit", v.time_maxlimit);
    v.min_speed = readScaled(reader, "min_speed", product32(v.min_speed, toKmh), fromKmh);
}

// 004d988c
void ScoreParameters::LoadCleanTurn(foundation::IniReader& reader) {
    if (!reader.SelectSection("clean_turn")) return;
    auto& v = clean_turn;
    v.C = reader.GetReal("C", v.C);
    v.C_perf = reader.GetReal("C_perf", v.C_perf);
    v.time_fallspeed = reader.GetReal("time_fallspeed", v.time_fallspeed);
    v.time_threshold = reader.GetReal("time_threshold", v.time_threshold);
    v.time_maxlimit = reader.GetReal("time_maxlimit", v.time_maxlimit);
    v.max_allowed_impulse = reader.GetReal("max_allowed_impulse", v.max_allowed_impulse);
    v.max_allowed_damage = reader.GetReal("max_allowed_damage", v.max_allowed_damage);
    v.min_length_passed = reader.GetReal("min_length_passed", v.min_length_passed);
    v.min_speed = readScaled(reader, "min_speed", product32(v.min_speed, toKmh), fromKmh);
    v.curv_threshold = reader.GetReal("curv_threshold", v.curv_threshold);
    v.debug = reader.GetBool("debug", v.debug);
}
}
