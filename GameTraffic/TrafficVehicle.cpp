#define NOMINMAX
#include <windows.h>
#include "TrafficVehicle.h"
#include "TrafficHostObjects.h"
#include "TrafficDrivingGeometry.h"
#include "NativeTrafficAudio.h"
#include "TrafficSpatialAudio.h"
#include "TrafficLog.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <limits>

using namespace TrafficDrivingGeometry;
namespace {
bool Dimensions(const float* bounds, float& length, float& width) {
    for (int i=0; i<6; ++i) if (!std::isfinite(bounds[i])) return false;
    width=bounds[3]-bounds[0];
    length=bounds[5]-bounds[2];
    return width>0.1f && width<20 && length>0.1f && length<40 && bounds[4]>bounds[1];
}
}

Vector3D TrafficPlayerFootprintPosition(const TrafficPlayerState& state) {
    return state.hasWorldBoundsCenter ? state.worldBoundsCenter :
        BoundsPosition(state.position,state.forward,state.boundsCenter);
}

TrafficPlayerState CaptureTrafficPlayerState(ITrafficEngineHost* host, const Vector3D& fallback) {
    TrafficPlayerState result;
    result.position=fallback;
    auto* player=FindTrafficPlayer(host);
    if (!player) return result;
    Point3 position{}, velocity{};
    TrafficMatrix tm;
    float bounds[6]{};
    player->GetPosition(&position);
    player->GetVelocity(&velocity);
    player->GetTransform(&tm);
    player->GetBounds(bounds);
    result.position={position.x,position.y,position.z};
    result.velocity={velocity.x,velocity.y,velocity.z};
    // Native car/model local forward is -Z (same conversion as traffic output).
    const Vector3D rawForward{-tm.m[2][0],0,-tm.m[2][2]};
    const bool validForward=Finite(rawForward) && std::hypot(rawForward.x,rawForward.z)>0.0001f;
    result.forward=Forward(rawForward);
    result.boundsCenter={(bounds[0]+bounds[3])*0.5f,(bounds[1]+bounds[4])*0.5f,(bounds[2]+bounds[5])*0.5f};
    result.valid=validForward && Finite(result.position) && Finite(result.velocity) &&
        Dimensions(bounds,result.length,result.width);
    if (result.valid) {
        const auto c=result.boundsCenter;
        result.worldBoundsCenter={
            tm.m[3][0]+tm.m[0][0]*c.x+tm.m[1][0]*c.y+tm.m[2][0]*c.z,
            tm.m[3][1]+tm.m[0][1]*c.x+tm.m[1][1]*c.y+tm.m[2][1]*c.z,
            tm.m[3][2]+tm.m[0][2]*c.x+tm.m[1][2]*c.y+tm.m[2][2]*c.z};
        result.hasWorldBoundsCenter=Finite(result.worldBoundsCenter);
        result.valid=result.hasWorldBoundsCenter;
        // Project all three local extents, including height under pitch/roll,
        // into a conservative rectangle aligned with the actual planar heading.
        const float height=bounds[4]-bounds[1];
        const Vector3D x{tm.m[0][0],0,tm.m[0][2]}, y{tm.m[1][0],0,tm.m[1][2]}, z{tm.m[2][0],0,tm.m[2][2]};
        const auto forward=result.forward, right=Right(forward);
        const float width=result.width,length=result.length;
        result.length=std::fabs(Dot(x,forward))*width+std::fabs(Dot(y,forward))*height+std::fabs(Dot(z,forward))*length;
        result.width=std::fabs(Dot(x,right))*width+std::fabs(Dot(y,right))*height+std::fabs(Dot(z,right))*length;
        result.valid=result.valid && std::isfinite(result.length) && std::isfinite(result.width) &&
            result.length>0.1f && result.width>0.1f;
    }
    return result;
}

AIPhysVehicle::AIPhysVehicle(ITrafficEngineHost* host, VehicleType type, const std::string& scene)
    : m_pHost(host), m_type(type), m_sceneName(scene), m_hModel(nullptr),
      m_position{}, m_direction{0,0,1}, m_speed(0), m_targetSpeed(0),
      m_pLane(nullptr), m_paramT(0), m_active(false), m_lifeTimer(0),
      m_groundHeight(0), m_groundClearance(0), m_diagnosticTimer(0),
      m_routeBlocked(false), m_blockedTimer(0), m_hornCooldown(0),
      m_isBraking(false), m_steerAngle(0), m_wheelbase(2.5f), m_flashTimer(0),
      m_waitingHysteresis(false), m_headlightFlashTimer(0) {}

AIPhysVehicle::~AIPhysVehicle() { SetActive(false); }

float AIPhysVehicle::Sample(TrafficRange range) {
    // Per-slot PRNG: traffic births never perturb police/global random state.
    m_random ^= m_random << 13;
    m_random ^= m_random >> 17;
    m_random ^= m_random << 5;
    const float fraction=static_cast<float>(m_random >> 8)*(1.0f/16777216.0f);
    return range.minimum+(range.maximum-range.minimum)*fraction;
}

