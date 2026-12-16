#pragma once

#include "ScoreNativeStorage.h"
#include "recovery/foundation_ini.h"

namespace lrc::game {

// Semantic owners for the original parameter globals. Every member records
// its native address; this aggregate is not asserted as one native object.
struct ComboParameters {
    float c_fall = 0.5f; // 0092a7f0
    float c_grow = 0.10000000149011612f; // 0092a7f4
    float activate_level = 45.0f; // 0092a7f8
    float scale_length = 50.0f; // 0092a7fc
    float limit = 60.0f; // 0092a800
    float duration = 2.0f; // 0092a804
};

struct AccuracyParameters {
    float C = 1.0f; // 0092a80c
    float C_perf = 1.0f; // 0092a810
    float C_speed = 0.10000000149011612f; // 0092a814
    float C_wholelap = 100.0f; // 0092a818
    float C_lap_perf = 1.0f; // 0092a81c
    float quantum_len = 100.0f; // 0092a820
    float min_speed = 60.0f; // 0092a824
    float max_allowed_impulse = 0.10000000149011612f; // 0092a828
    float max_allowed_damage = 1.0f; // 0092a82c
    float max_fly_time = 1.0f; // 0092a830
    bool debug = false; // 00931c8c
};

struct FastestLapParameters {
    float C_lap_score = 1.0f; // 0092a838
    float C_perf = 1.0f; // 0092a83c
};

struct SpeedParameters {
    float C = 1.0f; // 0092a840
    float C_perf = 1.0f; // 0092a844
};

struct SkidParameters {
    float nativeMultiplier = 1.0f; // 0092a848, native arithmetic constant, not an INI key
    float C = 1.0f; // 0092a850
    float C_perf = 1.0f; // 0092a854
    float skid_threshold = 0.20000000298023224f; // 0092a84c
    float time_threshold = 2.0f; // 0092a858
    float time_fallspeed = 3.0f; // 0092a85c
    float time_maxlimit = 3.0f; // 0092a860
    float skid_length = 0.10000000149011612f; // 0092a874
    float min_speed = 0.55555558204650879f; // 0092a864
    float point_take_rate = 0.30000001192092896f; // 0092a868
    float world_dist_low = 0.10000000149011612f; // 0092a86c
    float world_dist_high = 0.60000002384185791f; // 0092a870
};

struct PoliceTurnParameters {
    float C_score = 40.0f; // 0092a878
    float C_perf = 10.0f; // 0092a87c
    float C_back_score = 50.0f; // 0092a880
    float C_back_perf = 20.0f; // 0092a884
    float done_ang_threshold = 5.0f; // 0092a888
    float min_speed = 0.27777779102325439f; // 0092a88c
    float min_start_speed = 2.7777779102325439f; // 0092a890
    float side_speed_reset = 1.0f; // 0092a894
    float max_allowed_damage = 1.0f; // 0092a898
    float max_fly_time = 1.0f; // 0092a89c
    bool debug = false; // 00931cb4
};

struct OverturnParameters {
    float full_turn_tr = 0.34906584024429321f; // 0092a8b8
    float C_turnover[3] = {1.0f, 1.0f, 1.0f}; // 0092a8a0
    float C_perf[3] = {1.0f, 1.0f, 1.0f}; // 0092a8ac
};

struct JumpParameters {
    float C = 1.0f; // 0092a8bc
    float C_perf = 1.0f; // 0092a8c0
    float speed_threshold = 2.0f; // 0092a8d4
    float time_threshold = 2.0f; // 0092a8c4
    float time_fallspeed = 10.0f; // 0092a8c8
    float time_maxlimit = 10.0f; // 0092a8cc
    float score_add_interval = 0.5f; // 0092a8d0
};

struct KnockdownParameters {
    float C = 1.0f; // 0092a8d8
    float C_perf = 1.0f; // 0092a8dc
    float min_impulse = 1.0f; // 0092a8e0
    float hit_timeout = 0.5f; // 0092a8e4
};

struct DamageParameters {
    float brutal_dmg_level = 100.0f; // 0092a904
    float brutal_dmg_score = 200.0f; // 0092a908
    float C_perf = 1.0f; // 0092a8f4
    float C_damage_score[3] = {10.0f, 30.0f, 100.0f}; // 0092a8e8
    float damage_level[3] = {10.0f, 25.0f, 50.0f}; // 0092a8f8
    bool reset_opp_on_max_damage = true; // 0092a90c
};

struct KnockoutParameters {
    float C = 1.0f; // 0092a910
    float C_perf = 1.0f; // 0092a914
    float knockout_time = 3.0f; // 0092a918
    float time_interval_multi = 10.0f; // 0092a91c
    float min_impulse = 0.10000000149011612f; // 0092a920
    bool debug = false; // 00931cb8
};

struct OvertakeParameters {
    float C_sport = 20.0f; // 0092a924
    float C_agressive = 20.0f; // 0092a928
    float C_extreme = 20.0f; // 0092a92c
    float C_perf_sport = 1.0f; // 0092a930
    float C_perf_agressive = 1.0f; // 0092a934
    float C_perf_extreme = 1.0f; // 0092a938
    float C_lap = 20.0f; // 0092a93c
    float C_perf_lap = 2.0f; // 0092a940
    float starting_distance = 2.5f; // 0092a944
    float lead_distance = 5.0f; // 0092a948
    float lead_time = 2.0f; // 0092a94c
    float min_road_pos = 30.0f; // 0092a950
    float max_overtake_distance = 10.0f; // 0092a954
    float fly_time_extreme_style = 1.0f; // 0092a958
    // Native constants used by 004d6560/004d65cc, not read by 004d9b64.
    float nativeAggressiveImpulseThreshold = 1.0f; // 0092a95c
    float nativeAccumulatedAggressiveImpulseThreshold = 10.0f; // 0092a960
    bool debug = false; // 00931cbc
};

struct BlockingParameters {
    float C_sport = 10.0f; // 0092a964
    float C_agressive = 10.0f; // 0092a968
    float C_perf = 1.0f; // 0092a96c
    float distance_back = 6.0f; // 0092a970
    float distance_fwd = -1.0f; // 0092a974
    float xrange = 5.0f; // 0092a978
    float time = 1.0f; // 0092a97c
    float min_agressive_impulse = 1.0f; // 0092a980
};

struct TwoWheelParameters {
    float C = 1.0f; // 0092a984
    float C_perf = 1.0f; // 0092a988
    float time_fallspeed = 1.0f; // 0092a990
    float time_threshold = 0.5f; // 0092a98c
    float time_maxlimit = 3.0f; // 0092a994
    float min_speed = 0.83333337306976318f; // 0092a998
};

struct CleanTurnParameters {
    float C = 1.0f; // 0092a99c
    float C_perf = 1.0f; // 0092a9a0
    float time_fallspeed = 1.0f; // 0092a9a8
    float time_threshold = 0.5f; // 0092a9a4
    float time_maxlimit = 3.0f; // 0092a9ac
    float max_allowed_impulse = 1.0f; // 0092a9b4
    float max_allowed_damage = 0.10000000149011612f; // 0092a9b0
    float min_length_passed = 5.0f; // 0092a9b8
    float min_speed = 4.1666669845581055f; // 0092a9bc
    float curv_threshold = 0.0099999997764825821f; // 0092a9c0
    bool debug = false; // 00931cc0
};

struct PressureParameters {
    float C = 1.0f; // 0092a9c4
    float C_perf = 1.0f; // 0092a9c8
    float time_maxlimit = 1.0f; // 0092a9cc
    float time_fallspeed = 1.0f; // 0092a9d0
    float imp_gain_k = 1.0f; // 0092a9d8
    float time_threshold = 0.5f; // 0092a9d4
    float min_impulse = 0.10000000149011612f; // 0092a9dc
};

struct CleanLandingParameters {
    float C = 1.0f; // 0092a9e0
    float C_perf = 1.0f; // 0092a9e4
    float max_allowed_impulse = 1.0f; // 0092a9ec
    float max_allowed_damage = 0.10000000149011612f; // 0092a9e8
    float min_fly_time = 2.0f; // 0092a9f0
    float landing_time = 0.5f; // 0092a9f4
    bool debug = false; // 00931cc4
};

class ScoreParameters {
public:
    explicit ScoreParameters(NativeScoreAllocator& allocator);
    ~ScoreParameters();
    ScoreParameters(const ScoreParameters&) = delete;
    ScoreParameters& operator=(const ScoreParameters&) = delete;

