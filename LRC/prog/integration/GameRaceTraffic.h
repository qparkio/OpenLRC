#pragma once
#include "GameState.h"
#include "GameLiftedTraffic.h"
#include "game/GameVehiclePhysicalStorage.h"
#include "game/ScoreReplayServices.h"
#include "lifted/Lifted_race.h"
#include "game/GameGarageVisualServices.h"
#include "game/GamePlayerCar.h"
#include <cstring>
#include <initializer_list>

namespace lrc::game::traffic {
struct PlayerVehicle {
    void** methods;
    NativeScoreVehicle* vehicle;
    int type;
    float timers[8];
    int handles[8];
    std::uint8_t flags;
};
struct Driver {
    void** methods;
    void* actor;
};
struct Car {
    void** methods;
    std::uint32_t field04;
    NativePhysicalVehicleStorage* vehicle;
    std::uint8_t onMap, padding[3];
    std::uint32_t color;

    NativeScoreVehicle* scoreVehicle() const { return reinterpret_cast<NativeScoreVehicle*>(vehicle); }
    bool active() {
        using Active = std::uint8_t (__thiscall*)(Car*);
        return vehicle && reinterpret_cast<Active>(methods[0x5c/4])(this);
    }
};
struct Host {
    void** methods;
    ScoreNativeTable<Driver*> drivers;
    ScoreNativeTable<void*> objects;
    ScoreNativeTable<Car*> cars;
    ScoreNativeTable<void*> extra;
    ScoreNativeTable<void*> scratch[2];
};
static_assert(offsetof(Car, vehicle) == 8 && offsetof(Car, color) == 0x10);
static_assert(offsetof(Host, cars) == 0x24 && sizeof(Host) == 0x64);
inline Host*& current() { return raceProcess.get<Host*, 0x1c>(); }

template<class Callback> void forEachActive(Callback emit) {
    if (!raceProcess.get<void*>()) return;
    auto* host = current();
    if (!host) return;
    for (int i = 0; i < host->cars.count; ++i) {
        auto* car = host->cars.entries[i];
        if (car && car->active()) emit(*car, *car->scoreVehicle());
    }
}
inline void writeMap(std::vector<NativeMinimapTrafficRecord>& out) {
    out.clear();
    forEachActive([&](Car& handle, NativeScoreVehicle& car) {
        if (!handle.onMap) return;
        auto& marker = out.emplace_back();
        marker.color = handle.color;
        car.methods->writeTransform(&car, &marker.transform);
    });
}
inline void queryBoxes(const NativeScoreVector& position, float radius, ScoreNativeTable<NativeAITrafficBox>& out) {
    out.count = 0;
    forEachActive([&](Car&, NativeScoreVehicle& car) {
        const double x = double(car.position.x) - position.x;
        const double y = double(car.position.y) - position.y;
        const double z = double(car.position.z) - position.z;
        if (!(x*x + y*y + z*z < double(radius) * radius)) return;
        const auto* segment = VehicleSelectedSegment(&car);
        if (!segment) return;
        const int index = out.appendUninitialized(1);
        auto& box = out.entries[index];
        box.minimum = segment->minimum;
        box.maximum = segment->maximum;
        box.velocity = car.velocity;
        car.methods->writeTransform(&car, &box.transform);
    });
}
template<class T> T field(const void* p, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const unsigned char*>(p) + offset, sizeof(value));
    return value;
}
inline void prepareModel(void* owner) {
    if (owner) {
        if (auto* model = field<NativeGaragePaintableTexture*>(owner, 0x2c))
            ResetGaragePaintableTexture(model);
    }
}
inline void prepareActors() {
    auto* host = current();
    if (!host) return;
    for (int i = 0; i < host->cars.count; ++i) {
        auto* car = host->cars.entries[i];
        if (!car || !car->vehicle) continue;
        if (auto* owner = field<void*>(car->vehicle, 0x230)) prepareModel(field<void*>(owner, 0xc));
        if (car->vehicle) prepareModel(field<void*>(car->vehicle, 0x654));
    }
}
inline void removeListener(void* listener) {
    auto& list = raceWorldTransform.get<ScoreNativeTable<void*>, 0x1284>();
    for (int i = 0; i < list.count; ++i) {
        if (list.entries[i] != listener) continue;
        const int tail = list.count - i - 1;
        if (tail) std::memmove(list.entries + i, list.entries + i + 1, tail * sizeof(void*));
        --list.count;
        return;
    }
}

inline void destroyHost(Host& host) {
    host.methods = lrcVt_009bc4c0;
    for (int i = 0; i < host.drivers.count; ++i) {
        if (auto* driver = host.drivers.entries[i]) {
            driver->methods = lrcVt_009bc3e0;
            if (driver->actor) {
                auto** methods = field<void**>(driver->actor, 0);
                reinterpret_cast<void (__thiscall*)(void*)>(methods[6])(driver->actor);
            }
            lrc_score_host::releaseAnyMemory(driver);
        }
    }
    for (auto* group : {&host.objects, &host.extra})
        for (int i = 0; i < group->count; ++i) lrc_score_host::releaseAnyMemory(group->entries[i]);
    for (int i = 0; i < host.cars.count; ++i) {
        if (auto* handle = host.cars.entries[i]) {
            handle->methods = lrcVt_009bc440;
            GamePlayerCarServices::Required().DetachVehicle(handle->scoreVehicle());
            if (auto* vehicle = handle->scoreVehicle()) vehicle->methods->destroy(vehicle, 1);
            lrc_score_host::releaseAnyMemory(handle);
        }
    }
    host.scratch[1].release();
    host.scratch[0].release();
    host.extra.release();
    host.cars.release();
    host.objects.release();
    host.drivers.release();
    lrc_score_host::releaseAnyMemory(&host);
}
inline void clearActors() {
    if (!raceProcess.get<void*>()) return;
    if (auto stop = raceProcess.get<void (__cdecl*)(), 8>()) stop();
    removeListener(raceProcess.bytes + 0x20);
    if (current()) {
        destroyHost(*current());
        current() = nullptr;
    }
}
} // namespace lrc::game::traffic
