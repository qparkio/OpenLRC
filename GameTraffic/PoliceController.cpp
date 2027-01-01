#include "PoliceController.h"
#include "TrafficLog.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>

namespace {
bool Finite(const Vector3D& p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}
float DistanceSquared(const Vector3D& a, const Vector3D& b) {
    const float x=a.x-b.x, y=a.y-b.y, z=a.z-b.z;
    return x*x+y*y+z*z;
}
bool Number(const char* text, float& value) {
    if (!text || !*text) return false;
    char* end = nullptr;
    value = std::strtof(text, &end);
    return end != text && !*end && std::isfinite(value);
}
}

PoliceController::PoliceController(ITrafficEngineHost* host, CRoadNetwork* roads,
    const TrafficPoliceConfig& config, int raceMode, float spawnRadius)
    : m_host(host), m_roads(roads), m_config(config), m_raceMode(raceMode),
      m_spawnRadius(spawnRadius) {
    std::string zoneError;
    if (!m_zoneViolations.Load(config.zoneFiles,&zoneError))
        TrafficLog("police zones load failed: %s",zoneError.c_str());
    else TrafficLog("police zones loaded files=%zu single=%zu double=%zu stop=%zu stopPhaseAdapter=0",
        config.zoneFiles.size(),m_zoneViolations.GetZoneCount(9),
        m_zoneViolations.GetZoneCount(10),m_zoneViolations.GetZoneCount(8));
    if (!config.wallFile.empty()) {
        if (m_walls.Load(config.wallFile)) TrafficLog("police walls segments=%zu",m_walls.SegmentCount());
        else TrafficLog("police walls not loaded: %s",config.wallFile.c_str());
    }
    for (const auto& model : config.models)
        m_pool.push_back({std::make_unique<PoliceVehicle>(host, model, &m_walls), false});
    QueryPlayer();
    m_host->RegisterCollision(config.minImpulse, static_cast<ITrafficCollisionListener*>(this));
    TrafficLog("police init pool=%zu raceMode=%d minImpulse=%.2f player=%p",
        m_pool.size(), m_raceMode, config.minImpulse, m_player);
}

PoliceController::~PoliceController() {
    m_host->UnregisterCollision(static_cast<ITrafficCollisionListener*>(this));
    ClearViolations();
    for (auto& entry : m_pool) entry.actor->Deactivate();
}

void PoliceController::QueryPlayer() {
    if (m_player) return;
    m_player = FindTrafficPlayer(m_host);
    if (!m_player) return;
    auto* opponents = static_cast<ITrafficObjectCollection*>(m_host->GetObjectsByMask(4));
    if (opponents) {
        const int count = opponents->Count();
        if (count >= 0 && count <= 65536) for (int i=0;i<count;++i) {
            auto* item = static_cast<ITrafficQueryObject*>(opponents->Get(i));
            if (item) if (void* identity = item->QueryInterface(4)) m_opponents.push_back(identity);
        }
        opponents->Release();
    }
    TrafficLog("police player identity=%p opponents=%zu", m_player, m_opponents.size());
}

int PoliceController::GetActiveCount() const {
    int count = 0;
    for (const auto& entry : m_pool) if (entry.actor->IsActive()) ++count;
    return count;
}

