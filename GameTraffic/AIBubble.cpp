// Ambient placement follows whole road owners and the first 30% of a lane
// (10012F60). 10011210's offscreen-only rule belongs to police, not this pool.
#include "AIBubble.h"
#include "TrafficLog.h"
#include "TrafficDrivingGeometry.h"
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <limits>

namespace {
float DistanceSquared(const Vector3D& a, const Vector3D& b) {
    const float dx = a.x-b.x, dz = a.z-b.z;
    return dx*dx+dz*dz;
}

bool IsVisible(ITrafficEngineHost* host, const Vector3D& position, float radius) {
    const Point3 center = {position.x, position.y + 1.0f, position.z};
    return host->IsSphereVisible(&center, radius);
}

const TrafficModelConfig* ChooseModel(const std::vector<TrafficModelConfig>& models) {
    float total = 0.0f;
    for (const auto& model : models) total += std::max(0.0f, model.weight);
    if (total <= 0.0f) return nullptr;
    float chosen = total * (float(std::rand()) / (float(RAND_MAX) + 1.0f));
    for (const auto& model : models) {
        chosen -= std::max(0.0f, model.weight);
        if (chosen < 0.0f) return &model;
    }
    return &models.back();
}

// Check the collision-grounded point, not the record's approximate Y. The
// enlarged sphere also keeps long vehicles clear of the edge of the screen.
bool SpawnPoint(ITrafficEngineHost* host, AIBSplineLane* lane, float t,
                Vector3D& position) {
    position = lane->Evaluate3D(t);
    const Point3 origin = {position.x, position.y + 1.0f, position.z};
    const Point3 down = {0.0f, -1.0f, 0.0f};
    Point3 normal = {};
    float distance = 20.0f;
    if (!host->TraceRoad(&origin, &down, &distance, &normal) ||
        !std::isfinite(distance) || distance < 0.0f || distance > 20.0f) return false;
    position.y = origin.y - distance;
    return true;
}

Vector3D ObserverPosition(ITrafficEngineHost* host, const Vector3D& fallback) {
    TrafficMatrix observer;
    // Original bubble 10014363 -> 1001DCB0 uses host +20, not player +18.
    host->GetPlayerVehicleMatrix(&observer);
    const auto* p = observer.m[3];
    return std::isfinite(p[0]) && std::isfinite(p[1]) && std::isfinite(p[2])
        ? Vector3D{p[0],p[1],p[2]} : fallback;
}

AIBSplineLane* PopulationCandidate(const std::vector<AIBSplineLane*>& lanes, float& t) {
    float total = 0.0f;
    for (auto* lane : lanes) total += lane->lengthMeters;
    if (total <= 0.0f) return nullptr;
    float choice = total * (float(std::rand()) / (float(RAND_MAX)+1.0f));
    AIBSplineLane* chosen = lanes.back();
    for (auto* lane : lanes) {
        choice -= lane->lengthMeters;
        if (choice < 0) { chosen = lane; break; }
    }
    const float distance = chosen->lengthMeters * 0.3f *
        (float(std::rand()) / (float(RAND_MAX)+1.0f));
    t = chosen->DistanceToParameter(distance);
    return chosen;
}
}

AIBubble::AIBubble(float radius, float density)
    : m_radius(radius), m_density(density), m_center({0,0,0}) {}
AIBubble::~AIBubble() {}

ACBubble::ACBubble(ITrafficEngineHost* host, CRoadNetwork* roads,
                   const TrafficPopulationConfig& config)
    : AIBubble(config.radius, config.density), m_pHost(host), m_pRoadNetwork(roads),
      m_updateAccumulator(0.0f), m_startupFilled(false),
      m_minActivate(std::clamp(config.minActivate, 0, 128)),
      m_initialState(config.initialState),
      m_random(config.randomSeed >= 0 ? static_cast<unsigned>(config.randomSeed) : std::random_device{}()),
      m_maxVehicles(std::clamp(config.poolSize, 0, 128)),
      m_visibleSpawnDistance(std::max(config.radius, config.lodLow)) {
    if (m_initialState != 0) {
        TrafficLog("unsupported ambient population State=%d; activation disabled", m_initialState);
        return;
    }
    for (const auto& model : config.models) {
        if (!model.isPolice && !model.scene.empty() && std::isfinite(model.weight) && model.weight > 0.0f)
            m_modelPool.push_back(model);
    }
    PreparePool();
}

