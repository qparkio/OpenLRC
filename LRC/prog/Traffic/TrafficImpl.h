// ============================================================================
// LRC Engine - Traffic Subsystem
// Original File: LRC/prog/Traffic/TrafficImpl.h
// Virtual Address Range: 0x00401000 - 0x00407000
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include "dagor_types.h"
#include "dagor_math.h"

// Dagor dynamic array template alias
template <typename T>
using Tab = std::vector<T>;

// ----------------------------------------------------------------------------
// Traffic Minimap Marker (size: 52 bytes / 0x34)
// ----------------------------------------------------------------------------
struct TrafficMinimapMarker {
    TMatrix tm;          // 48 bytes (m[0]=right, m[1]=up, m[2]=fwd, m[3]=pos)
    uint32_t color;      // 4 bytes marker color (ARGB / RGBA)
};
static_assert(sizeof(TrafficMinimapMarker) == 52, "TrafficMinimapMarker ABI size must be 52 bytes");

// ----------------------------------------------------------------------------
// Traffic Proximity & Bounding Box (size: 84 bytes / 0x54)
// ----------------------------------------------------------------------------
struct TrafficCarBox {
    BBox3 box;           // 24 bytes (min 12 bytes + max 12 bytes)
    TMatrix tm;          // 48 bytes transform matrix
    Point3 vel;          // 12 bytes linear velocity
};
static_assert(sizeof(TrafficCarBox) == 84, "TrafficCarBox ABI size must be 84 bytes");

// ----------------------------------------------------------------------------
// Collision Listener Entry
// ----------------------------------------------------------------------------
struct ITrafficCollisionListener {
    virtual void OnCollision(void* objA, void* objB, const Point3* impulse) = 0;
};

struct TrafficCollisionListenerEntry {
    float threshold;
    ITrafficCollisionListener* listener;
};

// ----------------------------------------------------------------------------
// ITrafficCar Interface (Dagor Engine / lada.exe VTable: 0x009BC440)
// 27 Virtual Methods in strict ABI order
// ----------------------------------------------------------------------------
class ITrafficCar {
public:
    virtual void* QueryInterface(int type) = 0;                                         // +00: 0x00402BA0
    virtual void  GetBounds(void* out24) = 0;                                            // +04: 0x00402BB0
    virtual void  GetPhysicsState(void* out152) = 0;                                     // +08: 0x00402BE8
    virtual void  GetTransform(TMatrix* out48) = 0;                                      // +0C: 0x00402C30
    virtual void  GetPosition(Point3* out) = 0;                                          // +10: 0x00402C40
    virtual void  GetVelocity(Point3* out) = 0;                                          // +14: 0x00402C64
    virtual void  SetSimulationEnabled(bool enabled) = 0;                                // +18: 0x00402150
    virtual bool  IsSimulationEnabled() = 0;                                             // +1C: 0x0040219C
    virtual void  SetKinematicPose(const TMatrix* tm,
        const Point3* velocity, float steering, float param1, float param2) = 0;        // +20: 0x004021B4
    virtual void  DriveSteering(float steering, float throttle, float brake) = 0;        // +24: 0x004022D0
    virtual void  DriveToPoint(const Point3* target, float throttle, float brake) = 0;   // +28: 0x00402280
    virtual void  SetReverse(bool reverse) = 0;                                          // +2C: 0x00402308
    virtual bool  IsReverse() = 0;                                                       // +30: 0x0040232C
    virtual void  SetHandbrake(bool enabled) = 0;                                        // +34: 0x00402338
    virtual void  Slot38(int p1) = 0;                                                    // +38: 0x0040234C
    virtual float GetGroundClearance() = 0;                                              // +3C: 0x004024CC
    virtual float Slot40() = 0;                                                          // +40: 0x004024D8
    virtual float Slot44() = 0;                                                          // +44: 0x004025DC
    virtual void  SetLight(const char* name, bool enabled) = 0;                           // +48: 0x004027B4
    virtual bool  IsLightOn(const char* name) = 0;                                       // +4C: 0x004029B0
    virtual void  Slot50(int p1) = 0;                                                    // +50: 0x004010C4
    virtual float Slot54() = 0;                                                          // +54: 0x00402B24
    virtual void  SetVisible(bool visible) = 0;                                          // +58: 0x004026B4
    virtual bool  IsVisible() = 0;                                                       // +5C: 0x0040279C
    virtual void  SetObjectType(const char* type) = 0;                                   // +60: 0x00402B2C
    virtual void  SetMapMarker(bool enabled, uint32_t color) = 0;                        // +64: 0x00402B78
    virtual void  SetSiren(bool enabled) = 0;                                            // +68: 0x00402B8C
};