std::vector<TrafficObstacle> PoliceController::GetObstacles() const {
    std::vector<TrafficObstacle> result;
    for (const auto& entry : m_pool) if (entry.actor->IsActive()) {
        TrafficObstacle car;
        if (!entry.actor->IsReady()) {
            // The engine still reports its old parked transform until +20 is
            // consumed. Reserve the requested birth point during that interval.
            car.identity=entry.actor->GetHandle(); car.police=true;
            car.position=entry.actor->GetPosition(); car.length=car.width=8;
            result.push_back(car);
        } else if (ReadTrafficObstacle(entry.actor->GetHandle(),car,true)) {
            car.drivingRadius = 0.5f * entry.actor->GetVisibilityRadius();
            result.push_back(car);
        }
    }
    // Racers use the player-shaped wrapper, not ITrafficCar. Only the verified
    // common getters are used; its +18 is a violation callback, not physics.
    for (void* identity : m_opponents) {
        auto* racer=static_cast<ITrafficPlayer*>(identity);
        TrafficMatrix tm; Point3 velocity{}; float bounds[6]{};
        racer->GetTransform(&tm); racer->GetVelocity(&velocity); racer->GetBounds(bounds);
        TrafficObstacle car;
        car.identity=identity;
        const Vector3D center{(bounds[0]+bounds[3])*0.5f,(bounds[1]+bounds[4])*0.5f,(bounds[2]+bounds[5])*0.5f};
        car.position={tm.m[3][0]+tm.m[0][0]*center.x+tm.m[1][0]*center.y+tm.m[2][0]*center.z,
            tm.m[3][1]+tm.m[0][1]*center.x+tm.m[1][1]*center.y+tm.m[2][1]*center.z,
            tm.m[3][2]+tm.m[0][2]*center.x+tm.m[1][2]*center.y+tm.m[2][2]*center.z};
        car.forward=TrafficDrivingGeometry::Forward({-tm.m[2][0],0,-tm.m[2][2]});
        car.velocity={velocity.x,velocity.y,velocity.z};
        if (!Finite(car.position) || !Finite(car.velocity)) continue;
        if (bounds[5]-bounds[2]>0.1f && bounds[5]-bounds[2]<40) car.length=bounds[5]-bounds[2];
        if (bounds[3]-bounds[0]>0.1f && bounds[3]-bounds[0]<20) car.width=bounds[3]-bounds[0];
        result.push_back(car);
    }
    return result;
}

bool PoliceController::IsPolice(void* identity) const {
    for (const auto& entry : m_pool)
        if (identity && identity == entry.actor->GetHandle()) return true;
    return false;
}

void PoliceController::ClearViolations() {
    if (m_player) for (const auto& item : m_violations)
        m_player->OnViolation(item.first, false, 0.0f);
    m_violations.clear();
}

void PoliceController::SetState(State state) {
    if (state == m_state) return;
    if (state == PedestrianPending && (m_state == Pursuit || m_state == Stopping)) {
        m_pursuitTime = m_stateTime = 0;
        TrafficLog("police pursuit extended state=%d", m_state);
        return;
    }
    const State previous = m_state;
    if (state == Idle) {
        ClearViolations();
        m_score = 0;
        m_dispatch.clear();
        m_encounterStarted = false;
    }
    if ((state == Pursuit && previous != Stopping) || state == PedestrianPending) {
        m_pursuitTime = 0;
        m_encounterStarted = false;
    }
    m_state = state;
    m_stateTime = 0;
    TrafficLog("police state %d -> %d active=%d score=%d", previous, state, GetActiveCount(), m_score);
}

int PoliceController::OnGameEvent(int eventId, void* identity) {
    if (eventId != 0 || !identity) return 0;
    QueryPlayer();
    const bool playerEvent = m_player && identity == m_player;
    TrafficLog("police event id=%d identity=%p player=%p accepted=%d state=%d",
        eventId, identity, m_player, playerEvent, m_state);
    if (playerEvent && (m_dispatch.empty() || m_state == Pursuit || m_state == Stopping))
        SetState(PedestrianPending);
    return 0; // Original export always returns zero, including handled events.
}

void PoliceController::OnCollision(void* first, void* second, const Point3* impulse) {
    // EXE already applies authored MinImpulse before invoking this listener.
    // Defer mutation/dispatch to Update, as original root state1 did.
    if (!m_player) return;
    if (first != m_player && second != m_player) return;
    void* other = first == m_player ? second : first;
    if (!impulse || !std::isfinite(impulse->x) || !std::isfinite(impulse->y) || !std::isfinite(impulse->z)) return;
    if (IsPolice(other)) {
        TrafficLog("police player impact player=%p police=%p impulse=(%.2f,%.2f,%.2f)",
            m_player,other,impulse->x,impulse->y,impulse->z);
        return;
    }
    if (m_state != Idle || !m_dispatch.empty() ||
        std::find(m_opponents.begin(),m_opponents.end(),other) != m_opponents.end()) return;
    TrafficLog("police collision player=%p other=%p impulse=(%.2f,%.2f,%.2f)",
        m_player, other, impulse->x, impulse->y, impulse->z);
    SetState(CollisionPending);
}