void AIPhysVehicle::ApplyDriver(const TrafficDriverConfig& driver) {
    m_driver=driver;
    m_acceleration=std::max(0.1f,Sample(driver.acceleration));
    m_deceleration=std::max(0.1f,-Sample(driver.deceleration));
    m_emergencyDeceleration=std::max(m_deceleration,-Sample(driver.emergencyDeceleration));
    m_minimumGap=std::max(0.5f,Sample(driver.minimumGap));
    m_obstacleGap=std::max(m_minimumGap,Sample(driver.obstacleGap));
    m_overtakePriority=std::clamp(Sample(driver.overtakePriority),0.0f,1.0f);
}

bool AIPhysVehicle::Prepare() {
    if (!m_pHost) return false;
    if (!m_hModel) {
        const Point3 position{m_position.x,m_position.y,m_position.z};
        m_hModel=m_pHost->CreateTrafficCar(m_sceneName.c_str(),&position);
        if (!m_hModel) return false;
        m_hModel->SetVisible(false);
        m_hModel->SetSimulationEnabled(false);
    }
    float bounds[6]{};
    m_hModel->GetBounds(bounds);
    if (!Dimensions(bounds,m_length,m_width)) return false;
    m_boundsCenter={(bounds[0]+bounds[3])*0.5f,(bounds[1]+bounds[4])*0.5f,(bounds[2]+bounds[5])*0.5f};
    m_groundClearance=m_hModel->GetGroundClearance();
    if (!std::isfinite(m_groundClearance) || m_groundClearance<0 || m_groundClearance>5) return false;
    const float wheelbase=m_hModel->Slot40()+m_hModel->Slot44();
    if (std::isfinite(wheelbase) && wheelbase>0.1f && wheelbase<=m_length) m_wheelbase=wheelbase;
    return true;
}

void AIPhysVehicle::SetActive(bool active) {
    if (active || !m_hModel) return;
    NativeTrafficAudio::StopHorn(m_hModel);
    TrafficSpatialAudio::StopHorn(this);
    m_hornRemaining=0;
    m_hModel->SetSimulationEnabled(false);
    m_hModel->SetVisible(false);
    for (const char* light : {"headlight","stopsignal","backsignal","leftsignal","rightsignal"})
        m_hModel->SetLight(light,false);
    m_hModel->SetTurnSignal(0);
    m_active=false;
    m_laneChangeTarget=nullptr;
    m_velocity={};
    m_speed=0;
    m_isBraking=false;
    m_physicalState=false;
}

bool AIPhysVehicle::SpawnOnLane(AIBSplineLane* lane, float t) {
    if (!lane || !lane->enabled || lane->trafficBlocked || !std::isfinite(t) || !Prepare()) return false;
    const auto point=lane->Evaluate3D(std::clamp(t,0.0f,1.0f));
    float ground=0;
    if (!FindRoadHeight(point,point.y,ground)) return false;
    m_pLane=lane;
    m_paramT=std::clamp(t,0.0f,1.0f);
    m_position=point;
    m_groundHeight=ground;
    m_position.y=ground+m_groundClearance;
    m_direction=Forward(lane->GetTangentAtDistance(lane->ParameterToDistance(m_paramT)));
    ApplyDriver(m_driver);
    m_speedVariation=Sample(m_driver.speedVariation);
    m_targetSpeed=std::max(0.0f,lane->speedLimit+m_speedVariation);
    m_speed=m_targetSpeed;
    m_velocity={m_direction.x*m_speed,0,m_direction.z*m_speed};
    m_active=true;
    m_routeBlocked=false;
    m_laneChangeTarget=nullptr;
    m_lifeTimer=0;
    m_overtakeTimer=Sample(m_driver.overtakePause);
    m_hornCooldown=3;
    m_hornRemaining=0;
    m_steerAngle=0;
    m_blockedTimer=0;
    m_waitingHysteresis=false;
    m_flashTimer=0;
    m_headlightFlashTimer=m_warningCooldown=m_recoveryTime=0;
    m_physicalState=false;
    m_hModel->SetSimulationEnabled(false);
    m_hModel->SetTurnSignal(0);
    m_hModel->SetTransmissionGear(1);
    m_hModel->SetHandbrake(false);
    m_hModel->SetLight("headlight",false);
    m_hModel->SetLight("stopsignal",false);
    UpdateNativePose();
    m_hModel->SetVisible(true);
    return true;
}

bool AIPhysVehicle::FindRoadHeight(const Vector3D& point, float hint, float& height) const {
    const Point3 origin{point.x,hint+1,point.z}, down{0,-1,0};
    float distance=20;
    Point3 normal{};
    if (!m_pHost->TraceRoad(&origin,&down,&distance,&normal) ||
        !std::isfinite(distance) || distance<0 || distance>20) return false;
    height=origin.y-distance;
    return std::isfinite(height);
}

