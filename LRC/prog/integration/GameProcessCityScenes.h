#pragma once
#include "GameProcessApplicationWorldEngine.h"
#include "GameProcessCityScenePasses.h"
#include "GameProcessCityShadowTree.h"
#include "GameProcessEnvironmentSceneData.h"
#include <memory>

namespace lrc::foundation { struct IniSection; }
namespace lrc::game {
void ApplySceneTransparency(NativeCityShaderSceneMemberData&, const foundation::IniSection&);


//A genuine input borrow with the information that generic ByteInput lacks.
//Used by SceneRegistry::Load only when a caller owns this explicit DBLD family;
//the leading World/DBLD path calls LoadScene then Registry.Add directly.
//Standalone scene.scn input is handled separately by LoadFile.
class CityDbldSceneInput final:public foundation::ByteInput {
public:
    CityDbldSceneInput(resources::ResourcePackInput&,const NativeCityDbldBlock&,
        dagor_native::shaders::MaterialTextureResolver&,NativeGameMaterialElementProgress*,
        std::uint8_t nativeReadFlag,const char* diagnosticName);
    void Read(void*,std::int32_t)override;
    resources::ResourcePackInput& Pack()const noexcept;
    const NativeCityDbldBlock& Block()const noexcept;
    dagor_native::shaders::MaterialTextureResolver& Textures()const noexcept;
    NativeGameMaterialElementProgress* Progress()const noexcept;
    std::uint8_t ReadFlag()const noexcept;
    const char* Name()const noexcept;
private:
    resources::ResourcePackInput& pack_;
    NativeCityDbldBlock block_;
    dagor_native::shaders::MaterialTextureResolver& textures_;
    NativeGameMaterialElementProgress* progress_;
    std::uint8_t readFlag_;
    std::string name_;
};

//ONE full per-scene native0xDC/semantic identity owner for the actual Moscow
//DBLD path. The semantic bool is an explicit sidecar, never a native overlay.
//Constructor/read/GVD/mesh/Portal/tree/rawLM/warmup all execute before commit.
//The actual native interface still has exactly ONE lightmap getter; direct
//Render/Additional/Clip use the genuine separate original methods.
class GameProcessCityScenes final:public GameBinaryDumpSceneProvider,
    public GameApplicationWorldSceneHost {
public:
    GameProcessCityScenes(GameProcessFoundation&,GameProcessShaderLibrary&,
        GameProcessShaderMaterials&,GameProcessSceneMaterialCache&,
        GameNativeVertexDataServices&,GameShaderMeshServices&,
        GameProcessCitySceneConstruction&,GameProcessCityDecals&,
        GameProcessCitySceneRendering&,GameProcessCityScenePasses&,
        GameProcessCityShadowRenderer&,resources::ResourceLoadingRuntime&,
        foundation::ZlibWorkspace&);
    ~GameProcessCityScenes();
    GameProcessCityScenes(const GameProcessCityScenes&)=delete;
    GameProcessCityScenes& operator=(const GameProcessCityScenes&)=delete;

    void ValidateBorrowedOwners(GameProcessFoundation&,resources::ManagedTextureManager&,
        resources::ResourceLoadingRuntime&)const override;
    NativeGameShaderScene* LoadScene(resources::ResourcePackInput&,const NativeCityDbldBlock&,
        dagor_native::shaders::MaterialTextureResolver&,bool loadTextures,std::int32_t targetMode,
        NativeGameMaterialElementProgress*,std::uint8_t nativeReadFlag,const char*)override;
    void ConstructFileSky(void* storage);
    NativeGameShaderScene* LoadFile(const char* filename, void* sky, bool loadTextures, std::int32_t mode);
    void ConfigureTransparency(streaming::StreamingScene&, const foundation::IniSection&);
    void RemoveShadows(NativeGameShaderScene&)override;
    streaming::StreamingScene& SemanticIdentity(NativeGameShaderScene&)override;
    void DestroyScene(NativeGameShaderScene*,std::uint32_t flags)override;
    bool OwnsScene(const NativeGameShaderScene&)const noexcept override; //address only
    NativeGameShaderScene& NativeScene(streaming::StreamingScene&)override;
    streaming::StreamingScene* FindIdentity(const NativeGameShaderScene*)const noexcept override; //address only

    streaming::StreamingScene* CreateScene(foundation::ByteInput&,bool loadTextures,int mode)override;
    void DestroyScene(streaming::StreamingScene*)override; //genuine scalarflags1
    void BeginRender()override; //same original0064D138 Batch
    void EndRender()override; //actual0064D7EC/Flush BEFORE lease release
    void SetClip(streaming::StreamingScene&,const streaming::SceneClip&)override;
    void Render(streaming::StreamingScene&)override;
    void RenderAdditionalPass(streaming::StreamingScene&)override;
    //004357bc reflection pass: retain this scene's real raw-lightmap resolver
    //through enclosing End/Flush; use original00663ca0 for eligible objects.
    void RenderReflection(streaming::StreamingScene&,std::int32_t vertexThreshold,
        const dagor_native::dx9::MatrixTransform&,const float*,
        const foundation::PerspectiveFrustum&);

    const NativeCityShaderSceneMemberData& Members(const NativeGameShaderScene&)const;
    const NativeCityShadowTreeDataSummary& ShadowData(const NativeGameShaderScene&)const;
    std::size_t SceneCount()const noexcept;
    bool RenderScopeActive()const noexcept;
    //All native resolver/rawLM/mesh/Portal/tree borrowers die before the sole
    //material/Decals/Shadow/driver/vertex/cache/Foundation owners. A live render
    //scope must finish actual End/Flush; failed queued End retains its borrows.
    void Clear();
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
