#include "PoliceVehicle.h"
#include "TrafficLog.h"
#include "TrafficNavigation.h"
#include <algorithm>
#include <cmath>

namespace {
bool Finite(const Point3& p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}
bool Finite(const Vector3D& p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}
float Dot(const Vector3D& a, const Vector3D& b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}
Vector3D Cross(const Vector3D& a, const Vector3D& b) {
    return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};
}
bool Normalize(Vector3D& v) {
    const float lengthSquared = Dot(v, v);
    if (!std::isfinite(lengthSquared) || lengthSquared < 0.000001f) return false;
    const float inverse = 1.0f/std::sqrt(lengthSquared);
    v.x *= inverse; v.y *= inverse; v.z *= inverse;
    return true;
}
float PlanarSpeed(const Point3& v) {
    return std::hypot(v.x, v.z);
}
float Determinant(const TrafficMatrix& tm) {
    const Vector3D right{tm.m[0][0],tm.m[0][1],tm.m[0][2]};
    const Vector3D up{tm.m[1][0],tm.m[1][1],tm.m[1][2]};
    const Vector3D forward{tm.m[2][0],tm.m[2][1],tm.m[2][2]};
    return Dot(right,Cross(up,forward));
}
const char* const kLights[] = {
    "headlight", "backsignal", "leftsignal", "rightsignal", "stopsignal", "alarm", "alarm2"
};
}

PoliceVehicle::PoliceVehicle(ITrafficEngineHost* host, const TrafficPoliceModelConfig& model,const CRoadNetwork* roads)
    : m_host(host), m_model(model), m_roads(roads) {}

PoliceVehicle::~PoliceVehicle() { Deactivate(); }

bool PoliceVehicle::FindGround(const Vector3D& position, float& height, Vector3D& normal) const {
    const Point3 origin{position.x, position.y+1.0f, position.z};
    const Point3 down{0.0f, -1.0f, 0.0f};
    Point3 hitNormal{};
    float distance = 20.0f;
    if (!m_host->TraceRoad(&origin, &down, &distance, &hitNormal) ||
        !std::isfinite(distance) || distance < 0.0f || distance > 20.0f || !Finite(hitNormal))
        return false;
    height = origin.y-distance;
    normal = {hitNormal.x, hitNormal.y, hitNormal.z};
    if (!Normalize(normal) || normal.y < 0.2f) return false;
    return std::isfinite(height);
}

