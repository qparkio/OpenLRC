// ============================================================================
// LRC Engine - Traffic Subsystem Implementation
// Original File: LRC\prog\Traffic\TrafficImpl.cpp
// Virtual Address Range: 0x00401000 - 0x00407000
// ============================================================================

#include "TrafficImpl.h"
#include <cstdio>
#include <cstring>
#include <cmath>

// ----------------------------------------------------------------------------
// Function Pointer Types for GameTraffic.dll Exports
// ----------------------------------------------------------------------------
typedef int   (__cdecl *FnGetTrafficVersion)();
typedef void  (__cdecl *FnInitTraffic)(ITrafficEngineHost* host, int mode, const char* track_cfg);
typedef void  (__cdecl *FnCloseTraffic)();
typedef void  (__cdecl *FnActTraffic)(float dt);
typedef bool  (__cdecl *FnTrafficProcessConsoleCommand)(const char* cmd);
typedef void  (__cdecl *FnRenderTraffic)();
typedef void  (__cdecl *FnTrafficOnGameEvent)(int eventId, void* pData);

// Global DLL handle and resolved function pointers (VA: 0x00930140 - 0x00930158)
static HMODULE                       g_trafficDll                    = nullptr;
static FnGetTrafficVersion           g_fnGetTrafficVersion           = nullptr;
static FnInitTraffic                 g_fnInitTraffic                 = nullptr;
static FnCloseTraffic                g_fnCloseTraffic                = nullptr;
static FnActTraffic                  g_fnActTraffic                  = nullptr;
static FnTrafficProcessConsoleCommand g_fnTrafficProcessConsoleCommand = nullptr;
static FnRenderTraffic               g_fnRenderTraffic               = nullptr;
static FnTrafficOnGameEvent          g_fnTrafficOnGameEvent          = nullptr;

// Singleton Host instance (VA: 0x0093015C)
static TrafficEngineHostImpl*        g_trafficHost                   = nullptr;

// ============================================================================
// TrafficCarImpl Implementation (VA: 0x00402150 - 0x00402C64)
// ============================================================================

TrafficCarImpl::TrafficCarImpl()
    : nativeCar(nullptr)
    , m_simEnabled(true)
    , m_visible(true)
    , m_reverse(false)
    , m_handbrake(false)
    , m_markerEnabled(false)
    , m_markerColor(0xFFFFFFFF)
    , m_siren(false)
    , m_groundClearance(0.35f)
    , m_headlight(false)
    , m_brakelight(false)
{
    m_tm.identity();
    m_vel = Point3(0.0f, 0.0f, 0.0f);
    m_pos = Point3(0.0f, 0.0f, 0.0f);
    m_box = BBox3(Point3(-1.0f, -0.5f, -2.0f), Point3( 1.0f,  1.0f,  2.0f));
}

void* TrafficCarImpl::QueryInterface(int type)
{
    if (type == 1) return this;
    return nullptr;
}

void TrafficCarImpl::GetBounds(void* out24)
{
    if (out24) {
        memcpy(out24, &m_box, sizeof(BBox3));
    }
}

void TrafficCarImpl::GetPhysicsState(void* out152)
{
    if (out152) {
        memset(out152, 0, 152);
        memcpy(out152, &m_tm, sizeof(TMatrix));
        memcpy(reinterpret_cast<char*>(out152) + 48, &m_vel, sizeof(Point3));
    }
}

void TrafficCarImpl::GetTransform(TMatrix* out48)
{
    if (out48) {
        *out48 = m_tm;
    }
}

void TrafficCarImpl::GetPosition(Point3* out)
{
    if (out) {
        *out = m_tm.m[3];
    }
}

void TrafficCarImpl::GetVelocity(Point3* out)
{
    if (out) {
        *out = m_vel;
    }
}

void TrafficCarImpl::SetSimulationEnabled(bool enabled)
{
    m_simEnabled = enabled;
}

bool TrafficCarImpl::IsSimulationEnabled()
{
    return m_simEnabled;
}

