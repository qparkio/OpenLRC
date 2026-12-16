// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: AI Subsystem
// File: LRC/prog/ai/AICarPlayer.cpp
// Authentic reconstruction from lada.exe (VA: 0x0044a721 - 0x004571bc)
// Assert string: ../../LRC/prog/ai/AICarPlayer.cpp
// ============================================================================

#include "AICarPlayer.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>

// ============================================================================
// AIHandbrakeTurn Implementation
// ============================================================================
AIHandbrakeTurn::AIHandbrakeTurn()
    : hbLookupStartFixed(2.0f),
      hbLookupStartVel(1.0f),
      hbLookupEndFixed(2.0f),
      hbLookupEndVel(10.0f),
      hbUseCvel(80.0f / 3.6f),
      hbReleaseCvel(70.0f / 3.6f),
      hbWvelRatioOn(1.2f),
      hbWvelRatioOff(1.0f),
      hbMinOnCurv(0.03f),
      hbMinOffCurv(0.02f),
      hbTimeOut(0.5f),
      hbMaxWheelAng(5.0f * (M_PI / 180.0f)),
      hbReqGrow(1.0f),
      hbReqFall(1.0f),
      hbReqMax(2.0f),
      hbReqActivate(1.0f),
      active(false),
      timer(0.0f),
      currentRequest(0.0f)
{
}

void AIHandbrakeTurn::reset()
{
    active = false;
    timer = 0.0f;
    currentRequest = 0.0f;
}

// 0x004509d8: Load handbrakeTurn configuration block
void AIHandbrakeTurn::load(const DataBlock& blk)
{
    const DataBlock* hbBlk = blk.getBlockByName("handbrakeTurn");
    if (!hbBlk) return;

    hbLookupStartFixed = hbBlk->getReal("hbLookupStartFixed", 2.0f);
    hbLookupStartVel   = hbBlk->getReal("hbLookupStartVel", 1.0f);
    hbLookupEndFixed   = hbBlk->getReal("hbLookupEndFixed", 2.0f);
    hbLookupEndVel     = hbBlk->getReal("hbLookupEndVel", 10.0f);

    float useKmH = hbBlk->getReal("hbUseCvel", 80.0f);
    hbUseCvel = useKmH / 3.6f;

    float relKmH = hbBlk->getReal("hbReleaseCvel", 70.0f);
    hbReleaseCvel = relKmH / 3.6f;

    hbWvelRatioOn      = hbBlk->getReal("hbWvelRatioOn", 1.2f);
    hbWvelRatioOff     = hbBlk->getReal("hbWvelRatioOff", 1.0f);
    hbMinOnCurv        = hbBlk->getReal("hbMinOnCurv", 0.03f);
    hbMinOffCurv       = hbBlk->getReal("hbMinOffCurv", 0.02f);
    hbTimeOut          = hbBlk->getReal("hbTimeOut", 0.5f);

    float angDeg = hbBlk->getReal("hbMaxWheelAng", 5.0f);
    hbMaxWheelAng      = angDeg * (M_PI / 180.0f);

    hbReqGrow          = hbBlk->getReal("hbReqGrow", 1.0f);
    hbReqFall          = hbBlk->getReal("hbReqFall", 1.0f);
    hbReqMax           = hbBlk->getReal("hbReqMax", 2.0f);
    hbReqActivate      = hbBlk->getReal("hbReqActivate", 1.0f);
}

// 0x0044f238: Handbrake Turn State Machine Update
void AIHandbrakeTurn::update(AICarPlayer* player, float dt)
{
    if (!player) return;

    float speed = player->getSpeed();
    Road* road = nullptr; // queried via player

    float lookDist = player->getCurrentRoadDist() + hbLookupStartFixed + speed * hbLookupStartVel;
    float curvature = 0.0f; // curvature at lookDist

    if (!active) {
        // Activation check: Sharp turn ahead at high speed
        if (speed >= hbUseCvel && curvature >= hbMinOnCurv) {
            currentRequest += hbReqGrow * dt;
            if (currentRequest >= hbReqActivate) {
                active = true;
                timer = 0.0f;
                #ifdef _DEBUG
                printf("HANDBRAKE\n");
                #endif
            }
        } else {
            currentRequest = std::max(0.0f, currentRequest - hbReqFall * dt);
        }
    } else {
        // Active handbrake state
        timer += dt;
        if (timer >= hbTimeOut) {
            active = false;
            #ifdef _DEBUG
            printf("time hb off\n");
            #endif
        } else if (speed < hbReleaseCvel) {
            active = false;
            #ifdef _DEBUG
            printf("cvel hbr off\n");
            #endif
        } else if (curvature < hbMinOffCurv) {
            active = false;
            #ifdef _DEBUG
            printf("curv hbr off\n");
            #endif
        }
    }
}

