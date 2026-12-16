#include "VehicleDriver.h"
#include <cstring>
#include <stdexcept>

namespace {
lrc::car::VehicleDriverServices* activeDriverServices = nullptr;
const std::uint32_t nativeDefaultControlValue = 0; //008fb13c, literal bytes in evidence
void storeControlValue(NativeScoreVehicle* vehicle, NativeDriverControlState* state) {
    __asm {
        mov ecx, state
        test ecx, ecx
        jz defaultValue
        fld dword ptr [ecx + 0x114]
        jmp storeValue
    defaultValue:
        fld dword ptr [nativeDefaultControlValue]
    storeValue:
        mov ecx, vehicle
        fstp dword ptr [ecx + 0x990]
    }
}
}

namespace lrc::car {
VehicleDriverServices::~VehicleDriverServices() { Deactivate(); }
void VehicleDriverServices::Activate() {
    if (activeDriverServices && activeDriverServices != this)
        throw std::logic_error("Only one LRC driver controller registry can be active");
    activeDriverServices = this;
}
void VehicleDriverServices::Deactivate() noexcept {
    if (activeDriverServices == this) activeDriverServices = nullptr;
}
VehicleDriverServices& VehicleDriverServices::Required() {
    if (!activeDriverServices) throw std::logic_error("LRC driver services have not been activated");
    return *activeDriverServices;
}
NativeDriverControlGroup* VehicleDriverServices::FindController(NativeScoreVehicleController* controller) {
    //006e0890 matches only the first state's virtual+08 owner in each group.
    if (!controller) return nullptr;
    auto count = registry.groups.count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* group = registry.groups.entries[at];
        if (!group) continue; // keeps the cached count, as the native branch does
        NativeScoreVehicleController* current = nullptr;
        if (group->states.count != 0) {
            auto* first = group->states.entries[0];
            if (first) current = first->methods->controller(first);
        }
        if (current == controller) return registry.groups.entries[at];
        count = registry.groups.count;
    }
    return nullptr;
}
NativeDriverControlState* VehicleDriverServices::FindState(NativeDriverControlGroup* group, const char* name) {
    //006dfdb8 assumes a valid group; its absent controller registry is not
    //converted into a success/default state. Equality is case-insensitive.
    for (std::int32_t at = 0; at < group->states.count; ++at) {
        auto* value = group->states.entries[at];
        const auto& stored = value->name;
        const char* text = stored.characters && stored.count > 0 ? stored.characters : "";
        if (_stricmp(name, text) == 0) return group->states.entries[at];
    }
    return nullptr;
}
void __fastcall UpdateVehicleDriverTransform(NativeScoreVehicle* vehicle) {
    //004a8184 forwards an existing transform, without recomputing a pose.
    auto* driver = vehicle->driver;
    if (!driver || !vehicle->driverTransformOwner) return;
    driver->methods->setTransform(driver, &vehicle->driverTransformOwner->driverTransform);
}
void __fastcall SetVehicleDriver(NativeScoreVehicle* vehicle, NativeGamePlayerActor* driver) {
    //004a8d40: null and unchanged drivers skip setup but still assign+9d8
    //and propagate the existing transform through004a8184.
    if (driver != vehicle->driver && driver) {
        auto* director = driver->methods->animationDirector(driver);
        vehicle->gestureAnimation = director->methods->findNode(director, "gesture"); //009ca870
        vehicle->crashAnimation = director->methods->findNode(director, "crash"); //009ca878
        vehicle->accelerateAnimation = director->methods->findNode(director, "accelerate"); //009ca880
        const auto cabrio = vehicle->cabrio;
        const auto node = director->methods->findNode(director, "cabrio"); //009ca88c
        if (cabrio) director->methods->activate(director, node);
        else director->methods->deactivate(director, node);
        vehicle->driverFlags[0] = 0;
        vehicle->driverFlags[1] = 0;
        vehicle->driverFlags[2] = 0;
        auto* graph = driver->methods->animationGraph(driver);
        vehicle->wheelAngleParameter = lrc::game::FindActorGraphParameter(graph, "wheelang"); //009ca894
        std::memcpy(&vehicle->driverVelocity, &vehicle->velocity, sizeof(NativeScoreVector));
        auto& services = VehicleDriverServices::Required();
        auto* group = services.FindController(&vehicle->controller);
        vehicle->driverControlState = services.FindState(group, "gesture");
        storeControlValue(vehicle, vehicle->driverControlState);
    }
    vehicle->driver = driver;
    UpdateVehicleDriverTransform(vehicle);
}
}

void NativeScorePlayer::setLiveCar(NativeScoreModifierOwner* car) {
    //004f5504 keeps EBX as the selected physical vehicle through callbacks.
    liveCar = car;
    if (this != lrc_score_players::localPlayer) score->setScale(1.0f);
    auto* current = liveCar;
    if (!current || !current->vehicle) return;
    auto* vehicle = current->vehicle;
    auto* actor = actorC0;
    if (actor) lrc::car::SetVehicleDriver(vehicle, actor);
    const std::uint8_t controlled = this == lrc_score_players::localPlayer
        ? (lrc::game::PeekUserOptions()->autoGBox ? 1u : 0u) : 1u;
    vehicle->automaticGearbox = controlled;
}
