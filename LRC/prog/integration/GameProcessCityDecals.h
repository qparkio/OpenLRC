#pragma once
#include "GameShaderMaterialBridge.h"
#include "GameNativeShaderBuffer.h"
#include <array>
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessShaderLibrary;
class GameProcessShaderMaterials;

//Exact fields at ShaderScene+7c..a8. This is a member value, not a complete
//ShaderScene or a semantic DObject. Initialize supplies only00663f68.
struct NativeCityDecalData {
    NativeGameShaderMaterial* material=nullptr; //+7c
    NativeGameShaderElement* element=nullptr; //+80
    std::uint32_t words84[2]{};
    std::int32_t declaration=-1, stride=-1; //+8c DRIVER HANDLE,+90
    std::uint32_t words94[4]{};
    std::int32_t textureId=-1, textureNameId=-1; //+a4,+a8
};
//Sole relocated global IDs for the future native scene/decal render path.
//Original934f68..88 is BSS0; original92b7b4..c4 starts with five-1 words.
//00646b18 FIND never interns missing names and may return-1.
struct NativeCityDecalShaderNames {
    std::array<std::int32_t,9> harmonics{};
    std::int32_t sky=-1,luminosity=-1;
    std::array<std::int32_t,3> lightPositions{{-1,-1,-1}};
};

//0065c544's owned0x28 decal record. +24 is a genuine separate polymorphic
//buffer prefix, not GameNativeShaderBuffer0x1c (which has no vtable).
struct NativeCityDecalBuffer;
struct NativeCityDecalBufferMethods {
    void (__thiscall* destroy)(NativeCityDecalBuffer*,std::uint32_t flags);
};
struct NativeCityDecalBuffer {const NativeCityDecalBufferMethods* methods;};
struct NativeCityDecalObject {
    std::uint32_t unchangedPrefix[7];
    void* vertices; //+1c,owned by captured+20
    NativeScoreAllocator* allocator; //+20
    NativeCityDecalBuffer* buffer; //+24,genuine native virtual+00
};
//One-shot normal native deleting-destructor path. No record construction or
//render-ready object is synthesized. flags1 deletes with original007a792c.
void __fastcall DestroyNativeCityDecalObject(NativeCityDecalObject*,void*,std::uint32_t flags);

//Bounded original mandatory decal ctor/dtor component. It borrows the ONE
//Foundation/material/name/managed-texture/declaration/driver composition.
//Initialize needs live DX9. CPU preparation is named separately and never
//reports the ctor complete; full ShaderScene/World remains unavailable.
class GameProcessCityDecals final {
public:
    GameProcessCityDecals(GameProcessFoundation&,GameProcessShaderLibrary&,
        GameProcessShaderMaterials&,GameNativeShaderBufferServices&);
    ~GameProcessCityDecals();
    GameProcessCityDecals(const GameProcessCityDecals&)=delete;
    GameProcessCityDecals& operator=(const GameProcessCityDecals&)=delete;
    void PrepareMaterialData(); //00663f68..006640ac,true source/material/channels
    void Initialize(); //remaining00663f68,true element/declaration/name registration
    //Clear while material/buffer/managed-texture/Foundation owners are alive,
    //BEFORE shader-library classes, driver and native process exits. Retained
    //external material/element refs must obey those same borrowed lifetimes.
    //The shared cached element's real texture parameter is retired with
    //00652364(-1) BEFORE original00663e98 unregisters its alias; a remaining
    //external alias borrower is rejected before unregister. No forced refs.
    void Clear(); //host borrower retirement,00663e98,then enclosing material cleanup
    bool MaterialPrepared() const noexcept;
    bool Initialized() const noexcept;
    const NativeCityDecalData& Data() const noexcept;
    NativeCityDecalShaderNames& Names() noexcept;
    const dagor_native::shaders::ShaderVertexChannel* Channels() const noexcept;
    //Future genuine AddDecal owner may append its actually constructed0x28
    //records here. Clear invokes0065c544; no synthetic decal factory is supplied.
    ScoreNativeTable<NativeCityDecalObject*>& Objects() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeCityDecalData)==0x30);
static_assert(offsetof(NativeCityDecalData,declaration)==0x10);
static_assert(offsetof(NativeCityDecalData,textureId)==0x28);
static_assert(sizeof(NativeCityDecalShaderNames)==14*4);
static_assert(sizeof(NativeCityDecalObject)==0x28);
static_assert(offsetof(NativeCityDecalObject,vertices)==0x1c);
static_assert(offsetof(NativeCityDecalObject,buffer)==0x24);
}