void PoliceController::RecordViolation(int id, float value) {
    if (!m_player || m_state != Idle) return;
    // Original root ignores ordinary observations for the first half-second
    // after a state transition. A collision / pedestrian callback bypasses it.
    if (id != 5 && m_stateTime < 0.5f) return;
    auto previous = m_violations.find(id);
    if (previous != m_violations.end()) {
        // Intentional fix: stock used one key for collision and pedestrian hit.
        // A prior minor collision must not swallow the later severe event.
        if (id == 5 && value > 0.5f && previous->second.value <= 0.5f) {
            m_player->OnViolation(id, false, 0);
            m_violations.erase(previous);
            TrafficLog("police violation5 upgraded collision -> pedestrian");
        } else {
            previous->second.duration = m_time - previous->second.firstSeen;
            return;
        }
    }
    m_violations.emplace(id, Violation{value,m_time,0});
    m_player->OnViolation(id, true, value);
    if (id >= 1 && id <= 4) m_score += id;
    else if (id == 6) m_score += 5;
    else if (id == 5) m_score += value < 0.5f ? 10 : value > 0.5f ? 20 : 0;
    TrafficLog("police violation id=%d value=%.2f score=%d distinct=%zu",
        id, value, m_score, m_violations.size());
    if ((id == 5 && value > 0.5f) || m_violations.size() >= 4) QueueDispatch();
}

void PoliceController::QueueDispatch() {
    if (!m_dispatch.empty()) return;
    if (m_raceMode != 0 || m_score <= 15) m_dispatch = {3};
    else if (m_score <= 30) m_dispatch = {2};
    else if (m_score <= 45) m_dispatch = {3,1};
    else if (m_score <= 60) m_dispatch = {1,2};
    else m_dispatch = {3,3,1,2};
    m_retryTime = 0;
    TrafficLog("police dispatch requested count=%zu raceMode=%d score=%d", m_dispatch.size(),m_raceMode,m_score);
}

void PoliceController::QueueRetirement() {
    for (auto& entry : m_pool) if (entry.actor->IsActive()) {
        entry.retiring = true;
        entry.actor->SetPursuit(false);
    }
}