// ============================================================================
// AIDriveBack Implementation
// ============================================================================
AIDriveBack::AIDriveBack()
    : bumpedTimeout(1.5f),
      minSpeed(3.0f),
      driveBackTime(1.5f),
      stuckTimer(0.0f),
      reverseTimer(0.0f),
      inReverse(false)
{
}

void AIDriveBack::reset()
{
    stuckTimer = 0.0f;
    reverseTimer = 0.0f;
    inReverse = false;
}

// 0x0045097c: Load driveBack configuration block
void AIDriveBack::load(const DataBlock& blk)
{
    const DataBlock* dbBlk = blk.getBlockByName("driveBack");
    if (!dbBlk) return;

    bumpedTimeout = dbBlk->getReal("bumpedTimeout", 1.5f);
    minSpeed      = dbBlk->getReal("minSpeed", 3.0f);
    driveBackTime = dbBlk->getReal("driveBackTime", 1.5f);
}

// 0x0044ccc0: Collision Stuck Detection & Reverse Maneuver
void AIDriveBack::update(AICarPlayer* player, float dt)
{
    if (!player) return;

    float speed = player->getSpeed();

    if (!inReverse) {
        // If vehicle is commanded forward but speed is below threshold -> stuck
        if (speed < minSpeed) {
            stuckTimer += dt;
            if (stuckTimer >= bumpedTimeout) {
                inReverse = true;
                reverseTimer = driveBackTime;
                stuckTimer = 0.0f;
                #ifdef _DEBUG
                printf("bumped reset\n");
                #endif
            }
        } else {
            stuckTimer = 0.0f;
        }
    } else {
        // Executing reverse maneuver
        reverseTimer -= dt;
        if (reverseTimer <= 0.0f) {
            inReverse = false;
            #ifdef _DEBUG
            printf("go back reset\n");
            #endif
        }
    }
}

// ============================================================================
// AISelectAttack Implementation
// ============================================================================
AISelectAttack::AISelectAttack()
    : reselectTime(1.5f),
      frontDistance(20.0f),
      probability(0.3f),
      timer(0.0f),
      isAttacking(false)
{
}

void AISelectAttack::reset()
{
    timer = 0.0f;
    isAttacking = false;
}

// 0x004508cc: Load selectAttack configuration block
void AISelectAttack::load(const DataBlock& blk)
{
    const DataBlock* attBlk = blk.getBlockByName("selectAttack");
    if (!attBlk) return;

    reselectTime  = attBlk->getReal("reselectTime", 1.5f);
    frontDistance = attBlk->getReal("frontDistance", 20.0f);
    probability   = attBlk->getReal("probability", 0.3f);
}

void AISelectAttack::update(AICarPlayer* player, float dt)
{
    timer += dt;
    if (timer >= reselectTime) {
        timer = 0.0f;
        float roll = (float)::rand() / (float)RAND_MAX;
        isAttacking = (roll < probability);
    }
}

// ============================================================================
// AISelectBlocking Implementation
// ============================================================================
AISelectBlocking::AISelectBlocking()
    : reselectTime(1.5f),
      backDistance(50.0f),
      probability(0.3f),
      timer(0.0f),
      isBlocking(false)
{
}

void AISelectBlocking::reset()
{
    timer = 0.0f;
    isBlocking = false;
}

// 0x00450924: Load selectBlocking configuration block
void AISelectBlocking::load(const DataBlock& blk)
{
    const DataBlock* blkBlk = blk.getBlockByName("selectBlocking");
    if (!blkBlk) return;

    reselectTime = blkBlk->getReal("reselectTime", 1.5f);
    backDistance = blkBlk->getReal("backDistance", 50.0f);
    probability  = blkBlk->getReal("probability", 0.3f);
}

