#pragma once

#include "PoliceVehicle.h"
#include "TrafficHostObjects.h"
#include "TrafficViolations.h"
#include "TrafficViolationZones.h"
#include <map>
#include <memory>
#include <vector>

// Separate native police pool and dispatch state machine. Never enters ACBubble.
class PoliceController : public ITrafficCollisionListener {
public:
    PoliceController(ITrafficEngineHost* host, CRoadNetwork* roads,
        const TrafficPoliceConfig& config, int raceMode, float spawnRadius);
    ~PoliceController();
    void Update(float dt, const Vector3D& playerPosition, float retirementRadius,
        const std::vector<TrafficObstacle>* ambient=nullptr);
    std::vector<TrafficObstacle> GetObstacles() const;
    int OnGameEvent(int eventId, void* identity);
    void OnCollision(void* first, void* second, const Point3* impulse) override;
    bool ProcessConsoleCommand(int argc, const char* const* argv);
    int GetActiveCount() const;
    bool SetTrafficBoundEnabled(const std::string& name, bool enabled) {
        return m_zoneViolations.SetEnabled(name, enabled);
    }
private:
    enum State { Idle = 0, CollisionPending = 1, Pursuit = 2,
        Stopping = 3, Caught = 4, PedestrianPending = 5 };
    struct Entry {
        std::unique_ptr<PoliceVehicle> actor;
        bool retiring = false;
        float preparationTime = 0;
        int mode = 0;
    };
    struct Violation { float value, firstSeen, duration; };
    ITrafficEngineHost* m_host;
    CRoadNetwork* m_roads;
    TrafficPoliceConfig m_config;
    int m_raceMode;
    float m_spawnRadius;
    float m_retirementRadius = 300.0f;
    ITrafficPlayer* m_player = nullptr;
    std::vector<void*> m_opponents;
    std::vector<TrafficObstacle> m_ambientObstacles;
    TrafficWallMap m_walls;
    std::vector<Entry> m_pool;
    std::map<int, Violation> m_violations;
    TrafficViolations m_roadViolations;
    TrafficViolationZones m_zoneViolations;
    std::vector<int> m_dispatch;
    State m_state = Idle;
    int m_score = 0;
    float m_time = 0, m_stateTime = 0, m_pursuitTime = 0;
    float m_queryTime = 0, m_retryTime = 0, m_logTime = 0;
    bool m_hadActive = false;
    bool m_encounterStarted = false;
    void QueryPlayer();
    void SetState(State state);
    void ClearViolations();
    void RecordViolation(int id, float value);
    void QueueDispatch();
    void QueueRetirement();
    bool Spawn(int mode, const Vector3D* explicitPosition = nullptr);
    bool FindSpawnPoint(Vector3D& position, Vector3D& forward);
    bool IsPolice(void* identity) const;
};