ACBubble::~ACBubble() { Clear(); }

void ACBubble::Clear() {
    for (auto& entry : m_vehicles) delete entry.object;
    m_vehicles.clear();
    m_startupFilled = false;
    m_updateAccumulator = 0.0f;
}

size_t ACBubble::GetActiveVehicleCount() const {
    size_t count = 0;
    for (const auto& entry : m_vehicles) if (entry.object->IsActive()) ++count;
    return count;
}

size_t ACBubble::GetPreparedVehicleCount() const {
    size_t count = 0;
    for (const auto& entry : m_vehicles) if (entry.prepared) ++count;
    return count;
}

const TrafficModelConfig* ACBubble::ChoosePoolModel() {
    float total = 0.0f;
    for (const auto& model : m_modelPool) total += model.weight;
    if (!(total > 0.0f) || !std::isfinite(total)) return nullptr;
    float selected = std::generate_canonical<float, 24>(m_random) * total;
    for (const auto& model : m_modelPool) {
        selected -= model.weight;
        if (selected < 0.0f) return &model;
    }
    return &m_modelPool.back();
}

void ACBubble::PreparePool() {
    if (!m_pHost || m_modelPool.empty()) return;
    while (m_vehicles.size() < m_maxVehicles) {
        const auto* model = ChoosePoolModel();
        if (!model) break;
        m_vehicles.push_back({new AIAmbientCar(m_pHost, *model), 0.0f, false,
            model->driver.speedVariation});
        m_vehicles.back().object->SetRandomSeed(m_random());
    }
    for (auto& entry : m_vehicles) {
        if (!entry.object->IsActive()) entry.prepared = entry.object->Prepare();
    }
}

bool ACBubble::CanPlace(const AIPhysVehicle& vehicle, AIBSplineLane* lane, float t,
    const Vector3D& position, const TrafficPlayerState& player, bool startup,
    TrafficRange speedVariation) const {
    if (!player.valid || !lane || !std::isfinite(speedVariation.minimum) ||
        !std::isfinite(speedVariation.maximum) || !std::isfinite(lane->speedLimit) ||
        !std::isfinite(player.velocity.x) || !std::isfinite(player.velocity.z)) return false;
    const float length = vehicle.GetLength();
    const float width = vehicle.GetWidth();
    if (!(length > 0.0f && width > 0.0f && player.length > 0.0f && player.width > 0.0f))
        return false;
    const float radius = 0.5f * std::hypot(length, width);
    const float playerRadius = 0.5f * std::hypot(player.length, player.width);
    Vector2D tangent = lane->spline.Tangent(t);
    const float tangentLength = std::hypot(tangent.x, tangent.z);
    if (!(tangentLength > 0.0001f)) return false;
    tangent.x /= tangentLength;
    tangent.z /= tangentLength;
    const float maximumSpeedVariation = std::max(speedVariation.minimum, speedVariation.maximum);
    const float candidateSpeed = std::max(0.0f, lane->speedLimit + maximumSpeedVariation);
    const Vector3D candidateForward{tangent.x, 0.0f, tangent.z};
    const auto candidateCenter = TrafficDrivingGeometry::BoundsPosition(position,
        candidateForward, vehicle.GetBoundsCenter());
    const auto playerCenter = TrafficPlayerFootprintPosition(player);
    const float dx = candidateCenter.x - playerCenter.x;
    const float dz = candidateCenter.z - playerCenter.z;
    const float relativeX = tangent.x * candidateSpeed - player.velocity.x;
    const float relativeZ = tangent.z * candidateSpeed - player.velocity.z;
    const float relativeSquared = relativeX * relativeX + relativeZ * relativeZ;
    const float closestTime = relativeSquared > 0.001f
        ? std::clamp(-(dx * relativeX + dz * relativeZ) / relativeSquared, 0.0f, 2.0f) : 0.0f;
    const float closestX = dx + relativeX * closestTime;
    const float closestZ = dz + relativeZ * closestTime;
    // Inflate the maximum-speed sweep to cover every sampled spawn speed.
    const float speedRange = std::fabs(speedVariation.maximum - speedVariation.minimum);
    const float margin = radius + playerRadius + 12.0f + speedRange * 2.0f;
    const auto playerRight = TrafficDrivingGeometry::Right(player.forward);
    const float latDist = std::fabs(dx * playerRight.x + dz * playerRight.z);
    const float fwdDist = dx * player.forward.x + dz * player.forward.z;
    (void)tangent;

    if (fwdDist < 0.0f && fwdDist > -120.0f && latDist < 3.2f) return false;
    if (dx * dx + dz * dz < margin * margin ||
        closestX * closestX + closestZ * closestZ < margin * margin) return false;
    // A prepared car must not be born inside any existing physical footprint.
    // Conservative circles also cover differently oriented buses on curves.
    for (const auto& entry : m_vehicles) {
        if (!entry.object->IsActive()) continue;
        const float otherRadius = 0.5f * std::hypot(entry.object->GetLength(), entry.object->GetWidth());
        const float clearance = radius + otherRadius + 3.0f;
        if (DistanceSquared(entry.object->GetFootprintPosition(), candidateCenter) < clearance * clearance) return false;
    }
    for (const auto& other : m_externalObstacles)
        if (!TrafficSpawnClear(candidateCenter,{tangent.x*candidateSpeed,0,tangent.z*candidateSpeed},
            radius,other,2.0f,3.0f+speedRange*2.0f)) return false;
    // Only the first valid-player fill can introduce visible nearby objects.
    // Later front population is still prepared beyond the native draw distance.
    if (!startup && DistanceSquared(position, player.position) < m_visibleSpawnDistance * m_visibleSpawnDistance &&
        IsVisible(m_pHost, candidateCenter, radius)) return false;
    return true;
}

