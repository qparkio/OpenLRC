// Native pedestrian presentation and lane walking. Model/animation ABI follows
// original AIAmbientPedestrian 10010740 and wrapper 1000F260 in GameTraffic_old.
#include "Pedestrian.h"
#include "TrafficLog.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace {
bool CanFollow(const AIBSplineLane* lane) {
    return lane && lane->enabled && std::isfinite(lane->lengthMeters) && lane->lengthMeters > 0.001f;
}

AIBSplineLane* ChooseContinuation(const AIBSplineLane& lane) {
    if (lane.nextLanes.empty()) return nullptr;
    const auto count = lane.nextLanes.size();
    const size_t first = static_cast<size_t>(std::rand()) % count;
    for (size_t offset = 0; offset < count; ++offset) {
        auto* candidate = lane.nextLanes[(first + offset) % count];
        if (CanFollow(candidate)) return candidate;
    }
    return nullptr;
}
}

AIAmbientPedestrian::AIAmbientPedestrian(ITrafficEngineHost* host,
    const std::string& characterScene)
    : m_host(host), m_model(nullptr), m_name(characterScene),
      m_position{0, 0, 0}, m_direction{0, 0, 1}, m_speed(1.4f),
      m_distAlongPath(0), m_groundHeight(0), m_diagnosticTimer(0),
      m_pPath(nullptr), m_active(false), m_walking(false),
      m_idleState(-1), m_walkState(-1), m_deathState(-1), m_animationState(-1) {
}

AIAmbientPedestrian::~AIAmbientPedestrian() {
    SetActive(false);
}

void AIAmbientPedestrian::SetActive(bool active) {
    if (!active) {
        if (m_model && m_active) {
            SetWalking(false);
            m_model->SetVisible(false);
        }
        m_active = false;
        m_waitingForSignal = false;
    }
    // Activation must go through SpawnOnLane, which first validates ground,
    // updates the pose, and only then reveals the retained native wrapper.
}

bool AIAmbientPedestrian::FindGround(const Vector3D& point, float heightHint,
    float& height) const {
    const Point3 origin{point.x, heightHint + 1.0f, point.z};
    const Point3 down{0, -1, 0};
    Point3 normal{};
    float distance = 20.0f;
    if (!m_host->TraceRoad(&origin, &down, &distance, &normal) ||
        !std::isfinite(distance) || distance < 0 || distance > 20.0f)
        return false;
    height = origin.y - distance;
    return std::isfinite(height);
}

bool AIAmbientPedestrian::SpawnOnLane(AIBSplineLane* lane, float startT) {
    if (!m_host || !lane || !lane->enabled || !std::isfinite(startT) ||
        !std::isfinite(lane->lengthMeters) || lane->lengthMeters <= 0.001f)
        return false;
    const float t = std::clamp(startT, 0.0f, 1.0f);
    Vector3D position = lane->Evaluate3D(t);
    float groundHeight;
    if (!std::isfinite(position.x) || !std::isfinite(position.y) ||
        !std::isfinite(position.z) || !FindGround(position, position.y, groundHeight))
        return false;

    // Pedestrian foot-origin clearance is zero in the original: 10010415.
    // Only the car path 10008271 overwrites +12C with the car's clearance.
    position.y = groundHeight;
    if (!m_model) {
        const Point3 nativePosition{position.x, position.y, position.z};
        m_model = m_host->CreatePedestrianModel(m_name.c_str(), &nativePosition);
        if (!m_model) {
            TrafficLog("ped create failed scene=%s", m_name.c_str());
            return false;
        }
        m_model->SetVisible(false);
        // These are PDL state names, not the animGraph leaf name "walk".
        m_idleState = m_model->FindAnimationState("idle");
        m_walkState = m_model->FindAnimationState("walk_f");
        m_deathState = m_model->FindAnimationState("death");
        TrafficLog("ped native scene=%s handle=%p idle=%d walk_f=%d death=%d",
            m_name.c_str(), m_model, m_idleState, m_walkState, m_deathState);
    }
    if (m_idleState < 0 || m_walkState < 0) {
        m_model->SetVisible(false);
        m_active = false;
        return false;
    }

    m_pPath = lane;
    m_nextPath = ChooseContinuation(*lane);
    m_waitingForSignal = false;
    m_distAlongPath = lane->ParameterToDistance(t);
    m_position = position;
    m_groundHeight = groundHeight;
    const Vector2D tangent = lane->spline.Tangent(t);
    m_direction = {tangent.x, 0, tangent.z};
    m_diagnosticTimer = 5.0f;
    UpdateNativePose();
    SetWalking(m_distAlongPath < lane->lengthMeters - 0.001f || !lane->nextLanes.empty());
    m_model->SetVisible(true);
    m_active = true;
    TrafficLog("ped spawn scene=%s lane=%s t=%.3f pos=(%.2f,%.2f,%.2f) handle=%p visible=%d",
        m_name.c_str(), lane->laneName.c_str(), t, m_position.x, m_position.y,
        m_position.z, m_model, m_model->IsVisible());
    return true;
}

