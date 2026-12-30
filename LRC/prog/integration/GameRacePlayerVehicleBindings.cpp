#include "GameRacePlayerVehicleBindings.h"

#include "game/GameVehicleFactory.h"
#include <algorithm>
#include <cstring>

namespace lrc::game {
namespace {

using NativeTimingOperation = void (__thiscall*)(NativeHudSceneTiming*);

} //namespace

void __fastcall InstantiateGarageRaceResource(NativeGarageCarResource* resource,
    void*, std::int32_t placementIndex, std::uint8_t enabled) { //004fba80
    resource->vehicle = GameVehicleFactory::Required().InstantiateModel(
        *resource->model, placementIndex, enabled != 0);
}

NativeScoreVehicle* __fastcall AcquireGarageRaceVehicle(NativeScoreCar* car,
    void*, std::int32_t placementIndex, std::uint8_t enabled) { //004fba34
    if (placementIndex < 0) {
        InstantiateGarageRaceResource(&car->equipment->resource, nullptr,
            placementIndex, enabled);
        return car->equipment->resource.vehicle;
    }
    InstantiateGarageRaceResource(&car->resource, nullptr, placementIndex, enabled);
    return car->resource.vehicle;
}

NativeLocalGameCarPlayer* __fastcall CreateLocalRaceCarPlayer(
    NativeScoreVehicle* vehicle, NativeScorePlayer* player) { //0046808c
    //The existing factory captures SCORE, allocates0xf4 and executes00467e84.
    return CreateLocalCarPlayer(vehicle, player);
}

NativeGameCarPlayer* __fastcall CreateRegisteredRaceCarPlayer(
    NativeScoreVehicle* vehicle, NativeScorePlayer* player,
    const NativeScoreString* className, const char* definition) { //0046ea64
    auto& classes = GameCarPlayerClassServices::Required().state.classes;
    for (std::int32_t i = 0; i < classes.count; ++i) {
        auto* factory = classes.entries[i];
        const char* name = factory->methods->name(factory);
        const char* requested = className->characters && className->count > 0
            ? className->characters : ""; //original009bc520
        if (std::strcmp(name, requested) == 0) {
            //The genuine class slot receives the definition pointer in its
            //third stack word, forwarded unchanged by0046ead0.
            return factory->methods->create(factory, vehicle, player,
                definition);
        }
    }
    return nullptr;
}

void __fastcall SelectRaceSceneTiming(NativeHudSceneTiming* next) { //006d127c
    auto& current = GameHudServices::Required().state.timing; //sole009a1a40
    if (current) {
        const auto deactivate = reinterpret_cast<NativeTimingOperation>(
            current->methods->unknown00[3]); //native+0c
        deactivate(current);
    }
    current = next;
    if (next) {
        const auto activate = reinterpret_cast<NativeTimingOperation>(
            next->methods->unknown00[2]); //native+08
        activate(next);
    }
    //The original does not suppress deactivate/activate when old==next.
}

void __fastcall AssignGameRacePlayerPath(NativeGameCarPlayer* player, void*,
    NativeScorePath* path) { //0046860c
    player->path = path;
    RetainGameCarPlayerPath(path);
    auto* paths = CurrentGameCarPlayerPaths();
    if (!paths) return;
    const auto checkpointCount = paths->checkpoints.count;
    auto& bytes = player->visitedCheckpoints;
    auto* allocator = bytes.allocator;
    auto* replacement = static_cast<std::uint8_t*>(allocator->methods->allocate(
        allocator, static_cast<std::uint32_t>(checkpointCount)));
    const auto allocatedBytes = allocator->methods->blockSize(allocator, replacement);
    if (replacement) {
        if (bytes.entries) bytes.allocator->methods->release(bytes.allocator, bytes.entries);
        bytes.entries = replacement;
        bytes.count = checkpointCount;
        bytes.capacity = static_cast<std::int32_t>(allocatedBytes);
        for (std::int32_t i = 0; i < checkpointCount; ++i) bytes.entries[i] = 0;
    }
    //On allocation failure the native branch retains the old byte Tab and
    //uses its previous count; blockSize(null) still precedes that branch.

    auto& parameters = player->checkpointParameters;
    parameters.count = 0;
    const auto count = (std::min)(bytes.count, checkpointCount);
    parameters.appendUninitialized(count);
    for (int i = 0; i < count; ++i) {
        NativeScoreVector center, projected;
        WriteGameCarCheckpointCenter(paths, nullptr, &center, i);
        FindGameCarPathParameter(path, nullptr, &center, &projected, parameters.entries + i);
    }
}

} //namespace lrc::game
