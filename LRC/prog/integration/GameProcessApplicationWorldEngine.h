#pragma once
#include "GameApplicationWorld.h"
#include "GameProcessBinaryDumpResources.h"
#include <memory>

namespace lrc::game {
class GameProcessScenePreparation;
class GameProcessPortalVisibility;
class GameProcessStreamingEnvironmentData;
class GameProcessStreamingEnvironment;

//One explicit native/semantic identity map belongs to the actual full scene
//provider. This bridge must implement real00661238/00661F60/0066314C as well
//as ctor/read/warmup/dtor. A member DATA view cannot satisfy validation.
class GameApplicationWorldSceneHost:public streaming::StreamingSceneHost {
public:
    virtual void ValidateBorrowedOwners(GameProcessFoundation&,
        resources::ManagedTextureManager&,resources::ResourceLoadingRuntime&)const=0;
    virtual NativeGameShaderScene& NativeScene(streaming::StreamingScene&)=0;
    //Pure address lookup; an externally destroyed pointer may be supplied.
    virtual streaming::StreamingScene* FindIdentity(const NativeGameShaderScene*)const noexcept=0;
};

//Concrete prog composition of existing native controller/ground/environment/
//PVIS/DBLD endpoints. It owns ONE semantic SceneRegistry and an exit ticket;
//all original BSS cells and resource owners are borrowed. Cold construction
//publishes no World table. InitializeWorld requires the genuine complete
//scene provider/host, then executes existing004360BC through that same graph.
class GameProcessApplicationWorldEngine final:public GameApplicationWorldEngine,
    public GameBinaryDumpWorldDispatch {
public:
    GameProcessApplicationWorldEngine(GameProcessFoundation&,
        resources::ManagedTextureManager&,resources::ResourceLoadingRuntime&,
        GameProcessSceneController&,GameProcessStreamingEnvironmentData&,
        GameProcessStreamingEnvironment&,GameProcessBinaryDumpResources&,
        GameProcessScenePreparation&,GameProcessPortalVisibility&,
        GameBinaryDumpSceneProvider&,GameApplicationWorldSceneHost&);
    ~GameProcessApplicationWorldEngine();
    GameProcessApplicationWorldEngine(const GameProcessApplicationWorldEngine&)=delete;
    GameProcessApplicationWorldEngine& operator=(const GameProcessApplicationWorldEngine&)=delete;

    streaming::SceneRegistry& Registry()noexcept;
    foundation::LifecycleExitRegistration WorldExitRegistration()noexcept;
    void InitializeWorld(GameApplicationWorldServices&);
    void ReleaseCurrentLevel(); //retains controller/native ground storage
    void Shutdown(); //derived ground, then base original release/destruction
    bool Initialized()const noexcept; //storage lifetime only, NOT World/race ready

    //World.sky is a raw native0xDC pointer. The renderer's semantic sky cell
    //cannot alias it. The frame owner must synchronize this explicit sidecar
    //after publications/controller update and before drawing the background.
    void SynchronizeSkyIdentity();
    streaming::StreamingScene*& RenderSkyIdentity()noexcept;

    void* CreateSceneController()override;
    void BindSceneController(void*,NativeGameApplicationWorldIdentity&)override;
    void ShutdownSceneController(void*)override; //+18 Clear, not final Shutdown
    void DestroySceneController(void*)override;
    void InitializeGroundRegistry(NativeVehicleGroundMeshes&,ScoreNativeTable<std::int32_t>&,std::int32_t&)override;
    void DestroyGroundRegistry(NativeVehicleGroundMeshes&,ScoreNativeTable<std::int32_t>&,std::int32_t&)override;
    void ClearGroundRegistry(NativeVehicleGroundMeshes&,ScoreNativeTable<std::int32_t>&,std::int32_t&)override;
    void RemoveGroundResource(NativeVehicleGroundMeshes&,ScoreNativeTable<std::int32_t>&,std::int32_t&,std::int32_t)override;
    std::int32_t LoadGroundResource(NativeVehicleGroundMeshes&,ScoreNativeTable<std::int32_t>&,std::int32_t&,foundation::ByteInput&,std::int32_t)override;
    void ClearSceneRegistry(streaming::SceneRegistry&)override;
    void DestroyEnvironment(void*)override; //BODY only; caller frees borrowed0x5C
    std::uint32_t EnvironmentValue(void*,std::uint32_t)override;
    float EnvironmentScalar(void*,std::uint32_t)override;
    void DestroySky(void*)override; //BODY only; provider flags0 transfers0xDC
    void ReleaseBinaryDump(void*,std::uint32_t)override;
    void SeekInputRelative(foundation::ByteInput&,std::int32_t)override;
    void* LoadVisibility(foundation::ByteInput&)override;
    void DestroyVisibility(void*)override;
    NativeGameShaderScene& ShaderScene(streaming::StreamingScene&)override;

    void ValidateBorrowedOwners(GameProcessFoundation&,resources::ManagedTextureManager&,
        resources::ResourceLoadingRuntime&)const override;
    void ValidateWorld(NativeGameApplicationWorldIdentity&)const override;
    void ValidateExtraBlock(NativeGameApplicationWorldIdentity&,std::int32_t,const NativeCityDbldBlock&)const override;
    void UndoPublication(NativeGameApplicationWorldIdentity&,std::int32_t,NativeGameShaderScene&,bool sky)override;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