void AISelectBlocking::update(AICarPlayer* player, float dt)
{
    timer += dt;
    if (timer >= reselectTime) {
        timer = 0.0f;
        float roll = (float)::rand() / (float)RAND_MAX;
        isBlocking = (roll < probability);
    }
}

// ============================================================================
// AIWaitForHuman Implementation
// ============================================================================
AIWaitForHuman::AIWaitForHuman()
    : maxWaitTime(10.0f),
      enabled(true),
      worldDist(50.0f),
      splineDistBegin(30.0f),
      splineDistEnd(10.0f),
      splineDistMinSpeed(15.0f),
      waitSpeedHigh(25.0f),
      waitSpeedLow(15.0f),
      drainAdrenalinDist(60.0f),
      drainAdrenalinSpeed(5.0f),
      waitTimer(0.0f),
      isWaiting(false)
{
}

void AIWaitForHuman::reset()
{
    waitTimer = 0.0f;
    isWaiting = false;
}

// 0x004505f8: Load skill-dependent waitForHuman configuration
void AIWaitForHuman::load(const DataBlock& blk, int skillLevel)
{
    const DataBlock* wfBlk = blk.getBlockByName("waitForHuman");
    if (!wfBlk) return;

    char skillName[32];
    snprintf(skillName, sizeof(skillName), "skill%d", skillLevel);
    const DataBlock* skBlk = wfBlk->getBlockByName(skillName);
    if (!skBlk) {
        skBlk = wfBlk; // fallback to parent block
    }

    enabled             = skBlk->getBool("enabled", true);
    maxWaitTime         = skBlk->getReal("maxWaitTime", 10.0f);
    worldDist           = skBlk->getReal("worldDist", 50.0f);
    splineDistBegin     = skBlk->getReal("splineDistBegin", 30.0f);
    splineDistEnd       = skBlk->getReal("splineDistEnd", 10.0f);
    splineDistMinSpeed  = skBlk->getReal("splineDistMinSpeed", 15.0f);
    waitSpeedHigh       = skBlk->getReal("waitSpeedHigh", 25.0f);
    waitSpeedLow        = skBlk->getReal("waitSpeedLow", 15.0f);
    drainAdrenalinDist  = skBlk->getReal("drainAdrenalinDist", 60.0f);
    drainAdrenalinSpeed = skBlk->getReal("drainAdrenalinSpeed", 5.0f);
}

// 0x0044ff40: Rubber-band Wait Logic
void AIWaitForHuman::update(AICarPlayer* player, float dt)
{
    if (!enabled || !player) return;

    // Simulate human player distance checking
    float humanDist = 40.0f; // placeholder distance to human car

    if (!isWaiting) {
        if (humanDist >= splineDistBegin) {
            isWaiting = true;
            waitTimer = 0.0f;
            #ifdef _DEBUG
            printf("Wait started\n");
            #endif
        }
    } else {
        waitTimer += dt;
        if (waitTimer >= maxWaitTime) {
            isWaiting = false;
            #ifdef _DEBUG
            printf("WAIT EXPIRED!\n");
            #endif
        } else if (humanDist <= splineDistEnd) {
            isWaiting = false;
            #ifdef _DEBUG
            printf("AI Wait: Human successfully came close\n");
            printf("Wait ended\n");
            #endif
        }
    }
}

// ============================================================================
// AIAdjustToHuman Implementation
// ============================================================================
AIAdjustToHuman::AIAdjustToHuman()
    : enabled(true),
      adrGrowRate(1.2f),
      adrGainDistance(40.0f),
      maxTricksLastPlace(3.0f),
      deathMatchLastPlace(3.0f),
      torqueDist(30.0f),
      torqueAdd(50.0f)
{
}

void AIAdjustToHuman::reset()
{
}

// 0x00450380: Load skill-dependent adjustToHuman configuration
void AIAdjustToHuman::load(const DataBlock& blk, int skillLevel)
{
    const DataBlock* adjBlk = blk.getBlockByName("adjustToHuman");
    if (!adjBlk) return;

    char skillName[32];
    snprintf(skillName, sizeof(skillName), "skill%d", skillLevel);
    const DataBlock* skBlk = adjBlk->getBlockByName(skillName);
    if (!skBlk) {
        skBlk = adjBlk;
    }

    enabled             = skBlk->getBool("enabled", true);
    adrGrowRate         = skBlk->getReal("adrGrowRate", 1.2f);
    adrGainDistance     = skBlk->getReal("adrGainDistance", 40.0f);
    maxTricksLastPlace  = skBlk->getReal("maxTricksLastPlace", 3.0f);
    deathMatchLastPlace = skBlk->getReal("deathMatchLastPlace", 3.0f);
    torqueDist          = skBlk->getReal("torqueDist", 30.0f);
    torqueAdd           = skBlk->getReal("torqueAdd", 50.0f);
}

