// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: AI Subsystem
// File: LRC/prog/ai/AICarPlayer.h
// Authentic reconstruction from lada.exe (VA: 0x0044a721 - 0x004571bc)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "Road.h"
#include "NewRoad.h"
#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <string>

// Forward declarations
class AICarPlayer;

// ============================================================================
// AIControlState - Output Commands Dispatched to Vehicle Physics
// ============================================================================
struct AIControlState {
    float throttle;     // 0.0 .. 1.0
    float brake;        // 0.0 .. 1.0
    float steer;        // -1.0 (left) .. 1.0 (right)
    bool  handbrake;    // Handbrake flag
    bool  nitro;        // Adrenaline / boost / turbo flag
    bool  reverse;      // Reverse gear flag

    AIControlState()
        : throttle(0.0f), brake(0.0f), steer(0.0f),
          handbrake(false), nitro(false), reverse(false)
    {}

    void reset() {
        throttle = 0.0f;
        brake = 0.0f;
        steer = 0.0f;
        handbrake = false;
        nitro = false;
        reverse = false;
    }
};

// ============================================================================
// AIHandbrakeTurn - Subsystem for Executing High-Speed Hairpin Drifts
// Native address: 0x004509d8 (loader) & 0x0044f238 (update)
// ============================================================================
struct AIHandbrakeTurn {
    // Configuration parameters
    float hbLookupStartFixed; // 2.0f
    float hbLookupStartVel;   // 1.0f
    float hbLookupEndFixed;   // 2.0f
    float hbLookupEndVel;     // 10.0f
    float hbUseCvel;          // 80.0f km/h / 3.6f = 22.22 m/s
    float hbReleaseCvel;      // 70.0f km/h / 3.6f = 19.44 m/s
    float hbWvelRatioOn;      // 1.2f
    float hbWvelRatioOff;     // 1.0f
    float hbMinOnCurv;        // 0.03f
    float hbMinOffCurv;       // 0.02f
    float hbTimeOut;          // 0.5f
    float hbMaxWheelAng;      // 5.0 deg (in rad)
    float hbReqGrow;          // 1.0f
    float hbReqFall;          // 1.0f
    float hbReqMax;           // 2.0f
    float hbReqActivate;      // 1.0f

    // Runtime state
    bool  active;
    float timer;
    float currentRequest;

    AIHandbrakeTurn();
    void load(const DataBlock& blk);
    void reset();
    void update(AICarPlayer* player, float dt);
};

// ============================================================================
// AIDriveBack - Obstacle Collision & Reverse Recovery Subsystem
// Native address: 0x0045097c (loader) & 0x0044ccc0 (update)
// ============================================================================
struct AIDriveBack {
    // Configuration parameters
    float bumpedTimeout;  // 1.5f: Time immobile before initiating reverse
    float minSpeed;       // 3.0f: Velocity threshold to consider car stuck
    float driveBackTime;  // 1.5f: Duration to reverse out of collision

    // Runtime state
    float stuckTimer;
    float reverseTimer;
    bool  inReverse;

    AIDriveBack();
    void load(const DataBlock& blk);
    void reset();
    void update(AICarPlayer* player, float dt);
};

// ============================================================================
// AISelectAttack - Tactical Aggression & Overtaking Pressure Subsystem
// Native address: 0x004508cc (loader) & 0x0044fd20 (update)
// ============================================================================
struct AISelectAttack {
    float reselectTime;   // 1.5f
    float frontDistance;  // 20.0f
    float probability;    // 0.3f

    float timer;
    bool  isAttacking;

    AISelectAttack();
    void load(const DataBlock& blk);
    void reset();
    void update(AICarPlayer* player, float dt);
};

// ============================================================================
// AISelectBlocking - Defensive Positioning & Line Blocking Subsystem
// Native address: 0x00450924 (loader) & 0x0044fe38 (update)
// ============================================================================
struct AISelectBlocking {
    float reselectTime;   // 1.5f
    float backDistance;   // 50.0f
    float probability;    // 0.3f

    float timer;
    bool  isBlocking;

    AISelectBlocking();
    void load(const DataBlock& blk);
    void reset();
    void update(AICarPlayer* player, float dt);
};

// ============================================================================
// AIWaitForHuman - Dynamic Rubber-Banding / Throttle Throttling Subsystem
// Native address: 0x004505f8 (loader) & 0x0044ff40 (update)
// ============================================================================
struct AIWaitForHuman {
    float maxWaitTime;        // 10.0f: Max duration AI will wait before resuming race
    bool  enabled;            // true
    float worldDist;          // 50.0f: Max Euclidean distance to human
    float splineDistBegin;    // 30.0f: Spline distance ahead to begin waiting
    float splineDistEnd;      // 10.0f: Spline distance threshold where human has caught up
    float splineDistMinSpeed; // 15.0f: Min speed while human is trailing
    float waitSpeedHigh;      // 25.0f: Upper speed limit during wait state
    float waitSpeedLow;       // 15.0f: Lower speed limit during wait state
    float drainAdrenalinDist; // 60.0f: Distance to human at which adrenaline begins draining
    float drainAdrenalinSpeed;// 5.0f:  Rate of adrenaline drain

