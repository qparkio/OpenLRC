#pragma once

#include <string>
#include <vector>

// These are authored DataBlock values, not replacement hardcoded model lists.
struct TrafficRange {
    float minimum;
    float maximum;
};

struct TrafficDriverConfig {
    TrafficRange acceleration{3.0f, 5.0f};
    TrafficRange deceleration{-8.0f, -5.0f};
    TrafficRange emergencyDeceleration{-15.0f, -12.0f};
    TrafficRange speedVariation{-3.0f, 1.0f};
    TrafficRange overtakePause{5.0f, 10.0f};
    TrafficRange waitingPause{0.5f, 1.2f};
    TrafficRange minimumGap{1.0f, 2.0f};
    TrafficRange obstacleGap{7.0f, 10.0f};
    TrafficRange overtakePriority{0.0f, 0.5f};
    int overtakeType = 1;
    bool changeLane = true;
};

struct TrafficModelConfig {
    std::string configPath;
    std::string scene;
    float weight = 0.0f;
    int aiType = 0;
    bool isPolice = false;
    TrafficDriverConfig driver;
};

struct TrafficPopulationConfig {
    std::string configPath;
    std::string map;
    std::string objectType;
    float radius = 0.0f;
    float density = 0.0f;
    float lodLow = 0.0f;
    float lodMiddle = 0.0f;
    float lodHigh = 0.0f;
    int poolSize = 0;
    int minActivate = 0;
    int initialState = 0;
    int randomSeed = -1;
    std::vector<TrafficModelConfig> models;
};

// rootConfigPath is the filename passed to Init (normally traffic/default.blk).
// populationKey is "ACBubble" or "APBubble". Relative asset references resolve
// against the game root containing resources/, independently of the process cwd.
// Failed loads clear out and never install a fallback pool.
bool LoadTrafficPopulationConfig(const char* rootConfigPath, const char* populationKey,
    TrafficPopulationConfig& out, std::string* error = nullptr);

// The optional exclusion is exposed for authored-data audits. Ambient callers
// must leave it enabled. It does not implement the separate police event system.
bool LoadTrafficPopulationFile(const char* populationPath, TrafficPopulationConfig& out,
    std::string* error = nullptr, bool excludePolice = true);

// Separate CollizionControl.police entries. Duplicates preserve authored order;
// these are not ambient pool probabilities or wanted-level counts.
struct TrafficPoliceBehavior {
    float scale=0, minDistance=0, decelTime=1;
    float distance=0, rate=0, pointZone=0.1f;
    float zoneWidth=0, zoneHeight=0, zonePosition=0;
    bool openPath=true;
};
struct TrafficWallSensor { float ax, az, bx, bz; };
struct TrafficPoliceSteering {
    float mass=10, maxForce=30, maxAngularAcceleration=30, radius=30;
    TrafficPoliceBehavior wander{0.2f,0,1,6,0};
    TrafficPoliceBehavior separation{0.6f,3,1};
    TrafficPoliceBehavior cohesion{0.6f,3,2};
    TrafficPoliceBehavior avoid{1.3f,0,1.2f};
    TrafficPoliceBehavior thrust{5}, brake{25}, path{0.5f,0,0.5f}, wall{1.5f};
    TrafficPoliceBehavior flee{0}, pursuit{0.5f}, arrival{0.5f,0,0.8f}, hinder{0.5f};
    std::vector<TrafficWallSensor> sensors{{0,0,0,10},{0,0,3,4},{0,0,-3,4}};
};
struct TrafficPoliceModelConfig {
    std::string configPath;
    std::string scene;
    float maxSpeed = 0.0f;
    TrafficPoliceSteering steering;
};
struct TrafficPoliceConfig {
    std::string configPath;
    std::string wallFile;
    float minImpulse = 30.0f;
    int raceMode = 0; // Original 1003A434 reads settings.RaceMode, not init arg2.
    std::vector<std::string> zoneFiles; // CollizionControl.statics, authored order
    std::vector<TrafficPoliceModelConfig> models;
};
bool LoadTrafficPoliceConfig(const char* rootConfigPath, TrafficPoliceConfig& out,
    std::string* error = nullptr);
bool LoadTrafficStaticFiles(const char* rootConfigPath, std::vector<std::string>& out,
    std::string* error = nullptr);

struct TrafficCurveRule { std::string name; float distance = 0.0f; };
struct TrafficSignalRule { std::string name, state; };
struct TrafficCrossroadPhase {
    std::string id;
    float duration = 0.0f;
    std::vector<TrafficCurveRule> enableCurves, disableCurves;
    std::vector<std::string> enableBounds, disableBounds;
    std::vector<TrafficSignalRule> signals;
};
struct TrafficCrossroadConfig {
    std::string road;
    float timeOffset = 0.0f;
    std::vector<TrafficCrossroadPhase> phases;
};
struct TrafficControlConfig {
    float updateStep = 0.5f;
    float radius = 100.0f;
    std::vector<TrafficCrossroadConfig> crossroads;
};
bool LoadTrafficControlConfig(const char* rootConfigPath, TrafficControlConfig& out,
    std::string* error = nullptr);
