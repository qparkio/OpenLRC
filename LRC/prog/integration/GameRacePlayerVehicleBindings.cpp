#include "GameRacePlayerVehicleBindings.h"

#include "game/GameVehicleFactory.h"
#include <cstring>

namespace lrc::game {
namespace {

using NativeTimingOperation = void (__thiscall*)(NativeHudSceneTiming*);

//0046872b..0046875f: keep all three sums on the original x87 stack until
//division and the three float stores. Original008fa87c is exactly2.0f.
void WriteCheckpointMidpoint(const NativeCarPathCheckpoint* first,
    const NativeCarPathCheckpoint* second, NativeScoreVector* destination) {
    const float two = 2.0f;
    __asm {
        mov eax, first
        mov ecx, second
        mov edx, destination
        fld dword ptr [eax+24h]
        fadd dword ptr [ecx+30h]
        fld dword ptr [eax+28h]
        fadd dword ptr [ecx+34h]
        fld dword ptr [eax+2ch]
        fadd dword ptr [ecx+38h]
        fld dword ptr [two]
        fdiv st(3), st(0)
        fdiv st(2), st(0)
        fdivp st(1), st(0)
        fxch st(2)
        fstp dword ptr [edx]
        fstp dword ptr [edx+4]
        fstp dword ptr [edx+8]
    }
}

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
    //00440a0c is INC [ECX+24];RET. This is the genuine NativeCarPathResource
    //prefix, not a semantic object cast; neither null nor old-path release
    //is part of the original operation. INC preserves its32-bit wrap.
    __asm {
        mov eax, path
        inc dword ptr [eax+24h]
    }

    CurrentGameCarPlayerPaths(); //00468621
    if (!CurrentGameCarPlayerPaths()) return; //00468626
    const auto checkpointCount = CurrentGameCarPlayerPaths()->checkpoints.count;
    auto& bytes = player->table48;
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

    auto& parameters = player->table58;
    const auto count = bytes.count;
    if (count <= parameters.capacity) {
        parameters.count = count;
    } else {
        auto* memory = parameters.allocator;
        auto* entries = static_cast<std::uint32_t*>(memory->methods->reallocate(
            memory, parameters.entries, static_cast<std::uint32_t>(count) * 4u));
        const auto size = memory->methods->blockSize(memory, entries);
        if (entries) {
            parameters.count = count;
            parameters.capacity = static_cast<std::int32_t>(size >> 2);
            parameters.entries = entries;
        }
    }
    for (std::int32_t i = 0; i < bytes.count; ++i) {
        const auto* first = CurrentGameCarPlayerPaths()->checkpoints.entries + i;
        const auto* second = CurrentGameCarPlayerPaths()->checkpoints.entries + i;
        NativeScoreVector center, projected;
        WriteCheckpointMidpoint(first, second, &center);
        //table58 is native DWORD storage of the float result written by the
        //existing0043d400. Do not initialize it instead of calling that body.
        FindGameCarPathParameter(path, nullptr, &center, &projected,
            reinterpret_cast<float*>(parameters.entries + i));
    }
}

} //namespace lrc::game
