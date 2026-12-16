#pragma once

#include "ITrafficEngineHost.h"
#include "TrafficViolations.h"
#include <string>
#include <vector>

// Native AICollider: SFF 9 -> violation 3, 10 -> 4, 8 -> 6.
// 10014F40/10014640 test an enabled ODE box against the racer probe; there is
// no crossing-history, direction, minimum-speed or entry-only condition.
class TrafficViolationZones {
public:
    struct Box {
        Vector3D center{};
        Vector3D axes[3]{{1,0,0},{0,1,0},{0,0,1}};
        Vector3D size{}; // full lengths, as dGeomBoxSetLengths receives them
    };
    struct Zone {
        std::string name;
        int type = 0;
        int violation = 0;
        Box box;
        bool enabled = false;
    };

    // paths retain CollizionControl.statics parameter order. Native loads them
    // backwards and later exact-name assignments replace earlier same-type
    // shapes. A malformed load leaves the previous complete set untouched.
    bool Load(const std::vector<std::string>& paths, std::string* error = nullptr);
    void Reset() { m_elapsed = m_previousSpeed = 0.0f; }
    std::vector<TrafficViolationEvent> Update(float dt,
        const TrafficMatrix& playerTransform, const Vector3D& velocity);

    // Native stop boxes start enabled. Authored uppercase RED_STOP phase
    // commands miss lowercase SFF keys; preserve that stock behavior rather
    // than silently disabling ID6 or inventing aliases. Like 100169F0, this
    // entry point matches names bytewise/case-sensitively.
    bool SetEnabled(const std::string& name, bool enabled);
    const std::vector<Zone>& GetZones() const { return m_zones; }
    size_t GetZoneCount(int type = 0) const;

    // Exposed numeric kernels for independent original-instruction comparison.
    static Box FromSff(const Vector3D& center, const Vector3D& size,
        const Vector3D& euler);
    static bool MakePlayerProbe(const TrafficMatrix& transform,
        const Vector3D& velocity, Box& out);
    static bool Overlap(const Box& first, const Box& second);

private:
    std::vector<Zone> m_zones;
    float m_elapsed = 0.0f;
    float m_previousSpeed = 0.0f;
};