void AIPhysVehicle::BuildWorldMatrix(TrafficMatrix& tm) const {
    const auto f=Forward(m_direction), r=Right(f);
    tm.m[0][0]=-r.x; tm.m[0][1]=0; tm.m[0][2]=-r.z;
    tm.m[1][0]=0; tm.m[1][1]=1; tm.m[1][2]=0;
    tm.m[2][0]=-f.x; tm.m[2][1]=0; tm.m[2][2]=-f.z;
    tm.m[3][0]=m_position.x; tm.m[3][1]=m_position.y; tm.m[3][2]=m_position.z;
}
Vector3D AIPhysVehicle::GetFootprintPosition() const {
    if (m_physicalState) return m_nativeBoundsPosition;
    return BoundsPosition(m_position,m_direction,m_boundsCenter);
}

Vector3D AIPhysVehicle::PredictFootprint(float seconds, Vector3D& forward) const {
    forward=Forward(m_direction);
    if (m_physicalState) {
        const auto p=GetFootprintPosition();
        return {p.x+m_velocity.x*seconds,p.y,p.z+m_velocity.z*seconds};
    }
    const auto point=PathPoint(std::max(0.0f,m_speed*seconds),&forward);
    return BoundsPosition(point,forward,m_boundsCenter);
}

void AIPhysVehicle::RefreshPhysicalState() {
    if (!IsActive() || !m_hModel->IsSimulationEnabled()) return;
    Point3 p{},v{}; TrafficMatrix tm;
    m_hModel->GetPosition(&p); m_hModel->GetVelocity(&v); m_hModel->GetTransform(&tm);
    if (!Finite({p.x,p.y,p.z}) || !Finite({v.x,v.y,v.z})) return;
    for (const auto& row : tm.m) for (float f : row) if (!std::isfinite(f)) return;
    if (!m_physicalState) {
        m_recoveryTime=0;
        m_blockedTimer=0;
        m_recoveryAnchor={p.x,p.y,p.z};
        m_laneChangeTarget=nullptr;
        m_diagnosticTimer=0;
        TrafficLog("ambient physical takeover model=%s handle=%p",m_sceneName.c_str(),m_hModel);
    }
    m_physicalState=true;
    m_position={p.x,p.y,p.z}; m_velocity={v.x,v.y,v.z};
    // Native physical readback reverses queued local -Z (same bridge as police).
    m_direction=Forward({tm.m[2][0],0,tm.m[2][2]});
    m_physicalUpright=tm.m[1][1]>0.6f;
    m_speed=std::hypot(v.x,v.z);
    const auto c=m_boundsCenter;
    m_nativeBoundsPosition={tm.m[3][0]+tm.m[0][0]*c.x+tm.m[1][0]*c.y+tm.m[2][0]*c.z,
        tm.m[3][1]+tm.m[0][1]*c.x+tm.m[1][1]*c.y+tm.m[2][1]*c.z,
        tm.m[3][2]+tm.m[0][2]*c.x+tm.m[1][2]*c.y+tm.m[2][2]*c.z};
}

bool AIPhysVehicle::OncomingPlayer(const TrafficPlayerState& player) const {
    if (!player.valid || Dot(player.velocity,m_direction)>=-1.0f) return false;
    const auto delta=Difference(TrafficPlayerFootprintPosition(player),GetFootprintPosition());
    if (Dot(delta,m_direction)<=0) return false;
    const float horizon=std::max(3.0f,m_speed/m_deceleration+1.0f);
    return ContactTime(GetFootprintPosition(),m_direction,m_length,m_width,m_velocity,
        TrafficPlayerFootprintPosition(player),player.forward,player.length,player.width,
        player.velocity,horizon,0.5f)<=horizon;
}

void AIPhysVehicle::UpdateNativePose() {
    TrafficMatrix tm;
    BuildWorldMatrix(tm);
    const Point3 velocity{m_velocity.x,0,m_velocity.z};
    m_hModel->SetKinematicPose(&tm,&velocity,m_steerAngle,0,0);
}

Vector3D AIPhysVehicle::PathPoint(float ahead, Vector3D* tangent) const {
    if (m_laneChangeTarget) {
        const float distance=std::min(m_transition.Length(),m_transitionDistance+ahead);
        const float t=m_transition.DistanceToParameter(distance);
        const auto p=m_transition.Evaluate(t), f=m_transition.Tangent(t);
        if (tangent) *tangent=Forward({f.x,0,f.z});
        return {p.x,m_position.y,p.z};
    }
    AIBSplineLane* lane=m_pLane;
    float distance=lane->ParameterToDistance(m_paramT)+ahead;
    // Prediction follows the first available continuation without mutating route.
    for (int i=0; distance>lane->lengthMeters && i<8; ++i) {
        AIBSplineLane* next=nullptr;
        for (auto* candidate : lane->nextLanes)
            if (candidate && candidate->enabled && !candidate->trafficBlocked) { next=candidate; break; }
        if (!next) { distance=lane->lengthMeters; break; }
        distance-=lane->lengthMeters;
        lane=next;
    }
    if (tangent) *tangent=Forward(lane->GetTangentAtDistance(distance));
    auto p=lane->GetPointAtDistance(distance);
    p.y=m_position.y;
    return p;
}

