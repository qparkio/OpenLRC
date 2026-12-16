#pragma once
#include "GameVehicleGroundTrace.h"
#include "GameGarageVisualServices.h"

struct NativeVehicleGroundClone;
struct NativeVehicleGroundCloneMethods {
    void (__thiscall* destroy)(NativeVehicleGroundClone*, std::uint32_t); //+00
    void (__thiscall* reset)(NativeVehicleGroundClone*); //+04
    std::uint8_t (__thiscall* exceedsRatio)(NativeVehicleGroundClone*, float); //+08
    std::int32_t (__thiscall* recordCount)(NativeVehicleGroundClone*); //+0c
    std::int32_t (__thiscall* count10)(NativeVehicleGroundClone*); //+10
};
struct NativeVehicleGroundClone {
    const NativeVehicleGroundCloneMethods* methods;
    std::uint32_t kind;
    NativeScoreVector minimum, maximum;
};
struct NativeVehicleGroundCloneRecord {
    std::uint8_t unknown00[0x80]; //007dbb82 reserves records with stride0x80
};
struct NativeVehicleGroundMeshClone {
    NativeVehicleGroundClone base; //methods00a10614
    ScoreNativeTable<NativeVehicleGroundCloneRecord> records; //+20
    NativeGarageBitMask visited; //+30, word capacity and bit count
    std::int32_t ratioDenominator; //+40, initialized to-1
};
struct NativeVehicleGroundCloneEntry {
    NativeVehicleGroundMeshEntry* source; //borrowed actual source record
    NativeVehicleGroundMeshClone* clone; //owned
};
struct NativeVehicleGroundCollectionClone {
    NativeVehicleGroundClone base; //methods009ff464
    std::int32_t revision; //+20
    ScoreNativeTable<NativeVehicleGroundCloneEntry> meshes; //+24
};

namespace lrc::game {
NativeVehicleGroundMeshClone* CreateVehicleGroundMeshClone(NativeVehicleGroundMesh*); //007db6d0
NativeVehicleGroundCollectionClone* CreateVehicleGroundCollectionClone(
    NativeVehicleGroundMeshes&, std::int32_t& revision); //006d46dc, actual source+20
void DestroyVehicleGroundMeshClone(NativeVehicleGroundMeshClone*, std::uint32_t); //007da4d4
void DestroyVehicleGroundCollectionClone(NativeVehicleGroundCollectionClone*, std::uint32_t); //006d5110
}
static_assert(sizeof(NativeVehicleGroundCloneMethods) == 0x14);
static_assert(sizeof(NativeVehicleGroundClone) == 0x20);
static_assert(sizeof(NativeVehicleGroundCloneRecord) == 0x80);
static_assert(sizeof(NativeVehicleGroundMeshClone) == 0x44);
static_assert(offsetof(NativeVehicleGroundMeshClone, records) == 0x20);
static_assert(offsetof(NativeVehicleGroundMeshClone, visited) == 0x30);
static_assert(offsetof(NativeVehicleGroundMeshClone, ratioDenominator) == 0x40);
static_assert(sizeof(NativeVehicleGroundCloneEntry) == 8);
static_assert(sizeof(NativeVehicleGroundCollectionClone) == 0x34);
static_assert(offsetof(NativeVehicleGroundCollectionClone, revision) == 0x20);
static_assert(offsetof(NativeVehicleGroundCollectionClone, meshes) == 0x24);