// ----------------------------------------------------------------------------
// IModelInstance Interface (Dagor Engine / lada.exe VTable: 0x009BC3E0)
// 10 Virtual Methods in strict ABI order
// ----------------------------------------------------------------------------
class IModelInstance {
public:
    virtual void* QueryObjectType(int type) = 0;                                         // +00: 0x00401FF4
    virtual void  SetAnimationState(int stateId) = 0;                                    // +04: 0x00401F24
    virtual int   FindAnimationState(const char* name) = 0;                              // +08: 0x00401F3C
    virtual void  SetTransform(const TMatrix* tm) = 0;                                   // +0C: 0x00401DD0
    virtual void  SetVisible(bool visible) = 0;                                          // +10: 0x00401F60
    virtual bool  IsVisible() = 0;                                                       // +14: 0x00401F78
    virtual void* QueryInterface(int type) = 0;                                          // +18: 0x00401F88
    virtual void  GetBounds(void* out24) = 0;                                            // +1C: 0x00401F98
    virtual void  GetPhysicsState(void* out152) = 0;                                     // +20: 0x00402004
    virtual void  SetPhysicsState(const void* state) = 0;                                // +24: 0x0040204C
};

// ----------------------------------------------------------------------------
// ITrafficEngineHost Interface (Dagor Engine / lada.exe VTable: 0x009BC4C0)
// 18 Virtual Methods in strict ABI order
// ----------------------------------------------------------------------------
class ITrafficEngineHost {
public:
    virtual IModelInstance* CreateAnimatedModel(const char* sceneName, const Point3* pos) = 0; // +00: 0x00402FBC
    virtual IModelInstance* CreatePedestrianModel(const char* pedName, const Point3* pos) = 0; // +04: 0x004032B0
    virtual ITrafficCar*    CreateTrafficCar(const char* resName, const Point3* pos) = 0;     // +08: 0x004035D8
    virtual void*           GetObjectsByMask(unsigned mask) = 0;                              // +0C: 0x00403C94
    virtual void            RegisterCollision(float minImpulse, void* listener) = 0;          // +10: 0x004040E4
    virtual void            UnregisterCollision(void* listener) = 0;                          // +14: 0x004041D8
    virtual float           GetPlayerPosition(Point3* outPos) = 0;                            // +18: 0x00404258
    virtual int             CheckFrustumVisibility() = 0;                                     // +1C: 0x004035A4
    virtual void            GetPlayerVehicleMatrix(void* outTm48Bytes) = 0;                   // +20: 0x00402C88
    virtual bool            RaycastWorld(const Point3* origin, const Point3* direction, float maxDistance) = 0; // +24: 0x00402CFC
    virtual bool            TraceRoad(const Point3* origin, const Point3* direction,
                                      float* distance, Point3* normal) = 0;                   // +28: 0x00406C20
    virtual bool            IsSphereVisible(const Point3* center, float radius) = 0;          // +2C: 0x00402D10
    virtual void*           LoadDataBlock(const char* blkFileName) = 0;                       // +30: 0x00402F74
    virtual void            SendGameEvent(int eventId, void* pData) = 0;                      // +34: 0x00402F80
    virtual void            LogMessage(int p1, int p2, int p3) = 0;                           // +38: 0x00402FA8
    virtual void            DrawDebugLine(int p1, int p2, int p3) = 0;                        // +3C: 0x00402F94
    virtual void            OnCarCollisionWithPlayer(void* trafficCarHandle) = 0;             // +40: 0x00404264
    virtual void*           GetTrafficSettings() = 0;                                         // +44: 0x00404270
};

// ----------------------------------------------------------------------------
// Concrete Implementations of Engine-Traffic Host Objects
// ----------------------------------------------------------------------------
class TrafficCarImpl : public ITrafficCar {
public:
    void*       nativeCar;
    TMatrix     m_tm;
    Point3      m_vel;
    Point3      m_pos;
    BBox3       m_box;
    bool        m_simEnabled;
    bool        m_visible;
    bool        m_reverse;
    bool        m_handbrake;
    bool        m_markerEnabled;
    uint32_t    m_markerColor;
    bool        m_siren;
    std::string m_objectType;
    float       m_groundClearance;
    bool        m_headlight;
    bool        m_brakelight;

    TrafficCarImpl();
    virtual ~TrafficCarImpl() = default;

