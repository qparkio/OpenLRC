#pragma once

#include "GameVehicleFactory.h"
#include "include/native_dx9_blocks.h"

namespace lrc::game {
struct NativePhysicalFactoryFlare;
struct NativePhysicalFactoryFlareMethods {
    void (__thiscall* destroy)(NativePhysicalFactoryFlare*, std::uint32_t); //00461010/00570624
};
struct NativePhysicalFactoryFlare {
    const NativePhysicalFactoryFlareMethods* methods;
    NativeDriverTransformOwner* helper; //+04,borrowed from vehicle.helpers
    std::uint32_t words08[12]; //+08..34,only first six zeroed by00570cdc
    float fadeWeight, inverseFadeTime; //+38/+3c
    float minimumAngleCosine, maximumAngleCosine; //+40/+44
    float size, farSize, size50, range, rangeSquared, farRange; //+48..5c
    std::uint32_t color; //+60
    dagor_native::dx9::TextureResourceRecord* textureOwner; //+64,frame0 of actual mattex cache
    std::int16_t textureId; //+68,constructor writes-1
    std::int16_t reflectionTextureId; //+6a,written only for a nonempty rmtex
    std::int32_t field6c;
};
struct NativePhysicalFlareVertex { float x, y, z, u, v; }; //FVF0x102,stride0x14
struct NativePhysicalFlareState {
    NativePhysicalFlareVertex (&vertices)[4]; //0092a6e0..72f,UVs retain native defaults
    std::uint32_t& fogColor; //00979a2c
};
class GameVehicleFlareServices {
public:
    explicit GameVehicleFlareServices(NativePhysicalFlareState) noexcept;
    ~GameVehicleFlareServices();
    void Activate();
    void Deactivate() noexcept;
    static GameVehicleFlareServices& Required();
    NativePhysicalFlareState state;
};
NativePhysicalFactoryFlare* ConstructPhysicalFactoryFlare(NativePhysicalFactoryFlare*,
    NativeDriverTransformOwner*, const foundation::DataBlock&); //00570cdc,RET08
void DestroyPhysicalFactoryFlare(NativePhysicalFactoryFlare*, std::uint32_t); //00570624→00461010
const NativePhysicalFactoryFlareMethods& PhysicalFactoryFlareBaseMethods(); //009c6b98,00460ff0
void __fastcall DestroyPhysicalFactoryFlareMembers(NativePhysicalFactoryFlare*); //00461010,RET0
void DrawPhysicalFactoryFlare(NativePhysicalFactoryFlare*, float, float, float,
    float, float, float); //004616e8,RET18
void __fastcall DrawPhysicalFactoryFlareNative(NativePhysicalFactoryFlare*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t); //004616e8,RET18; all six raw words are unused
void BeginPhysicalFactoryFlares(); //00461aec
void EndPhysicalFactoryFlares(); //00461c60
}
static_assert(sizeof(lrc::game::NativePhysicalFactoryFlare) == 0x70);
static_assert(offsetof(lrc::game::NativePhysicalFactoryFlare, fadeWeight) == 0x38);
static_assert(offsetof(lrc::game::NativePhysicalFactoryFlare, textureOwner) == 0x64);
static_assert(offsetof(lrc::game::NativePhysicalFactoryFlare, textureId) == 0x68);
static_assert(sizeof(lrc::game::NativePhysicalFlareVertex) == 0x14);