bool PoliceController::FindSpawnPoint(Vector3D& position, Vector3D& forward) {
    namespace G=TrafficDrivingGeometry;
    if (!m_roads) return false;
    auto obstacles=GetObstacles();
    obstacles.insert(obstacles.end(),m_ambientObstacles.begin(),m_ambientObstacles.end());
    TrafficMatrix camera;
    m_host->GetPlayerVehicleMatrix(&camera); // observer, not player transform
    const Vector3D center = {camera.m[3][0],camera.m[3][1],camera.m[3][2]};
    Point3 playerPoint = {};
    m_player->GetPosition(&playerPoint);
    const Vector3D player = {playerPoint.x,playerPoint.y,playerPoint.z};
    if (!Finite(center) || !Finite(player)) return false;
    TrafficMatrix playerTm; m_player->GetTransform(&playerTm);
    Point3 velocity{}; m_player->GetVelocity(&velocity);
    const auto playerForward=G::Forward({-playerTm.m[2][0],0,-playerTm.m[2][2]});
    const bool moving=std::hypot(velocity.x,velocity.z)>2;
    const float maximumDistance=std::min(180.0f,m_retirementRadius-15.0f);
    struct Candidate { Vector3D point,forward; const AIBSplineLane* lane; float score; };
    std::vector<Candidate> candidates;
    // Owner bounding-box centres are not road positions. Sample actual RFF
    // lanes, outside junctions, facing along the lane toward the pursuit.
    for (auto* lane : m_roads->GetPopulationLanes(center,m_spawnRadius)) {
        if (!lane || !lane->enabled || lane->junction || lane->lengthMeters<20) continue;
        for (float station=8;station<lane->lengthMeters-8;station+=20) {
            const auto point=lane->GetPointAtDistance(station);
            const float distance=std::hypot(point.x-player.x,point.z-player.z);
            if (distance<45 || distance>maximumDistance) continue;
            const auto direction=G::Forward(lane->GetTangentAtDistance(station));
            const auto toPlayer=G::Forward(G::Difference(player,point));
            const float approach=G::Dot(direction,toPlayer);
            if (approach<0.3f || (moving && G::Dot(direction,playerForward)<0.5f)) continue;
            const float score=std::fabs(distance-85)+80*(1-approach);
            candidates.push_back({point,direction,lane,score});
        }
    }
    std::stable_sort(candidates.begin(),candidates.end(),[](const Candidate& a,const Candidate& b){return a.score<b.score;});
    for (const auto& site : candidates) {
        Point3 candidate = {site.point.x,site.point.y+3.0f,site.point.z};
        if (m_host->IsSphereVisible(&candidate,6.0f)) continue;
        const Point3 down = {0,-1,0};
        Point3 normal = {};
        float distance = 20.0f;
        if (!m_host->TraceRoad(&candidate,&down,&distance,&normal) ||
            !std::isfinite(distance) || distance < 0 || distance > 20) continue;
        const Vector3D grounded{candidate.x,candidate.y-distance,candidate.z};
        if (std::fabs(grounded.y-player.y)>3 || std::fabs(grounded.y-site.point.y)>3) continue;
        bool occupied=false;
        for (const auto& other : obstacles)
            if (!TrafficSpawnClear(grounded,{},6.0f,other,1.0f)) { occupied=true; break; }
        if (occupied) continue;
        // Check the grounded car sphere too; elevated bound seeds can be outside
        // the frustum while the actual road point is visible.
        candidate.y = grounded.y+1;
        if (m_host->IsSphereVisible(&candidate,6.0f)) continue;
        const float normalLength = std::sqrt(normal.x*normal.x+normal.y*normal.y+normal.z*normal.z);
        if (!std::isfinite(normalLength) || normalLength < 0.001f || normal.y/normalLength < 0.75f) continue;
        const auto right=G::Right(site.forward);
        const Point3 ray{site.forward.x,0,site.forward.z};
        bool wall=false;
        for (float lateral : {-1.0f,0.0f,1.0f}) {
            const Point3 origin{grounded.x+right.x*lateral,grounded.y+1,grounded.z+right.z*lateral};
            if (m_host->RaycastWorld(&origin,&ray,15)) { wall=true; break; }
        }
        if (wall) continue;
        position=grounded; forward=site.forward;
        TrafficLog("police lane spawn road=%s lane=%s distance=%.2f pos=(%.2f,%.2f,%.2f)",
            site.lane->roadName.c_str(),site.lane->laneName.c_str(),std::sqrt(DistanceSquared(player,position)),position.x,position.y,position.z);
        return true;
    }
    // Stock falls back to 20m behind the player, even inside the camera. Keep
    // the dispatch pending instead: no visible pop-in and no lost police call.
    return false;
}

bool PoliceController::Spawn(int mode, const Vector3D* explicitPosition) {
    if (!m_player) return false;
    const char* scene = mode == 3 ? "traffic2105_gai" : "traffic2110_gai";
    for (size_t i=0;i<m_pool.size();++i) {
        auto& entry = m_pool[i];
        if (entry.actor->IsActive() || m_config.models[i].scene != scene) continue;
        Vector3D position, forward;
        if (explicitPosition) {
            position = *explicitPosition;
            TrafficMatrix playerTm;
            m_player->GetTransform(&playerTm);
            forward = {-playerTm.m[2][0],0,-playerTm.m[2][2]};
        } else if (!FindSpawnPoint(position,forward)) return false;
        entry.actor->SetTarget(m_player);
        if (!entry.actor->Spawn(position,forward,mode)) return false;
        entry.retiring = false;
        entry.preparationTime = 0;
        entry.mode = mode;
        m_hadActive = true;
        TrafficLog("police spawned scene=%s mode=%d handle=%p pos=(%.2f,%.2f,%.2f)",
            scene,mode,entry.actor->GetHandle(),position.x,position.y,position.z);
        return true;
    }
    return false;
}