void AIAdjustToHuman::update(AICarPlayer* player, float dt)
{
    if (!enabled || !player) return;
    // Torque / boost scaling based on gap to player
}

// ============================================================================
// AICarPlayer Implementation
// ============================================================================
AICarPlayer::AICarPlayer(Road* roadInstance, NewRoad* graphInstance)
    : road(roadInstance),
      roadGraph(graphInstance),
      carPos(0.0f, 0.0f, 0.0f),
      carVel(0.0f, 0.0f, 0.0f),
      carForward(0.0f, 0.0f, 1.0f),
      carRight(1.0f, 0.0f, 0.0f),
      speed(0.0f),
      currentRoadDist(0.0f),
      targetLaneOffset(0.0f),
      fixed_targ_dist(6.0f),
      vel_targ_dist(0.1f),
      obstacle_max_dist(40.0f),
      random_targ_fp_change(0.0f),
      optional_select_coeff(50.0f),
      skillLevel(0),
      currentBehavior("NormalDrive")
{
}

AICarPlayer::~AICarPlayer()
{
}

void AICarPlayer::reset()
{
    controls.reset();
    handbrakeTurn.reset();
    driveBack.reset();
    selectAttack.reset();
    selectBlocking.reset();
    waitForHuman.reset();
    adjustToHuman.reset();
    speed = 0.0f;
    currentRoadDist = 0.0f;
    targetLaneOffset = 0.0f;
}

// 0x004515ac & 0x00453020: Load core AI parameters from resources/game/ai.blk
void AICarPlayer::loadConfig(const char* ai_blk)
{
    DataBlock blk;
    if (!blk.load(ai_blk)) {
        return;
    }

    const DataBlock* genBlk = blk.getBlockByName("general");
    if (!genBlk) genBlk = &blk;

    fixed_targ_dist       = genBlk->getReal("fixed_targ_dist", 6.0f);
    vel_targ_dist         = genBlk->getReal("vel_targ_dist", 0.1f);
    obstacle_max_dist     = genBlk->getReal("obstacle_max_dist", 40.0f);
    random_targ_fp_change = genBlk->getReal("random_targ_fp_change", 0.0f);
    optional_select_coeff = genBlk->getReal("optional_select_coeff", 50.0f);

    // Overtake configuration (0x00453020)
    overtake.minRadiusOvertake = genBlk->getReal("minRadiusOvertake", 0.5f);
    overtake.maxRadiusOvertake = genBlk->getReal("maxRadiusOvertake", 1.5f);
    overtake.maxTimeOvertake   = genBlk->getReal("maxTimeOvertake", 10.0f);
    overtake.actRate           = genBlk->getReal("actRate", 0.05f);
}

// 0x004525f0: Load tactical subsystems from resources/game/ai_subsystems.blk
void AICarPlayer::loadSubsystems(const char* subsys_blk)
{
    DataBlock blk;
    if (!blk.load(subsys_blk)) {
        return;
    }

    handbrakeTurn.load(blk);
    driveBack.load(blk);
    selectAttack.load(blk);
    selectBlocking.load(blk);
    waitForHuman.load(blk, skillLevel);
    adjustToHuman.load(blk, skillLevel);
}

void AICarPlayer::setTransform(const Point3& pos, const Point3& forward, const Point3& velocity)
{
    carPos = pos;
    carForward = forward;
    carForward.normalize();
    carVel = velocity;
    speed = velocity.length();

    Point3 up(0.0f, 1.0f, 0.0f);
    carRight = Point3::cross(up, carForward);
    carRight.normalize();

    if (road) {
        currentRoadDist = road->getTotalLength() > 0.0f ? 
            std::fmod(pos.x, road->getTotalLength()) : pos.x;
        if (currentRoadDist < 0.0f) currentRoadDist += road->getTotalLength();
    }
}