void AIAmbientPedestrian::SetWalking(bool walking) {
    m_walking = walking;
    const int state = walking ? m_walkState : m_idleState;
    if (m_model && state >= 0 && state != m_animationState) {
        m_model->SetAnimationState(state);
        m_animationState = state;
    }
}

void AIAmbientPedestrian::UpdateNativePose() {
    float dx = m_direction.x, dz = m_direction.z;
    const float length = std::sqrt(dx * dx + dz * dz);
    if (!std::isfinite(length) || length <= 0.0001f) { dx = 0; dz = 1; }
    else { dx /= length; dz /= length; }
    TrafficMatrix tm;
    // 10009280 builds (right,up,forward). 1000F160 negates X and Z before
    // 1000F260 calls animated model +0C, exactly as it does for traffic cars.
    tm.m[0][0] = -dz; tm.m[0][1] = 0; tm.m[0][2] = dx;
    tm.m[2][0] = -dx; tm.m[2][1] = 0; tm.m[2][2] = -dz;
    tm.m[3][0] = m_position.x;
    tm.m[3][1] = m_position.y;
    tm.m[3][2] = m_position.z;
    m_model->SetTransform(&tm);
}

void AIAmbientPedestrian::Update(float dt, const Vector3D&) {
    if (!m_active || !m_model || !m_pPath || !std::isfinite(dt) || dt <= 0)
        return;
    AIBSplineLane* lane = m_pPath;
    AIBSplineLane* next = m_nextPath;
    const auto* previousNext = m_nextPath;
    float previousDistance = m_distAlongPath;
    float distance = previousDistance + m_speed * dt;
    bool atEnd = false;
    const bool wasWaitingForSignal = m_waitingForSignal;
    bool waitingForSignal = wasWaitingForSignal;
    constexpr float SignalApproachDistance = 3.0f;
    for (unsigned transitions = 0;; ++transitions) {
        if (!CanFollow(next)) next = ChooseContinuation(*lane);
        if (next && next->trafficBlocked) {
            const float remaining = lane->lengthMeters - previousDistance;
            // Original 10010660 checks the selected next curve by name within
            // a random 0..3 m approach. A pedestrian already on the closed
            // curve continues across it, and someone waiting keeps that route.
            if (!waitingForSignal && remaining < SignalApproachDistance) {
                const float threshold = SignalApproachDistance * (float(std::rand()) / float(RAND_MAX));
                waitingForSignal = remaining < threshold;
            }
            if (waitingForSignal || distance >= lane->lengthMeters) {
                // A coarse frame may approach the crossing from farther away.
                // Limit its progress to the approach, never enter a closed curve.
                distance = std::max(previousDistance, lane->lengthMeters - SignalApproachDistance);
                waitingForSignal = true;
                break;
            }
        } else {
            waitingForSignal = false;
        }
        if (distance < lane->lengthMeters) break;
        if (!next || transitions >= 32) {
            distance = lane->lengthMeters;
            atEnd = true;
            break;
        }
        distance -= lane->lengthMeters;
        lane = next;
        next = ChooseContinuation(*lane);
        previousDistance = 0;
    }

    const float t = lane->DistanceToParameter(distance);
    Vector3D position = lane->Evaluate3D(t);
    float groundHeight;
    if (!std::isfinite(position.x) || !std::isfinite(position.z) ||
        !FindGround(position, m_groundHeight, groundHeight)) {
        // Keep the last supported pose visible. A missing ray must not turn
        // into an on-screen disappearance or a guessed underground position.
        if (lane == m_pPath) {
            m_nextPath = next;
            m_waitingForSignal = waitingForSignal;
        }
        SetWalking(false);
        return;
    }
    m_pPath = lane;
    m_nextPath = next;
    m_waitingForSignal = waitingForSignal;
    m_distAlongPath = distance;
    m_groundHeight = groundHeight;
    m_position = position;
    m_position.y = groundHeight;
    const Vector2D tangent = lane->spline.Tangent(t);
    m_direction = {tangent.x, 0, tangent.z};
    SetWalking(!atEnd && !waitingForSignal);
    UpdateNativePose();

    if (!wasWaitingForSignal && waitingForSignal)
        TrafficLog("ped signal wait handle=%p lane=%s crossing=%s walking=%d visible=%d", m_model,
            lane->laneName.c_str(), next->laneName.c_str(), m_walking, m_model->IsVisible());
    else if (wasWaitingForSignal && !waitingForSignal && m_walking && previousNext && !previousNext->trafficBlocked)
        TrafficLog("ped signal resume handle=%p lane=%s crossing=%s walking=%d visible=%d", m_model,
            lane->laneName.c_str(), previousNext->laneName.c_str(), m_walking, m_model->IsVisible());

    m_diagnosticTimer -= dt;
    if (m_diagnosticTimer <= 0) {
        TrafficLog("ped pose handle=%p lane=%s pos=(%.2f,%.2f,%.2f) walking=%d state=%d visible=%d signalWait=%d",
            m_model, lane->laneName.c_str(), m_position.x, m_position.y, m_position.z,
            m_walking, m_animationState, m_model->IsVisible(), m_waitingForSignal);
        m_diagnosticTimer = 5.0f;
    }
}
