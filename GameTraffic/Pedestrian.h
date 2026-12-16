// ============================================================================
// Lada Racing Club - GameTraffic.dll
// Pedestrian Simulation Header
// ============================================================================

#pragma once

#include <string>
#include "ITrafficEngineHost.h"
#include "RoadNetwork.h"

class AIAmbientPedestrian {
public:
    AIAmbientPedestrian(ITrafficEngineHost* host, const std::string& characterScene);
    ~AIAmbientPedestrian();

    bool SpawnOnLane(AIBSplineLane* lane, float startT);
    void Update(float dt, const Vector3D& playerPos);
    Vector3D GetPosition() const { return m_position; }
    AIBSplineLane* GetLane() const { return m_pPath; }
    IModelInstance* GetModelHandle() const { return m_model; }

    bool IsActive() const { return m_active; }
    bool IsWalking() const { return m_walking; }
    bool IsStopped() const { return m_active && !m_walking; }
    bool IsWaitingForSignal() const { return m_active && m_waitingForSignal; }
    void SetActive(bool active);

private:
    bool FindGround(const Vector3D& point, float heightHint, float& height) const;
    void UpdateNativePose();
    void SetWalking(bool walking);

    ITrafficEngineHost* m_host;
    IModelInstance* m_model; // Engine-owned, retained while inactive for reuse.
    std::string m_name;
    Vector3D m_position;
    Vector3D m_direction;
    float m_speed;
    float m_distAlongPath;
    float m_groundHeight;
    float m_diagnosticTimer;
    AIBSplineLane* m_pPath;
    AIBSplineLane* m_nextPath = nullptr;
    bool m_active;
    bool m_walking;
    bool m_waitingForSignal = false;
    int m_idleState;
    int m_walkState;
    int m_deathState;
    int m_animationState;
};