void ACBubble::FillPopulation(const TrafficPlayerState& player, bool startup) {
    if (!m_pRoadNetwork || !m_pHost || !player.valid || m_initialState != 0 || !(m_density > 0.0f)) return;
    size_t freeCount = 0;
    for (const auto& entry : m_vehicles)
        if (!entry.object->IsActive() && entry.prepared) ++freeCount;
    if (freeCount < static_cast<size_t>(m_minActivate)) return;
    const auto selected = m_pRoadNetwork->GetPopulationLanes(player.position, m_radius + m_visibleSpawnDistance);
    struct Group {
        std::vector<AIBSplineLane*> lanes;
        float length = 0.0f;
        float occupied = 0.0f;
        bool failed = false;
    };
    std::vector<Group> groups;
    // Group by the actual stable owner, never a possibly duplicated road name.
    for (const auto* owners : {&m_pRoadNetwork->GetRoads(), &m_pRoadNetwork->GetJunctions()}) {
        for (const auto& owner : *owners) {
            Group group;
            for (const auto& lane : owner.lanes) {
                const auto found = std::find(selected.begin(), selected.end(), &lane);
                if (found != selected.end() && lane.enabled && !lane.trafficBlocked && std::isfinite(lane.lengthMeters) && lane.lengthMeters > 0.01f) {
                    group.lanes.push_back(*found);
                    group.length += lane.lengthMeters;
                }
            }
            if (group.lanes.empty()) continue;
            for (const auto& entry : m_vehicles) {
                if (entry.object->IsActive() &&
                    std::find(group.lanes.begin(), group.lanes.end(), entry.object->GetLane()) != group.lanes.end())
                    group.occupied += entry.object->GetLength();
            }
            groups.push_back(std::move(group));
        }
    }
    const float targetDensity = (m_density > 0.012f && m_density < 0.025f) ? 0.055f : m_density;
    size_t budget = freeCount * 5;
    while (budget > 0) {
        Group* group = nullptr;
        for (auto& candidate : groups) {
            if (candidate.failed || candidate.occupied >= candidate.length * targetDensity) continue;
            if (!group || candidate.occupied / candidate.length < group->occupied / group->length) group = &candidate;
        }
        if (!group) break;
        Entry* slot = nullptr;
        for (auto& entry : m_vehicles) {
            if (!entry.object->IsActive() && entry.prepared) { slot = &entry; break; }
        }
        if (!slot) break;
        bool placed = false;
        // Prefer the least occupied lane, and prioritize oncoming traffic for lively roads
        size_t first = m_random() % group->lanes.size();
        float lowestScore = std::numeric_limits<float>::infinity();
        const size_t tieStart = first;
        for (size_t i = 0; i < group->lanes.size(); ++i) {
            const size_t index = (tieStart + i) % group->lanes.size();
            auto* lane = group->lanes[index];
            float occupiedLength = 0.0f;
            for (const auto& entry : m_vehicles) {
                if (entry.object->IsActive() && entry.object->GetLane() == lane)
                    occupiedLength += entry.object->GetLength();
            }
            float score = occupiedLength / lane->lengthMeters;
            Vector2D midTangent = lane->spline.Tangent(0.5f);
            float heading = midTangent.x * player.forward.x + midTangent.z * player.forward.z;
            if (heading < -0.2f) score *= 0.5f; // Prioritize oncoming lanes
            if (score < lowestScore) { lowestScore = score; first = index; }
        }
        for (size_t trial = 0; trial < group->lanes.size() * 5 && budget > 0; ++trial) {
            --budget;
            auto* lane = group->lanes[(first + trial) % group->lanes.size()];
            const float range = startup ? 1.0f : 0.3f;
            const float distance = lane->lengthMeters * range * std::generate_canonical<float, 24>(m_random);
            const float t = lane->DistanceToParameter(distance);
            Vector3D position;
            if (!SpawnPoint(m_pHost, lane, t, position) ||
                !CanPlace(*slot->object, lane, t, position, player, startup, slot->speedVariation)) continue;
            if (!slot->object->SpawnOnLane(lane, t)) continue;
            slot->hiddenSeconds = 0.0f;
            group->occupied += slot->object->GetLength();
            placed = true;
            break;
        }
        if (!placed) group->failed = true;
    }
}