void TrafficCarImpl::SetKinematicPose(const TMatrix* tm, const Point3* velocity,
    float steering, float param1, float param2)
{
    (void)steering;
    (void)param1;
    (void)param2;
    if (tm) {
        m_tm = *tm;
        m_pos = m_tm.m[3];
    }
    if (velocity) {
        m_vel = *velocity;
    }
}

void TrafficCarImpl::DriveSteering(float steering, float throttle, float brake)
{
    (void)steering;
    (void)throttle;
    (void)brake;
}

void TrafficCarImpl::DriveToPoint(const Point3* target, float throttle, float brake)
{
    (void)target;
    (void)throttle;
    (void)brake;
}

void TrafficCarImpl::SetReverse(bool reverse)
{
    m_reverse = reverse;
}

bool TrafficCarImpl::IsReverse()
{
    return m_reverse;
}

void TrafficCarImpl::SetHandbrake(bool enabled)
{
    m_handbrake = enabled;
}

void TrafficCarImpl::Slot38(int p1)
{
    (void)p1;
}

float TrafficCarImpl::GetGroundClearance()
{
    return m_groundClearance;
}

float TrafficCarImpl::Slot40()
{
    return 0.35f;
}

float TrafficCarImpl::Slot44()
{
    return 0.0f;
}

void TrafficCarImpl::SetLight(const char* name, bool enabled)
{
    if (!name) return;
    if (_stricmp(name, "headlight") == 0 || _stricmp(name, "headlights") == 0) {
        m_headlight = enabled;
    } else if (_stricmp(name, "brakelight") == 0 || _stricmp(name, "brakelights") == 0) {
        m_brakelight = enabled;
    }
}

bool TrafficCarImpl::IsLightOn(const char* name)
{
    if (!name) return false;
    if (_stricmp(name, "headlight") == 0 || _stricmp(name, "headlights") == 0) {
        return m_headlight;
    } else if (_stricmp(name, "brakelight") == 0 || _stricmp(name, "brakelights") == 0) {
        return m_brakelight;
    }
    return false;
}

void TrafficCarImpl::Slot50(int p1)
{
    (void)p1;
}

float TrafficCarImpl::Slot54()
{
    return 1.0f;
}

void TrafficCarImpl::SetVisible(bool visible)
{
    m_visible = visible;
}

bool TrafficCarImpl::IsVisible()
{
    return m_visible;
}

void TrafficCarImpl::SetObjectType(const char* type)
{
    if (type) {
        m_objectType = type;
    }
}

void TrafficCarImpl::SetMapMarker(bool enabled, uint32_t color)
{
    m_markerEnabled = enabled;
    m_markerColor = color;
}

void TrafficCarImpl::SetSiren(bool enabled)
{
    m_siren = enabled;
}

// ============================================================================
// TrafficModelInstance Implementation (VA: 0x00401DD0 - 0x0040204C)
// ============================================================================

TrafficModelInstance::TrafficModelInstance()
    : nativeModel(nullptr)
    , m_visible(true)
    , m_animState(0)
{
    m_tm.identity();
}

void* TrafficModelInstance::QueryObjectType(int type)
{
    (void)type;
    return nativeModel;
}

void TrafficModelInstance::SetAnimationState(int stateId)
{
    m_animState = stateId;
}

int TrafficModelInstance::FindAnimationState(const char* name)
{
    if (!name) return 0;
    if (_stricmp(name, "idle") == 0) return 0;
    if (_stricmp(name, "walk") == 0) return 1;
    if (_stricmp(name, "run") == 0) return 2;
    return 0;
}

void TrafficModelInstance::SetTransform(const TMatrix* tm)
{
    if (tm) {
        m_tm = *tm;
    }
}

void TrafficModelInstance::SetVisible(bool visible)
{
    m_visible = visible;
}

bool TrafficModelInstance::IsVisible()
{
    return m_visible;
}

void* TrafficModelInstance::QueryInterface(int type)
{
    (void)type;
    return this;
}