float AIPhysVehicle::ObstacleGap(const TrafficPlayerState& player,
    const std::vector<AIPhysVehicle*>* cars, float& leaderSpeed) const {
    float gap=100;
    leaderSpeed=m_targetSpeed;
    std::array<Vector3D,60> path{}, pathForward{};
    std::array<bool,60> sampled{};
    auto inspect=[&](Vector3D pos,Vector3D velocity,Vector3D forward,float length,float width) {
        if (!Finite(pos) || !Finite(velocity)) return;
        const auto relative=Difference(pos,m_position);
        if (relative.x*relative.x+relative.z*relative.z>80.0f*80.0f) return;
        // Direct projected gap gives exact straight-road following distance;
        // swept samples additionally cover curves and transition corridors.
        const auto delta=Difference(pos,GetFootprintPosition());
        const auto right=Right(m_direction);
        const float longitudinal=Dot(delta,m_direction);
        const float lateral=std::fabs(Dot(delta,right));
        const float lateralExtent=m_width*0.5f+Support(right,forward,length,width)+0.25f;
        float distance=100;
        // A tangent-line gap is not distance along a committed curved escape
        // route. It can stop a car forever halfway into an otherwise clear
        // neighbour; the swept footprint samples below are authoritative there.
        if (!m_laneChangeTarget && longitudinal>=0 && lateral<lateralExtent && std::fabs(delta.y)<3)
            distance=std::max(0.0f,longitudinal-m_length*0.5f-Support(m_direction,forward,length,width));
        for (int s=0; s<60 && s<gap; ++s) {
            if (!sampled[s]) {
                path[s]=PathPoint(static_cast<float>(s),&pathForward[s]);
                sampled[s]=true;
            }
            const auto f=pathForward[s];
            if (Overlap(BoundsPosition(path[s],f,m_boundsCenter),f,m_length,m_width,pos,forward,length,width,0.25f)) {
                distance=std::min(distance,std::max(0.0f,static_cast<float>(s)-1));
                break;
            }
        }
        if (distance<gap) {
            gap=distance;
            leaderSpeed=std::max(0.0f,Dot(velocity,m_direction));
        }
    };
    if (player.valid) inspect(TrafficPlayerFootprintPosition(player),player.velocity,player.forward,player.length,player.width);
    else if (Finite(player.position)) {
        // Unknown player shape is conservative occupancy, never 'clear'.
        inspect(player.position,{},Forward(Difference(player.position,m_position)),8,4);
    }
    if (cars) for (auto* car : *cars)
        if (car && car!=this && car->IsActive()) inspect(car->GetFootprintPosition(),car->GetVelocity(),
            Forward(car->GetDirection()),car->GetLength(),car->GetWidth());
    if (m_external) for (const auto& car : *m_external)
        inspect(car.position,car.velocity,car.forward,car.length,car.width);
    return gap;
}

