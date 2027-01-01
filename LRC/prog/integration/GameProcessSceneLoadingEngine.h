#pragma once
#include "GameApplicationSceneLoading.h"
#include <cstdint>
#include <memory>

namespace lrc::game {
class GameProcessBinaryDumpResources;
class GameProcessCityScenes;
class GameProcessStreamingEnvironmentData;
class GameProcessStreamingEnvironment;
class GameProcessPhysicalObjects;
class GameProcessActorEngine;
class GameProcessCarModelVisual;
class GameProcessTextureResources;
class GameProcessShaderLibrary;
class GameSceneEffectResources;
class GameEffectPlugins;

// The Moscow streaming path uses the world dump listener. Static DAG files
// supply sectors, track cameras and placement scripts. Separate scene effects
// and sky loaders have their own entry points.
class GameProcessSceneLoadingEngine final:public GameApplicationSceneLoadingEngine {
public:
    GameProcessSceneLoadingEngine(GameProcessBinaryDumpResources&, GameProcessCityScenes&,
        GameProcessStreamingEnvironmentData&,GameProcessStreamingEnvironment&,
        GameProcessPhysicalObjects&,GameSceneEffectResources&,float& farPlane,std::int32_t& lensFlareCount,
        void*& lensFlareRenderer) noexcept;

    void* LoadBinaryDump(const char*,GameApplicationBinaryDumpListener&,
        std::int32_t,NativeProcessSceneLoadingJob*)override;
    void* LoadBinaryDump(const char*,NativeGameApplicationWorldIdentity&,
        std::int32_t,NativeProcessSceneLoadingJob*)override;
    void* BinaryDumpScene(void*)override;
    void ConstructEnvironment(void*,void*,void*,const foundation::DataBlock&,const char*)override;
    void ConstructDiagnosticEffects(void*,foundation::DataBlock&)override;
    void RegisterBuiltinEffects()override;
    void LoadEffectPlugins(resources::EffectPrototypeRegistry&,const char*)override;
    void BindEffectPlugins(resources::EffectPrototypeRegistry&,physics::CollisionFxInterface&)override;
    std::int32_t LoadSceneFile(streaming::SceneRegistry&,const char*,std::int32_t)override;
    void SetFarClip(float)override;
    void ConstructSky(void*)override;
    void LoadSky(void*,const char*,std::uint32_t,std::int32_t)override;
    void ConfigureSceneEnvironment(const foundation::IniSection&)override;
    void LoadSunFlareTextures(const char*,std::uint32_t)override;
    void ConfigureSceneTransparency(streaming::StreamingScene*,const foundation::IniSection&)override;
    void LoadVisibilityClipMeshes(foundation::IniReader&)override;
    void ReleaseVisibilityClipMeshes()override;
    void SelectSunFlarePass(std::uint32_t)override;
    void ReleaseResourceCache()override;
    void ShutdownSceneResources()override;
    void InitializeSectorTree(NativeGameSectorTree&)override;
    std::int32_t LoadSectorTree(const char*,NativeGameSectorTree&,std::uint32_t,std::uint32_t)override;
    void UpdateSectorTree(NativeGameSectorNode*)override;
    NativeGameSectorNode* FindSectorNode(NativeGameSectorNode*,const char*)override;
    void DestroySectorTree(NativeGameSectorTree&)override;
    void* BuildSectors(NativeGameSectorGeometry&)override;
    void DestroySectors(void*)override;
    std::uint32_t LoadObjectPlacements(foundation::ByteInput&)override;
    void LoadFlareResources(foundation::ByteInput&,const NativeSceneFlareTextureMap&)override;
    std::uint32_t LoadDefinitions(foundation::DataBlock&,foundation::ByteInput&,const char*)override;
    void RegisterSpectatorObjectFactory()override;
    void AddPlacementClass(foundation::IniReader&)override;
    void LoadPlacements(const char*,bool,std::int32_t)override;
    void LoadRawPlacement(const foundation::IniSection&,const NativeScoreVector&,
        std::uint32_t,std::int32_t)override;
private:
    GameProcessBinaryDumpResources& dumps_;
    GameProcessCityScenes& scenes_;
    GameProcessStreamingEnvironmentData& environmentData_;
    GameProcessStreamingEnvironment& environment_;
    GameProcessPhysicalObjects& objects_;
    GameSceneEffectResources& effects_;
    float& farPlane_; //0092cfec
    std::int32_t& lensFlareCount_; //009a156c
    void*& lensFlareRenderer_; //009a1578
    std::uint32_t sunFlarePass_=0; //009b2640
};

class GameSceneEffectResources final {
public:
    GameSceneEffectResources(resources::GameResources&, GameProcessTextureResources&,
        GameProcessActorEngine&, GameProcessCarModelVisual&, GameProcessShaderLibrary&);
    ~GameSceneEffectResources();
    GameEffectPlugins& Plugins() noexcept;
    resources::GameResources& Resources() noexcept;
    void SelectShader(int index);
    void SetTexture(int index, int textureId);
    void Shutdown();
    void RegisterBuiltinEffects();
    resources::DefaultResourceFactories& Factories() noexcept;
    physics::CollisionFxInterface& CollisionEffects() noexcept;
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    std::unique_ptr<GameEffectPlugins> plugins_;
};
}