    virtual void* QueryInterface(int type) override;
    virtual void  GetBounds(void* out24) override;
    virtual void  GetPhysicsState(void* out152) override;
    virtual void  GetTransform(TMatrix* out48) override;
    virtual void  GetPosition(Point3* out) override;
    virtual void  GetVelocity(Point3* out) override;
    virtual void  SetSimulationEnabled(bool enabled) override;
    virtual bool  IsSimulationEnabled() override;
    virtual void  SetKinematicPose(const TMatrix* tm,
        const Point3* velocity, float steering, float param1, float param2) override;
    virtual void  DriveSteering(float steering, float throttle, float brake) override;
    virtual void  DriveToPoint(const Point3* target, float throttle, float brake) override;
    virtual void  SetReverse(bool reverse) override;
    virtual bool  IsReverse() override;
    virtual void  SetHandbrake(bool enabled) override;
    virtual void  Slot38(int p1) override;
    virtual float GetGroundClearance() override;
    virtual float Slot40() override;
    virtual float Slot44() override;
    virtual void  SetLight(const char* name, bool enabled) override;
    virtual bool  IsLightOn(const char* name) override;
    virtual void  Slot50(int p1) override;
    virtual float Slot54() override;
    virtual void  SetVisible(bool visible) override;
    virtual bool  IsVisible() override;
    virtual void  SetObjectType(const char* type) override;
    virtual void  SetMapMarker(bool enabled, uint32_t color) override;
    virtual void  SetSiren(bool enabled) override;
};

class TrafficModelInstance : public IModelInstance {
public:
    void*   nativeModel;
    TMatrix m_tm;
    bool    m_visible;
    int     m_animState;

    TrafficModelInstance();
    virtual ~TrafficModelInstance() = default;

    virtual void* QueryObjectType(int type) override;
    virtual void  SetAnimationState(int stateId) override;
    virtual int   FindAnimationState(const char* name) override;
    virtual void  SetTransform(const TMatrix* tm) override;
    virtual void  SetVisible(bool visible) override;
    virtual bool  IsVisible() override;
    virtual void* QueryInterface(int type) override;
    virtual void  GetBounds(void* out24) override;
    virtual void  GetPhysicsState(void* out152) override;
    virtual void  SetPhysicsState(const void* state) override;
};

class TrafficEngineHostImpl : public ITrafficEngineHost {
public:
    Tab<TrafficCarImpl*>          cars;
    Tab<TrafficModelInstance*>    models;
    Tab<TrafficCollisionListenerEntry> collisionListeners;
    TMatrix                       playerMatrix;
    Point3                        playerPosition;
    float                         minimapScale;
    int                           trafficState;

    TrafficEngineHostImpl();
    virtual ~TrafficEngineHostImpl() = default;

    virtual IModelInstance* CreateAnimatedModel(const char* sceneName, const Point3* pos) override;
    virtual IModelInstance* CreatePedestrianModel(const char* pedName, const Point3* pos) override;
    virtual ITrafficCar*    CreateTrafficCar(const char* resName, const Point3* pos) override;
    virtual void*           GetObjectsByMask(unsigned mask) override;
    virtual void            RegisterCollision(float minImpulse, void* listener) override;
    virtual void            UnregisterCollision(void* listener) override;
    virtual float           GetPlayerPosition(Point3* outPos) override;
    virtual int             CheckFrustumVisibility() override;
    virtual void            GetPlayerVehicleMatrix(void* outTm48Bytes) override;
    virtual bool            RaycastWorld(const Point3* origin, const Point3* direction, float maxDistance) override;
    virtual bool            TraceRoad(const Point3* origin, const Point3* direction,
                                      float* distance, Point3* normal) override;
    virtual bool            IsSphereVisible(const Point3* center, float radius) override;
    virtual void*           LoadDataBlock(const char* blkFileName) override;
    virtual void            SendGameEvent(int eventId, void* pData) override;
    virtual void            LogMessage(int p1, int p2, int p3) override;
    virtual void            DrawDebugLine(int p1, int p2, int p3) override;
    virtual void            OnCarCollisionWithPlayer(void* trafficCarHandle) override;
    virtual void*           GetTrafficSettings() override;
};

// ----------------------------------------------------------------------------
// Traffic Subsystem API (Called by LRC Game Engine)
// ----------------------------------------------------------------------------
bool traffic_init(const char* track_cfg = nullptr, int mode = -1);
void traffic_close();
void traffic_act(float dt);
void traffic_render();
void traffic_get_minimap_markers(Tab<TrafficMinimapMarker>& outMarkers);
void traffic_get_nearby_cars(const Point3& center, float radius, Tab<TrafficCarBox>& outCars);
void traffic_dispatch_collision(void* objA, void* objB, const Point3* impulse);
bool traffic_process_console_command(const char* cmd);
void traffic_on_game_event(int eventId, void* pData);
TrafficEngineHostImpl* traffic_get_host();
