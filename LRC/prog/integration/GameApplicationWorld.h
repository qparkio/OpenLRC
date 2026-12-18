#pragma once
#include "GameApplicationScene.h"
#include "game/GameVehicleGroundTrace.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeGameShaderScene;
struct NativeSceneFlareTextureMap;
struct NativeGameApplicationWorldIdentity;
std::uint32_t __fastcall baseExtraBlock(NativeGameApplicationWorldIdentity*, void*, std::int32_t,
    std::uint32_t, foundation::ByteInput*, const NativeSceneFlareTextureMap*);
std::uint32_t __fastcall derivedExtraBlock(NativeGameApplicationWorldIdentity*, void*, std::int32_t,
    std::uint32_t, foundation::ByteInput*, const NativeSceneFlareTextureMap*);
struct NativeGameApplicationWorldMethods {
    std::uint32_t (__thiscall* floatingPointTarget)(NativeGameApplicationWorldIdentity*); //+00,base7ef7e8/derived4354e0
    std::uint32_t (__thiscall* targetMode)(NativeGameApplicationWorldIdentity*); //+04,base806bbc/derived435500
    std::uint32_t (__thiscall* unusedWord)(NativeGameApplicationWorldIdentity*, std::uint32_t); //+08,48fda8 RET4 returns0
    std::uint32_t (__thiscall* environmentValue)(NativeGameApplicationWorldIdentity*, std::uint32_t); //+0c,42e398
    std::uint32_t (__thiscall* acceptsScene)(NativeGameApplicationWorldIdentity*, std::int32_t, std::uint32_t); //+10,42e3b0
    void (__thiscall* unused14)(NativeGameApplicationWorldIdentity*, std::uint32_t, std::uint32_t); //+14,70310c RET8
    void (__thiscall* publishSky)(NativeGameApplicationWorldIdentity*, std::int32_t, void*); //+18,42e3b8
    std::int32_t (__thiscall* addScene)(NativeGameApplicationWorldIdentity*, std::int32_t, streaming::StreamingScene*); //+1c,42e3cc
    void (__thiscall* unused20)(NativeGameApplicationWorldIdentity*, std::uint32_t, std::uint32_t); //+20,70310c RET8
    std::uint32_t (__thiscall* extraBlock)(NativeGameApplicationWorldIdentity*, std::int32_t, std::uint32_t,
        foundation::ByteInput*, const NativeSceneFlareTextureMap*); //+24,42e3e0/439254 RET10
    std::uint32_t (__thiscall* unused28)(NativeGameApplicationWorldIdentity*); //+28,7ef7e8 RET0 returns0
    void (__thiscall* removeScene)(NativeGameApplicationWorldIdentity*, std::int32_t); //+2c,43771c/439608
    float (__thiscall* environmentScalar)(NativeGameApplicationWorldIdentity*, std::uint32_t); //+30,437700
    void (__thiscall* clearScenes)(NativeGameApplicationWorldIdentity*); //+34,4376f4/4395d4
};
//Only the native identity is represented here. The native embedded SceneRegistry
//at+04 is the existing semantic Engine owner below; it is never overlaid on a
//C++ registry. Native fields beyond the identity are borrowed separately.
struct NativeGameApplicationWorldIdentity { const NativeGameApplicationWorldMethods* methods; };
struct NativeGameApplicationWorldState {
    NativeGameApplicationWorldIdentity& identity; //00930980
    streaming::SceneRegistry& scenes; //00930984, same GameApplicationSceneServices
    void*& sky; //009309bc, original ShaderScene owner
    NativeScoreVector& skyPosition; //009309c0..c8
    void*& sceneController; //009309cc, same SceneServices
    void*& environment; //009309d0, same SceneServices
    void*& binaryDump; //009309d4, borrowed Engine level-dump owner
    NativeScoreProfileBlock*& streamConfiguration; //009309d8, semantic DataBlock handle
    const char*& streamName; //009309dc, live only during binary callback loading
    NativeVehicleGroundMeshes& groundMeshes; //009309e0, same GameVehicleFactory.state
    ScoreNativeTable<std::int32_t>& groundResourceIds; //009309f0, parallel native Tab
    std::int32_t& groundRevision; //00930a00, same GameVehicleFactory.state
    void*& visibility; //00930a04, Engine PVIS owner
};
struct GameApplicationWorldEngine {
    virtual ~GameApplicationWorldEngine() = default;
    virtual void* CreateSceneController() = 0; //006d2c8c, actual allocation0x34
    virtual void BindSceneController(void*, NativeGameApplicationWorldIdentity&) = 0; //controller virtual+04
    virtual void ShutdownSceneController(void*) = 0; //controller virtual+18
    virtual void DestroySceneController(void*) = 0; //controller virtual+00, no stack args
    virtual void InitializeGroundRegistry(NativeVehicleGroundMeshes&, ScoreNativeTable<std::int32_t>&,
        std::int32_t&) = 0; //006d4e90, same canonical ground owner
    virtual void DestroyGroundRegistry(NativeVehicleGroundMeshes&, ScoreNativeTable<std::int32_t>&,
        std::int32_t&) = 0; //006d4ce8
    virtual void ClearGroundRegistry(NativeVehicleGroundMeshes&, ScoreNativeTable<std::int32_t>&,
        std::int32_t&) = 0; //006d49dc
    virtual void RemoveGroundResource(NativeVehicleGroundMeshes&, ScoreNativeTable<std::int32_t>&,
        std::int32_t&, std::int32_t resourceId) = 0; //006d4a90
    virtual std::int32_t LoadGroundResource(NativeVehicleGroundMeshes&, ScoreNativeTable<std::int32_t>&,
        std::int32_t&, foundation::ByteInput&, std::int32_t resourceId) = 0; //006d4c98
    virtual void ClearSceneRegistry(streaming::SceneRegistry&) = 0; //006a67dc, retain registry owner
    virtual void DestroyEnvironment(void*) = 0; //006a56c4, destructor body borrowed
    virtual std::uint32_t EnvironmentValue(void*, std::uint32_t) = 0; //006a59c8
    virtual float EnvironmentScalar(void*, std::uint32_t) = 0; //006a61f0
    virtual void DestroySky(void*) = 0; //0065cc0c
    virtual void ReleaseBinaryDump(void*, std::uint32_t flags) = 0; //006bc0d0
    virtual void SeekInputRelative(foundation::ByteInput&, std::int32_t) = 0; //input virtual+14
    virtual void* LoadVisibility(foundation::ByteInput&) = 0; //006b06b4
    virtual void DestroyVisibility(void*) = 0; //visibility virtual+00
    //The concrete existing scene host exposes its actual ShaderScene payload;
    //this does not cast the semantic StreamingScene to a native layout.
    virtual NativeGameShaderScene& ShaderScene(streaming::StreamingScene&) = 0;
};
class GameApplicationWorldServices {
public:
    GameApplicationWorldServices(NativeGameApplicationWorldState state,
        GameFoundationBridge& foundation, GameApplicationWorldEngine& engine,
        foundation::LifecycleExitRegistration exits) noexcept
        : state(state), foundation(foundation), engine(engine), exits(exits) {}
    ~GameApplicationWorldServices();
    void Activate();
    void Deactivate() noexcept;
    static GameApplicationWorldServices& Required();
    void Initialize(); //004360bc world constructor slice
    void Destroy(); //00436940 static lifetime body
    void ReleaseCurrentLevel(); //world base release sequence shared with0043137c/0042f328
    std::uint32_t LoadExtraBlock(std::int32_t resourceId, std::uint32_t tag,
        foundation::ByteInput&, bool derived); //0042e3e0/00439254
    void RemoveScene(std::int32_t resourceId, bool derived); //0043771c/00439608
    void ClearScenes(bool derived); //004376f4/004395d4
    void DestroyEnvironment(void*, std::uint32_t); //0042df78 deleting adapter
    void DestroySky(void*, std::uint32_t); //0042df98 deleting adapter
    NativeGameApplicationWorldState state;
    GameFoundationBridge& foundation;
    GameApplicationWorldEngine& engine;
    foundation::LifecycleExitRegistration exits;
private:
    void DestroyBase(); //004367b4, after writing base table
    void ReadStreamConfiguration(foundation::ByteInput&);
};
void LoadGameLighting2DBlock(foundation::ByteInput&); //00423708, projector.cpp LightGrid2D owner009306a0
void ClearGameLighting2D(); //004231ec, same lighting owner
void GameWorldSceneStatistics(std::int32_t* scenes,std::int32_t* lightmaps,std::int32_t* objects); //0043954c
struct NativeGameWorldSceneView {
    streaming::StreamingScene* const* entries; //borrowed0093098c
    std::int32_t count; //00930988
};
NativeGameWorldSceneView* __fastcall SnapshotGameWorldScenes(NativeGameWorldSceneView*,void* unusedEDX); //0043572c
static_assert(sizeof(NativeGameWorldSceneView)==8);
static_assert(sizeof(NativeGameApplicationWorldIdentity) == 4);
static_assert(sizeof(NativeGameApplicationWorldMethods) == 0x38);
static_assert(offsetof(NativeGameApplicationWorldMethods, extraBlock) == 0x24);
static_assert(offsetof(NativeGameApplicationWorldMethods, clearScenes) == 0x34);
}
