// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club - TrafficLib (Gaijin Entertainment)
// Host interface under reconstruction. Only used slots are verified below.
// Binary VTable VMA: 0x009BC4C0 (18 Virtual Methods)
// ============================================================================

#pragma once

#include <cstdint>

// Forward declaration of Dagor DataBlock
class DataBlock;

// Dagor 3D Vector (12 bytes)
struct Point3 {
    float x, y, z;
};

// Dagor Affine 4x3 Transform Matrix (12 floats = 48 bytes)
// row[0] = Right (X), row[1] = Up (Y), row[2] = Forward (Z), row[3] = Position (X, Y, Z)
struct TrafficMatrix {
    float m[4][3];

    TrafficMatrix() {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f;
    }
};
static_assert(sizeof(Point3) == 12 && sizeof(TrafficMatrix) == 48, "Dagor ABI");

// Engine-owned car wrapper at vtable 0x009BC440, distinct from the animated
// model wrapper at 0x009BC3E0. NO virtual destructor. Keep every slot in order.
class ITrafficCar {
protected:
    ~ITrafficCar() = default;
public:
    virtual void* QueryInterface(int type) = 0;                          // +00
    virtual void GetBounds(void* out24) = 0;                             // +04
    virtual void GetPhysicsState(void* out152) = 0;                      // +08
    virtual void GetTransform(TrafficMatrix* out48) = 0;                 // +0C: 00402C30
    virtual void GetPosition(Point3* out) = 0;                           // +10
    virtual void GetVelocity(Point3* out) = 0;                           // +14
    virtual void SetSimulationEnabled(bool enabled) = 0;                 // +18
    virtual bool IsSimulationEnabled() = 0;                             // +1C
    // Queued mode 3; native update consumes this only while visible and with
    // simulation disabled. Do not enable physics until native pose readback.
    virtual void SetKinematicPose(const TrafficMatrix* tm,
        const Point3* velocity, float steering, float param1, float param2) = 0; // +20: 004021B4, ret 0x14
    virtual void DriveSteering(float steering, float throttle, float brake) = 0; // +24: 004022D0, ret 0x0C
    // Native mode 1 steers toward the world point; speed/pursuit remain AI work.
    virtual void DriveToPoint(const Point3* target, float throttle, float brake) = 0; // +28: 00402280, ret 0x0C
    virtual void SetReverse(bool reverse) = 0;                           // +2C: 00402308
    virtual bool IsReverse() = 0;                                      // +30: 0040232C
    virtual void SetHandbrake(bool enabled) = 0;                         // +34: 00402338, ret 4

    // 0040234C (ret 4): Sets transmission gear in native powertrain
    virtual void Slot38(int gear) = 0;                                   // +38: SetTransmissionGear
    void SetTransmissionGear(int gear) { Slot38(gear); }

    // 004024CC: fld [nativeCar+0x55C], ret (no arguments).
    // Original AIPhysVehicle uses this with the downward road trace.
    virtual float GetGroundClearance() = 0;                             // +3C: suspension clearance

    // 004024D8: front wheel longitudinal offset (front axle arm from COM, flag 0x116)
    virtual float Slot40() = 0;                                         // +40: GetFrontAxleOffset
    float GetFrontAxleOffset() { return Slot40(); }

    // 004025DC: rear wheel longitudinal offset (rear axle arm from COM, flag !0x116)
    // Note: Total wheelbase = GetFrontAxleOffset() + GetRearAxleOffset()
    virtual float Slot44() = 0;                                         // +44: GetRearAxleOffset
    float GetRearAxleOffset() { return Slot44(); }
    float GetWheelbase() { return Slot40() + Slot44(); }

    virtual void SetLight(const char* name, bool enabled) = 0;            // +48: 004027B4, ret 8
    virtual bool IsLightOn(const char* name) = 0;                        // +4C: 004029B0, ret 4

    // 004010C4: turn signals / hazard lights mode (0=off, 1=left, 2=right, 3=hazard)
    virtual void Slot50(int mode) = 0;                                   // +50: SetTurnSignal
    void SetTurnSignal(int mode) { Slot50(mode); }

    // 00402B24: float constant 0.0f (vehicle mass scale override)
    virtual float Slot54() = 0;                                         // +54: GetVehicleMassScale
    float GetVehicleMassScale() { return Slot54(); }

    virtual void SetVisible(bool visible) = 0;                           // +58
    virtual bool IsVisible() = 0;                                      // +5C: 0040279C
    virtual void SetObjectType(const char* type) = 0;                    // +60: 00402B2C, ret 4
    virtual void SetMapMarker(bool enabled, std::uint32_t color) = 0;    // +64: 00402B78, ret 8
    virtual void SetSiren(bool enabled) = 0;                             // +68: 00402B8C, ret 4
};

/**
 * Dagor Model Instance (AnimChar2 / DynSceneRes wrapper in lada.exe)
 * VTable: 0x009BC3E0
 */