bool PoliceVehicle::Spawn(const Vector3D& position, const Vector3D& forward, int mode) {
    if (IsActive() || !m_host || m_model.scene.empty() ||
        !std::isfinite(m_model.maxSpeed) || m_model.maxSpeed <= 0.0f ||
        !Finite(position) || !Finite(forward)) return false;

    float ground = 0.0f;
    Vector3D up{};
    if (!FindGround(position, ground, up)) return false;
    Vector3D direction = forward;
    const float verticalComponent = Dot(direction, up);
    direction.x -= up.x*verticalComponent;
    direction.y -= up.y*verticalComponent;
    direction.z -= up.z*verticalComponent;
    if (!Normalize(direction)) return false;
    Vector3D right = Cross(up, direction);
    if (!Normalize(right)) return false;

    const Point3 factoryPosition{position.x, ground, position.z};
    if (!m_car) m_car = m_host->CreateTrafficCar(m_model.scene.c_str(), &factoryPosition);
    if (!m_car) return false;
    const float clearance = m_car->GetGroundClearance();
    if (!std::isfinite(clearance) || clearance < 0.0f || clearance > 5.0f) {
        m_car->SetSiren(false);
        m_car->SetMapMarker(false, 0xFFFFFFFFu);
        m_car->SetSimulationEnabled(false);
        m_car->SetVisible(false);
        TrafficLog("police invalid-clearance model=%s value=%g", m_model.scene.c_str(), clearance);
        return false;
    }
    // Original 10027830 stores half +44; 10027450 tests a sphere at twice
    // that radius. This is the native wheel span, not BLK's AI-neighbor Radius.
    const float nativeSpan = m_car->Slot44();
    m_visibilityRadius = std::isfinite(nativeSpan) && nativeSpan > 0.0f ? nativeSpan : 6.0f;

    m_position = {position.x, ground+clearance, position.z};
    m_spawnForward = direction;
    m_spawnUp = up;
    // Exact original input: DLL 10009280 builds (right,up,forward), then
    // 1000F160 negates X/Z. EXE 40144B..4014BB flips Z again before SetTm.
    // SetTm 483E1C rebuilds the physical basis from reference vertices through
    // 470DF0 and an inverse bind; validate the FULL resulting readback below.
    m_spawnMatrix.m[0][0] = -right.x; m_spawnMatrix.m[0][1] = -right.y; m_spawnMatrix.m[0][2] = -right.z;
    m_spawnMatrix.m[1][0] = up.x; m_spawnMatrix.m[1][1] = up.y; m_spawnMatrix.m[1][2] = up.z;
    m_spawnMatrix.m[2][0] = -direction.x; m_spawnMatrix.m[2][1] = -direction.y; m_spawnMatrix.m[2][2] = -direction.z;
    m_spawnMatrix.m[3][0] = m_position.x;
    m_spawnMatrix.m[3][1] = m_position.y;
    m_spawnMatrix.m[3][2] = m_position.z;

    m_car->SetSimulationEnabled(false);
    m_car->SetReverse(false);
    m_car->SetHandbrake(false);
    m_car->SetSiren(false);
    m_car->SetMapMarker(false, 0xFFFFFFFFu);
    for (const char* light : kLights) m_car->SetLight(light, false);
    const Point3 zeroVelocity{};
    m_car->SetKinematicPose(&m_spawnMatrix, &zeroVelocity, 0.0f, 0.0f, 0.0f);
    // Hidden cars skip their native controller (EXE 40125D). Reused wrappers
    // are parked outside the map by SetVisible(false); their pose must be
    // consumed while visible, BEFORE enabling simulation/overwriting mode 3.
    m_car->SetVisible(true);
    m_active = true;
    m_pendingPose = true;
    m_pursuit = true;
    m_pendingTime = m_flashTimer = m_logTime = 0.0f;
    m_flashPhase = false;
    m_mode = mode;
    m_driveState=mode;
    m_route.clear(); m_routeIndex=0;
    m_routeTimer=m_stuckTime=m_reverseTime=m_lastThrottle=0;
    m_reversing=false; m_lastProgress=m_position;
    m_haveHeading=false; m_yawRate=0;
    TrafficLog("police spawn-pending model=%s mode=%d pos=(%.2f,%.2f,%.2f) forward=(%.3f,%.3f,%.3f) clearance=%.3f handle=%p",
        m_model.scene.c_str(), mode, m_position.x, m_position.y, m_position.z,
        direction.x, direction.y, direction.z, clearance, m_car);
    return true;
}

bool PoliceVehicle::ReadNativeState(TrafficMatrix& matrix, Point3& position, Point3& velocity) const {
    m_car->GetTransform(&matrix);
    m_car->GetPosition(&position);
    m_car->GetVelocity(&velocity);
    if (!Finite(position) || !Finite(velocity)) return false;
    for (const auto& row : matrix.m)
        for (float component : row)
            if (!std::isfinite(component)) return false;
    return true;
}

