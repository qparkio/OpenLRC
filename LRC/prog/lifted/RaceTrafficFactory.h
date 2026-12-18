#pragma once
#include "RaceTrafficVehicles.h"
#include "RaceVehicleSetup.h"
#include "integration/GameStartupSettings.h"
#include "integration/GameIniFiles.h"
#include "game/ScoreContactEvents.h"
#include <new>
#include <cstdlib>

namespace {
namespace traffic {
NativeScoreVehicle* makeTrafficVehicle(const char* resource, const NativeScoreVector& location) {
    auto pose = raceWorldTransform.get<NativeScoreTransform, 0xe8>();
    pose.columns[9] = location.x;
    pose.columns[10] = location.y;
    pose.columns[11] = location.z;
    lrc::game::GameIniFiles files(lrc::game::GameFoundationBridge::Required().Files());
    lrc::foundation::IniReader settings;
    settings.LoadFileAndSelect(raceSettingsFile, "graphics", files);
    auto& halfLevels = raceDevices.get<Byte, 0xc0>();
    struct ResetDetail {
        Byte& flag;
        ~ResetDetail() { flag = 0; }
    } reset{halfLevels};
    if (lrc::game::ReadCarDetail(settings) == 0) halfLevels = 1;
    return createRaceVehicle(resource, &pose, 1, 0, 0, 0);
}

void configureTrafficVehicle(NativeScoreVehicle& car) {
    // Traffic does not participate in the driver's damage and contact scores.
    if (car.scoreDamage) {
        car.scoreDamage->methods->destroy(car.scoreDamage, 1);
        car.scoreDamage = nullptr;
    }
    if (car.contacts) {
        car.contacts->destroy();
        lrc_score_host::releaseAnyMemory(car.contacts);
        car.contacts = nullptr;
    }
}

void attachTrafficDriver(NativeScoreVehicle& car) {
    lrc::foundation::DataBlock drivers;
    lrc::game::LoadGameDataBlockFile(drivers, "resources/cars/drivers.blk");
    const auto* traffic = drivers.GetBlockByName("traffic");
    if (!traffic || !traffic->ParamCount()) return;
    lrc::game::GameLuaString driver(traffic->GetStr(std::rand() % traffic->ParamCount()));
    attachVehicleScene(reinterpret_cast<NativePhysicalCarStorage*>(&car), nullptr, &driver.value);
}

TrafficCarView* __fastcall createTrafficCar(Registry* registry, void*, const char* resource,
                                           const NativeScoreVector* location) {
    auto* car = makeTrafficVehicle(resource, *location);
    if (!car) return nullptr;

    // The car is visible to the scene during driver loading. Undo registration
    // and both controller links if any of the later allocations fail.
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    TrafficCarView* handle = nullptr;
    TrafficCarController* controller = nullptr;
    auto& cars = registry->groups[2];
    bool registered = false;
    int slot = -1;
    try {
        configureTrafficVehicle(*car);
        registerActiveTrafficVehicle(car);
        registered = true;
        car->flags250 |= 0x800;
        auto* storage = heap->methods->allocate(heap, sizeof(TrafficCarView));
        if (!storage) throw std::bad_alloc();
        handle = new(storage) TrafficCarView{lrcVt_009bc440, nullptr, car, 0, {}, -1};
        storage = heap->methods->allocate(heap, sizeof(TrafficCarController));
        if (!storage) throw std::bad_alloc();
        controller = new(storage) TrafficCarController{};
        handle->controller = createTrafficController(controller, nullptr, car);
        car->collisionOwner = car->gameOwner = lrc::game::ScoreCarOwner(&controller->player);
        if (auto* model = visual(handle))
            lrc::game::GameGarageVisualServices::Required().ApplyTrafficReflection(*model);
        slot = cars.append(reinterpret_cast<TrafficModelView*>(handle));
        if (slot < 0) throw std::bad_alloc();
        attachTrafficDriver(*car);
    } catch (...) {
        if (slot >= 0) cars.erase(slot);
        if (registered) lrc::game::GamePlayerCarServices::Required().DetachVehicle(car);
        if (handle && handle->controller) {
            car->collisionOwner = car->gameOwner = nullptr;
            lrc::game::DestroyGameCarPlayer(&controller->player, 0);
        }
        if (controller) heap->methods->release(heap, controller);
        if (handle) heap->methods->release(heap, handle);
        car->methods->destroy(car, 1);
        throw;
    }
    return handle;
}
} // namespace traffic
} // namespace
