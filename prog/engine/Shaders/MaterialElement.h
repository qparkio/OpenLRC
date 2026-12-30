#pragma once
#include "MaterialObject.h"
#include "../include/native_shader_names.h"
#include "../include/native_shader_state.h"
#include "../recovery/managed_textures.h"

namespace dagor_native::shaders {
struct MaterialStaticVariable {
    ShaderGlobalText name;
    std::int32_t nameId;
    ShaderGlobalType type;
    MaterialStaticValue defaultValue;
    std::uint8_t dynamic,padding[3];
}; // 0x2C, fields proven by 0066FA04 and 00666198
struct MaterialVariableBinding {std::int32_t byteOffset,variableIndex;};
struct MaterialStateScript {
    ShaderStateScript state;
    ShaderValueTable<std::uint32_t> words;
    std::uint32_t unattributed28;
}; // 44-byte script stride in 00666B71..00666B88
struct MaterialPassGroup {
    ShaderValueTable<MaterialStateScript> passes;
    ShaderValueTable<std::int32_t> captureCommands;
    ShaderValueTable<ShaderOverrideEntry> overrides; // +20, observed by 0066F660
};
struct MaterialElementCode {
    std::uint32_t unattributedPrefix[5];
    ShaderVariantProgram variants; // +14
    std::uint32_t unattributed4c[4];
    std::int32_t staticByteCount,dynamicByteCount,flagsByteOffset; // +5C/+60/+64
    ShaderValueTable<std::int32_t> initializerWords; // +68: offset, opcode[,texture index]
    ShaderValueTable<MaterialVariableBinding> variables; // +78
    std::uint32_t unattributed88,unattributed8c;
    ShaderPointerTable<MaterialPassGroup> passGroups; // +90
};
using MaterialStateBlockGroup=ShaderValueTable<std::int32_t>;
struct MaterialDynamicBinding {std::int32_t type,sourceIndex,parameterIndex;};
class MaterialElementProgress {
public:virtual ~MaterialElementProgress()=default;
    virtual void Step(const char* source,std::int32_t line)=0;
};
struct MaterialElementRuntime {
    MaterialObjectRuntime& materials;
    lrc::resources::ManagedTextureManager& textures;
    ShaderStateRuntime& stateBlocks;
    ShaderNameRegistry& names;
    ShaderGlobalRuntime& globals;
    ShaderScriptRuntime& script;
    lrc::foundation::EngineDiagnostics& diagnostics;
};
class MaterialDynamicTypeError final:public std::runtime_error {
public:MaterialDynamicTypeError():std::runtime_error("native invalid dynamic type would reuse unspecified constructor registers"){}
};

std::int32_t FindMaterialShaderName(const ShaderNameRegistry&,const char*); //00646B18
std::int32_t FindMaterialStaticVariable(const MaterialShaderClass&,std::int32_t nameId); //0066FA04
MaterialStaticValue MaterialVectorValue(const ShaderMaterial&,std::int32_t index); //00652468
float MaterialRealValue(const ShaderMaterial&,std::int32_t index); //006524CC
std::int32_t MaterialIntegerValue(const ShaderMaterial&,std::int32_t index); //006524E0
void DeleteMaterialStateBlockGroup(MaterialElementRuntime&,MaterialStateBlockGroup&,std::uint32_t flags); //00666110

void InitializeMaterialValues(const MaterialElementCode& code, const MaterialDescription& description,
    lrc::resources::ManagedTextureManager& textures, ShaderValueTable<std::uint8_t>& staticValues,
    ShaderValueTable<std::int32_t>& textureOffsets, ShaderValueTable<std::int32_t>& unresolvedTextures);
void BindMaterialIntervals(const MaterialElementCode& code, const MaterialShaderClass& shader,
    const ShaderNameRegistry& names, ShaderGlobalRuntime& globals, lrc::foundation::EngineDiagnostics& diagnostics,
    ShaderValueTable<MaterialDynamicBinding>& dynamicBindings);

// Semantic DObject composition. These named fields match the documented
// native offsets after its 12-byte base, but the host DObject ABI is different.
class ShaderElement final:public lrc::foundation::DObject {
public:
    ShaderElement(MaterialElementRuntime&,MaterialElementCode&,ShaderMaterial&,
        const void* unused=nullptr,MaterialElementProgress* progress=nullptr); //00666198
    ~ShaderElement() noexcept(false) override; //00665E04
    const char* ClassName()const override; //006660F4
    // Host composition for the recovered interpreter, not a native ABI claim.
    void Execute(ShaderScriptWords&,std::uint8_t uploadVertexParameters,ShaderScriptBytes* overrides);
    // Explicit host ownership bridge; no native vtable or object-layout claim.
    void BindHostDeletion(void* context, void (*destroy)(void*, ShaderElement&)) noexcept;
    MaterialElementCode* code;
    ShaderValueTable<std::uint8_t> staticValues,dynamicValues; // native+10/+20
    ShaderScriptTab<float>* vertexParameters; // +30, borrowed
    ShaderPointerTable<MaterialStateBlockGroup> stateBlocks; // +34
    std::int32_t cachedGroupIndex; // +44
    MaterialStateBlockGroup* selectedBlocks; // +48, borrowed
    MaterialPassGroup* selectedPasses; // +4C, borrowed
    ShaderValueTable<std::int32_t> textureOffsets; // +50
    ShaderVariantState* variantState; // +60, owned
    ShaderValueTable<MaterialDynamicBinding> dynamicBindings; // +64
    ShaderGlobalText shaderName; // +74
    ShaderValueTable<std::int32_t> unresolvedTextures; // +84
    std::uint32_t property94;
    std::uint8_t vertexParametersUploaded;
private:
    void DeleteThis() override;
    void InitializeValues(ShaderMaterial&);
    void InitializeBlocks(ShaderMaterial&,MaterialElementProgress*);
    void InitializeDynamicBindings(ShaderMaterial&);
    void ReleaseOwnedFields();
    MaterialElementRuntime& runtime_;
    void* hostDeleteContext_ = nullptr;
    void (*hostDelete_)(void*, ShaderElement&) = nullptr;
};
// Required when a state-block registry contains semantic ShaderElement contexts.
// The callback builds the original interpreter view and copies its mutations back.
void ConnectMaterialElementScriptExecutor(MaterialElementRuntime&);
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(MaterialStaticVariable)==0x2c && offsetof(MaterialStaticVariable,dynamic)==0x28);
static_assert(sizeof(MaterialElementCode)==0xa0 && offsetof(MaterialElementCode,variants)==0x14);
static_assert(offsetof(MaterialElementCode,staticByteCount)==0x5c && offsetof(MaterialElementCode,variables)==0x78);
static_assert(sizeof(MaterialStateScript)==44 && offsetof(MaterialStateScript,words)==0x18);
static_assert(sizeof(MaterialStateBlockGroup)==16 && sizeof(MaterialDynamicBinding)==12);
static_assert(offsetof(MaterialPassGroup,overrides)==0x20);
#endif
}
