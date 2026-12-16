#include "TrafficViolations.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>

namespace {
bool Finite(const Vector3D& value) {
    return std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z);
}

struct Projection {
    const AIBSplineLane* lane = nullptr;
    Vector2D tangent{};
    float distance = std::numeric_limits<float>::max();
};

Projection Project(const AIBSplineLane& lane, const Vector3D& position) {
    Projection result;
    // 10027080 copies the raw RFF control points into the base lane's +0C
    // polyline. 10025CF0 derives straight segment tangents; 10025240 projects
    // onto those segments. The cubic curve at +84 is a separate representation.
    const auto& points = lane.spline.GetControlPoints();
    const Vector2D* data = points.empty() ? lane.spline.p : points.data();
    const size_t count = points.empty() ? 4 : points.size();
    for (size_t i = 1; i < count; ++i) {
        const Vector2D start = data[i-1];
        // Keep native FST32 boundaries (10025CF0, 10024590) explicit. In
        // particular, native Z normalization reloads a rounded reciprocal.
        const float dx=static_cast<float>(double(data[i].x)-start.x);
        const double dzLive=double(data[i].z)-start.z;
        const float dz=static_cast<float>(dzLive);
        const double length=std::sqrt(double(dx)*dx+dzLive*dz);
        if (!std::isfinite(length) || length <= 0.0) continue;
        const double inverse=1.0/length;
        const Vector2D tangent{static_cast<float>(inverse*dx),
            static_cast<float>(double(static_cast<float>(inverse))*dz)};
        const float storedLength=static_cast<float>(length);
        const double along=(double(position.x)-start.x)*tangent.x+
            (double(position.z)-start.z)*tangent.z;
        Vector2D closest;
        if (along < 0.0) closest=start;
        else if (along > storedLength) closest=data[i];
        else {
            const float x=static_cast<float>(along*tangent.x);
            const float z=static_cast<float>(double(static_cast<float>(along))*tangent.z);
            closest={static_cast<float>(double(x)+start.x),static_cast<float>(double(z)+start.z)};
        }
        const double px=double(position.x)-closest.x,pz=double(position.z)-closest.z;
        const double distance=std::sqrt(px*px+pz*pz);
        // 100252BA compares live x87 distance to the previous float32 best.
        // Exact representable ties keep the first segment; rounded ties can
        // replace it. Avoid an invented epsilon tie-break here.
        if (distance < result.distance) result={&lane,tangent,static_cast<float>(distance)};
    }
    return result;
}

bool IsActiveOwner(const AIRoad& owner, const Vector3D& observer, float radius) {
    // Same whole-owner XYZ sphere intersection as 1001FBA0 and the rebuilt
    // GetPopulationLanes. Do not use an arbitrary lateral road-width cutoff.
    const double x=(double(owner.startPos.x)+owner.endPos.x)*0.5;
    const double y=(double(owner.startPos.y)+owner.endPos.y)*0.5;
    const double z=(double(owner.startPos.z)+owner.endPos.z)*0.5;
    const double dx=double(owner.startPos.x)-owner.endPos.x;
    const double dy=double(owner.startPos.y)-owner.endPos.y;
    const double dz=double(owner.startPos.z)-owner.endPos.z;
    const double combined=double(radius)+0.5*std::sqrt(dx*dx+dy*dy+dz*dz);
    const double px=observer.x-x,py=observer.y-y,pz=observer.z-z;
    return px*px+py*py+pz*pz <= combined*combined;
}