void TrafficModelInstance::GetBounds(void* out24)
{
    if (out24) {
        BBox3 box(Point3(-0.5f, 0.0f, -0.5f), Point3(0.5f, 1.8f, 0.5f));
        memcpy(out24, &box, sizeof(BBox3));
    }
}

void TrafficModelInstance::GetPhysicsState(void* out152)
{
    if (out152) {
        memset(out152, 0, 152);
        memcpy(out152, &m_tm, sizeof(TMatrix));
    }
}

void TrafficModelInstance::SetPhysicsState(const void* state)
{
    if (state) {
        memcpy(&m_tm, state, sizeof(TMatrix));
    }
}

// ============================================================================
// TrafficEngineHostImpl Implementation (VA: 0x00402C88 - 0x00404270)
// ============================================================================

TrafficEngineHostImpl::TrafficEngineHostImpl()
    : minimapScale(350.0f)
    , trafficState(0)
{
    playerMatrix.identity();
    playerPosition = Point3(0.0f, 0.0f, 0.0f);
}

IModelInstance* TrafficEngineHostImpl::CreateAnimatedModel(const char* sceneName, const Point3* pos)
{
    (void)sceneName;
    TrafficModelInstance* model = new TrafficModelInstance();
    if (pos) {
        model->m_tm.m[3] = *pos;
    }
    models.push_back(model);
    return model;
}

IModelInstance* TrafficEngineHostImpl::CreatePedestrianModel(const char* pedName, const Point3* pos)
{
    return CreateAnimatedModel(pedName, pos);
}

ITrafficCar* TrafficEngineHostImpl::CreateTrafficCar(const char* resName, const Point3* pos)
{
    TrafficCarImpl* car = new TrafficCarImpl();
    if (resName) {
        car->SetObjectType(resName);
    }
    if (pos) {
        car->m_tm.m[3] = *pos;
        car->m_pos = *pos;
    }
    cars.push_back(car);
    return car;
}

void* TrafficEngineHostImpl::GetObjectsByMask(unsigned mask)
{
    (void)mask;
    return nullptr;
}

void TrafficEngineHostImpl::RegisterCollision(float minImpulse, void* listener)
{
    if (!listener) return;
    TrafficCollisionListenerEntry entry;
    entry.threshold = minImpulse;
    entry.listener = reinterpret_cast<ITrafficCollisionListener*>(listener);
    collisionListeners.push_back(entry);
}

void TrafficEngineHostImpl::UnregisterCollision(void* listener)
{
    for (size_t i = 0; i < collisionListeners.size(); ++i) {
        if (collisionListeners[i].listener == reinterpret_cast<ITrafficCollisionListener*>(listener)) {
            collisionListeners.erase(collisionListeners.begin() + i);
            break;
        }
    }
}

float TrafficEngineHostImpl::GetPlayerPosition(Point3* outPos)
{
    if (outPos) {
        *outPos = playerPosition;
    }
    return minimapScale;
}

int TrafficEngineHostImpl::CheckFrustumVisibility()
{
    return trafficState;
}

void TrafficEngineHostImpl::GetPlayerVehicleMatrix(void* outTm48Bytes)
{
    if (outTm48Bytes) {
        memcpy(outTm48Bytes, &playerMatrix, sizeof(TMatrix));
    }
}

bool TrafficEngineHostImpl::RaycastWorld(const Point3* origin, const Point3* direction, float maxDistance)
{
    (void)origin;
    (void)direction;
    (void)maxDistance;
    return false;
}

bool TrafficEngineHostImpl::TraceRoad(const Point3* origin, const Point3* direction,
                                      float* distance, Point3* normal)
{
    if (!origin || !direction || !distance || !normal) return false;

    // Default ray downward trace to road surface at Y = 0 or terrain height
    if (direction->y < -0.1f) {
        float hitDist = origin->y;
        if (hitDist > 0.0f && hitDist < 50.0f) {
            *distance = hitDist;
            normal->x = 0.0f;
            normal->y = 1.0f;
            normal->z = 0.0f;
            return true;
        }
    }
    return false;
}