bool PoliceVehicle::PoseApplied(const TrafficMatrix& matrix, const Point3& position,
    const Point3& velocity) const {
    (void)position;
    // +10 returns origin transformed by native local +198..1A0, which can be
    // a COM offset. Only +0C's matrix origin is comparable to the requested TM.
    const Vector3D matrixError{matrix.m[3][0]-m_position.x, matrix.m[3][1]-m_position.y, matrix.m[3][2]-m_position.z};
    Vector3D right{matrix.m[0][0], matrix.m[0][1], matrix.m[0][2]};
    Vector3D forward{matrix.m[2][0], matrix.m[2][1], matrix.m[2][2]};
    Vector3D up{matrix.m[1][0], matrix.m[1][1], matrix.m[1][2]};
    // EXE uses a left-handed native car basis. Runtime PID12728 confirmed
    // X/Y unchanged and Z reversed from the queued input, det=-1. Reject the
    // opposite parity; forcing det=+1 would block every real police car.
    const Vector3D expectedRight{m_spawnMatrix.m[0][0],m_spawnMatrix.m[0][1],m_spawnMatrix.m[0][2]};
    return Dot(matrixError, matrixError) < 0.01f && std::fabs(Determinant(matrix)+1.0f) < 0.03f &&
        Normalize(right) && Normalize(forward) && Normalize(up) && Dot(right,expectedRight) > 0.99f &&
        Dot(forward, m_spawnForward) > 0.99f &&
        Dot(up, m_spawnUp) > 0.99f &&
        velocity.x*velocity.x+velocity.y*velocity.y+velocity.z*velocity.z < 0.01f;
}

void PoliceVehicle::UpdateLights(float dt) {
    m_flashTimer += dt;
    if (m_flashTimer < 0.5f) return;
    const int intervals = static_cast<int>(m_flashTimer/0.5f);
    m_flashTimer = std::fmod(m_flashTimer, 0.5f);
    if (intervals & 1) m_flashPhase = !m_flashPhase;
    // Original AIOpponentCar uses these two names and a 0.5 s interval.
    m_car->SetLight("alarm", m_flashPhase);
    m_car->SetLight("alarm2", !m_flashPhase);
}

void PoliceVehicle::BrakeAndHold() {
    // Root's original stopped mode 6 uses handbrake + stopsignal. Keep the
    // actor visible; the manager retires it when its visibility policy permits.
    m_car->DriveSteering(0.0f, 0.0f, 1.0f);
    m_car->SetHandbrake(true);
    m_car->SetLight("stopsignal", true);
}

void PoliceVehicle::Update(float dt, const Vector3D& playerPosition, const Vector3D& playerVelocity,
    const std::vector<TrafficObstacle>* obstacles, Vector3D playerForward) {
    if (!IsActive() || !std::isfinite(dt) || dt <= 0.0f) return;
    // No positional integration here: native dynamics consume these controls.
    const float elapsed = std::min(dt, 0.25f);
    TrafficMatrix nativeMatrix;
    Point3 nativePosition{}, nativeVelocity{};
    const bool valid = ReadNativeState(nativeMatrix, nativePosition, nativeVelocity);
    if (m_pendingPose) {
        m_pendingTime += elapsed;
        if (!valid || !PoseApplied(nativeMatrix, nativePosition, nativeVelocity)) {
            // Native collisions can enable simulation. Requeue only while
            // preparing the initial pose; never teleport a running pursuit.
            if (m_car->IsSimulationEnabled()) {
                m_car->SetSimulationEnabled(false);
                const Point3 zeroVelocity{};
                m_car->SetKinematicPose(&m_spawnMatrix, &zeroVelocity, 0.0f, 0.0f, 0.0f);
            }
            if (m_pendingTime >= m_logTime+2.0f) {
                m_logTime = m_pendingTime;
                TrafficLog("police waiting-pose handle=%p t=%.2f actual=(%.2f,%.2f,%.2f) tm=(%.2f,%.2f,%.2f) right=(%.3f,%.3f,%.3f) up=(%.3f,%.3f,%.3f) forward=(%.3f,%.3f,%.3f) det=%.3f",
                    m_car, m_pendingTime, nativePosition.x, nativePosition.y, nativePosition.z,
                    nativeMatrix.m[3][0],nativeMatrix.m[3][1],nativeMatrix.m[3][2],
                    nativeMatrix.m[0][0],nativeMatrix.m[0][1],nativeMatrix.m[0][2],
                    nativeMatrix.m[1][0],nativeMatrix.m[1][1],nativeMatrix.m[1][2],
                    nativeMatrix.m[2][0], nativeMatrix.m[2][1], nativeMatrix.m[2][2],Determinant(nativeMatrix));
            }
            return;
        }
        // +20 must have been consumed before +24/+28 replaces mode 3.
        m_pendingPose = false;
        m_logTime = 0.0f;
        m_car->SetSimulationEnabled(true);
        m_car->SetMapMarker(true, 0xFF0000FFu); // Original 10027513.
        m_car->SetSiren(true);               // Original 10027520.
        m_flashPhase = true;
        m_car->SetLight("alarm", true);
        m_car->SetLight("alarm2", false);
        TrafficLog("police physics-ready handle=%p pending=%.3f maxSpeed=%.2f det=%.3f right=(%.3f,%.3f,%.3f) up=(%.3f,%.3f,%.3f) forward=(%.3f,%.3f,%.3f)",
            m_car, m_pendingTime, m_model.maxSpeed,Determinant(nativeMatrix),
            nativeMatrix.m[0][0],nativeMatrix.m[0][1],nativeMatrix.m[0][2],
            nativeMatrix.m[1][0],nativeMatrix.m[1][1],nativeMatrix.m[1][2],
            nativeMatrix.m[2][0],nativeMatrix.m[2][1],nativeMatrix.m[2][2]);
    }

    if (!valid) { BrakeAndHold(); return; }
    m_position = {nativePosition.x, nativePosition.y, nativePosition.z};
    if (!m_car->IsSimulationEnabled()) m_car->SetSimulationEnabled(true);
    UpdateLights(elapsed);
    if (!m_pursuit || !Finite(playerPosition) || !Finite(playerVelocity)) {
        m_driveState=6; m_stuckTime=0; m_reversing=false;
        BrakeAndHold(); return;
    }
    Drive(elapsed,nativeMatrix,nativeVelocity,playerPosition,playerVelocity,playerForward,obstacles);
}