bool WrongWay(const CRoadNetwork& roads, const Vector3D& position,
    const Vector3D& forward, const Vector3D& observer, float radius) {
    if (!Finite(position) || !Finite(forward) || !Finite(observer) ||
        !std::isfinite(radius) || radius < 0.0f) return false;
    Projection best;
    const AIRoad* bestOwner = nullptr;
    float bestHeight = std::numeric_limits<float>::max();
    for (const auto* owners : {&roads.GetRoads(),&roads.GetJunctions()}) {
        for (const auto& owner : *owners) {
            if (!IsActiveOwner(owner,observer,radius)) continue;
            Projection nearest;
            for (const auto& lane : owner.lanes) {
                // The native nearest-lane loop 1002DDD0 examines every lane
                // belonging to the selected owner, including lanes with no cars.
                const Projection candidate = Project(lane,position);
                // 1002DE55..61 accepts equality: the last tied lane wins.
                if (candidate.lane && candidate.distance <= nearest.distance) nearest=candidate;
            }
            if (!nearest.lane) continue;
            // Native owner+5C is the signed integer elevation field, copied by
            // 100233B4 (Road) / 100237C2 (Junction), NOT the sphere midpoint Y.
            int32_t height;
            std::memcpy(&height,&owner.rawFields[3],sizeof(height));
            const float heightDistance=static_cast<float>(std::fabs(double(position.y)-height));
            // Preserve the actual 1001FEE4..1FEFC comparator. It replaces the
            // winner if EITHER height error OR planar distance is smaller.
            // This is not a lexicographic sort; exact ties retain owner order.
            if (!bestOwner || heightDistance < bestHeight || nearest.distance < best.distance) {
                best=nearest; bestOwner=&owner; bestHeight=heightDistance;
            }
        }
    }
    // Junction constructor 10024522 sets owner+61=1. The 1001BD93 gate tests
    // this only AFTER nearest selection, so a nearer junction suppresses ID2.
    // 1001BE06 compares this tangent with cached normalized player local +Z,
    // not velocity: reversing a correctly oriented car is not this violation.
    return bestOwner && !bestOwner->junction &&
        double(best.tangent.x)*forward.x+double(best.tangent.z)*forward.z < 0.0;
}
}

float TrafficViolations::SamplingInterval(float planarSpeed) {
    if (!std::isfinite(planarSpeed)) return 0.1f;
    // Exact float constants at 10060190, 10060BC8, 10060BC4.
    return static_cast<float>(double(0.1f)-
        double(std::clamp(planarSpeed,0.0f,40.0f))*0.001997500192373991f);
}

std::vector<TrafficViolationEvent> TrafficViolations::Update(float dt,
    const CRoadNetwork& roads, const Vector3D& position, const Vector3D& forward,
    const Vector3D& velocity, const Vector3D& observerCenter, float populationRadius) {
    std::vector<TrafficViolationEvent> result;
    if (!std::isfinite(dt) || dt <= 0.0f || !Finite(velocity)) return result;
    const float speed=static_cast<float>(std::sqrt(double(velocity.x)*velocity.x+double(velocity.z)*velocity.z));
    if (!std::isfinite(speed)) return result;
    // 1001BC70 chooses the period before 1001B460 refreshes native velocity.
    const float interval=SamplingInterval(m_previousSpeed);
    m_previousSpeed=speed;
    m_elapsed += dt;
    if (!std::isfinite(m_elapsed)) { Reset(); return result; }
    if (m_elapsed < interval) return result;
    const bool wrongWay=WrongWay(roads,position,forward,observerCenter,populationRadius);
    // 1001BE40 executes even without a road. Native uses fixed 17 m/s and a
    // 10 km/h tolerance, rather than the nearest road's ambient speed limit.
    const double excessKmh=(double(speed)-17.0f)*3.6f;
    // Native can emit the same observations many times during one Update.
    // Root time is constant throughout that call, so duplicates write the
    // same firstSeen/duration and cannot affect its distinct-ID map. Coalesce
    // them to bound output and avoid an unbounded loop after a large frame.
    m_elapsed=std::fmod(m_elapsed,interval);
    if (wrongWay) result.push_back({2,0.0f});
    if (excessKmh >= 10.0f) result.push_back({1,static_cast<float>(excessKmh)});
    return result;
}
