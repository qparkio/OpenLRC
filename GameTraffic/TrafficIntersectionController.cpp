#include "TrafficIntersectionController.h"
#include <cmath>
#include <utility>

TrafficIntersectionController::TrafficIntersectionController(CRoadNetwork* cars,
    CRoadNetwork* pedestrians, const TrafficControlConfig& config, BoundCallback bounds,
    SignalCallback signals)
    : m_cars(cars), m_pedestrians(pedestrians), m_config(config), m_bounds(std::move(bounds)),
      m_signalState(std::move(signals)), m_activePhases(config.crossroads.size(), -1) {
    for (auto* network : {cars, pedestrians}) if (network)
        for (auto* lane : network->GetAllLanes()) if (lane)
            m_lanes[lane->laneName].push_back(lane);
    Apply(0, true);
}

void TrafficIntersectionController::SetCurve(const TrafficCurveRule& rule, bool blocked) {
    const auto found = m_lanes.find(rule.name);
    if (found == m_lanes.end()) return; // Native name lookup also permits missing keys.
    for (auto* lane : found->second) {
        lane->trafficBlocked = blocked;
        // Preserve the authored restriction distance independently of geometry
        // enabled/dead-end flags; a red phase must not destroy its route.
        lane->trafficStopDistance = blocked ? rule.distance : 0.0f;
    }
}

void TrafficIntersectionController::ApplyPhase(size_t index, int selected) {
    if (selected == m_activePhases[index]) return;
    m_activePhases[index] = selected;
    const auto& phase = m_config.crossroads[index].phases[selected];
    // Native 100335A0 applies enables first, restrictions second.
    for (const auto& rule : phase.enableCurves) SetCurve(rule, false);
    for (const auto& rule : phase.disableCurves) SetCurve(rule, true);
    for (const auto& signal : phase.signals) {
        auto& state = m_signals[signal.name];
        if (state == signal.state) continue;
        state = signal.state;
        if (m_signalState) m_signalState(signal.name, state);
    }
    if (m_bounds) {
        for (const auto& name : phase.enableBounds) m_bounds(name, true);
        for (const auto& name : phase.disableBounds) m_bounds(name, false);
    }
}

void TrafficIntersectionController::Apply(double time, bool initial) {
    for (size_t i = 0; i < m_config.crossroads.size(); ++i) {
        const auto& crossroad = m_config.crossroads[i];
        double cycle = 0;
        for (const auto& phase : crossroad.phases) cycle += phase.duration;
        if (!std::isfinite(cycle) || cycle <= 0) continue;
        double previous = initial ? time : m_appliedTime;
        double local = std::fmod(previous + crossroad.timeOffset, cycle);
        if (local < 0) local += cycle;
        int selected = int(crossroad.phases.size()) - 1;
        for (size_t j = 0; j < crossroad.phases.size(); ++j) {
            if (local < crossroad.phases[j].duration) { selected = int(j); break; }
            local -= crossroad.phases[j].duration;
        }
        if (initial) { ApplyPhase(i, selected); continue; }
        // Phase lists may only change part of the previous state. Preserve
        // intermediate writes even when one frame spans several phases.
        const int count = int(crossroad.phases.size());
        const double span = time - previous;
        if (span >= cycle) {
            for (int step = 1; step <= count; ++step)
                ApplyPhase(i, (selected + step) % count);
            // Whole cycles repeat idempotent state setters; one is sufficient.
            previous += std::floor(span / cycle) * cycle;
        }
        double boundary = previous + crossroad.phases[selected].duration - local;
        while (boundary <= time) {
            selected = (selected + 1) % count;
            ApplyPhase(i, selected);
            boundary += crossroad.phases[selected].duration;
        }
    }
    m_appliedTime = time;
}

void TrafficIntersectionController::Update(float dt) {
    if (!std::isfinite(dt) || dt <= 0) return;
    m_elapsed += dt;
    m_accumulator += dt;
    if (m_config.updateStep <= 0 || m_accumulator < m_config.updateStep) return;
    m_accumulator = std::fmod(m_accumulator, double(m_config.updateStep));
    Apply(m_elapsed - m_accumulator);
}

const std::string* TrafficIntersectionController::GetSignalState(const std::string& name) const {
    const auto found = m_signals.find(name);
    return found == m_signals.end() ? nullptr : &found->second;
}
