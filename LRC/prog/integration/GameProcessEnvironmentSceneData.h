#pragma once

#include "GameProcessCitySceneLoader.h"
#include <memory>

namespace lrc::game {
//A description of retained0066A8A4/0066A9B0 bytes, not an allocated native
//tree or a shared renderer. ShaderScene member+74 remains null in DATA.
struct EnvironmentShadowDataSummary {
    std::uint32_t version=0,depth=0;
    std::uint32_t internalNodes=0,leafNodes=0,receiverRows=0,triangleIndices=0;
    std::uint32_t consumedBytes=0,trailingWord=0;
};

//006BDA1E's ENVI uses the SAME00896628 reader with loadTextures=0,
//targetMode=1. Its shipped DUAL header has zero lightmaps; there is no DDS
//header substitution. The actual material/source/mesh endpoints below hold
//real native refs. The frozen general CityDATA/Loader owners are not changed.
//No full006BBFEC/00660B7C/RemoveShadows/World publication is provided here.
class GameProcessEnvironmentSceneData final {
public:
    GameProcessEnvironmentSceneData(GameProcessFoundation&,GameProcessShaderLibrary&,
        GameProcessShaderMaterials&,GameProcessSceneMaterialCache&,
        GameNativeVertexDataServices&,GameShaderMeshServices&,
        resources::ResourceLoadingRuntime&,NativeGameMaterialElementProgress&,foundation::ZlibWorkspace&);
    ~GameProcessEnvironmentSceneData();
    GameProcessEnvironmentSceneData(const GameProcessEnvironmentSceneData&)=delete;
    GameProcessEnvironmentSceneData& operator=(const GameProcessEnvironmentSceneData&)=delete;

    //Absolute range in the SAME master pack. Resolver is the real DBLD
    //TextureResolver: local material index -> ENVI indices -> DBLD/TEXP ->
    //canonical managed ID. It does not register/acquire another alias.
    //Success leaves payload end; failure restores cursor and previous graph.
    //This finite path accepts original20051221/DUAL/zeroLM, not nonzero DUAL
    //lightmaps, full native shadow loading or a fake complete ShaderScene.
    void ReadEnviData(resources::ResourcePackInput&,const NativeCityDbldBlock&,
        dagor_native::shaders::MaterialTextureResolver&,const char* diagnosticName);
    void ClearData();

    //Explicit008978B2 mesh stage with the existing BinaryGVD factory and
    //actual native shader/vertex/index/declaration objects. Requires live
    //canonical DX9 BEFORE mutation; absent/failed resources never mean success.
    //There is no loadTextures=1 local preload, full warmup or shadow creation.
    void BuildMeshes();
    bool MeshesBuilt()const noexcept;
    std::size_t BuiltVertexData()const noexcept;

    bool Prepared()const noexcept;
    const CityShaderSceneData& SerializedData()const;
    const EnvironmentShadowDataSummary& ShadowData()const;
    const NativeCityShaderSceneMemberData& Members()const; //methods=null,byte34=1
    const NativeCitySceneLoadCallbackMemberData& LoadCallbackMembers()const;
    NativeGameShaderMeshData& MeshInput(std::size_t objectIndex)const;
    NativeGameMeshVertexFactory& VertexFactory(); //genuine one-slot BinaryGVD

    //Clear before the borrowed cache/material/vertex/mesh/Actor/progress/
    //Foundation owners. Separate instances may share cached materials while
    //owning distinct sources, input rows and member arrays. The canonical
    //ZlibWorkspace is borrowed by sequential readers; it is not duplicated.
    //Returned pointers are borrowed and invalidated by ReadEnviData/Clear.
private:
    struct State;
    std::unique_ptr<State> state_;
};

//Same exact LoadCB subobject ABI as0065C6A4/00896414/008963F4. These tables
//are complete material/source/texture getter interfaces, not an IGenLoad or
//ShaderScene table. They resolve only this owner's genuine current records.
NativeGameShaderMaterial* __fastcall GetNativeEnvironmentSceneMaterial(
    NativeCitySceneObjectGetter*,void*,std::int32_t);
NativeGameGlobalVertexDataSource* __fastcall GetNativeEnvironmentSceneSource(
    NativeCitySceneObjectGetter*,void*,std::int32_t);
std::int32_t __fastcall ResolveNativeEnvironmentSceneTexture(
    NativeCitySceneTextureResolver*,void*,std::int32_t);
}
