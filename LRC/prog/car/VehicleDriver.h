#pragma once

#include "game/GamePlayerActors.h"

struct NativeDriverTransformOwner {
    NativeScoreTransform localTransform;
    NativeScoreTransform driverTransform; // +30, 004a8184
};
struct NativeDriverControlState;
struct NativeDriverControlStateMethods {
    std::uintptr_t unknown00[2];
    NativeScoreVehicleController* (__thiscall* controller)(NativeDriverControlState*); // +08
    std::uintptr_t unknown0c;
    void (__thiscall* start)(NativeDriverControlState*); // +10
    std::uintptr_t unknown14;
    void (__thiscall* advance)(NativeDriverControlState*, float); // +18
};
struct NativeDriverControlState {
    const NativeDriverControlStateMethods* methods;
    std::uint8_t unknown04[0x14];
    NativeScoreString name; // +18, 006dfdb8 tests+1c/+20
    std::uint8_t unknown28[0xec];
    float value; // +114, 004b5880 returns live ST0
};
struct NativeDriverControlGroup {
    ScoreNativeTable<NativeDriverControlState*> states; // +00
};
struct NativeDriverControlRegistry {
    std::uint8_t unknown00[0x28];
    ScoreNativeTable<NativeDriverControlGroup*> groups; // +28, actual00931420
};

namespace lrc::car {
class VehicleDriverServices {
public:
    explicit VehicleDriverServices(NativeDriverControlRegistry& registry) noexcept : registry(registry) {}
    ~VehicleDriverServices();
    void Activate();
    void Deactivate() noexcept;
    static VehicleDriverServices& Required();
    NativeDriverControlGroup* FindController(NativeScoreVehicleController*); // 006e0890
    NativeDriverControlState* FindState(NativeDriverControlGroup*, const char*); // 006dfdb8
    NativeDriverControlRegistry& registry;
};

void __fastcall SetVehicleDriver(NativeScoreVehicle*, NativeGamePlayerActor*); // 004a8d40, thiscall adapter
void __fastcall UpdateVehicleDriverTransform(NativeScoreVehicle*); // 004a8184
}

static_assert(offsetof(NativeDriverTransformOwner, driverTransform) == 0x30);
static_assert(offsetof(NativeDriverControlStateMethods, controller) == 0x08);
static_assert(offsetof(NativeDriverControlState, name) == 0x18);
static_assert(offsetof(NativeDriverControlState, value) == 0x114);
static_assert(offsetof(NativeDriverControlRegistry, groups) == 0x28);
