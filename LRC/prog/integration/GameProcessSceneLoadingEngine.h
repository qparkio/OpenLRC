#pragma once
#include "GameApplicationSceneLoading.h"
#include <cstdint>
#include <memory>

namespace lrc::game {
class GameProcessBinaryDumpResources;
class GameProcessStreamingEnvironmentData;
class GameProcessStreamingEnvironment;
class GameProcessPhysicalObjects;

//Concrete GameApplicationSceneLoadingEngine for the path the ORIGINAL executes
//on the Moscow scene: InitializeScene0042f328 -> loadStandardScene with
//[scene]streaming_scene -> 006bcebc(World variant) -> 006bc0c4 -> 006a40d8,
//plus 0067e4f0, 006c4394/006c456c, 006a7158, 00699c58 and the shutdown pair
//006a088c/006a69a0. Dynamic evidence: tools/trace/FINDINGS_20261011.md (every
//address was hooked in the original and counted). Every other endpoint was
//never reached by the original on this scene; it throws a named logic_error
//instead of reporting a fabricated success, so a different scene fails loudly.
class GameProcessSceneLoadingEngine final:public GameApplicationSceneLoadingEngine {
public:
    GameProcessSceneLoadingEngine(GameProcessBinaryDumpResources&,
        GameProcessStreamingEnvironmentData&,GameProcessStreamingEnvironment&,
        GameProcessPhysicalObjects&,float& farPlane,std::int32_t& lensFlareCount,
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
    GameProcessStreamingEnvironmentData& environmentData_;
    GameProcessStreamingEnvironment& environment_;
    GameProcessPhysicalObjects& objects_;
    float& farPlane_; //0092cfec
    std::int32_t& lensFlareCount_; //009a156c
    void*& lensFlareRenderer_; //009a1578
    std::uint32_t sunFlarePass_=0; //009b2640
    std::uint8_t visibilityClipUse_=0; //0092d2b4
    std::uint8_t visibilityClipEnable_=0; //009a1864
    std::uint8_t visibilityClipZTest_=1; //0092d2a8
};

//InitializeScene's effect-plugin branch (effectPluginsPending, 0092a664) needs the
//semantic DefaultResourceFactories and CollisionFxInterface. Those depend on a
//texture codec and a dynamic-buffer host that the process does not compose yet.
//These hosts throw when used, so the branch fails loudly instead of succeeding.
class GameUnavailableEffectOwners final {
public:
    explicit GameUnavailableEffectOwners(resources::GameResources&);
    ~GameUnavailableEffectOwners();
    GameUnavailableEffectOwners(const GameUnavailableEffectOwners&)=delete;
    GameUnavailableEffectOwners& operator=(const GameUnavailableEffectOwners&)=delete;
    resources::DefaultResourceFactories& Factories() noexcept;
    physics::CollisionFxInterface& CollisionEffects() noexcept;
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}