std::vector<TrafficObstacle> ACBubble::GetObstacles() const {
    std::vector<TrafficObstacle> result;
    for (const auto& entry : m_vehicles) if (entry.object->IsActive()) {
        auto* car=entry.object;
        result.push_back({car->GetModelHandle(),car->GetFootprintPosition(),car->GetDirection(),
            car->GetVelocity(),car->GetLength(),car->GetWidth(),false});
    }
    return result;
}

void ACBubble::Update(float dt, const Vector3D& playerPos, const TrafficPlayerState* playerState,
    const std::vector<TrafficObstacle>* external) {
    if (!std::isfinite(dt) || dt <= 0.0f) return;
    m_externalObstacles=external ? *external : std::vector<TrafficObstacle>{};
    const TrafficPlayerState captured = playerState ? *playerState : CaptureTrafficPlayerState(m_pHost, playerPos);
    m_center = captured.valid ? captured.position : playerPos;
    if (!m_startupFilled && captured.valid) {
        PreparePool();
        FillPopulation(captured, true);
        m_startupFilled = GetActiveVehicleCount() > 0 || !(m_density > 0.0f) || m_initialState != 0;
    }
    std::vector<AIPhysVehicle*> activeCars;
    for (const auto& entry : m_vehicles)
        if (entry.object->IsActive()) activeCars.push_back(entry.object);
    // Read all physical cars before perception. A hit car may be sideways or
    // rolling across another lane; its old spline pose is no longer occupancy.
    for (auto* vehicle : activeCars) vehicle->RefreshPhysicalState();
    // Advance the population together. Letting each car integrate an entire
    // long frame before its neighbours sees a mixture of different times.
    float remaining=std::min(dt,0.5f);
    while (remaining>0.000001f) {
        const float step=std::min(remaining,1.0f/60);
        for (auto* vehicle : activeCars) vehicle->Update(step,playerPos,&activeCars,&captured,external);
        remaining-=step;
    }
    for (auto& entry : m_vehicles) {
        auto* vehicle = entry.object;
        if (!vehicle->IsActive()) continue;
        const auto& position = vehicle->GetPosition();
        const float radius = 0.5f * std::hypot(vehicle->GetLength(), vehicle->GetWidth());
        const bool visible = IsVisible(m_pHost, vehicle->GetFootprintPosition(), radius);
        entry.hiddenSeconds = visible ? 0.0f : entry.hiddenSeconds + dt;
        const float distance2 = DistanceSquared(position, m_center);
        const bool outOfRange = distance2 > m_radius * m_radius * 2.56f;
        const bool blocked = vehicle->IsRouteBlocked() && distance2 > 35.0f * 35.0f;
        if ((outOfRange || blocked) && entry.hiddenSeconds >= 1.5f) {
            vehicle->SetActive(false);
            entry.hiddenSeconds = 0.0f;
        }
    }
    m_updateAccumulator += dt;
    while (m_updateAccumulator >= 0.2f) {
        m_updateAccumulator -= 0.2f;
        PreparePool();
        FillPopulation(captured, false);
    }
}

