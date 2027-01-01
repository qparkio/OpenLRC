#pragma once
#include "TrafficDrivingGeometry.h"
#include "ITrafficEngineHost.h"

// Frame snapshot shared by ambient traffic, racers and police. No ownership of
// engine wrappers and no additions to their ABI/vtables.
struct TrafficObstacle {
    const void* identity = nullptr;
    Vector3D position{}, forward{0,0,1}, velocity{};
    float length=4.5f, width=2.0f;
    bool police=false;
    float drivingRadius=0; // AIPhysVehicle radius, half the rear axle offset when available
};

// Conservative swept circles also cover a turning car before its first native
// physics update. Spawn safety must cross pool boundaries, just like driving.
inline bool TrafficSpawnClear(Vector3D position,Vector3D velocity,float radius,
    const TrafficObstacle& other,float horizon,float margin=3.0f) {
    if (std::fabs(position.y-other.position.y)>3.0f) return true;
    const float dx=position.x-other.position.x,dz=position.z-other.position.z;
    const float vx=velocity.x-other.velocity.x,vz=velocity.z-other.velocity.z;
    const float speed2=vx*vx+vz*vz;
    const float time=speed2>0.001f ? std::clamp(-(dx*vx+dz*vz)/speed2,0.0f,horizon) : 0.0f;
    const float clearance=radius+0.5f*std::hypot(other.length,other.width)+margin;
    return std::hypot(dx+vx*time,dz+vz*time)>clearance;
}

inline bool ReadTrafficObstacle(ITrafficCar* car, TrafficObstacle& out, bool police=false) {
    if (!car || !car->IsVisible()) return false;
    TrafficMatrix tm; Point3 v{}; float bounds[6]{};
    car->GetTransform(&tm); car->GetVelocity(&v); car->GetBounds(bounds);
    for (const auto& row : tm.m) for (float x : row) if (!std::isfinite(x)) return false;
    if (!TrafficDrivingGeometry::Finite({v.x,v.y,v.z})) return false;
    out.identity=car; out.police=police; out.velocity={v.x,v.y,v.z};
    out.forward=TrafficDrivingGeometry::Forward({tm.m[2][0],0,tm.m[2][2]});
    const Vector3D c{(bounds[0]+bounds[3])*0.5f,(bounds[1]+bounds[4])*0.5f,(bounds[2]+bounds[5])*0.5f};
    out.position={tm.m[3][0]+tm.m[0][0]*c.x+tm.m[1][0]*c.y+tm.m[2][0]*c.z,
        tm.m[3][1]+tm.m[0][1]*c.x+tm.m[1][1]*c.y+tm.m[2][1]*c.z,
        tm.m[3][2]+tm.m[0][2]*c.x+tm.m[1][2]*c.y+tm.m[2][2]*c.z};
    if (!TrafficDrivingGeometry::Finite(out.position)) return false;
    if (bounds[5]-bounds[2]>0.1f && bounds[5]-bounds[2]<40) out.length=bounds[5]-bounds[2];
    if (bounds[3]-bounds[0]>0.1f && bounds[3]-bounds[0]<20) out.width=bounds[3]-bounds[0];
    return true;
}