class IModelInstance {
protected:
    ~IModelInstance() = default;
public:
    virtual void* QueryObjectType(int type) = 0;          // +00: 00401FF4
    virtual void SetAnimationState(int stateId) = 0;     // +04: 00401F24, PDL state
    virtual int FindAnimationState(const char* name) = 0;// +08: 00401F3C, ret 4
    virtual void SetTransform(const TrafficMatrix* tm) = 0; // +0C: 00401DD0, 48 bytes
    virtual void SetVisible(bool visible) = 0;           // +10: 00401F60
    virtual bool IsVisible() = 0;                        // +14: 00401F78
    virtual void* QueryInterface(int type) = 0;          // +18: 00401F88, type 8
    virtual void GetBounds(void* out24) = 0;             // +1C: 00401F98
    virtual void GetPhysicsState(void* out152) = 0;      // +20: 00402004
    virtual void SetPhysicsState(const void* state) = 0; // +24: 0040204C
};

/**
 * ITrafficEngineHost - Dagor Engine 2.0 Host Interface (lada.exe VTable: 0x009BC4C0)
 * IMPORTANT: NO VIRTUAL DESTRUCTOR!
 * VTable begins directly at offset 0 with CreateAnimatedModel.
 * Uses Microsoft 32-bit x86 __thiscall convention.
 */
class ITrafficEngineHost {
protected:
    ~ITrafficEngineHost() = default;

public:
    // [00] +0x00 (0x00402fbc, ret 8): animated model (NOT a traffic car)
    virtual IModelInstance* CreateAnimatedModel(const char* sceneName, const Point3* pos) = 0;

    // [01] +0x04 (0x004032b0, ret 8): Create pedestrian 3D model instance in scene graph
    virtual IModelInstance* CreatePedestrianModel(const char* pedName, const Point3* pos) = 0;

    // [02] +0x08 (0x004035d8, ret 8): native traffic CAR wrapper (0x009BC440).
    // Original AIPhysVehicle ctor calls this at 0x100282F8 with scene and Point3.
    virtual ITrafficCar* CreateTrafficCar(const char* resName, const Point3* pos) = 0;

    // [03] +0x0C (0x00403c94, ret 4): collection by mask, NOT destruction.
    virtual void* GetObjectsByMask(unsigned mask) = 0;

    // [04] +0x10 (004040E4, ret8): {float threshold, collision listener*}.
    // Listener +00 receives (objectA, objectB, const Point3* impulse), ret12.
    virtual void  RegisterCollision(float minImpulse, void* listener) = 0;

    // [05] +0x14 (004041D8, ret4): unregister that exact listener identity.
    virtual void  UnregisterCollision(void* listener) = 0;

    // [06] +0x18 (00404258 -> 0053CB90, ret4): optional player XYZ output;
    // returns HALF the speed-interpolated minimap scale, NOT player speed.
    // Original police retirement radius uses this return value (Moscow 300..400m).
    virtual float GetPlayerPosition(Point3* outPos) = 0;

    // [07] +0x1C (0x004035a4, ret 0): engine traffic state 0/1/2.
    // Legacy reconstructed name; NOT a frustum test. Use +2C for visibility.
    virtual int   CheckFrustumVisibility() = 0;

    // [08] +0x20 (0x00402c88, ret 4): observer 4x3 transform, copied from
    // global 9799FC. Original bubble center uses its translation (1001DCB0).
    // Legacy method name retained; this is not the player's car transform.
    virtual void  GetPlayerVehicleMatrix(void* outTm48Bytes) = 0;

    // [09] +0x24 (0x00402cfc, ret 12): World line-of-sight raycast against scene objects (0x9309E0)
    // 00402CFC -> 00467BC4 -> 006D4374 (reads origin, direction, distance; returns hit bool in AL)
    virtual bool  RaycastWorld(const Point3* origin, const Point3* direction, float maxDistance) = 0;

    // [10] +0x28 (0x00406c20, ret 16): original 1001DCE0 passes a unit
    // direction and IN/OUT distance, not an endpoint or a hit-position buffer.
    // Success is returned in AL. The normal is a 12-byte output.
    virtual bool TraceRoad(const Point3* origin, const Point3* direction,
        float* distance, Point3* normal) = 0;

    // [11] +0x2C (0x00402D10, ret 8): camera-frustum sphere visibility.
    // 00402F52..62 returns bool; original 10011000/10011210 pass center/radius.
    virtual bool IsSphereVisible(const Point3* center, float radius) = 0;

    // [12] +0x30 (0x00402f74, ret 4): Load DataBlock configuration file (.blk)
    virtual void* LoadDataBlock(const char* blkFileName) = 0;

    // [13] +0x34 (0x00402f80, ret 8): Dispatch gameplay event to Dagor EventSys
    virtual void  SendGameEvent(int eventId, void* pData) = 0;

    // [14] +0x38 (0x00402fa8, ret 12): Diagnostic logging
    virtual void  LogMessage(int p1, int p2, int p3) = 0;

    // [15] +0x3C (0x00402f94, ret 12): Debug draw / render line
    virtual void  DrawDebugLine(int p1, int p2, int p3) = 0;

    // [16] +0x40 (0x00404264, ret 4): Notify engine of collision between player and traffic car
    virtual void  OnCarCollisionWithPlayer(void* trafficCarHandle) = 0;

    // [17] +0x44 (0x00404270, ret 0): Returns pointer to traffic settings structure
    virtual void* GetTrafficSettings() = 0;
};
