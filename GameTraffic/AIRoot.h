// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club - TrafficLib (Gaijin Entertainment)
// Master AI Root Controller Header: AIRoot
// ============================================================================

#pragma once

#include "RoadNetwork.h"
#include "AIBubble.h"
#include "ODEPhysics.h"
#include "ITrafficEngineHost.h"
#include "TrafficLightModels.h"
#include <string>

class PoliceController;
class TrafficIntersectionController;

class AIRoot {
public:
    AIRoot();
    ~AIRoot();

    bool Initialize(void* pHost, int raceMode, const char* pConfigBlk);
    void Update(float dt);
    void Render();
    void Shutdown();

    int OnGameEvent(int eventId, void* pEventData);
    bool ProcessConsoleCommand(int argc, const char* const* argv);

    int GetVehicleCount() const;
    int GetPedestrianCount() const;
    int GetPoliceCount() const;
    ITrafficEngineHost* GetHost() const { return m_pHost; }

private:
    void StopSimulation(bool reuseLightModels);
    bool m_initialized;
    int m_raceMode;
    Vector3D m_playerPos;
    float m_diagnosticTimer = 0.0f;

    ITrafficEngineHost* m_pHost;
    CRoadNetwork m_roadNetwork;
    CRoadNetwork m_pedRoadNetwork;
    CODEPhysics m_physics;
    TrafficLightModels m_lights;

    ACBubble* m_pCarBubble;
    APBubble* m_pPedBubble;
    PoliceController* m_pPolice = nullptr;
    TrafficIntersectionController* m_pTrafficControl = nullptr;
};

extern AIRoot* g_pAIRoot;
