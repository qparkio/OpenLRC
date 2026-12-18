#include "GameLiftedTraffic.h"
#include "GameState.h"
#include "GameRaceHorn.h"
#include "GameRaceTraffic.h"
#include "game/GameVehiclePhysicalMethods.h"
#include "lifted/Lifted_race.h"
#include "../../../GameTraffic/TrafficHornHostApi.h"
#include <windows.h>
#include <atomic>
#include <cmath>
#include <type_traits>

namespace lrc::game {
namespace {
std::atomic<DWORD> trafficHornThread{};

NativePhysicalVehicleStorage* FindTrafficCar(void* handle) noexcept {
    if (!handle || GetCurrentThreadId() != trafficHornThread.load()) return nullptr;
    const auto* host = traffic::current();
    if (!host) return nullptr;
    const auto& cars = host->cars;
    if (!cars.entries || cars.count <= 0 || cars.count > cars.capacity) return nullptr;

    // Compare with the current host's live wrappers before inspecting the handle.
    for (std::int32_t index = 0; index < cars.count; ++index) {
        const auto* car = cars.entries[index];
        if (car != handle) continue;
        if (car->methods != lrcVt_009bc440 || !car->vehicle) return nullptr;
        // Native and lifted constructors publish distinct tables for the same factory-car layout.
        const auto* methods = car->vehicle->base.methods;
        const auto* liftedMethods = reinterpret_cast<const NativeScoreVehicleMethods*>(lrcVt_009dc400);
        if (methods != &PhysicalFactoryCarMethods() && methods != liftedMethods) return nullptr;
        return car->vehicle;
    }
    return nullptr;
}

bool Finite(const NativeScoreVector& vector) noexcept {
    return std::isfinite(vector.x) && std::isfinite(vector.y) && std::isfinite(vector.z);
}
}

void BindGameTrafficHornThread() noexcept {
    trafficHornThread.store(GetCurrentThreadId());
}

// Export an undecorated Win32 name for the rebuilt traffic DLL. The original
// traffic host vtable and the DLL's seven required exports are unchanged.
#pragma comment(linker, "/EXPORT:LrcSetTrafficHornV1=_LrcSetTrafficHornV1")
extern "C" std::int32_t __cdecl LrcSetTrafficHornV1(void* handle, std::int32_t state) {
    if (state != 0 && state != 1) return 0;
    auto* car = FindTrafficCar(handle);
    if (!car || !car->sounds.horn) return 0;
    if (state == 0) {
        stopRaceHorn(car);
        return 1;
    }

    constexpr std::uint32_t HiddenVehicle = 0x10000u;
    const auto velocity = car->base.velocity;
    NativeScoreVector position{};
    if ((car->base.flags & HiddenVehicle) != 0 || !Finite(velocity) ||
        ModifierVehiclePosition(reinterpret_cast<NativeScoreVehicle*>(car), &position) != &position ||
        !Finite(position)) return 0;

    startRaceHorn(car);
    auto* horn = car->sounds.horn;
    if (!IsVehicleObjectSoundPlaying(horn)) return 0;
    SetVehicleObjectSoundPosition(horn, nullptr, &position);
    SetVehicleObjectSoundVelocity(horn, nullptr, &velocity);
    return 1;
}

static_assert(std::is_same_v<decltype(&LrcSetTrafficHornV1), lrc::traffic::SetHornV1>);

void GameNativeMinimapTraffic::WriteVehicleTransforms(
    ScoreNativeTable<NativeMinimapTrafficRecord>& output) {
    traffic::writeMap(output);
}
void GameNativeAITraffic::QueryBoxes(const NativeScoreVector& position, float radius,
    ScoreNativeTable<NativeAITrafficBox>& output) {
    static_assert(sizeof(NativeAITrafficBox) == 0x54);
    traffic::queryBoxes(position, radius, output);
}
}

// Register ABI used by the remaining native path planners.
void __fastcall queryRaceTraffic(const NativeScoreVector* position,
        ScoreNativeTable<NativeAITrafficBox>* output, float radius) {
    lrc::game::traffic::queryBoxes(*position, radius, *output);
}
