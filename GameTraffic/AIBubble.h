// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club - TrafficLib (Gaijin Entertainment)
// Spatial AI Bubble Manager Header: AIBubble, ACBubble, APBubble
// ============================================================================

#pragma once

#include "TrafficVehicle.h"
#include "Pedestrian.h"
#include "RoadNetwork.h"
#include "ITrafficEngineHost.h"
#include "TrafficConfig.h"
#include <vector>
#include <random>

/**
 * AIBubble - Base spatial activity sphere around the player
 */
class AIBubble {
public:
    AIBubble(float radius, float density);
    virtual ~AIBubble();

    void SetRadius(float r) { m_radius = r; }
    float GetRadius() const { return m_radius; }

    void SetDensity(float d) { m_density = d; }
    float GetDensity() const { return m_density; }

protected:
    float m_radius;
    float m_density;
    Vector3D m_center;
};

/**
 * ACBubble - Vehicle Bubble Manager (Gaijin ACBubble in TACBubble.blk)
 */
class ACBubble : public AIBubble {
public:
    ACBubble(ITrafficEngineHost* pHost, CRoadNetwork* pRoads, const TrafficPopulationConfig& config);
    virtual ~ACBubble();

    void Update(float dt, const Vector3D& playerPos, const TrafficPlayerState* playerState = nullptr,
        const std::vector<TrafficObstacle>* external = nullptr);
    std::vector<TrafficObstacle> GetObstacles() const;
    void Render();

    size_t GetActiveVehicleCount() const;
    size_t GetPreparedVehicleCount() const;
    void Clear();

private:
    void PreparePool();
    void FillPopulation(const TrafficPlayerState& playerState, bool startup);
    bool CanPlace(const AIPhysVehicle& vehicle, AIBSplineLane* lane, float t,
        const Vector3D& position, const TrafficPlayerState& playerState, bool startup,
        TrafficRange speedVariation) const;
    const TrafficModelConfig* ChoosePoolModel();

    ITrafficEngineHost* m_pHost;
    CRoadNetwork* m_pRoadNetwork;
    struct Entry {
        AIPhysVehicle* object;
        float hiddenSeconds;
        bool prepared = false;
        TrafficRange speedVariation{0.0f, 0.0f};
    };
    std::vector<Entry> m_vehicles;
    std::vector<TrafficObstacle> m_externalObstacles;
    float m_updateAccumulator;
    bool m_startupFilled;
    int m_minActivate;
    int m_initialState;
    std::mt19937 m_random;
    size_t m_maxVehicles;
    std::vector<TrafficModelConfig> m_modelPool;
    float m_visibleSpawnDistance;
};

/**
 * APBubble - Pedestrian Bubble Manager (Gaijin APBubble in TAPBubble.blk)
 */
class APBubble : public AIBubble {
public:
    APBubble(ITrafficEngineHost* pHost, CRoadNetwork* pRoads, const TrafficPopulationConfig& config);
    virtual ~APBubble();

    void Update(float dt, const Vector3D& playerPos);
    void Render();

    size_t GetActivePedestrianCount() const;
    void Clear();

private:
    ITrafficEngineHost* m_pHost;
    CRoadNetwork* m_pRoadNetwork;
    struct Entry { AIAmbientPedestrian* object; float hiddenSeconds; };
    std::vector<Entry> m_pedestrians;
    std::vector<TrafficModelConfig> m_modelPool;
    size_t m_maxPedestrians;
    float m_spawnCooldown;
    float m_visibleSpawnDistance;
    void SpawnPedestriansAround(const Vector3D& playerPos);
};
