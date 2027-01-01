#pragma once

#include "ITrafficEngineHost.h"
#include "RoadNetwork.h"
#include "TrafficConfig.h"
#include "PoliceDriver.h"

// An engine-owned physical police car, independent of the ambient spline pool.
class PoliceVehicle {
public:
    PoliceVehicle(ITrafficEngineHost* host, const TrafficPoliceModelConfig& model, const TrafficWallMap* walls=nullptr);
    ~PoliceVehicle();
    PoliceVehicle(const PoliceVehicle&) = delete;
    PoliceVehicle& operator=(const PoliceVehicle&) = delete;

    bool Spawn(const Vector3D& position, const Vector3D& forward, int mode);
    void Update(float dt, const Vector3D& playerPosition, const Vector3D& playerVelocity,
        const std::vector<TrafficObstacle>* obstacles=nullptr, Vector3D playerForward={0,0,0});
    void SetTarget(const void* target) { m_target = target; }
    void SetPursuit(bool pursuit) { m_pursuit = pursuit; }
    void Deactivate();

    bool IsActive() const { return m_active && m_car; }
    bool IsReady() const { return IsActive() && !m_pendingPose; }
    ITrafficCar* GetHandle() const { return m_car; }
    const Vector3D& GetPosition() const { return m_position; }
    float GetVisibilityRadius() const { return m_visibilityRadius; }
    int GetDrivingState() const { return m_driver.CurrentMode(); }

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
    const TrafficWallMap* m_walls = nullptr;
    const void* m_target = nullptr;
    PoliceDriver m_driver;
    float m_driveTime = 0;
};
