#pragma once
#include "TrafficConfig.h"
#include "RoadNetwork.h"
#include <functional>
#include <map>

// Timed authored movement permissions and named traffic signal states.
class TrafficIntersectionController {
public:
    using BoundCallback = std::function<void(const std::string&, bool)>;
    using SignalCallback = std::function<void(const std::string&, const std::string&)>;
    TrafficIntersectionController(CRoadNetwork* cars, CRoadNetwork* pedestrians,
        const TrafficControlConfig& config, BoundCallback bounds = {}, SignalCallback signals = {});
    void Update(float dt);
    const std::string* GetSignalState(const std::string& name) const;
    size_t GetCrossroadCount() const { return m_config.crossroads.size(); }
private:
    void Apply(double time, bool initial = false);
    void ApplyPhase(size_t crossroad, int phase);
    void SetCurve(const TrafficCurveRule& rule, bool blocked);
    CRoadNetwork* m_cars;
    CRoadNetwork* m_pedestrians;
    TrafficControlConfig m_config;
    BoundCallback m_bounds;
    SignalCallback m_signalState;
    std::vector<int> m_activePhases;
    std::map<std::string, std::vector<AIBSplineLane*>> m_lanes;
    std::map<std::string, std::string> m_signals;
    double m_elapsed = 0;
    double m_accumulator = 0;
    double m_appliedTime = 0;
};