void PoliceController::Update(float dt, const Vector3D& playerPosition, float retirementRadius,
    const std::vector<TrafficObstacle>* ambient) {
    if (!std::isfinite(dt) || dt <= 0 || !Finite(playerPosition)) return;
    m_ambientObstacles=ambient ? *ambient : std::vector<TrafficObstacle>{};
    m_retirementRadius = std::isfinite(retirementRadius) && retirementRadius > 0 ? retirementRadius : 300.0f;
    m_time += dt;
    m_queryTime -= dt;
    if (!m_player && m_queryTime <= 0) { QueryPlayer(); m_queryTime = 0.5f; }
    if (!m_player) return;
    Point3 playerVelocity = {};
    m_player->GetVelocity(&playerVelocity);
    const Vector3D velocity = {playerVelocity.x,playerVelocity.y,playerVelocity.z};
    if (!Finite(velocity)) return;
    const float speed = std::sqrt(velocity.x*velocity.x+velocity.z*velocity.z);
    // CollisionControl runs before the root consumes pending hit states.
    // Both native detectors use +0C matrix origin, not +10 centre of mass.
    // The host +20 matrix is a separate observer used for active road owners.
    TrafficMatrix playerTm, observerTm;
    m_player->GetTransform(&playerTm);
    m_host->GetPlayerVehicleMatrix(&observerTm);
    const Vector3D origin = {playerTm.m[3][0],playerTm.m[3][1],playerTm.m[3][2]};
    Vector3D forward = {playerTm.m[2][0],0,playerTm.m[2][2]};
    const float forwardLength = std::hypot(forward.x,forward.z);
    if (std::isfinite(forwardLength) && forwardLength > 0) {
        forward.x /= forwardLength; forward.z /= forwardLength;
    }
    const Vector3D observer = {observerTm.m[3][0],observerTm.m[3][1],observerTm.m[3][2]};
    if (m_roads) for (const auto& event : m_roadViolations.Update(dt,*m_roads,
        origin,forward,velocity,observer,m_spawnRadius)) RecordViolation(event.id,event.value);
    for (const auto& event : m_zoneViolations.Update(dt,playerTm,velocity))
        RecordViolation(event.id,event.value);

    bool ready = false;
    for (const auto& entry : m_pool) if (entry.actor->IsReady() && !entry.retiring) ready = true;
    if (ready && (m_state == Pursuit || m_state == Stopping || m_state == Caught)) m_encounterStarted = true;
    if (m_state != Pursuit || ready) m_stateTime += dt;
    if (m_state != Idle && m_encounterStarted) m_pursuitTime += dt;

    if (m_state == CollisionPending || m_state == PedestrianPending) {
        const float severity = m_state == PedestrianPending ? 1.0f : 0.0f;
        // Original sets raw state0 here; calling SetState(Idle) would incorrectly
        // clear the previous violation ledger before the new event is merged.
        m_state = Idle;
        m_stateTime = 0;
        RecordViolation(5,severity);
    }

    m_retryTime -= dt;
    if (!m_dispatch.empty() && m_retryTime <= 0) {
        if (Spawn(m_dispatch.front())) {
            m_dispatch.erase(m_dispatch.begin());
            if (m_state != Pursuit && m_state != Stopping) SetState(Pursuit);
        }
        m_retryTime = 0.25f;
    }

    // Authored expiry uses duration updated by repeated observations, not a
    // blanket seven-second time-to-live for every one-shot event.
    for (auto it=m_violations.begin();it!=m_violations.end();) {
        if (it->second.duration >= 7.0f) {
            m_player->OnViolation(it->first,false,0);
            it=m_violations.erase(it);
        } else ++it;
    }
    if ((m_state == Pursuit || m_state == Stopping || m_state == Caught) && m_pursuitTime >= 60.0f) {
        TrafficLog("police pursuit timeout elapsed=%.2f",m_pursuitTime);
        QueueRetirement();
        SetState(Idle);
    }

    auto obstacles=GetObstacles();
    if (ambient) obstacles.insert(obstacles.end(),ambient->begin(),ambient->end());
    TrafficMatrix playerMatrix; m_player->GetTransform(&playerMatrix);
    const auto playerForward=TrafficDrivingGeometry::Forward({-playerMatrix.m[2][0],0,-playerMatrix.m[2][2]});
    float nearestSquared = std::numeric_limits<float>::max();
    for (auto& entry : m_pool) {
        if (!entry.actor->IsActive()) continue;
        entry.actor->SetPursuit(!entry.retiring && (m_state == Pursuit || m_state == Stopping));
        entry.actor->Update(dt,origin,velocity,&obstacles,playerForward);
        if (!entry.actor->IsActive()) continue;
        if (!entry.actor->IsReady()) {
            entry.preparationTime += dt;
            if (entry.preparationTime >= 5.0f && !entry.retiring) {
                Point3 actual = {};
                entry.actor->GetHandle()->GetPosition(&actual);
                if (Finite({actual.x,actual.y,actual.z}) &&
                    !m_host->IsSphereVisible(&actual,entry.actor->GetVisibilityRadius())) {
                    TrafficLog("police placement retry handle=%p mode=%d waited=%.2f",
                        entry.actor->GetHandle(),entry.mode,entry.preparationTime);
                    entry.actor->Deactivate();
                    // Keep the native handle for reuse. A failed handshake may
                    // retry outside view, never force physics or hide in view.
                    if (m_state == Pursuit || m_state == Stopping) m_dispatch.push_back(entry.mode);
                    m_retryTime = 0.25f;
                    continue;
                }
            }
        } else entry.preparationTime = 0;
        const auto& position = entry.actor->GetPosition();
        const float distanceSquared = DistanceSquared(position,playerPosition);
        if (entry.actor->IsReady() && !entry.retiring) nearestSquared = std::min(nearestSquared,distanceSquared);
        if (distanceSquared > m_retirementRadius*m_retirementRadius) entry.retiring = true;
        if (entry.retiring) {
            // 10027830 replaces the configured radius with Slot44()/2;
            // 10027450 tests twice that value, i.e. the native wheel span.
            const Point3 point = {position.x,position.y,position.z};
            if (!m_host->IsSphereVisible(&point,entry.actor->GetVisibilityRadius())) {
                TrafficLog("police retired handle=%p distance=%.2f",entry.actor->GetHandle(),std::sqrt(distanceSquared));
                entry.actor->Deactivate();
                entry.retiring = false;
            }
        }
    }
    if (m_state == Pursuit && speed <= 1.5f && nearestSquared < 900.0f) SetState(Stopping);
    else if (m_state == Stopping) {
        if (speed > 1.5f) SetState(Pursuit);
        else if (m_stateTime >= 4.0f) {
            TrafficLog("police caught player=%p",m_player);
            m_player->OnViolation(7,true,0);
            m_player->OnViolation(7,false,0);
            ClearViolations();
            m_dispatch.clear();
            SetState(Caught);
        }
    }
    if (m_hadActive && GetActiveCount() == 0 && m_dispatch.empty()) {
        SetState(Idle);
        m_hadActive = false;
    }
    m_logTime -= dt;
    if (m_logTime <= 0) {
        TrafficLog("police tick state=%d active=%d pending=%zu elapsed=%.2f stop=%.2f speed=%.2f radius=%.2f",
            m_state,GetActiveCount(),m_dispatch.size(),m_pursuitTime,m_stateTime,speed,m_retirementRadius);
        m_logTime = 5;
    }
}