void ACBubble::Render() {}

APBubble::APBubble(ITrafficEngineHost* host, CRoadNetwork* roads,
                   const TrafficPopulationConfig& config)
    : AIBubble(config.radius, config.density), m_pHost(host), m_pRoadNetwork(roads),
      m_modelPool(config.models), m_maxPedestrians(std::clamp(config.poolSize, 0, 128)),
      m_spawnCooldown(0.0f), m_visibleSpawnDistance(std::max(config.radius, config.lodHigh)) {}
APBubble::~APBubble() { Clear(); }
void APBubble::Clear() {
    for (auto& entry : m_pedestrians) delete entry.object;
    m_pedestrians.clear();
}
size_t APBubble::GetActivePedestrianCount() const {
    size_t count = 0;
    for (const auto& entry : m_pedestrians) if (entry.object->IsActive()) ++count;
    return count;
}
void APBubble::Update(float dt, const Vector3D& playerPos) {
    m_center = ObserverPosition(m_pHost, playerPos);
    for (auto& entry : m_pedestrians) {
        auto* pedestrian = entry.object;
        if (!pedestrian->IsActive()) continue;
        pedestrian->Update(dt, playerPos);
        const auto& position = pedestrian->GetPosition();
        const bool visible = IsVisible(m_pHost, position, 2.5f);
        entry.hiddenSeconds = visible ? 0.0f : entry.hiddenSeconds + dt;
        const float distance2 = DistanceSquared(position, playerPos);
        const bool outOfRange = distance2 > m_radius*m_radius*2.56f;
        const bool stopped = pedestrian->IsStopped() && !pedestrian->IsWaitingForSignal() &&
            distance2 > 20.0f*20.0f;
        if ((outOfRange || stopped) && entry.hiddenSeconds >= 1.5f) {
            TrafficLog("recycle ped handle=%p reason=%s hidden=%.2f visible=0",
                pedestrian->GetModelHandle(), outOfRange ? "distance" : "route", entry.hiddenSeconds);
            pedestrian->SetActive(false);
            entry.hiddenSeconds = 0.0f;
        }
    }
    m_spawnCooldown -= dt;
    if (m_density > 0.0f && m_spawnCooldown <= 0.0f &&
        GetActivePedestrianCount() < m_maxPedestrians) {
        SpawnPedestriansAround(playerPos);
        m_spawnCooldown = 0.15f;
    }
}
void APBubble::SpawnPedestriansAround(const Vector3D& playerPos) {
    if (!m_pRoadNetwork || !m_pHost || m_modelPool.empty()) return;
    // Shipped pedestrian scenes use no_render_dist=150. Create them beyond
    // that boundary so approaching pedestrians already exist before drawing.
    const auto lanes = m_pRoadNetwork->GetPopulationLanes(m_center, m_radius + m_visibleSpawnDistance);
    for (int attempt = 0; attempt < 48; ++attempt) {
        float t = 0.0f;
        auto* lane = PopulationCandidate(lanes, t);
        Vector3D position;
        if (!lane || !lane->enabled || !SpawnPoint(m_pHost, lane, t, position)) continue;
        const float distance2 = DistanceSquared(position, playerPos);
        if (distance2 < 25.0f*25.0f) continue;
        if (distance2 < m_visibleSpawnDistance*m_visibleSpawnDistance && IsVisible(m_pHost, position, 2.5f)) continue;
        bool occupied = false;
        for (const auto& entry : m_pedestrians)
            if (entry.object->IsActive() &&
                DistanceSquared(entry.object->GetPosition(), position) < 3.0f*3.0f)
                occupied = true;
        if (occupied) continue;
        Entry* slot = nullptr;
        for (auto& entry : m_pedestrians) if (!entry.object->IsActive()) { slot = &entry; break; }
        if (!slot) {
            if (m_pedestrians.size() >= m_maxPedestrians) return;
            const auto* model = ChooseModel(m_modelPool);
            if (!model) return;
            m_pedestrians.push_back({new AIAmbientPedestrian(m_pHost, model->scene), 0.0f});
            slot = &m_pedestrians.back();
        }
        if (slot->object->SpawnOnLane(lane, t)) {
            slot->hiddenSeconds = 0.0f;
            return;
        }
    }
}
void APBubble::Render() {}