bool TrafficEngineHostImpl::IsSphereVisible(const Point3* center, float radius)
{
    (void)center;
    (void)radius;
    return true;
}

void* TrafficEngineHostImpl::LoadDataBlock(const char* blkFileName)
{
    (void)blkFileName;
    return nullptr;
}

void TrafficEngineHostImpl::SendGameEvent(int eventId, void* pData)
{
    (void)eventId;
    (void)pData;
}

void TrafficEngineHostImpl::LogMessage(int p1, int p2, int p3)
{
    (void)p1;
    (void)p2;
    (void)p3;
}

void TrafficEngineHostImpl::DrawDebugLine(int p1, int p2, int p3)
{
    (void)p1;
    (void)p2;
    (void)p3;
}

void TrafficEngineHostImpl::OnCarCollisionWithPlayer(void* trafficCarHandle)
{
    (void)trafficCarHandle;
}

void* TrafficEngineHostImpl::GetTrafficSettings()
{
    return nullptr;
}

// ============================================================================
// Traffic Subsystem API
// ============================================================================

bool traffic_init(const char* track_cfg, int mode)
{
    if (g_trafficDll != nullptr) {
        return true; // Already initialized
    }

    // Determine executable name and target DLL
    char modulePath[MAX_PATH] = { 0 };
    GetModuleFileNameA(NULL, modulePath, MAX_PATH);

    const char* dllName = "GameTraffic.dll";
    size_t len = strlen(modulePath);
    if (len >= 8 && _stricmp(modulePath + len - 8, "-dev.exe") == 0) {
        dllName = "GameTraffic-dev.dll";
        g_trafficDll = LoadLibraryA(dllName);
    }

    if (!g_trafficDll) {
        dllName = "GameTraffic.dll";
        g_trafficDll = LoadLibraryA(dllName);
    }

    if (!g_trafficDll) {
        return false;
    }

    // Check version requirement (required version 8)
    g_fnGetTrafficVersion = (FnGetTrafficVersion)GetProcAddress(g_trafficDll, "get_traffic_version");
    if (!g_fnGetTrafficVersion) {
        FreeLibrary(g_trafficDll);
        g_trafficDll = nullptr;
        return false;
    }

    int version = g_fnGetTrafficVersion();
    if (version != 8) {
        FreeLibrary(g_trafficDll);
        g_trafficDll = nullptr;
        return false;
    }

    // Resolve core interface function pointers
    g_fnInitTraffic                 = (FnInitTraffic)GetProcAddress(g_trafficDll, "init_traffic");
    g_fnCloseTraffic                = (FnCloseTraffic)GetProcAddress(g_trafficDll, "close_traffic");
    g_fnActTraffic                  = (FnActTraffic)GetProcAddress(g_trafficDll, "act_traffic");
    g_fnTrafficProcessConsoleCommand = (FnTrafficProcessConsoleCommand)GetProcAddress(g_trafficDll, "traffic_process_console_command");
    g_fnRenderTraffic               = (FnRenderTraffic)GetProcAddress(g_trafficDll, "render_traffic");
    g_fnTrafficOnGameEvent          = (FnTrafficOnGameEvent)GetProcAddress(g_trafficDll, "traffic_on_game_event");

    if (!g_fnInitTraffic) {
        FreeLibrary(g_trafficDll);
        g_trafficDll = nullptr;
        return false;
    }

    if (!g_trafficHost) {
        g_trafficHost = new TrafficEngineHostImpl();
    }

    // Invoke DLL init_traffic(host, mode, track_cfg)
    g_fnInitTraffic(g_trafficHost, mode, track_cfg ? track_cfg : "");
    return true;
}

