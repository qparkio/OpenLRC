#pragma once

#include "RoadNetwork.h"
#include <vector>

// An observation, not a new offence counter. The original root ledger merges
// repeated IDs and decides when its set contains four different violations.
struct TrafficViolationEvent {
    int id;
    float value;
};

// Original collision-control speed / direction observations (1001BC70).
// The caller obtains matrix origin, local +Z and velocity from ITrafficPlayer.
class TrafficViolations {
public:
    std::vector<TrafficViolationEvent> Update(float dt, const CRoadNetwork& roads,
        const Vector3D& position, const Vector3D& forward, const Vector3D& velocity,
        const Vector3D& observerCenter, float populationRadius);
    void Reset() { m_elapsed = m_previousSpeed = 0.0f; }

    // Shared original speed-dependent sampling period for line/stop zones.
    static float SamplingInterval(float planarSpeed);

private:
    float m_elapsed = 0.0f;
    float m_previousSpeed = 0.0f;
};
