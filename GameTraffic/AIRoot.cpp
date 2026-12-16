// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club - TrafficLib (Gaijin Entertainment)
// Master AI Root Controller Implementation: AIRoot
// ============================================================================

#include "AIRoot.h"
#include "TrafficLog.h"
#include "TrafficConfig.h"
#include "PoliceController.h"
#include "TrafficIntersectionController.h"
#include "NativeTrafficAudio.h"
#include <iostream>

AIRoot* g_pAIRoot = nullptr;

AIRoot::AIRoot()
    : m_initialized(false), m_raceMode(0), m_playerPos({0, 0, 0}),
      m_pHost(nullptr), m_pCarBubble(nullptr), m_pPedBubble(nullptr) {
}

AIRoot::~AIRoot() {
    Shutdown();
}

bool AIRoot::Initialize(void* pHost, int raceMode, const char* pConfigBlk) {
    StopSimulation(pHost && pHost == m_pHost);

    m_pHost = static_cast<ITrafficEngineHost*>(pHost);
    m_raceMode = raceMode;
    TrafficLog("init traffic-behavior-20261010 host=%p raceMode=%d config=%s", pHost, raceMode,
        pConfigBlk ? pConfigBlk : "(null)");
    if (!m_pHost) return false;
    // Bind before cars exist and outside DllMain's loader lock. Destruction
    // only uses the cached result, including when no horn played this session.
    NativeTrafficAudio::Initialize();

    TrafficPopulationConfig cars, pedestrians;
    std::string error;
    const char* configPath = pConfigBlk && *pConfigBlk ? pConfigBlk : "resources/traffic/default.blk";
    if (!LoadTrafficPopulationConfig(configPath, "ACBubble", cars, &error)) {
        TrafficLog("car config failed: %s", error.c_str());
        return false;
    }
    const bool pedestrianConfigLoaded = LoadTrafficPopulationConfig(configPath, "APBubble", pedestrians, &error);
    if (!pedestrianConfigLoaded) TrafficLog("pedestrian config failed: %s", error.c_str());
    if (cars.initialState != 0) {
        TrafficLog("unsupported ambient initial State=%d (FOLLOWING_LANE=0 required)", cars.initialState);
        return false;
    }

    // 1. Initialize ODE physics
    m_physics.Initialize();

    // 2. Load the authored road network and traffic light models.
    const bool roadsLoaded = m_roadNetwork.LoadRoadsRFF(cars.map);
    std::vector<std::string> statics;
    bool lightsLoaded = false;
    if (roadsLoaded) {
        if (LoadTrafficStaticFiles(configPath, statics, &error)) lightsLoaded = m_lights.Load(*m_pHost, statics);
        else TrafficLog("traffic light configuration unavailable: %s", error.c_str());
    }
    TrafficLog("load roads=%d roadCount=%zu lanes=%zu lights=%d", roadsLoaded,
        m_roadNetwork.GetRoads().size(), m_roadNetwork.GetLaneCount(), lightsLoaded);
    if (!roadsLoaded) return false;

    // 3. Initialize spatial spawning bubbles
    m_pCarBubble = new ACBubble(m_pHost, &m_roadNetwork, cars);
    if (pedestrianConfigLoaded && m_pedRoadNetwork.LoadRoadsRFF(pedestrians.map))
        m_pPedBubble = new APBubble(m_pHost, &m_pedRoadNetwork, pedestrians);
    TrafficLog("population carModels=%zu carPool=%d pedModels=%zu pedPool=%d pedLanes=%zu",
        cars.models.size(), cars.poolSize, pedestrians.models.size(),
        pedestrians.poolSize, m_pedRoadNetwork.GetLaneCount());

    TrafficPoliceConfig police;
    if (LoadTrafficPoliceConfig(configPath,police,&error))
        m_pPolice = new PoliceController(m_pHost,&m_roadNetwork,police,police.raceMode,cars.radius);
    else TrafficLog("police config failed: %s",error.c_str());

    TrafficControlConfig trafficControl;
    if (LoadTrafficControlConfig(configPath, trafficControl, &error)) {
        m_pTrafficControl = new TrafficIntersectionController(&m_roadNetwork, &m_pedRoadNetwork,
            trafficControl, [this](const std::string& name, bool enabled) {
                if (m_pPolice) m_pPolice->SetTrafficBoundEnabled(name, enabled);
            }, [this](const std::string& name, const std::string& state) {
                m_lights.SetState(name, state);
            });
        TrafficLog("traffic phases crossroads=%zu", m_pTrafficControl->GetCrossroadCount());
    } else TrafficLog("traffic phases unavailable: %s", error.c_str());

    m_initialized = true;
    m_diagnosticTimer = 0.0f;
    return true;
}

