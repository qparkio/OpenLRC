#pragma once

#include "ITrafficEngineHost.h"
#include "RoadNetwork.h"
#include "TrafficConfig.h"
#include "TrafficPerception.h"

// An engine-owned physical police car, independent of the ambient spline pool.
// Native factory/control/lights are reversed; the original seven-state steering
// force graph is not fully reconstructed. This actor supplies bounded pursuit
// commands to the native controller rather than simulating/teleporting a car.
class PoliceVehicle {
public:
    PoliceVehicle(ITrafficEngineHost* host, const TrafficPoliceModelConfig& model, const CRoadNetwork* roads=nullptr);
    ~PoliceVehicle();
    PoliceVehicle(const PoliceVehicle&) = delete;
    PoliceVehicle& operator=(const PoliceVehicle&) = delete;

    bool Spawn(const Vector3D& position, const Vector3D& forward, int mode);
    void Update(float dt, const Vector3D& playerPosition, const Vector3D& playerVelocity,
        const std::vector<TrafficObstacle>* obstacles=nullptr, Vector3D playerForward={0,0,0});
    void SetPursuit(bool pursuit) { m_pursuit = pursuit; }
    void Deactivate();

    bool IsActive() const { return m_active && m_car; }
    bool IsReady() const { return IsActive() && !m_pendingPose; }
    ITrafficCar* GetHandle() const { return m_car; }
    const Vector3D& GetPosition() const { return m_position; }
    float GetVisibilityRadius() const { return m_visibilityRadius; }
    int GetDrivingState() const { return m_driveState; }

private:
    bool FindGround(const Vector3D& position, float& height, Vector3D& normal) const;
    bool ReadNativeState(TrafficMatrix& matrix, Point3& position, Point3& velocity) const;
    bool PoseApplied(const TrafficMatrix& matrix, const Point3& position,
        const Point3& velocity) const;
    void UpdateLights(float dt);
    void BrakeAndHold();
    void Drive(float dt,const TrafficMatrix& matrix,const Point3& velocity,
        Vector3D playerPosition,Vector3D playerVelocity,Vector3D playerForward,
        const std::vector<TrafficObstacle>* obstacles);

    ITrafficEngineHost* m_host;
    TrafficPoliceModelConfig m_model;
    ITrafficCar* m_car = nullptr; // Host owns it; retain between Spawn calls.
    TrafficMatrix m_spawnMatrix;
    Vector3D m_position{};
    Vector3D m_spawnForward{0.0f, 0.0f, 1.0f};
    Vector3D m_spawnUp{0.0f, 1.0f, 0.0f};
    bool m_active = false;
    bool m_pendingPose = false;
    bool m_pursuit = true;
    bool m_flashPhase = false;
    float m_flashTimer = 0.0f;
    float m_pendingTime = 0.0f;
    float m_logTime = 0.0f;
    float m_visibilityRadius = 6.0f;
    int m_mode = 0;
    int m_driveState = 2;
    const CRoadNetwork* m_roads=nullptr;
    std::vector<AIBSplineLane*> m_route;
    size_t m_routeIndex=0;
    Vector3D m_routeGoal{},m_lastProgress{};
    float m_routeTimer=0,m_stuckTime=0,m_reverseTime=0,m_lastThrottle=0,m_avoidSide=1;
    bool m_reversing=false;
    float m_reverseSteering=0;
    Vector3D m_previousForward{};
    float m_yawRate=0;
    bool m_haveHeading=false;
};