bool AIPhysVehicle::BeginLaneChange(const TrafficPlayerState& player,
    const std::vector<AIPhysVehicle*>* cars, bool urgent) {
    if (!m_driver.changeLane || m_laneChangeTarget ||
        m_pLane->junction) return false;
    const float current=m_pLane->ParameterToDistance(m_paramT);
    // 1000B770 creates four control points. Safety/comfort span additionally
    // gives the 2.4m/s legacy lateral motion enough time without a side jump.
    const float duration=m_driver.overtakeType==0 ? 3.0f : 2.5f;
    // Original emergency candidate 1000B770 mode 1: stations 0,4q,10q,14q,
    // q=min(speed/10,1). A stopped vehicle needs a finite departure corridor
    // to get around a disabled car; that is an intentional jam-recovery fix.
    const float q=std::clamp(m_speed/10.0f,0.5f,1.0f);
    const float span=urgent ? 14*q : std::max(14.0f,duration*m_speed);
    if (current+span+m_length>=m_pLane->lengthMeters) return false;
    for (auto* target : m_pLane->SameDirectionNeighbours()) {
        const float start=ProjectDistance(*target,m_position);
        if (start+span+m_length>=target->lengthMeters) continue;
        const auto tf=Forward(target->GetTangentAtDistance(start));
        if (Dot(m_direction,tf)<0.85f) continue;
        const auto end=target->GetPointAtDistance(start+span);
        const auto ef=Forward(target->GetTangentAtDistance(start+span));
        BSpline2 transition;
        if (urgent) {
            const auto first=m_pLane->GetPointAtDistance(current+4*q);
            const auto second=target->GetPointAtDistance(start+10*q);
            transition.SetControlPoints({{m_position.x,m_position.z},{first.x,first.z},
                {second.x,second.z},{end.x,end.z}});
        } else transition.SetControlPoints({{m_position.x,m_position.z},
            {m_position.x+m_direction.x*span/3,m_position.z+m_direction.z*span/3},
            {end.x-ef.x*span/3,end.z-ef.z*span/3},{end.x,end.z}});
        const float total=transition.Length();
        bool clear=true;
        auto inspect=[&](Vector3D pos,Vector3D velocity,Vector3D forward,float length,float width,
                         const AIPhysVehicle* moving=nullptr) {
            for (float d=0; d<=total+0.001f; d+=0.75f) {
                const float t=transition.DistanceToParameter(std::min(d,total));
                const auto p=transition.Evaluate(t), tangent=transition.Tangent(t);
                const Vector3D f=Forward({tangent.x,0,tangent.z});
                const float time=m_speed>=1 ? d/m_speed : std::sqrt(2*d/m_acceleration);
                Vector3D predictedForward=forward;
                const Vector3D predicted=moving ? moving->PredictFootprint(time,predictedForward) :
                    Vector3D{pos.x+velocity.x*time,pos.y,pos.z+velocity.z*time};
                if (Overlap(BoundsPosition({p.x,m_position.y,p.z},f,m_boundsCenter),f,m_length,m_width,predicted,predictedForward,
                    length,width,0.5f)) { clear=false; return; }
            }
            // A fast rear approach must not enter the target lane immediately
            // after the transition ends. Use relative closing speed explicitly.
            const auto delta=Difference(pos,BoundsPosition(end,ef,m_boundsCenter));
            const float along=Dot(delta,ef), lateral=std::fabs(Dot(delta,Right(ef)));
            if (lateral<m_width+width && along<0 &&
                -along < (std::max(0.0f,Dot(velocity,ef)-m_speed)*3+m_length+length)) clear=false;
        };
        if (player.valid) inspect(TrafficPlayerFootprintPosition(player),player.velocity,player.forward,player.length,player.width);
        else if (Finite(player.position)) inspect(player.position,{},tf,8,4);
        if (cars) for (auto* car : *cars) if (clear && car && car!=this && car->IsActive())
            inspect(car->GetFootprintPosition(),car->GetVelocity(),Forward(car->GetDirection()),car->GetLength(),car->GetWidth(),car);
        if (!clear) continue;
        if (m_external) for (const auto& car : *m_external)
            inspect(car.position,car.velocity,car.forward,car.length,car.width);
        if (!clear) continue;
        m_transition=std::move(transition);
        m_transitionDistance=0;
        m_transitionEndDistance=start+span;
        m_laneChangeTarget=target;
        return true;
    }
    return false;
}