bool PoliceController::ProcessConsoleCommand(int argc, const char* const* argv) {
    if (argc < 1 || !argv || !argv[0]) return false;
    if (std::strcmp(argv[0],"tmode") == 0) {
        if (argc != 2 || !argv[1]) return false;
        if (std::strcmp(argv[1],"0") == 0) {
            QueueRetirement();
            // Also cancel a pending dispatch while state is still Idle.
            ClearViolations(); m_dispatch.clear(); m_score = 0;
            SetState(Idle);
            return true;
        }
        if (std::strcmp(argv[1],"1") == 0) { SetState(Pursuit); return true; }
        return false;
    }
    if (std::strcmp(argv[0],"tpolice") != 0) return false;
    QueryPlayer();
    int mode = 2;
    if (argc >= 2 && argv[1] && *argv[1]) switch (*argv[1]) {
        case 's': mode=3; break; case 'l': mode=4; break;
        case 'r': mode=5; break; case 'b': mode=1; break;
        case 'p': mode=PoliceDriver::Path; break;
    }
    Vector3D position;
    if (argc == 5) {
        if (!Number(argv[2],position.x) || !Number(argv[3],position.y) || !Number(argv[4],position.z)) return false;
        Spawn(mode,&position);
    } else if (argc <= 2) Spawn(mode);
    else return false;
    TrafficLog("police console tpolice mode=%d active=%d",mode,GetActiveCount());
    return true;
}