// 0x00454e00: Main Update Loop
void AICarPlayer::update(float dt)
{
    if (dt <= 0.0f) return;

    // 1. Update tactical subsystem timers and state machines
    updateTacticalManeuvers(dt);

    // 2. Reverse recovery override
    if (driveBack.inReverse) {
        controls.reset();
        controls.throttle = 0.8f;
        controls.reverse = true;
        controls.steer = 0.5f; // cut wheels while reversing out
        return;
    }

    // 3. Spline Tracking & Steering lookahead
    updateSplineTracking(dt);

    // 4. Obstacle Avoidance & Overtake line selection
    updateObstacleAvoidance(dt);
}

// 0x00454e00 lines 1520-1577: Pure pursuit waypoint calculation
void AICarPlayer::updateSplineTracking(float dt)
{
    if (!road) return;

    // Lookahead distance: L = fixed + vel * v
    float lookahead = fixed_targ_dist + vel_targ_dist * speed;
    float targetDist = currentRoadDist + lookahead;

    if (road->getTotalLength() > 0.0f) {
        targetDist = std::fmod(targetDist, road->getTotalLength());
    }

    // Centerline position and tangent
    Point3 targetPos = road->getPoint(targetDist, targetLaneOffset);
    float curvature = road->getCurvature(targetDist);

    // Calculate pure pursuit steering
    updateSteering(dt, targetPos);

    // Speed governor based on curvature and human wait state
    updateThrottleAndBrake(dt, curvature);
}

// Steering error calculation
void AICarPlayer::updateSteering(float dt, const Point3& targetPoint)
{
    Point3 toTarget = targetPoint - carPos;
    toTarget.y = 0.0f; // horizontal plane only
    float dist = toTarget.length();
    if (dist < 1e-4f) {
        controls.steer = 0.0f;
        return;
    }

    toTarget.normalize();

    // Lateral offset error projected onto vehicle right vector
    float lateralError = Point3::dot(toTarget, carRight);

    // Proportional steering command clamped to [-1, 1]
    float steerGain = 2.0f;
    controls.steer = std::clamp(lateralError * steerGain, -1.0f, 1.0f);
}

// Curvature and speed regulation
void AICarPlayer::updateThrottleAndBrake(float dt, float targetCurvature)
{
    // Max allowable lateral acceleration ~ 8.0 m/s^2
    const float maxLatAcc = 8.5f;
    float safeSpeed = 60.0f; // top speed on straightaways (m/s)

    if (targetCurvature > 1e-4f) {
        safeSpeed = std::sqrt(maxLatAcc / targetCurvature);
    }

    // Cap speed if rubber-band wait active
    if (waitForHuman.isWaiting) {
        safeSpeed = std::min(safeSpeed, waitForHuman.waitSpeedLow);
    }

    // Handbrake execution
    if (handbrakeTurn.active) {
        controls.handbrake = true;
        controls.throttle = 0.2f;
        controls.brake = 0.0f;
        return;
    } else {
        controls.handbrake = false;
    }

    if (speed < safeSpeed - 1.0f) {
        controls.throttle = 1.0f;
        controls.brake = 0.0f;
        controls.reverse = false;
    } else if (speed > safeSpeed + 2.0f) {
        controls.throttle = 0.0f;
        controls.brake = std::clamp((speed - safeSpeed) / 5.0f, 0.2f, 1.0f);
        controls.reverse = false;
    } else {
        controls.throttle = 0.4f;
        controls.brake = 0.0f;
        controls.reverse = false;
    }
}

void AICarPlayer::updateObstacleAvoidance(float dt)
{
    // Adjust targetLaneOffset if attacking or blocking
    if (selectAttack.isAttacking) {
        targetLaneOffset = overtake.maxRadiusOvertake;
    } else if (selectBlocking.isBlocking) {
        targetLaneOffset = 0.0f; // hold the center of the track
    } else {
        targetLaneOffset = 0.0f;
    }
}

void AICarPlayer::updateTacticalManeuvers(float dt)
{
    handbrakeTurn.update(this, dt);
    driveBack.update(this, dt);
    selectAttack.update(this, dt);
    selectBlocking.update(this, dt);
    waitForHuman.update(this, dt);
    adjustToHuman.update(this, dt);
}
