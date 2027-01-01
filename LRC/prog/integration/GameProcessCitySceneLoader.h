#pragma once
#include "GameProcessCityShaderScene.h"
#include "GameProcessCityVertexFactory.h"
#include "GameProcessSceneMaterialCache.h"
#include <memory>

namespace lrc::game {
// Complete two-slot material/source getter from LoadCB+00. Returns borrowed
// genuine Actor objects; no semantic Engine DObject vtable is substituted.
struct NativeCitySceneObjectGetter;
struct NativeCitySceneObjectGetterMethods {
    NativeGameShaderMaterial* (__thiscall* material)(NativeCitySceneObjectGetter*,std::int32_t);
    NativeGameGlobalVertexDataSource* (__thiscall* source)(NativeCitySceneObjectGetter*,std::int32_t);
};
struct NativeCitySceneObjectGetter { const NativeCitySceneObjectGetterMethods* methods; };
// LoadCB+04 is008963F4's texture INDEX resolver, NOT a color transform.
struct NativeCitySceneTextureResolver;
struct NativeCitySceneTextureResolverMethods {
    std::int32_t (__thiscall* resolve)(NativeCitySceneTextureResolver*,std::int32_t);
};
struct NativeCitySceneTextureResolver { const NativeCitySceneTextureResolverMethods* methods; };
struct NativeCitySceneLoadCallbackMemberData {
    NativeCitySceneObjectGetter objects; //+00, table00A22580 (two actual slots)
    NativeCitySceneTextureResolver textures; //+04,00A22588 (one actual slot)
    std::uint32_t unavailableIGenLoad[5]; //+08..1B, NO native IGenLoad table published
    NativeCityVertexFactoryMemberData vertex; //+1C, genuine BinaryScene factory
    // vertex.scratch is full+50's native POD Tab<int32> texture mapping here.
    // The frozen suffix helper only initializes/releases that raw allocation;
    // this owner stores/counts its DWORD entries explicitly, never as bytes.
};

NativeGameShaderMaterial* __fastcall GetNativeCitySceneMaterial(
    NativeCitySceneObjectGetter*,void*,std::int32_t); //0065C6A4,RET04,null invalid
NativeGameGlobalVertexDataSource* __fastcall GetNativeBinaryCitySceneSource(
    NativeCitySceneObjectGetter*,void*,std::int32_t); //00896414,RET04,native fatal invalid
std::int32_t __fastcall ResolveNativeCitySceneTexture(
    NativeCitySceneTextureResolver*,void*,std::int32_t); //008963F4,RET04,-1 invalid
//0064B2F4/0064BF70's real native rows and Ptr protocol. The supplied read-slot
//prefix is an explicit adapter, NEVER a cast of foundation::ByteInput's vtable.
void __fastcall ReadNativeCityShaderMeshRow(NativeGameShaderMeshDataEntry*,void*,
    NativeGameVertexDataInput*,NativeCitySceneObjectGetter*); //RET08
void __fastcall ReadNativeCityShaderMeshInput(NativeGameShaderMeshData*,void*,
    NativeGameVertexDataInput*,NativeCitySceneObjectGetter*); //RET08
void ReadNativeCityShaderMeshInput(NativeGameShaderMeshData&,foundation::ByteInput&,
    NativeCitySceneObjectGetter&);

// Per-scene READ/member/GPU composition for actual DBLD0SCN/SCNH. Canonical
// shader/material/cache/GVD/progress/driver/Zlib owners are borrowed once.
// No full ShaderScene table, shadow renderer, RSCN dispatcher, full destructor
// or World-ready publication is supplied by these explicit member endpoints.
class GameProcessCitySceneLoader final {
public:
    GameProcessCitySceneLoader(GameProcessFoundation&,GameProcessShaderLibrary&,
        GameProcessShaderMaterials&,GameProcessSceneMaterialCache&,
        GameNativeVertexDataServices&,GameShaderMeshServices&,
        resources::ResourceLoadingRuntime&,NativeGameMaterialElementProgress&,
        foundation::ZlibWorkspace&);
    ~GameProcessCitySceneLoader();
    GameProcessCitySceneLoader(const GameProcessCitySceneLoader&)=delete;
    GameProcessCitySceneLoader& operator=(const GameProcessCitySceneLoader&)=delete;

    // Exact bytes/ranges and native inputs replace the previous instance only
    // after all required DATA/refs succeed. Failure restores the input cursor
    // and preserves the old instance; new cache-only refs are Collect'ed.
    void ReadStandalone(resources::ResourcePackInput&, std::int32_t bytes, const char* filename);
    void ReadAndPrepareNativeMembers(resources::ResourcePackInput&,std::int32_t payloadBytes,
        dagor_native::shaders::MaterialTextureResolver& sTXP,const char* diagnosticName);
    // Callable existing DBLD envelope backend: block.payloadOffset is absolute
    // in the SAME open pack; tags0SCN/SCNH only. Success leaves payload end.
    void ReadDbldPayload(resources::ResourcePackInput&,const NativeCityDbldBlock&,
        dagor_native::shaders::MaterialTextureResolver& sTXP,const char* diagnosticName);
    void PreloadLocalTextures(); //008968D6..0089694C,real0068E138(id,0),D0/D3
    void BuildMeshes(); //real0064C4C4 +BinaryScene00896468/Upload/PreLoad
    void LoadEmbeddedLightmaps(); //real00660468 DDS/HDR leaf, RAW refs+14
    void ClearMembers(); //own member refs/tables; NOT full0065CC0C

    bool MembersPrepared()const noexcept;
    bool LocalTexturesPreloaded()const noexcept;
    bool MeshesBuilt()const noexcept;
    bool LightmapsLoaded()const noexcept;
    const CityShaderSceneData& SerializedData()const;
    const NativeCityShaderSceneMemberData& Members()const;
    const NativeCitySceneLoadCallbackMemberData& LoadCallbackMembers()const;
    NativeGameShaderMeshData& MeshInput(std::size_t)const;
    dagor_native::dx9::TextureResourceRecord* Lightmap(std::size_t)const;
    std::size_t BuiltVertexData()const noexcept;
    // Independent instances may coexist. Destroy/clear them BEFORE cache,
    // material/Actor/driver/progress/Foundation owners and process exits.
    // Returned native pointers are borrowed and invalidated by replacement.
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeCitySceneObjectGetterMethods)==8);
static_assert(sizeof(NativeCitySceneTextureResolverMethods)==4);
static_assert(sizeof(NativeCitySceneLoadCallbackMemberData)==0x6c);
static_assert(offsetof(NativeCitySceneLoadCallbackMemberData,textures)==4);
static_assert(offsetof(NativeCitySceneLoadCallbackMemberData,vertex)==0x1c);
}
