#include "PoliceVehicle.h"
#include "TrafficLog.h"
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

PoliceVehicle::PoliceVehicle(ITrafficEngineHost* host, const TrafficPoliceModelConfig& model, const TrafficWallMap* walls)
    : m_host(host), m_model(model), m_walls(walls) {}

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
    m_driver.Reset(mode);
    m_driveTime = 0;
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
    constexpr float step = 0.05f; // fixed AIOpponentCar tick (100281a0 / 10029260)
    m_driveTime += elapsed;
    while (m_driveTime + 1e-6f >= step) {
        m_driveTime = (std::max)(m_driveTime - step, 0.0f);
        Drive(step, nativeMatrix, nativeVelocity, playerPosition, playerVelocity, playerForward, obstacles);
    }
}

void PoliceVehicle::Drive(float dt, const TrafficMatrix& matrix, const Point3& velocity,
                          Vector3D playerPosition, Vector3D playerVelocity, Vector3D playerForward,
                          const std::vector<TrafficObstacle>* obstacles) {
    Vector3D heading{matrix.m[2][0], 0, matrix.m[2][2]};
    if (!Normalize(heading) || matrix.m[1][1] < 0.6f) { BrakeAndHold(); return; }
    playerForward.y = 0;
    if (!Finite(playerForward) || !Normalize(playerForward)) {
        playerForward = {playerVelocity.x, 0, playerVelocity.z};
        if (!Normalize(playerForward)) playerForward = heading;
    }
    const PoliceFrame frame{
        {matrix.m[3][0], matrix.m[3][2]}, {heading.x, heading.z}, {velocity.x, velocity.z},
        {playerPosition.x, playerPosition.z}, {playerForward.x, playerForward.z},
        {playerVelocity.x, playerVelocity.z}, 0.5f * m_visibilityRadius, matrix.m[3][1],
        m_car, m_target, obstacles, m_walls
    };
    const int before = m_driver.CurrentMode();
    const auto command = m_driver.Step(m_model, frame, m_pursuit, dt);
    const Point3 point{command.target.x, matrix.m[3][1], command.target.z};
    m_car->SetHandbrake(command.handbrake);
    m_car->SetLight("stopsignal", command.handbrake);
    m_car->DriveToPoint(&point, command.throttle, command.brake);
    m_logTime += dt;
    if (m_logTime >= 2.0f || before != m_driver.CurrentMode()) {
        m_logTime = 0;
        TrafficLog("police drive handle=%p mode=%d state=%d pos=(%.2f,%.2f,%.2f) speed=%.2f "
                   "target=(%.2f,%.2f) gas=%.3f brake=%.3f hold=%d",
            m_car, m_mode, m_driver.CurrentMode(), m_position.x, m_position.y, m_position.z,
            PlanarSpeed(velocity), point.x, point.z, command.throttle, command.brake, command.handbrake);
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
