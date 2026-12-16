#include "ScoreParameters.h"

namespace lrc::game {

// 004d2544
void ScoreParameters::LoadCombo(foundation::IniReader& reader) {
    if (!reader.SelectSection("combo")) return;
    auto& values = combo;
    values.c_fall = reader.GetReal("c_fall", values.c_fall);
    values.c_grow = reader.GetReal("c_grow", values.c_grow);
    values.activate_level = reader.GetReal("activate_level", values.activate_level);
    values.scale_length = reader.GetReal("scale_length", values.scale_length);
    values.limit = reader.GetReal("limit", values.limit);
    values.duration = reader.GetReal("duration", values.duration);
}

// 004da95c
void ScoreParameters::LoadFastestLap(foundation::IniReader& reader) {
    if (!reader.SelectSection("fastestlap")) return;
    auto& values = fastestlap;
    values.C_lap_score = reader.GetReal("C_lap_score", values.C_lap_score);
    values.C_perf = reader.GetReal("C_perf", values.C_perf);
}

// 004da138
void ScoreParameters::LoadJump(foundation::IniReader& reader) {
    if (!reader.SelectSection("jump")) return;
    auto& values = jump;
    values.C = reader.GetReal("C", values.C);
    values.C_perf = reader.GetReal("C_perf", values.C_perf);
    values.speed_threshold = reader.GetReal("speed_threshold", values.speed_threshold);
    values.time_threshold = reader.GetReal("time_threshold", values.time_threshold);
    values.time_fallspeed = reader.GetReal("time_fallspeed", values.time_fallspeed);
    values.time_maxlimit = reader.GetReal("time_maxlimit", values.time_maxlimit);
    values.score_add_interval = reader.GetReal("score_add_interval", values.score_add_interval);
}

// 004da0c0
void ScoreParameters::LoadKnockdown(foundation::IniReader& reader) {
    if (!reader.SelectSection("knockdown")) return;
    auto& values = knockdown;
    values.C = reader.GetReal("C", values.C);
    values.C_perf = reader.GetReal("C_perf", values.C_perf);
    values.min_impulse = reader.GetReal("min_impulse", values.min_impulse);
    values.hit_timeout = reader.GetReal("hit_timeout", values.hit_timeout);
}

// 004d9cf0
void ScoreParameters::LoadKnockout(foundation::IniReader& reader) {
    if (!reader.SelectSection("knockout")) return;
    auto& values = knockout;
    values.C = reader.GetReal("C", values.C);
    values.C_perf = reader.GetReal("C_perf", values.C_perf);
    values.knockout_time = reader.GetReal("knockout_time", values.knockout_time);
    values.time_interval_multi = reader.GetReal("time_interval_multi", values.time_interval_multi);
    values.min_impulse = reader.GetReal("min_impulse", values.min_impulse);
    values.debug = reader.GetBool("debug", values.debug);
}

// 004d9b64
void ScoreParameters::LoadOvertake(foundation::IniReader& reader) {
    if (!reader.SelectSection("overtake2")) return;
    auto& values = overtake2;
    values.C_sport = reader.GetReal("C_sport", values.C_sport);
    values.C_agressive = reader.GetReal("C_agressive", values.C_agressive);
    values.C_extreme = reader.GetReal("C_extreme", values.C_extreme);
    values.C_perf_sport = reader.GetReal("C_perf_sport", values.C_perf_sport);
    values.C_perf_agressive = reader.GetReal("C_perf_agressive", values.C_perf_agressive);
    values.C_perf_extreme = reader.GetReal("C_perf_extreme", values.C_perf_extreme);
    values.C_lap = reader.GetReal("C_lap", values.C_lap);
    values.C_perf_lap = reader.GetReal("C_perf_lap", values.C_perf_lap);
    values.starting_distance = reader.GetReal("starting_distance", values.starting_distance);
    values.lead_distance = reader.GetReal("lead_distance", values.lead_distance);
    values.lead_time = reader.GetReal("lead_time", values.lead_time);
    values.min_road_pos = reader.GetReal("min_road_pos", values.min_road_pos);
    values.max_overtake_distance = reader.GetReal("max_overtake_distance", values.max_overtake_distance);
    values.fly_time_extreme_style = reader.GetReal("fly_time_extreme_style", values.fly_time_extreme_style);
    values.debug = reader.GetBool("debug", values.debug);
}

// 004d9a8c
void ScoreParameters::LoadBlocking(foundation::IniReader& reader) {
    if (!reader.SelectSection("blocking")) return;
    auto& values = blocking;
    values.C_sport = reader.GetReal("C_sport", values.C_sport);
    values.C_agressive = reader.GetReal("C_agressive", values.C_agressive);
    values.C_perf = reader.GetReal("C_perf", values.C_perf);
    values.distance_back = reader.GetReal("distance_back", values.distance_back);
    values.distance_fwd = reader.GetReal("distance_fwd", values.distance_fwd);
    values.xrange = reader.GetReal("xrange", values.xrange);
    values.time = reader.GetReal("time", values.time);
    values.min_agressive_impulse = reader.GetReal("min_agressive_impulse", values.min_agressive_impulse);
}

// 004d97cc
void ScoreParameters::LoadPressure(foundation::IniReader& reader) {
    if (!reader.SelectSection("pressure")) return;
    auto& values = pressure;
    values.C = reader.GetReal("C", values.C);
    values.C_perf = reader.GetReal("C_perf", values.C_perf);
    values.time_maxlimit = reader.GetReal("time_maxlimit", values.time_maxlimit);
    values.time_fallspeed = reader.GetReal("time_fallspeed", values.time_fallspeed);
    values.imp_gain_k = reader.GetReal("imp_gain_k", values.imp_gain_k);
    values.time_threshold = reader.GetReal("time_threshold", values.time_threshold);
    values.min_impulse = reader.GetReal("min_impulse", values.min_impulse);
}

// 004d9700
void ScoreParameters::LoadCleanLanding(foundation::IniReader& reader) {
    if (!reader.SelectSection("clean_landing")) return;
    auto& values = clean_landing;
    values.C = reader.GetReal("C", values.C);
    values.C_perf = reader.GetReal("C_perf", values.C_perf);
    values.max_allowed_impulse = reader.GetReal("max_allowed_impulse", values.max_allowed_impulse);
    values.max_allowed_damage = reader.GetReal("max_allowed_damage", values.max_allowed_damage);
    values.min_fly_time = reader.GetReal("min_fly_time", values.min_fly_time);
    values.landing_time = reader.GetReal("landing_time", values.landing_time);
    values.debug = reader.GetBool("debug", values.debug);
}

}
