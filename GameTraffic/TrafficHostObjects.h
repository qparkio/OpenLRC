#pragma once

#include "ITrafficEngineHost.h"

// EXE 009BC3D4. GetObjectsByMask returns an owned query container, not an
// object to destroy. Release frees this container only; its items are borrowed.
class ITrafficObjectCollection {
protected:
    ~ITrafficObjectCollection() = default;
public:
    virtual int Count() = 0;                 // 00401DB0, +00
    virtual void* Get(int index) = 0;        // 00401DB4, +04, ret4
    virtual void Release() = 0;             // 00401DC4, +08
};

class ITrafficQueryObject {
protected:
    ~ITrafficQueryObject() = default;
public:
    virtual void* QueryInterface(int mask) = 0;
};

// Player/opponent wrapper 009BC410, NOT ITrafficCar (009BC440).
// Original 1001C890 queries mask2 and stores this exact identity for event0.
class ITrafficPlayer {
protected:
    ~ITrafficPlayer() = default;
public:
    virtual void* QueryInterface(int mask) = 0;                          // +00
    virtual void GetBounds(void* out24) = 0;                             // +04
    virtual void GetPhysicsState(void* out152) = 0;                      // +08
    virtual void GetTransform(TrafficMatrix* out48) = 0;                 // +0C
    virtual void GetPosition(Point3* out) = 0;                           // +10
    virtual void GetVelocity(Point3* out) = 0;                           // +14
    virtual void OnViolation(int id, bool active, float value) = 0;      // +18, ret12
};

class ITrafficCollisionListener {
protected:
    ~ITrafficCollisionListener() = default;
public:
    virtual void OnCollision(void* first, void* second, const Point3* impulse) = 0;
};

inline ITrafficPlayer* FindTrafficPlayer(ITrafficEngineHost* host) {
    if (!host) return nullptr;
    auto* collection = static_cast<ITrafficObjectCollection*>(host->GetObjectsByMask(2));
    if (!collection) return nullptr;
    ITrafficPlayer* player = nullptr;
    const int count = collection->Count();
    if (count > 0 && count <= 65536) {
        for (int i = 0; i < count && !player; ++i) {
            auto* object = static_cast<ITrafficQueryObject*>(collection->Get(i));
            if (object) player = static_cast<ITrafficPlayer*>(object->QueryInterface(2));
        }
    }
    collection->Release();
    return player;
}