void traffic_close()
{
    if (g_trafficDll && g_fnCloseTraffic) {
        g_fnCloseTraffic();
    }

    if (g_trafficHost) {
        for (int i = 0; i < g_trafficHost->cars.size(); ++i) {
            delete g_trafficHost->cars[i];
        }
        g_trafficHost->cars.clear();

        for (int i = 0; i < g_trafficHost->models.size(); ++i) {
            delete g_trafficHost->models[i];
        }
        g_trafficHost->models.clear();
        g_trafficHost->collisionListeners.clear();

        delete g_trafficHost;
        g_trafficHost = nullptr;
    }

    if (g_trafficDll) {
        FreeLibrary(g_trafficDll);
        g_trafficDll = nullptr;
    }

    g_fnGetTrafficVersion           = nullptr;
    g_fnInitTraffic                 = nullptr;
    g_fnCloseTraffic                = nullptr;
    g_fnActTraffic                  = nullptr;
    g_fnTrafficProcessConsoleCommand = nullptr;
    g_fnRenderTraffic               = nullptr;
    g_fnTrafficOnGameEvent          = nullptr;
}

void traffic_act(float dt)
{
    if (g_trafficDll && g_fnActTraffic) {
        g_fnActTraffic(dt);
    }
}

void traffic_render()
{
    if (g_trafficDll && g_fnRenderTraffic) {
        g_fnRenderTraffic();
    }
}

// VA: 0x00405D48
void traffic_get_minimap_markers(Tab<TrafficMinimapMarker>& outMarkers)
{
    outMarkers.clear();
    if (!g_trafficDll || !g_trafficHost) return;

    for (int i = 0; i < g_trafficHost->cars.size(); ++i) {
        TrafficCarImpl* car = g_trafficHost->cars[i];
        if (car && car->IsVisible() && car->m_markerEnabled) {
            TrafficMinimapMarker marker;
            car->GetTransform(&marker.tm);
            marker.color = car->m_markerColor;
            outMarkers.push_back(marker);
        }
    }
}

// VA: 0x00405B30
void traffic_get_nearby_cars(const Point3& center, float radius, Tab<TrafficCarBox>& outCars)
{
    outCars.clear();
    if (!g_trafficDll || !g_trafficHost) return;

    float r2 = radius * radius;
    for (int i = 0; i < g_trafficHost->cars.size(); ++i) {
        TrafficCarImpl* car = g_trafficHost->cars[i];
        if (car && car->IsVisible()) {
            Point3 pos = car->m_tm.m[3];
            float dx = pos.x - center.x;
            float dy = pos.y - center.y;
            float dz = pos.z - center.z;
            if (dx * dx + dy * dy + dz * dz < r2) {
                TrafficCarBox box;
                box.box = car->m_box;
                box.tm = car->m_tm;
                box.vel = car->m_vel;
                outCars.push_back(box);
            }
        }
    }
}

// VA: 0x00405E94
void traffic_dispatch_collision(void* objA, void* objB, const Point3* impulse)
{
    if (!g_trafficHost || !impulse) return;
    if (g_trafficHost->collisionListeners.size() == 0) return;

    float mag = sqrtf(impulse->x * impulse->x + impulse->y * impulse->y + impulse->z * impulse->z);

    for (int i = 0; i < g_trafficHost->collisionListeners.size(); ++i) {
        const auto& entry = g_trafficHost->collisionListeners[i];
        if (entry.listener && mag >= entry.threshold) {
            entry.listener->OnCollision(objA, objB, impulse);
        }
    }
}

// VA: 0x00406C40
bool traffic_process_console_command(const char* cmd)
{
    if (g_trafficDll && g_fnTrafficProcessConsoleCommand && cmd) {
        return g_fnTrafficProcessConsoleCommand(cmd);
    }
    return false;
}

// VA: 0x00405B11 / 0x00406BA1
void traffic_on_game_event(int eventId, void* pData)
{
    if (g_trafficDll && g_fnTrafficOnGameEvent) {
        g_fnTrafficOnGameEvent(eventId, pData);
    }
}

TrafficEngineHostImpl* traffic_get_host()
{
    return g_trafficHost;
}