void AIPhysVehicle::UpdatePhysical(float dt, const TrafficPlayerState& player,
    const std::vector<AIPhysVehicle*>* cars) {
    NativeTrafficAudio::StopHorn(m_hModel);
    TrafficSpatialAudio::StopHorn(this);
    m_hornRemaining=0;
    m_recoveryTime+=dt;
    m_flashTimer=std::fmod(m_flashTimer+dt,0.7f);
    const auto hold=[&]() {
        m_routeBlocked=true;
        m_hModel->DriveSteering(0,0,1);
        m_hModel->SetLight("stopsignal",true);
        m_hModel->SetLight("leftsignal",m_flashTimer<0.35f);
        m_hModel->SetLight("rightsignal",m_flashTimer<0.35f);
    };
    // Never turn an overturned/airborne wreck into a spline car or reset its
    // physical velocity. The existing offscreen lifecycle can retire it.
    if (!m_physicalState || !m_physicalUpright || std::fabs(m_velocity.y)>2 || m_recoveryTime<1) {
        hold(); return;
    }
    // Contact jitter can report nonzero speed while a body remains pinned to
    // a kerb. Use actual displacement to detect a failed recovery attempt.
    if (std::hypot(m_position.x-m_recoveryAnchor.x,m_position.z-m_recoveryAnchor.z)>0.5f) {
        m_recoveryAnchor=m_position; m_blockedTimer=0;
    } else m_blockedTimer+=dt;
    float distance=ProjectDistance(*m_pLane,m_position);
    auto routePoint=m_pLane->GetPointAtDistance(distance);
    if (!m_laneChangeTarget && std::hypot(routePoint.x-m_position.x,routePoint.z-m_position.z)>8) {
        hold(); return;
    }
    if (!m_laneChangeTarget && distance>m_pLane->lengthMeters-2) {
        for (auto* next : m_pLane->nextLanes) if (next && next->enabled && !next->trafficBlocked) {
            m_pLane=next; distance=ProjectDistance(*next,m_position); break;
        }
    }
    m_paramT=m_pLane->DistanceToParameter(distance);
    m_targetSpeed=std::max(0.0f,m_pLane->speedLimit+m_speedVariation);
    if (m_laneChangeTarget) {
        AIBSplineLane transition;
        transition.spline=m_transition; transition.lengthMeters=m_transition.Length();
        m_transitionDistance=ProjectDistance(transition,m_position);
        if (m_transitionDistance>transition.lengthMeters-1) {
            m_pLane=m_laneChangeTarget; m_laneChangeTarget=nullptr;
            distance=ProjectDistance(*m_pLane,m_position);
            m_paramT=m_pLane->DistanceToParameter(distance);
        }
    }
    float leader=0;
    float gap=ObstacleGap(player,cars,leader);
    m_overtakeTimer-=dt;
    if ((gap<m_obstacleGap+m_speed || m_blockedTimer>2.5f) && m_overtakeTimer<=0 && !m_laneChangeTarget) {
        BeginLaneChange(player,cars,m_blockedTimer>2.5f);
        m_overtakeTimer=std::max(1.0f,Sample(m_driver.waitingPause));
        gap=ObstacleGap(player,cars,leader);
    }
    float stopGap=100;
    if (!m_laneChangeTarget) {
        bool available=false;
        for (auto* next : m_pLane->nextLanes) if (next && next->enabled && !next->trafficBlocked) available=true;
        if (!available) stopGap=std::max(0.0f,m_pLane->lengthMeters-distance-m_length*0.5f);
        if (m_pLane->trafficBlocked && distance<=m_pLane->trafficStopDistance)
            stopGap=std::min(stopGap,std::max(0.0f,m_pLane->trafficStopDistance-distance-m_length*0.5f));
    }
    if (stopGap<gap) { gap=stopGap; leader=0; }
    const auto target=PathPoint(std::max(5.0f,m_speed*0.6f));
    const auto toward=Forward(Difference(target,m_position));
    float wanted=std::min(m_targetSpeed,leader+std::sqrt(2*m_deceleration*std::max(0.0f,gap-m_minimumGap)));
    wanted=std::min(wanted,m_targetSpeed/(1+12*(1-std::clamp(Dot(toward,m_direction),-1.0f,1.0f))));
    if (gap<=m_minimumGap) wanted=0;
    bool waitingForSignal=m_pLane->trafficBlocked;
    for (auto* next : m_pLane->nextLanes) if (next && next->trafficBlocked) waitingForSignal=true;
    // A permanently pinned physical car may be retired by the existing
    // offscreen + distance policy. Never remove it in view or at a red signal.
    m_routeBlocked=m_blockedTimer>8 && !waitingForSignal;
    const float throttle=std::clamp((wanted-m_speed)*0.35f,0.0f,1.0f);
    const float brake=std::clamp((m_speed-wanted)*0.45f,0.0f,1.0f);
    const Point3 point{target.x,m_position.y,target.z};
    m_hModel->SetReverse(false);
    m_hModel->SetHandbrake(wanted<0.01f && m_speed<0.15f);
    m_hModel->SetLight("leftsignal",false); m_hModel->SetLight("rightsignal",false);
    m_hModel->SetLight("stopsignal",brake>0.05f || wanted<0.01f);
    m_hModel->DriveToPoint(&point,throttle,brake);
    m_diagnosticTimer-=dt;
    if (m_diagnosticTimer<=0) {
        m_diagnosticTimer=2;
        TrafficLog("ambient recovery handle=%p pos=(%.2f,%.2f,%.2f) speed=%.2f wanted=%.2f throttle=%.3f brake=%.3f",
            m_hModel,m_position.x,m_position.y,m_position.z,m_speed,wanted,throttle,brake);
    }
}

void AIPhysVehicle::Update(float dt,const Vector3D& playerPos,
    const std::vector<AIPhysVehicle*>* cars,const TrafficPlayerState* suppliedPlayer,
    const std::vector<TrafficObstacle>* external) {
    if (!m_active || !m_hModel || !m_pLane || !std::isfinite(dt) || dt<=0) return;
    m_external=external;
    const auto player=suppliedPlayer ? *suppliedPlayer : CaptureTrafficPlayerState(m_pHost,playerPos);
    if (m_hModel->IsSimulationEnabled()) {
        RefreshPhysicalState();
        UpdatePhysical(std::min(dt,0.5f),player,cars);
        return;
    }
    // Integrate small steps so braking/corridor protection does not depend on
    // frame rate. A stalled frame is bounded instead of teleporting forward.
    float remaining=std::min(dt,0.5f);
    while (remaining>0.000001f) {
        const float step=std::min(remaining,1.0f/60);
        UpdateStep(step,player,cars);
        remaining-=step;
    }
    UpdateNativePose();
}