    // Runtime state
    float waitTimer;
    bool  isWaiting;

    AIWaitForHuman();
    void load(const DataBlock& blk, int skillLevel);
    void reset();
    void update(AICarPlayer* player, float dt);
};

// ============================================================================
// AIAdjustToHuman - Torque & Boost Dynamic Skill Balancing Subsystem
// Native address: 0x00450380 (loader) & 0x004501b4 (update)
// ============================================================================
struct AIAdjustToHuman {
    bool  enabled;            // true
    float adrGrowRate;        // 1.2f
    float adrGainDistance;    // 40.0f
    float maxTricksLastPlace; // 3.0f
    float deathMatchLastPlace;// 3.0f
    float torqueDist;         // 30.0f
    float torqueAdd;          // 50.0f

    AIAdjustToHuman();
    void load(const DataBlock& blk, int skillLevel);
    void reset();
    void update(AICarPlayer* player, float dt);
};

// ============================================================================
// AIOvertakeParams - Overtaking Envelope Configuration
// Native address: 0x00453020
// ============================================================================
struct AIOvertakeParams {
    float minRadiusOvertake; // 0.5f: Min lateral clearance required to pass
    float maxRadiusOvertake; // 1.5f: Max lateral clearance used for passing
    float maxTimeOvertake;   // 10.0f: Max duration to execute overtake maneuver
    float actRate;           // 0.05f: Update rate for overtake decisions

    AIOvertakeParams()
        : minRadiusOvertake(0.5f),
          maxRadiusOvertake(1.5f),
          maxTimeOvertake(10.0f),
          actRate(0.05f)
    {}
};

// ============================================================================
// AICarPlayer - Autonomous Vehicle Controller & Racing AI
// Reconstructed from LRC/prog/ai/AICarPlayer.cpp (0x0044a721 - 0x004571bc)
// ============================================================================
class AICarPlayer {
public:
    AICarPlayer(Road* roadInstance = nullptr, NewRoad* graphInstance = nullptr);
    virtual ~AICarPlayer();

    // Lifecycle
    virtual void update(float dt);
    virtual void reset();

    // Configuration Loading
    void loadConfig(const char* ai_blk = "resources/game/ai.blk");
    void loadSubsystems(const char* subsys_blk = "resources/game/ai_subsystems.blk");

    // Kinematics and Placement
    void setTransform(const Point3& pos, const Point3& forward, const Point3& velocity);
    void setSkillLevel(int skill) { skillLevel = skill; }
    int  getSkillLevel() const { return skillLevel; }

    // Subsystems Accessors
    AIHandbrakeTurn&  getHandbrakeTurn()  { return handbrakeTurn; }
    AIDriveBack&      getDriveBack()      { return driveBack; }
    AISelectAttack&   getSelectAttack()   { return selectAttack; }
    AISelectBlocking& getSelectBlocking() { return selectBlocking; }
    AIWaitForHuman&   getWaitForHuman()   { return waitForHuman; }
    AIAdjustToHuman&  getAdjustToHuman()  { return adjustToHuman; }

    // Control Output
    const AIControlState& getControls() const { return controls; }

    // Queries
    const Point3& getPosition() const { return carPos; }
    const Point3& getVelocity() const { return carVel; }
    float getSpeed() const { return speed; }
    float getCurrentRoadDist() const { return currentRoadDist; }
    const std::string& getCurrentBehavior() const { return currentBehavior; }

    // Road Binding
    void setRoad(Road* r) { road = r; }
    void setNewRoad(NewRoad* nr) { roadGraph = nr; }

protected:
    // Core AI Step Routines
    void updateSplineTracking(float dt);
    void updateObstacleAvoidance(float dt);
    void updateTacticalManeuvers(float dt);
    void updateThrottleAndBrake(float dt, float targetCurvature);
    void updateSteering(float dt, const Point3& targetPoint);

    // References
    Road*    road;
    NewRoad* roadGraph;

    // Kinematics
    Point3 carPos;
    Point3 carVel;
    Point3 carForward;
    Point3 carRight;
    float  speed;
    float  currentRoadDist;
    float  targetLaneOffset;

    // Steering Lookahead Parameters (0x004515ac)
    float fixed_targ_dist;       // 6.0f: Base lookahead distance
    float vel_targ_dist;         // 0.1f: Speed-proportional lookahead factor
    float obstacle_max_dist;     // 40.0f: Raycast / detection range for cars & obstacles
    float random_targ_fp_change; // 0.0f: Randomized waypoint variation
    float optional_select_coeff; // 50.0f: Weight for choosing optional shortcut routes

    // Subsystem Components
    AIHandbrakeTurn  handbrakeTurn;
    AIDriveBack      driveBack;
    AISelectAttack   selectAttack;
    AISelectBlocking selectBlocking;
    AIWaitForHuman   waitForHuman;
    AIAdjustToHuman  adjustToHuman;
    AIOvertakeParams overtake;

    // Controller Output
    AIControlState controls;
    int skillLevel;
    std::string currentBehavior;
};
