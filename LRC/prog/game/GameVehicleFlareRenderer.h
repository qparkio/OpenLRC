#pragma once

#include "GameVehicleFactory.h"
#include "include/native_dx9_blocks.h"

namespace lrc::game {
using NativePhysicalFactoryFlare = NativeVehicleImpactEffect;
using NativePhysicalFactoryFlareMethods = NativeVehicleImpactEffectMethods;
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
void DrawPhysicalFactoryFlare(NativePhysicalFactoryFlare*);
std::uint32_t __fastcall AttachPhysicalEffectNode(NativeVehicleImpactEffects*, void*,
    NativeGameSectorNode*, NativeDriverTransformOwner*, const char*, std::uint32_t);
void BeginPhysicalFactoryFlares(); //00461aec
void EndPhysicalFactoryFlares(); //00461c60

// Restore fog and depth writes on an interrupted submission too.
template<class Submit>
void RenderPhysicalFactoryFlares(Submit submit) {
    BeginPhysicalFactoryFlares();
    try {
        submit();
    } catch (...) {
        EndPhysicalFactoryFlares();
        throw;
    }
    EndPhysicalFactoryFlares();
}
}
static_assert(sizeof(lrc::game::NativePhysicalFactoryFlare) == 0x70);
static_assert(offsetof(lrc::game::NativePhysicalFactoryFlare, intensity) == 0x38);
static_assert(offsetof(lrc::game::NativePhysicalFactoryFlare, textureOwner) == 0x64);
static_assert(offsetof(lrc::game::NativePhysicalFactoryFlare, textureId) == 0x68);
static_assert(sizeof(lrc::game::NativePhysicalFlareVertex) == 0x14);