void AIPhysVehicle::UpdateStep(float dt,const TrafficPlayerState& player,
    const std::vector<AIPhysVehicle*>* cars) {
    m_lifeTimer+=dt;
    m_overtakeTimer-=dt;
    m_hornCooldown-=dt;
    m_warningCooldown-=dt;
    const bool oncoming=OncomingPlayer(player);
    if (oncoming && m_warningCooldown<=0) {
        m_headlightFlashTimer=0.65f;
        m_warningCooldown=1.5f;
    }
    if (m_hornRemaining>0) {
        m_hornRemaining-=dt;
        if (m_hornRemaining<=0) {
            NativeTrafficAudio::StopHorn(m_hModel);
            TrafficSpatialAudio::StopHorn(this);
        } else {
            TrafficSpatialAudio::UpdateHorn(this,m_position,player);
        }
    }
    float leaderSpeed=0;
    float gap=ObstacleGap(player,cars,leaderSpeed);
    if ((oncoming || (gap<m_obstacleGap+m_speed && m_overtakeTimer<=0)) && !m_laneChangeTarget) {
        // Emergency avoidance is not a probabilistic ordinary overtake attempt.
        if (oncoming || m_blockedTimer>2.5f || Sample({0,1})<m_overtakePriority)
            BeginLaneChange(player,cars,oncoming || m_blockedTimer>2.5f);
        m_overtakeTimer=Sample(m_driver.overtakePause);
        gap=ObstacleGap(player,cars,leaderSpeed);
    }
    float stopGap=100;
    const float distance=m_pLane->ParameterToDistance(m_paramT);
    if (m_pLane->trafficBlocked && distance<=m_pLane->trafficStopDistance)
        stopGap=std::max(0.0f,m_pLane->trafficStopDistance-distance-(m_length*0.5f-m_boundsCenter.z));
    if (!m_laneChangeTarget) {
        bool available=false;
        for (auto* next : m_pLane->nextLanes) if (next && next->enabled && !next->trafficBlocked) available=true;
        if (!available) stopGap=std::min(stopGap,std::max(0.0f,m_pLane->lengthMeters-distance-(m_length*0.5f-m_boundsCenter.z)));
    }
    if (stopGap<gap) { gap=stopGap; leaderSpeed=0; }
    const float previousSpeed=m_speed;
    float wanted=m_targetSpeed;
    if (m_routeBlocked) wanted=0;
    else if (gap<100) {
        const float usable=std::max(0.0f,gap-m_minimumGap);
        const float safeClosing=std::sqrt(2*m_deceleration*usable);
        wanted=std::min(wanted,leaderSpeed+safeClosing);
        // Time headway makes following stable before emergency braking.
        wanted=std::min(wanted,leaderSpeed+usable/1.5f);
        if (gap<=m_minimumGap) wanted=0;
    }
    if (wanted<=0.01f) {
        if (!m_waitingHysteresis) m_waitingRemaining=std::max(0.0f,Sample(m_driver.waitingPause));
        m_waitingHysteresis=true;
    } else if (m_waitingHysteresis) {
        m_waitingRemaining-=dt;
        if (m_waitingRemaining>0) wanted=0;
        else m_waitingHysteresis=false;
    }
    const float braking=(gap<2*m_minimumGap) ? m_emergencyDeceleration : m_deceleration;
    if (m_speed>wanted) m_speed=std::max(wanted,m_speed-braking*dt);
    else m_speed=std::min(wanted,m_speed+m_acceleration*dt);
    float movement=0.5f*(previousSpeed+m_speed)*dt;
    // Hard swept-distance cap prevents crossing a stationary obstacle even
    // when authored deceleration cannot stop within the current gap.
    const float allowedMovement=std::max(0.0f,gap-m_minimumGap);
    if (movement>allowedMovement) {
        movement=allowedMovement;
        m_speed=std::min(m_speed,movement/dt);
    }
    if (movement<=0.00001f && wanted==0) m_speed=0;
    const Vector3D previous=m_position;
    Vector3D next=m_position, direction=m_direction;
    if (m_laneChangeTarget) {
        m_transitionDistance=std::min(m_transition.Length(),m_transitionDistance+movement);
        const float t=m_transition.DistanceToParameter(m_transitionDistance);
        const auto p=m_transition.Evaluate(t),f=m_transition.Tangent(t);
        next={p.x,m_position.y,p.z}; direction=Forward({f.x,0,f.z});
        if (m_transitionDistance>=m_transition.Length()-0.00001f) {
            m_pLane=m_laneChangeTarget;
            m_targetSpeed=std::max(0.0f,m_pLane->speedLimit+m_speedVariation);
            m_paramT=m_pLane->DistanceToParameter(m_transitionEndDistance);
            m_laneChangeTarget=nullptr;
        }
    } else if (movement>0) {
        AIBSplineLane* lane=m_pLane;
        float d=distance+movement;
        for (int transitions=0; d>=lane->lengthMeters && transitions<8; ++transitions) {
            AIBSplineLane* following=nullptr;
            for (auto* candidate : lane->nextLanes)
                if (candidate && candidate->enabled && !candidate->trafficBlocked) { following=candidate; break; }
            if (!following) { d=lane->lengthMeters; break; }
            d-=lane->lengthMeters;
            lane=following;
        }
        m_pLane=lane;
        m_targetSpeed=std::max(0.0f,lane->speedLimit+m_speedVariation);
        m_paramT=lane->DistanceToParameter(d);
        next=lane->Evaluate3D(m_paramT); direction=Forward(lane->GetTangentAtDistance(d));
    }
    // Float spline/inverse round trips can move a stopped body backwards by
    // one coordinate ULP. Keep the actual point, rather than lying about its
    // velocity. Larger reverse displacements indicate an invalid route seam.
    const auto displacement=Difference(next,previous);
    if (Dot(displacement,direction)<0) {
        const float xUlp=std::fabs(std::nextafter(previous.x,std::numeric_limits<float>::infinity())-previous.x);
        const float zUlp=std::fabs(std::nextafter(previous.z,std::numeric_limits<float>::infinity())-previous.z);
        if (std::fabs(displacement.x)<=8*xUlp && std::fabs(displacement.z)<=8*zUlp) {
            next.x=previous.x;
            next.z=previous.z;
        } else {
            m_speed=0;
            m_velocity={};
            m_routeBlocked=true;
            return;
        }
    }
    float ground=0;
    if (!FindRoadHeight(next,m_groundHeight,ground)) {
        m_speed=0; m_velocity={}; m_routeBlocked=true;
        return;
    }
    m_groundHeight=ground;
    next.y=ground+m_groundClearance;
    // No separate render offset: perception and native pose use this position.
    m_position=next;
    m_direction=direction;
    m_velocity={(next.x-previous.x)/dt,0,(next.z-previous.z)/dt};
    const auto look=PathPoint(std::max(1.0f,m_speed*0.3f));
    const auto delta=Difference(look,m_position);
    const float lateral=Dot(delta,Right(direction));
    const float denominator=delta.x*delta.x+delta.z*delta.z;
    const float desired=denominator>0.01f ? std::clamp(std::atan(2*m_wheelbase*lateral/denominator),-0.38f,0.38f) : 0;
    const float steeringRate=2.0f;
    m_steerAngle+=std::clamp(desired-m_steerAngle,-steeringRate*dt,steeringRate*dt);
    m_isBraking=m_speed<previousSpeed-0.001f || wanted<0.1f;
    m_hModel->SetLight("stopsignal",m_isBraking);
    m_hModel->SetHandbrake(m_speed<0.01f && wanted<0.01f);
    if (m_speed < 0.15f && wanted < 0.15f) {
        m_blockedTimer += dt;
    } else {
        m_blockedTimer = 0.0f;
    }
    m_flashTimer=std::fmod(m_flashTimer+dt,0.7f);
    int signal=0;
    if (m_blockedTimer >= 2.5f || m_routeBlocked) {
        signal = 3;
        m_hModel->SetTurnSignal(3);
        m_hModel->SetLight("leftsignal", m_flashTimer < 0.35f);
        m_hModel->SetLight("rightsignal", m_flashTimer < 0.35f);
    } else if (m_laneChangeTarget) {
        const float side=Dot(Difference(m_laneChangeTarget->GetPointAtDistance(m_transitionEndDistance),m_position),Right(direction));
        signal=side<0 ? 1 : 2;
        m_hModel->SetTurnSignal(signal);
        m_hModel->SetLight("leftsignal",signal==1 && m_flashTimer<0.35f);
        m_hModel->SetLight("rightsignal",signal==2 && m_flashTimer<0.35f);
    } else {
        m_hModel->SetTurnSignal(0);
        m_hModel->SetLight("leftsignal",false);
        m_hModel->SetLight("rightsignal",false);
    }
    if (m_headlightFlashTimer > 0.0f) {
        m_headlightFlashTimer -= dt;
        bool highBeam = (m_headlightFlashTimer > 0.45f && m_headlightFlashTimer <= 0.65f) ||
                        (m_headlightFlashTimer > 0.15f && m_headlightFlashTimer <= 0.35f);
        m_hModel->SetLight("headlight", highBeam);
    } else {
        m_hModel->SetLight("headlight", false);
    }
    if ((oncoming || gap<m_obstacleGap) && m_hornCooldown<=0) {
        if (m_warningCooldown<=0) { m_headlightFlashTimer=0.65f; m_warningCooldown=1.5f; }
        if (NativeTrafficAudio::StartHorn(m_hModel)) {
            m_hornRemaining = 1.0f;
        } else if (TrafficSpatialAudio::StartHorn(this, static_cast<int>(m_type), m_position, player)) {
            m_hornRemaining = 1.0f;
        }
        m_hornCooldown=std::max(1.5f,Sample(m_driver.overtakePause));
    }
}

AIAmbientCar::AIAmbientCar(ITrafficEngineHost* host,const std::string& scene)
    : AIPhysVehicle(host,VEHICLE_AMBIENT_CAR_STD,scene) {}
AIAmbientCar::AIAmbientCar(ITrafficEngineHost* host,const TrafficModelConfig& model)
    : AIPhysVehicle(host,static_cast<VehicleType>(std::clamp(model.aiType,0,7)),model.scene) {
    m_driver=model.driver;
}

