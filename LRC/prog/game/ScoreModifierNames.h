#pragma once

// Mutable native name pointers at 008fbc5c..008fbc98. Some dispatchers use
// pointer identity, so the virtual getters must share these storage locations.
namespace lrc_score_names {
extern const char* accuracy;
extern const char* fastestlap;
extern const char* speed;
extern const char* skid;
extern const char* policeturn;
extern const char* overturn;
extern const char* jump;
extern const char* knockdown;
extern const char* damage;
extern const char* knockout;
extern const char* overtake;
extern const char* blocking;
extern const char* twoWheel;
extern const char* cleanTurn;
extern const char* pressure;
extern const char* cleanLanding;
}