    // 004d23d0: reload retains each current value if its section/key is absent.
    void Load(foundation::IniReader& reader);

    ComboParameters combo;
    AccuracyParameters accuracy;
    FastestLapParameters fastestlap;
    SpeedParameters speed;
    SkidParameters skid;
    PoliceTurnParameters policeturn;
    OverturnParameters overturn2;
    JumpParameters jump;
    KnockdownParameters knockdown;
    DamageParameters damage2;
    KnockoutParameters knockout;
    OvertakeParameters overtake2;
    BlockingParameters blocking;
    TwoWheelParameters two_wheel_riding;
    CleanTurnParameters clean_turn;
    PressureParameters pressure;
    CleanLandingParameters clean_landing;
    bool check_for_player_went_back = true; // 0092a7ec
    float policeTurnCosine = 0.0f; // 00931cb0, derived by 004da2c8
    ScoreNativeTable<float> speedThresholds; // 00931c90
    ScoreNativeTable<float> speedRewards; // 00931ca0

private:
    void LoadCombo(foundation::IniReader& reader); // 004d2544
    void LoadAccuracy(foundation::IniReader& reader); // 004da9a4
    void LoadFastestLap(foundation::IniReader& reader); // 004da95c
    void LoadSpeed(foundation::IniReader& reader); // 004da578
    void LoadSkid(foundation::IniReader& reader); // 004da440
    void LoadPoliceTurn(foundation::IniReader& reader); // 004da2c8
    void LoadOverturn(foundation::IniReader& reader); // 004da1f8
    void LoadJump(foundation::IniReader& reader); // 004da138
    void LoadKnockdown(foundation::IniReader& reader); // 004da0c0
    void LoadDamage(foundation::IniReader& reader); // 004d9da4
    void LoadKnockout(foundation::IniReader& reader); // 004d9cf0
    void LoadOvertake(foundation::IniReader& reader); // 004d9b64
    void LoadBlocking(foundation::IniReader& reader); // 004d9a8c
    void LoadTwoWheel(foundation::IniReader& reader); // 004d99d0
    void LoadCleanTurn(foundation::IniReader& reader); // 004d988c
    void LoadPressure(foundation::IniReader& reader); // 004d97cc
    void LoadCleanLanding(foundation::IniReader& reader); // 004d9700
};

}
