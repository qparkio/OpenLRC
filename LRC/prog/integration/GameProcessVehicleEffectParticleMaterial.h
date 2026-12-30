#pragma once
#include "GameProcessVehicleEffectPBlocks.h"
#include "game/GameLegacyMaterialTextures.h"
#include "include/native_dx9_driver_dispatch.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessVehicleEffectPrototypes;
struct NativeVehicleEffectParticleMaterial;
struct NativeVehicleEffectParticleMaterialMethods {
    using Material = NativeVehicleEffectParticleMaterial;
    std::uintptr_t entity[10];
    void (__thiscall* begin)(Material*);
    void (__thiscall* end)(Material*);
    int (__thiscall* frames)(Material*, int*, int*);
    std::uint32_t (__thiscall* sorted)(Material*);
    int (__thiscall* equivalent)(Material*, Material*);
    void (__thiscall* advance)(Material*, float);
    std::uintptr_t properties[6];
};
struct NativeVehicleEffectParticleMaterialObserver {
    const NativeVehicleEffectPropertyObserverMethods* methods; //009DE020,00574D78
    NativeVehicleEffectParticleMaterial* owner;
};
// Actual00574888 allocation0x58/table009DE0A0. The constructor leaves padding,
// maxTextureStages<3 field3D, and the final26 bytes untouched.
struct NativeVehicleEffectParticleMaterial {
    const NativeVehicleEffectParticleMaterialMethods* methods;
    NativeVehicleEffectPropertyBlockData* properties;
    NativeVehicleEffectParticleMaterialObserver observer;
    std::uint8_t sorted;
    std::uint8_t untouched11[3];
    std::int32_t framesWidth,framesHeight;
    float depthBias;
    std::uint8_t depthWrite,depthEnabled;
    std::uint16_t textureId;
    dagor_native::dx9::TextureResourceRecord* texture; //borrowed one reference from sole Legacy cache
    NativeScoreString textureName;
    std::int32_t blendMode;
    std::uint8_t modulate2x,field3d;
    std::uint8_t untouched3e[26];
};
// Optional editor interface0092D940+04. This is borrowed only from a future
// genuine editor composition; the null-controller gaming path does not use it.
struct NativeVehicleEffectEditorAccessMethods {
    std::uintptr_t create;
    void (__thiscall* ensure)(void*,NativeVehicleEffectPropertyBlockData*);
};
struct NativeVehicleEffectEditorAccess { const NativeVehicleEffectEditorAccessMethods* methods; };

// Complete original material/prototype methods. No full effect interface,
// particle renderer, manager, World, or module readiness is published here.
class GameProcessVehicleEffectParticleMaterial final {
public:
    GameProcessVehicleEffectParticleMaterial(GameProcessFoundation&,
        GameProcessVehicleEffectPBlocks&,GameProcessVehicleEffectPrototypes&,
        GameLegacyMaterialTextureServices&,std::uint32_t& appliedFogColor00979A2C);
    ~GameProcessVehicleEffectParticleMaterial();
    GameProcessVehicleEffectParticleMaterial(const GameProcessVehicleEffectParticleMaterial&)=delete;
    GameProcessVehicleEffectParticleMaterial& operator=(const GameProcessVehicleEffectParticleMaterial&)=delete;
    void Activate(); //00574E05/00574E1C sole prototype00932AB8 CRT/exit
    void Register(); //00574E28 ->006D09C8, full five-slot prototype only
    void Shutdown(); //all entities first; borrowed prototype object lives until this owner dies
    bool Active() const noexcept;
    static GameProcessVehicleEffectParticleMaterial& Required();
    NativeVehicleEffectPrototype& Prototype() noexcept;
    const NativeVehicleEffectParticleMaterialMethods& Methods() const noexcept;
    NativeVehicleEffectParticleMaterial* Create(); //00574888/+54: no World registration
    NativeVehicleEffectParticleMaterial* Destroy(NativeVehicleEffectParticleMaterial*,std::uint32_t flags=1);
    void Validate(const NativeVehicleEffectParticleMaterial&) const;
    std::uint32_t LiveMaterials() const noexcept;
    std::int32_t Read(NativeVehicleEffectParticleMaterial&,foundation::FileHandle&); //00572F2C
    std::int32_t Write(const NativeVehicleEffectParticleMaterial&,foundation::FileHandle&); //00572F1C
    void Define(NativeVehicleEffectPropertyBlockData&); //005731A4
    void ReadProperties(const NativeVehicleEffectParticleMaterial&,NativeVehicleEffectPropertyBlockData&); //00573B98
    void ApplyProperties(NativeVehicleEffectParticleMaterial&,NativeVehicleEffectPropertyBlockData*); //00573C68
    void InitializeProperties(NativeVehicleEffectParticleMaterial&); //00574E40/+54
    void Begin(const NativeVehicleEffectParticleMaterial&); //0057445C
    void End(const NativeVehicleEffectParticleMaterial&); //00574604
    void BindEditorAccess(NativeVehicleEffectEditorAccess* borrowed) noexcept;
    void EnsureEditor(NativeVehicleEffectParticleMaterial&); //00572F0C ->007A35B8
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeVehicleEffectParticleMaterial)==0x58);
static_assert(offsetof(NativeVehicleEffectParticleMaterial,observer)==0x08);
static_assert(offsetof(NativeVehicleEffectParticleMaterial,framesWidth)==0x14);
static_assert(offsetof(NativeVehicleEffectParticleMaterial,textureId)==0x22);
static_assert(offsetof(NativeVehicleEffectParticleMaterial,textureName)==0x28);
static_assert(offsetof(NativeVehicleEffectParticleMaterial,blendMode)==0x38);
static_assert(sizeof(NativeVehicleEffectParticleMaterialMethods)==0x58);
}