void AIRoot::Update(float dt) {
    if (!m_initialized) return;
    if (!std::isfinite(dt) || dt <= 0.0f) return;

    // 1. Query player position from host engine bridge (Slot 6: 0x00404258, ret 4)
    float policeRetirementRadius = 300.0f;
    if (m_pHost) {
        Point3 pPos = {0};
        policeRetirementRadius = m_pHost->GetPlayerPosition(&pPos);
        m_playerPos = { pPos.x, pPos.y, pPos.z };
    }

    // 2. Update crossroads and traffic lights
    if (m_pTrafficControl) m_pTrafficControl->Update(dt);

    // 3. Update ambient vehicles in player bubble
    const auto otherVehicles=m_pPolice ? m_pPolice->GetObstacles() : std::vector<TrafficObstacle>{};
    if (m_pCarBubble) {
        const auto player = CaptureTrafficPlayerState(m_pHost, m_playerPos);
        m_pCarBubble->Update(dt, m_playerPos, &player,&otherVehicles);
    }

    // 4. Update ambient pedestrians
    if (m_pPedBubble) {
        m_pPedBubble->Update(dt, m_playerPos);
    }
    if (m_pPolice) {
        const auto ambient=m_pCarBubble ? m_pCarBubble->GetObstacles() : std::vector<TrafficObstacle>{};
        m_pPolice->Update(dt,m_playerPos,policeRetirementRadius,&ambient);
    }

    // 5. Physics simulation step
    m_physics.QuickStep(dt);
    m_diagnosticTimer -= dt;
    if (m_diagnosticTimer <= 0.0f) {
        float distance = 0;
        m_roadNetwork.FindNearestLane(m_playerPos, 10000.0f, &distance);
        TrafficLog("tick dt=%.5f player=(%.2f,%.2f,%.2f) cars=%d pedestrians=%d police=%d nearestLane=%.2f",
            dt, m_playerPos.x, m_playerPos.y, m_playerPos.z, GetVehicleCount(), GetPedestrianCount(), GetPoliceCount(), distance);
        m_diagnosticTimer = 5.0f;
    }
}

void AIRoot::Render() {
    // In Dagor Engine 2.0, traffic car instances created via CreateModelInstance
    // are registered directly in the scene graph (AnimChar2 / DynSceneRes)
    // and are rendered automatically by the engine's main render pipeline.
}

void AIRoot::Shutdown() {
    StopSimulation(false);
}

void AIRoot::StopSimulation(bool reuseLightModels) {
    delete m_pTrafficControl;
    m_pTrafficControl = nullptr;
    if (reuseLightModels) m_lights.Hide();
    else m_lights.Clear();
    if (m_pPolice) {
        delete m_pPolice;
        m_pPolice = nullptr;
    }
    if (m_pCarBubble) {
        delete m_pCarBubble;
        m_pCarBubble = nullptr;
    }
    if (m_pPedBubble) {
        delete m_pPedBubble;
        m_pPedBubble = nullptr;
    }
    m_physics.Shutdown();
    m_pHost = nullptr;
    m_initialized = false;
}

int AIRoot::OnGameEvent(int eventId, void* pEventData) {
    return m_pPolice ? m_pPolice->OnGameEvent(eventId,pEventData) : 0;
}

bool AIRoot::ProcessConsoleCommand(int argc, const char* const* argv) {
    if (argc < 1 || !argv || !argv[0]) return false;
    if (m_pPolice && m_pPolice->ProcessConsoleCommand(argc,argv)) return true;
    const std::string cmd = argv[0];
    const char* pArg1 = argc > 1 ? argv[1] : nullptr;

    if (cmd == "traffic_density" && pArg1 && m_pCarBubble) {
        float d = (float)atof(pArg1);
        m_pCarBubble->SetDensity(d);
        return true;
    } else if (cmd == "traffic_radius" && pArg1 && m_pCarBubble) {
        float r = (float)atof(pArg1);
        m_pCarBubble->SetRadius(r);
        return true;
    }
    return false;
}

int AIRoot::GetVehicleCount() const {
    return m_pCarBubble ? (int)m_pCarBubble->GetActiveVehicleCount() : 0;
}

int AIRoot::GetPedestrianCount() const {
    return m_pPedBubble ? (int)m_pPedBubble->GetActivePedestrianCount() : 0;
}

int AIRoot::GetPoliceCount() const {
    return m_pPolice ? m_pPolice->GetActiveCount() : 0;
}
