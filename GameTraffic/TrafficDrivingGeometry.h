#pragma once
#include "RoadNetwork.h"
#include <cmath>

namespace TrafficDrivingGeometry {
inline bool Finite(Vector3D p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}
inline float Dot(Vector3D a, Vector3D b) { return a.x*b.x + a.z*b.z; }
inline Vector3D Forward(Vector3D v) {
    const float length = std::hypot(v.x, v.z);
    return length > 0.0001f ? Vector3D{v.x/length,0,v.z/length} : Vector3D{0,0,1};
}
inline Vector3D Right(Vector3D f) { return {f.z,0,-f.x}; }
inline Vector3D Difference(Vector3D a, Vector3D b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }
inline Vector3D BoundsPosition(Vector3D origin, Vector3D forward, Vector3D localCenter) {
    const auto right=Right(forward);
    return {origin.x-right.x*localCenter.x-forward.x*localCenter.z,
        origin.y+localCenter.y,
        origin.z-right.z*localCenter.x-forward.z*localCenter.z};
}
inline float Support(Vector3D axis, Vector3D forward, float length, float width) {
    return 0.5f*(std::fabs(Dot(axis,forward))*length + std::fabs(Dot(axis,Right(forward)))*width);
}
// Four separating axes of the two oriented XZ rectangles. Uses actual local
// model dimensions, not a world AABB which widens when a car turns.
inline bool Overlap(Vector3D a, Vector3D af, float al, float aw,
                    Vector3D b, Vector3D bf, float bl, float bw, float margin = 0) {
    if (std::fabs(a.y-b.y) > 3.0f) return false;
    const auto delta = Difference(b,a);
    for (auto axis : {af, Right(af), bf, Right(bf)}) {
        if (std::fabs(Dot(delta,axis)) > Support(axis,af,al,aw) +
            Support(axis,bf,bl,bw) + margin) return false;
    }
    return true;
}
// Continuous SAT for two translating footprints. Returns the first contact
// time, or horizon+1 when the two swept rectangles do not intersect. Unlike
// clamping a leader's speed to zero, this retains oncoming closing velocity.
inline float ContactTime(Vector3D a, Vector3D af, float al, float aw, Vector3D av,
                         Vector3D b, Vector3D bf, float bl, float bw, Vector3D bv,
                         float horizon, float margin = 0) {
    if (std::fabs(a.y-b.y)>3 || !Finite(av) || !Finite(bv)) return horizon+1;
    const auto delta=Difference(b,a), velocity=Difference(bv,av);
    float enter=0, leave=horizon;
    for (auto axis : {af,Right(af),bf,Right(bf)}) {
        const float extent=Support(axis,af,al,aw)+Support(axis,bf,bl,bw)+margin;
        const float p=Dot(delta,axis), v=Dot(velocity,axis);
        if (std::fabs(v)<0.00001f) {
            if (std::fabs(p)>extent) return horizon+1;
        } else {
            float lo=(-extent-p)/v, hi=(extent-p)/v;
            if (lo>hi) std::swap(lo,hi);
            enter=std::max(enter,lo); leave=std::min(leave,hi);
            if (enter>leave) return horizon+1;
        }
    }
    return enter;
}
inline float ProjectDistance(const AIBSplineLane& lane, Vector3D p) {
    float best = 0, squared = 3.402823466e38f;
    const int count = std::max(1,static_cast<int>(std::ceil(lane.lengthMeters/2)));
    for (int i=0; i<=count; ++i) {
        const float d=lane.lengthMeters*i/count;
        const auto q=lane.GetPointAtDistance(d);
        const float error=(q.x-p.x)*(q.x-p.x)+(q.z-p.z)*(q.z-p.z);
        if (error < squared) { best=d; squared=error; }
    }
    float lo=std::max(0.0f,best-2), hi=std::min(lane.lengthMeters,best+2);
    for (int i=0; i<16; ++i) {
        const float left=(2*lo+hi)/3, right=(lo+2*hi)/3;
        const auto a=lane.GetPointAtDistance(left),b=lane.GetPointAtDistance(right);
        const float ea=(a.x-p.x)*(a.x-p.x)+(a.z-p.z)*(a.z-p.z);
        const float eb=(b.x-p.x)*(b.x-p.x)+(b.z-p.z)*(b.z-p.z);
        if (ea<eb) hi=right; else lo=left;
    }
    return (lo+hi)*0.5f;
}
}
