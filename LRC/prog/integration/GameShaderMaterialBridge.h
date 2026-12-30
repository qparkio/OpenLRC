#pragma once
#include "GameShaderMaterialSource.h"
#include "GameActorEngine.h"
#include "Shaders/MaterialDescription.h"
#include "Shaders/MaterialMeshChannels.h"
#include "include/native_shader_variant_values.h"
#include "include/native_shader_matrices.h"
#include "Shaders/RenderElementCache.h"
#include "recovery/managed_textures.h"

namespace lrc::game {
struct NativeGameMaterialElementProgress;
struct NativeGameMaterialElementProgressMethods {
    void (__thiscall* step)(NativeGameMaterialElementProgress*, const char*, std::int32_t);
};
struct NativeGameMaterialElementProgress {
    const NativeGameMaterialElementProgressMethods* methods;
};
using NativeGameMaterialStateBlocks = ScoreNativeTable<std::int32_t>;
struct NativeGameShaderElement {
    NativeActorReferenceObject reference;
    dagor_native::shaders::MaterialElementCode* code; //+0c, existing Engine code record
    ScoreNativeTable<std::uint8_t> staticValues, dynamicValues; //+10/+20
    ScoreNativeTable<float>* vertexParameters; //+30, borrowed
    ScoreNativeTable<NativeGameMaterialStateBlocks*> stateBlocks; //+34
    std::int32_t cachedGroupIndex; //+44
    NativeGameMaterialStateBlocks* selectedBlocks; //+48, borrowed
    dagor_native::shaders::MaterialPassGroup* selectedPasses; //+4c, borrowed
    ScoreNativeTable<std::int32_t> textureOffsets; //+50
    dagor_native::shaders::ShaderVariantState* variantState; //+60
    ScoreNativeTable<dagor_native::shaders::MaterialDynamicBinding> dynamicBindings; //+64
    NativeScoreString shaderName; //+74
    ScoreNativeTable<std::int32_t> unresolvedTextures; //+84
    std::uint32_t property94;
    std::uint8_t vertexParametersUploaded, untouched99[3];
};
// The shader records both selected pass tables and dynamic parameter bytes.
// Geometry in the queue borrows the selections until the batch is flushed.
struct NativeGameShaderCapture {
    ScoreNativeTable<std::uint8_t> values;
    NativeGameMaterialStateBlocks* selectedBlocks;
    dagor_native::shaders::MaterialPassGroup* selectedPasses;
    std::int32_t groupIndex;
    std::uint8_t forceState;
};
static_assert(sizeof(NativeGameShaderCapture) == 0x20);

struct NativeGameShaderElementProfiling {
    std::uint64_t& beginTicks; //00934fe0/e4
    std::uint64_t& endTicks; //00934fe8/ec, GameApplicationScene.profileStart
    std::uint64_t& elapsed; //00934ff0/f4, same scene profileElapsed
    std::int32_t& divisor; //00934ff8
    std::uint8_t& reset; //00934ffc, same scene profileActive
    std::uint8_t& started; //00934ffd, same scene profileStarted
    std::uint32_t& count; //00935010
    std::uint32_t& mode; //00935014
    std::uint32_t& selections; //00935018, same scene profileDrawCount
};
using NativeGameMaterialOverrides = ScoreNativeTable<dagor_native::shaders::MaterialVariantOverride>;
// The native material participates in the same Actor/scene DObject registry.
// Its plain serialized descriptor and variant program are existing Engine
// records; neither is a semantic ShaderMaterial object.
struct NativeGameShaderMaterial {
    NativeActorReferenceObject reference; //+00
    dagor_native::shaders::MaterialDescription description; //+0c..a7
    ScoreNativeTable<NativeGameShaderElement*> elements; //+a8
    ScoreNativeTable<float>* vertexParameters; //+b8, borrowed by all instantiated elements
    std::int32_t cachedElementIndex; //+bc
    dagor_native::shaders::ShaderVariantState* variantState; //+c0
};
class GameShaderMaterialServices {
public:
    GameShaderMaterialServices(GameFoundationBridge&,
        dagor_native::shaders::ShaderVariantValueRuntime&,
        dagor_native::shaders::ShaderNameRegistry&,
        resources::ManagedTextureManager&,
        dagor_native::shaders::ShaderStateRuntime&,
        dagor_native::shaders::ShaderGlobalRuntime&,
        dagor_native::shaders::ShaderScriptRuntime&,
        dagor_native::shaders::ShaderMatrixRuntime&,
        dagor_native::shaders::RenderElementCache&,
        dagor_native::dx9::InitializingDriver*&, NativeGameShaderElementProfiling) noexcept;
    ~GameShaderMaterialServices();
    void Activate();
    void Deactivate() noexcept;
    static GameShaderMaterialServices& Required();
    GameFoundationBridge& foundation;
    dagor_native::shaders::ShaderVariantValueRuntime& variants;
    dagor_native::shaders::ShaderNameRegistry& names;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::ShaderStateRuntime& stateBlocks;
    dagor_native::shaders::ShaderGlobalRuntime& globals;
    dagor_native::shaders::ShaderScriptRuntime& script;
    dagor_native::shaders::ShaderMatrixRuntime& matrices;
    dagor_native::shaders::RenderElementCache& renderCache;
    dagor_native::dx9::InitializingDriver*& driver;
    NativeGameShaderElementProfiling profiling;
private:
    dagor_native::shaders::ShaderVariantProgramRuntime* previousVariantDispatch_ = nullptr;
};
NativeGameShaderMaterial* __fastcall CreateGameShaderMaterial(
    NativeGameMaterialSource*, std::uint8_t textureOption); //00650dd4,ECX/EDX
NativeGameShaderMaterial* __fastcall ConstructGameShaderMaterialAt(void*, void*,
    const dagor_native::shaders::MaterialDescription*); //00650ef4,RET04
void AddGameShaderMaterialReference(NativeGameShaderMaterial*); //006880ec
void ReleaseGameShaderMaterial(NativeGameShaderMaterial*); //00688104
void AddGameShaderElementReference(NativeGameShaderElement*); //006880ec
void ReleaseGameShaderElement(NativeGameShaderElement*); //00688104
NativeScoreString* __fastcall DescribeGameShaderMaterial(
    NativeGameShaderMaterial*, void*, NativeScoreString*); //00650674,hidden output,RET04
std::uint32_t __fastcall SetGameShaderMaterialInt(
    NativeGameShaderMaterial*, void*, std::int32_t nameId, std::int32_t); //00652194,RET08
std::uint32_t __fastcall SetGameShaderMaterialReal(
    NativeGameShaderMaterial*, void*, std::int32_t nameId, float); //00652224,RET08
std::uint32_t __fastcall SetGameShaderMaterialVector(
    NativeGameShaderMaterial*, void*, std::int32_t nameId,
    const dagor_native::shaders::MaterialStaticValue*); //006522b4,RET08
std::uint32_t __fastcall SetGameShaderMaterialTexture(
    NativeGameShaderMaterial*, void*, std::int32_t nameId, std::int32_t textureId); //00652364,RET08
std::uint32_t __fastcall MatchGameShaderMaterialChannels(
    NativeGameShaderMaterial*, void*, const NativeGameMaterialOverrides*,
    const dagor_native::shaders::ShaderVertexChannel*, std::int32_t); //006529d4,RET0c
NativeGameShaderElement* __fastcall AcquireGameShaderMaterialElement(
    NativeGameShaderMaterial*, void*, const NativeGameMaterialOverrides*,
    const void* unusedArgument, NativeGameMaterialElementProgress*); //0065286c,RET0c
void RenderNativeGameShaderElement(NativeGameShaderElement*, std::int32_t firstVertex,
    std::int32_t vertices, std::int32_t firstFace, std::int32_t faces); //native virtual+24,0066a2c0
void InitializeGameShaderElementProfiling(); //0066a544

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(NativeGameShaderMaterial) == 0xc4);
static_assert(offsetof(NativeGameShaderMaterial, description) == 0x0c);
static_assert(offsetof(NativeGameShaderMaterial, elements) == 0xa8);
static_assert(offsetof(NativeGameShaderMaterial, variantState) == 0xc0);
static_assert(sizeof(NativeGameShaderElement) == 0x9c);
static_assert(offsetof(NativeGameShaderElement, code) == 0x0c);
static_assert(offsetof(NativeGameShaderElement, stateBlocks) == 0x34);
static_assert(offsetof(NativeGameShaderElement, shaderName) == 0x74);
static_assert(offsetof(NativeGameShaderElement, vertexParametersUploaded) == 0x98);
#endif
}