void PoliceVehicle::Drive(float dt,const TrafficMatrix& matrix,const Point3& nativeVelocity,
    Vector3D playerPosition,Vector3D playerVelocity,Vector3D playerForward,
    const std::vector<TrafficObstacle>* obstacles) {
    namespace G=TrafficDrivingGeometry;
    const auto& settings=m_model.steering;
    const float speed = PlanarSpeed(nativeVelocity);
    const float playerSpeed = std::hypot(playerVelocity.x, playerVelocity.z);
    const float distance = std::hypot(playerPosition.x-m_position.x, playerPosition.z-m_position.z);
    if (!std::isfinite(speed) || !std::isfinite(playerSpeed) || !std::isfinite(distance)) {
        BrakeAndHold(); return;
    }
    Vector3D forward{matrix.m[2][0],0,matrix.m[2][2]};
    if (!Normalize(forward) || matrix.m[1][1]<0.6f) { BrakeAndHold(); return; }
    const auto right=G::Right(forward);
    if (m_haveHeading) {
        const float rotation=std::atan2(G::Dot(forward,G::Right(m_previousForward)),G::Dot(forward,m_previousForward));
        const float measured=rotation/std::max(dt,0.001f);
        m_yawRate+=(std::clamp(measured,-10.0f,10.0f)-m_yawRate)*dt/(0.06f+dt);
    }
    m_previousForward=forward; m_haveHeading=true;
    const float forwardSpeed=nativeVelocity.x*forward.x+nativeVelocity.z*forward.z;
    const float slipAngle=speed>2 ?
        std::atan2(nativeVelocity.x*right.x+nativeVelocity.z*right.z,forwardSpeed) : 0;
    if (!Normalize(playerForward)) {
        playerForward=playerSpeed>0.1f ? G::Forward(playerVelocity) : forward;
    }
    const float leadTime = std::clamp(distance/(speed+playerSpeed+5.0f), 0.0f, 1.0f);
    Vector3D target{playerPosition.x+playerVelocity.x*leadTime, playerPosition.y,
        playerPosition.z+playerVelocity.z*leadTime};
    // Original 10029CF0 writes these BhPursuit local zones for modes 1..5.
    // Retain their distinction; do not alias every police mode to one target.
    const float zones[5][4]={{-1,-2,1,-2},{-2,5,2,5},{-2,2,2,2},{-2,2,-2,2},{2,2,2,2}};
    const auto& zone=zones[std::clamp(m_mode,1,5)-1];
    const auto playerRight=G::Right(playerForward);
    const float side=std::clamp(G::Dot(G::Difference(m_position,playerPosition),playerRight),zone[0],zone[2]);
    target.x+=playerRight.x*side+playerForward.x*zone[1];
    target.z+=playerRight.z*side+playerForward.z*zone[1];
    float bounds[6]{}; m_car->GetBounds(bounds);
    const float length=bounds[5]-bounds[2]>0.1f ? bounds[5]-bounds[2] : 4.5f;
    const float width=bounds[3]-bounds[0]>0.1f ? bounds[3]-bounds[0] : 2.0f;
    const auto playerDelta=G::Difference(playerPosition,m_position);
    // Close, aligned interception targets the player's path instead of holding
    // the flank formation two metres away forever. Keep a forward lookahead so
    // crossing the front bumper cannot flip the aim point behind the wheels.
    const bool contactRun=playerSpeed>2 && distance<28 && G::Dot(forward,playerForward)>0.7f &&
        G::Dot(playerDelta,forward)>-length && std::fabs(G::Dot(playerDelta,right))<6;
    if (contactRun) {
        const float lead=std::max(playerSpeed*0.55f,8.0f-G::Dot(playerDelta,playerForward));
        target={playerPosition.x+playerForward.x*lead,playerPosition.y,
            playerPosition.z+playerForward.z*lead};
    }
    const float nativeWheelbase=m_car->Slot40()+m_car->Slot44();
    const float wheelbase=std::isfinite(nativeWheelbase) && nativeWheelbase>1 && nativeWheelbase<length ? nativeWheelbase : 2.5f;
    const float deceleration=std::max(3.0f,settings.brake.scale/std::max(settings.mass,0.1f)*2);
    const float probeDistance=std::clamp(speed*settings.avoid.decelTime+speed*speed/(2*deceleration),8.0f,65.0f);
    unsigned wallRejects=0,vehicleRejects=0;
    const void* blockingVehicle=nullptr;
    auto wallClear=[&](Vector3D dir,float range) {
        const auto cross=G::Right(dir);
        const Point3 ray{dir.x,0,dir.z};
        for (float lateral : {-width*0.45f,0.0f,width*0.45f}) {
            const Point3 origin{m_position.x+dir.x*(length*0.5f+0.1f)+cross.x*lateral,
                m_position.y+0.4f,m_position.z+dir.z*(length*0.5f+0.1f)+cross.z*lateral};
            if (m_host->RaycastWorld(&origin,&ray,range)) { ++wallRejects; return false; }
        }
        return true;
    };
    auto corridor=[&](Vector3D dir,float range) {
        if (settings.wall.scale>0 && !wallClear(dir,range)) return false;
        if (obstacles && settings.avoid.scale>0) for (const auto& other : *obstacles) {
            if (other.identity==m_car) continue;
            // Escape an existing overlap, never accelerate farther into it.
            const auto delta=G::Difference(other.position,m_position);
            if (G::Dot(delta,dir)<-(length+other.length)*0.5f) continue;
            const float travelSpeed=std::max(3.0f,speed);
            const Vector3D velocity{dir.x*travelSpeed,0,dir.z*travelSpeed};
            const float horizon=range/travelSpeed;
            if (G::ContactTime(m_position,dir,length,width,velocity,other.position,other.forward,
                other.length,other.width,other.velocity,horizon,0.5f)<=horizon) {
                ++vehicleRejects; blockingVehicle=other.identity; return false;
            }
        }
        return true;
    };

    Vector3D toward=G::Forward(G::Difference(target,m_position));
    m_routeTimer-=dt;
    const bool blocked=!wallClear(toward,std::min(distance,150.0f));
    const bool turnBack=!blocked && G::Dot(toward,forward)<-0.35f;
    if (m_roads && settings.path.scale>0 && blocked && !turnBack) {
        if (m_routeTimer<=0 || m_route.empty() || std::hypot(m_routeGoal.x-target.x,m_routeGoal.z-target.z)>20) {
            m_route=TrafficNavigation::Route(*m_roads,m_position,forward,target);
            m_routeIndex=0; m_routeGoal=target; m_routeTimer=2;
        }
        if (!m_route.empty()) {
            auto* lane=m_route[m_routeIndex];
            float along=G::ProjectDistance(*lane,m_position);
            if (along>lane->lengthMeters-2 && m_routeIndex+1<m_route.size()) {
                lane=m_route[++m_routeIndex]; along=G::ProjectDistance(*lane,m_position);
            }
            if (m_routeIndex+1<m_route.size() || distance>15) {
                float ahead=along+std::clamp(6.0f+speed*0.65f,6.0f,40.0f);
                size_t lookIndex=m_routeIndex;
                while (ahead>lane->lengthMeters && lookIndex+1<m_route.size()) {
                    ahead-=lane->lengthMeters; lane=m_route[++lookIndex];
                }
                target=lane->GetPointAtDistance(std::min(lane->lengthMeters,ahead));
                toward=G::Forward(G::Difference(target,m_position));
                m_driveState=7;
            }
        }
    } else { m_route.clear(); m_driveState=std::clamp(m_mode,1,5); }

    // The authored wall rays participate in decisions, in addition to a full
    // car-width corridor. Dynamic obstacles come from the shared frame snapshot.
    bool sensorBlocked=false;
    if (settings.wall.scale>0) for (const auto& sensor : settings.sensors) {
        const Vector3D delta{right.x*(sensor.bx-sensor.ax)+forward.x*(sensor.bz-sensor.az),0,
            right.z*(sensor.bx-sensor.ax)+forward.z*(sensor.bz-sensor.az)};
        const float range=std::hypot(delta.x,delta.z);
        if (range<0.001f) continue;
        const Point3 origin{m_position.x+right.x*sensor.ax+forward.x*(sensor.az+length*0.5f+0.1f),
            m_position.y+0.4f,m_position.z+right.z*sensor.ax+forward.z*(sensor.az+length*0.5f+0.1f)};
        const Point3 ray{delta.x/range,0,delta.z/range};
        if (m_host->RaycastWorld(&origin,&ray,range)) sensorBlocked=true;
    }

    if (obstacles && settings.separation.scale>0) for (const auto& other : *obstacles) {
        if (!other.police || other.identity==m_car) continue;
        const auto delta=G::Difference(m_position,other.position);
        const float separation=std::hypot(delta.x,delta.z);
        if (separation>0.1f && separation<settings.radius) {
            const float gap=separation-(width+other.width)*0.5f;
            if (gap<settings.separation.minDistance) {
                const float weight=settings.separation.scale*(settings.separation.minDistance-gap)/std::max(1.0f,separation);
                toward.x+=delta.x*weight; toward.z+=delta.z*weight;
            }
        }
    }
    toward=G::Forward(toward);
    float bestScore=-1e20f; Vector3D selected=forward; bool clear=false;
    // Keep the turn side stable while the target is directly behind; atan2's
    // +/-pi seam must not flip the wheels left/right every update.
    const float desiredAngle=G::Dot(toward,forward)<-0.8f ? m_avoidSide*1.4f :
        std::atan2(G::Dot(toward,right),G::Dot(toward,forward));
    for (float offset : {0.0f,0.35f,-0.35f,0.7f,-0.7f,1.05f,-1.05f}) {
        const float angle=std::clamp(desiredAngle+offset,-1.4f,1.4f);
        const Vector3D dir{forward.x*std::cos(angle)+right.x*std::sin(angle),0,
            forward.z*std::cos(angle)+right.z*std::sin(angle)};
        if (!corridor(dir,probeDistance)) continue;
        const float score=G::Dot(dir,toward)*3-std::fabs(angle)*0.2f+
            ((angle*m_avoidSide>0) ? 0.05f : 0);
        if (score>bestScore) { bestScore=score; selected=dir; clear=true; }
    }
    if (clear && std::fabs(G::Dot(selected,right))>0.1f)
        m_avoidSide=G::Dot(selected,right)>0 ? 1.0f : -1.0f;
    const float progress=std::hypot(m_position.x-m_lastProgress.x,m_position.z-m_lastProgress.z);
    if (progress>1 || speed>1 || distance<8) { m_stuckTime=0; m_lastProgress=m_position; }
    else if (!clear || sensorBlocked || m_lastThrottle>0.2f) m_stuckTime+=dt;
    const Vector3D backward{-forward.x,0,-forward.z};
    if (!m_reversing && m_stuckTime>=2 && speed<0.5f && corridor(backward,5)) {
        m_reversing=true; m_reverseTime=1.5f; m_stuckTime=0;
        // In reverse, wheel sign must change to keep rotating the body in the
        // intended turn direction. The old same-sign command undid the forward
        // turn, causing repeated back-and-forth attempts in narrow streets.
        m_reverseSteering=-m_avoidSide*0.55f;
    }
    if (m_reversing) {
        m_driveState=8; // Additional recovery state; original public modes remain 1..7.
        m_reverseTime-=dt;
        const bool reversingClear=m_reverseTime>0 && corridor(backward,5);
        if (!reversingClear && speed<0.4f) {
            m_reversing=false; m_car->SetReverse(false); m_routeTimer=0; m_lastThrottle=0;
        } else {
            m_car->SetReverse(true); m_car->SetHandbrake(false);
            m_car->SetLight("backsignal",true);
            m_car->SetLight("stopsignal",!reversingClear);
            m_car->DriveSteering(m_reverseSteering,reversingClear && speed<3 ? 0.5f : 0,
                reversingClear && speed<3 ? 0.0f : 1.0f);
            return;
        }
    }
    m_car->SetLight("backsignal",false);
    toward=selected;
    const float headingError = std::acos(std::clamp(Dot(forward, toward), -1.0f, 1.0f));
    // Active interception must keep closing to physical contact with a moving
    // offender. The previous following-distance controller converged to a 6m
    // gap, then deliberately drove slower than the player: it could never ram.
    const bool contactPursuit=playerSpeed>2.0f;
    const float closingSpeed=contactPursuit ? std::clamp(distance*0.7f,4.0f,25.0f) :
        std::max(0.0f,distance-5.0f)*0.7f;
    float desiredSpeed = std::min(m_model.maxSpeed,playerSpeed+closingSpeed);
    // Native 401B02..401B62 turns heading error directly into wheel angle.
    // A far offset target therefore used to oversteer and invoke an excessive
    // speed penalty even on gentle bends. Pure-pursuit curvature provides the
    // actual wheel command; speed is bounded by lateral acceleration instead.
    // 7.5 m/s^2 is deliberate pursuit tuning, not an original ODE constant.
    const float targetDistance=std::hypot(target.x-m_position.x,target.z-m_position.z);
    const float steeringLookahead=std::max(5.0f,std::min(targetDistance,6.0f+speed*0.65f));
    const float curvature=2*G::Dot(toward,right)/steeringLookahead;
    float wheelAngle=std::clamp(std::atan(wheelbase*curvature),-0.55f,0.55f);
    if (contactRun && clear) {
        // At a moving contact target, limit steering to the speed we need to
        // retain rather than braking every time the target crosses our nose.
        // Walls and unrelated cars can still cancel the approach below.
        const float contactSpeed=std::min(m_model.maxSpeed,std::max(speed,playerSpeed+6));
        const float contactWheel=std::atan(wheelbase*7.5f/std::max(1.0f,contactSpeed*contactSpeed));
        wheelAngle=std::clamp(wheelAngle,-contactWheel,contactWheel);
    }
    const float turnLimit=std::sqrt(7.5f/std::max(0.0001f,std::fabs(std::tan(wheelAngle)/wheelbase)));
    desiredSpeed=std::min(desiredSpeed,turnLimit);
    if (!contactPursuit && distance<6) desiredSpeed=std::min(desiredSpeed,playerSpeed);
    if (!clear) desiredSpeed=0;
    if (distance < 5.5f && playerSpeed < 0.5f && speed < 0.5f) { m_driveState=6; BrakeAndHold(); return; }

    const float speedError = desiredSpeed-speed;
    const float acceleration=std::max(0.1f,settings.maxForce/settings.mass);
    float throttle = std::clamp(speedError/(acceleration*std::max(0.1f,settings.arrival.decelTime))*
        settings.thrust.scale/5, 0.0f, 1.0f);
    const float brake = clear ? std::clamp(-speedError*settings.brake.scale/50, 0.0f, 1.0f) : 1.0f;
    // Native telemetry showed ~3 rad/s yaw while still requesting full lock
    // and more gas as translational speed fell. Feed back actual rotation and
    // sideslip: countersteer and release gas instead of powering a spin.
    const float plannedWheel=wheelAngle;
    const float desiredYaw=std::max(0.0f,forwardSpeed)*std::tan(plannedWheel)/wheelbase;
    wheelAngle=std::clamp(plannedWheel-0.28f*(m_yawRate-desiredYaw)+0.45f*slipAngle,-0.55f,0.55f);
    if (speed>2) throttle=std::min(throttle,std::clamp(1.0f-(std::fabs(slipAngle)-0.2f)*1.6f,0.0f,1.0f));
    throttle=std::min(throttle,std::clamp(1.0f-0.7f*(std::fabs(m_yawRate)-std::fabs(desiredYaw)-0.4f),0.0f,1.0f));
    m_lastThrottle=throttle;
    m_car->SetReverse(false);
    m_car->SetHandbrake(false);
    m_car->SetLight("stopsignal", brake > 0.05f);
    const float lookahead=std::max(5.0f,std::min(distance,probeDistance));
    // Encode the wheel angle as a nearby aim point for the verified +28 host
    // command. The native car still owns steering, acceleration and collisions.
    Point3 driveTarget{target.x,target.y,target.z};
    if (std::fabs(wheelAngle)>0.0001f || headingError>0.001f || G::Dot(toward,G::Forward(G::Difference(target,m_position)))<0.999f)
        driveTarget={m_position.x+(forward.x*std::cos(wheelAngle)+right.x*std::sin(wheelAngle))*lookahead,
            m_position.y,m_position.z+(forward.z*std::cos(wheelAngle)+right.z*std::sin(wheelAngle))*lookahead};
    m_car->DriveToPoint(&driveTarget, throttle, brake);

    m_logTime += dt;
    if (m_logTime >= 2.0f) {
        m_logTime = 0.0f;
        TrafficLog("police drive handle=%p mode=%d state=%d pos=(%.2f,%.2f,%.2f) speed=%.2f wanted=%.2f distance=%.2f throttle=%.3f brake=%.3f clear=%d wheel=%.3f contact=%d wallRejects=%u vehicleRejects=%u blocker=%p yaw=%.3f slip=%.3f",
            m_car, m_mode,m_driveState, m_position.x, m_position.y, m_position.z, speed, desiredSpeed, distance, throttle, brake,clear,wheelAngle,contactRun,wallRejects,vehicleRejects,blockingVehicle,m_yawRate,slipAngle);
    }
}

void PoliceVehicle::Deactivate() {
    if (!m_car || !m_active) return;
    m_car->DriveSteering(0.0f, 0.0f, 1.0f);
    m_car->SetHandbrake(true);
    m_car->SetSiren(false); // Native 499BB8(false) stops the looping Alarm sound.
    m_car->SetMapMarker(false, 0xFFFFFFFFu);
    for (const char* light : kLights) m_car->SetLight(light, false);
    m_car->SetSimulationEnabled(false);
    m_car->SetVisible(false);
    m_active = m_pendingPose = false;
    TrafficLog("police deactivate handle=%p", m_car);
}
