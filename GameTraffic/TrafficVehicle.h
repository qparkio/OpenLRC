// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club - TrafficLib (Gaijin Entertainment)
// Ambient vehicles. Separate native police actors live in PoliceVehicle.h.
// ============================================================================

#pragma once

#include "RoadNetwork.h"
#include "ITrafficEngineHost.h"
#include "TrafficConfig.h"
#include "TrafficPerception.h"
#include <string>

struct TrafficPlayerState {
    Vector3D position{}, velocity{}, forward{0, 0, 1};
    Vector3D boundsCenter{}; // Local bbox midpoint; actual origin stays position.
    Vector3D worldBoundsCenter{};
    bool hasWorldBoundsCenter = false;
    float length = 0, width = 0;
    bool valid = false;
};
Vector3D TrafficPlayerFootprintPosition(const TrafficPlayerState& state);
TrafficPlayerState CaptureTrafficPlayerState(ITrafficEngineHost* host,
    const Vector3D& fallbackPosition);

enum VehicleType {
    VEHICLE_AMBIENT_CAR_STD     = 0, // VAZ-2108 / VAZ-2109
    VEHICLE_AMBIENT_CAR_PRIVATE = 1, // Volga / Muscovite
    VEHICLE_AMBIENT_CAR_PUBLIC  = 2, // Ikarus / Trolleybus
    VEHICLE_AMBIENT_CAR_SPECIAL = 3, // Gazelle / Kamaz
    VEHICLE_AMBIENT_CAR_CAMPER  = 4, // VAZ-2104 with luggage rack
    VEHICLE_AMBIENT_CAR_RACER   = 5, // Tuned street racer
    VEHICLE_AMBIENT_CAR_TAXI    = 6,
    VEHICLE_OPPONENT_POLICE     = 7  // VAZ-2105 / 2110 GAI
};

/**
 * AIPhysVehicle - Base vehicle class in TrafficLib (Gaijin AIPhysVehicle / AIAmbientCar)
 */
class AIPhysVehicle {
public:
    AIPhysVehicle(ITrafficEngineHost* pHost, VehicleType type, const std::string& sceneName);
    virtual ~AIPhysVehicle();

    bool Prepare();
    void SetRandomSeed(std::uint32_t seed) { m_random = seed ? seed : 1; }
    float GetLength() const { return m_length; }
    float GetWidth() const { return m_width; }
    Vector3D GetFootprintPosition() const;
    Vector3D PredictFootprint(float seconds, Vector3D& forward) const;
    void RefreshPhysicalState();
    const Vector3D& GetBoundsCenter() const { return m_boundsCenter; }
    const Vector3D& GetVelocity() const { return m_velocity; }
    bool IsChangingLane() const { return m_laneChangeTarget != nullptr; }
    virtual bool SpawnOnLane(AIBSplineLane* pLane, float startT = 0.0f);
    virtual void Update(float dt, const Vector3D& playerPos, const std::vector<AIPhysVehicle*>* otherCars = nullptr,
        const TrafficPlayerState* playerState = nullptr, const std::vector<TrafficObstacle>* external = nullptr);

    bool IsActive() const { return m_active && (m_hModel != nullptr); }
    void SetActive(bool act);

    const Vector3D& GetPosition() const { return m_position; }
    const Vector3D& GetDirection() const { return m_direction; }
    float GetSpeed() const { return m_speed; }
    ITrafficCar* GetModelHandle() const { return m_hModel; }
    AIBSplineLane* GetLane() const { return m_pLane; }
    bool IsRouteBlocked() const { return m_routeBlocked; }

protected:
    void BuildWorldMatrix(TrafficMatrix& outTm) const;
    void UpdateNativePose();
    bool FindRoadHeight(const Vector3D& point, float heightHint, float& height) const;

    ITrafficEngineHost* m_pHost;
    VehicleType m_type;
    std::string m_sceneName;
    ITrafficCar* m_hModel; // Engine-owned car from host slot +0x08

    Vector3D m_position;
    Vector3D m_direction;
    float m_speed;
    float m_targetSpeed;

    AIBSplineLane* m_pLane;
    float m_paramT; // Progress along spline [0.0, 1.0]
    bool m_active;
    float m_lifeTimer;
    float m_groundHeight;
    float m_groundClearance;
    float m_diagnosticTimer;
    bool m_routeBlocked;
    float m_blockedTimer;
    float m_hornCooldown;
    bool m_isBraking;
    float m_steerAngle;
    float m_wheelbase;
    float m_flashTimer;
    bool m_waitingHysteresis;
    float m_headlightFlashTimer;
    TrafficDriverConfig m_driver;
    std::uint32_t m_random = 1;
    float Sample(TrafficRange range);
    float m_length = 0, m_width = 0;
    Vector3D m_velocity{}, m_boundsCenter{};
    float m_acceleration = 3, m_deceleration = 6, m_emergencyDeceleration = 13;
    float m_minimumGap = 1.5f, m_obstacleGap = 8.5f;
    float m_overtakeTimer = 0, m_hornRemaining = 0;
    float m_overtakePriority = 0, m_waitingRemaining = 0;
    float m_speedVariation = 0;
    bool m_physicalState = false;
    bool m_physicalUpright = true;
    Vector3D m_nativeBoundsPosition{}, m_recoveryAnchor{};
    float m_recoveryTime = 0, m_warningCooldown = 0;
    const std::vector<TrafficObstacle>* m_external = nullptr; // Borrowed only for Update.
    AIBSplineLane* m_laneChangeTarget = nullptr;
    BSpline2 m_transition;
    float m_transitionDistance = 0, m_transitionEndDistance = 0;
    void UpdateStep(float dt, const TrafficPlayerState& player,
        const std::vector<AIPhysVehicle*>* otherCars);
    Vector3D PathPoint(float ahead, Vector3D* tangent = nullptr) const;
    float ObstacleGap(const TrafficPlayerState& player,
        const std::vector<AIPhysVehicle*>* otherCars, float& leaderSpeed) const;
    bool BeginLaneChange(const TrafficPlayerState& player,
        const std::vector<AIPhysVehicle*>* otherCars, bool urgent = false);
    bool OncomingPlayer(const TrafficPlayerState& player) const;
    void UpdatePhysical(float dt, const TrafficPlayerState& player,
        const std::vector<AIPhysVehicle*>* otherCars);
    void ApplyDriver(const TrafficDriverConfig& driver);
};

/**
 * AIAmbientCar - Civilian traffic car (VAZ-2108, VAZ-2109, Gazel, etc.)
 */
class AIAmbientCar : public AIPhysVehicle {
public:
    AIAmbientCar(ITrafficEngineHost* pHost, const std::string& sceneName);
    AIAmbientCar(ITrafficEngineHost* pHost, const TrafficModelConfig& model);
    virtual ~AIAmbientCar() = default;
};
