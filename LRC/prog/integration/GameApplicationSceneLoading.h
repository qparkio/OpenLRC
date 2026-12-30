#pragma once
#include "GameApplicationStartup.h"
#include "GameApplicationWorld.h"
#include "GameIniFiles.h"
#include "include/native_shader_functions.h"
#include "recovery/game_resource_factories.h"
#include "core/CollisionFxInterface.h"
#include "gui/ScreenLog.h"
#include <cstddef>
#include <cstdint>

namespace dagor_native::shaders { struct ShaderMeshInputFace; }
struct NativeActorSceneRenderOwner;

namespace lrc::game {
struct NativeTrackCameraCatalog;
struct NativeGameMaterialSource;
struct NativeGameSectorNode;
struct NativeGameSectorTree;
struct NativeGameSceneNodeController;
struct NativeGameSceneNodeVisitor;
struct NativeGameSceneAnimationChannel;
struct NativeProcessSceneLoadingJob;
using NativeGameSceneAnimationLinks=ScoreNativeTable<NativeGameSceneAnimationChannel>;
struct NativeGameSceneRow {
    std::uint32_t keyLabelId; //+00,006d81d8 maps the file label index through Tree.nameIds
    std::uint32_t fileWord; //+04,file DWORD copied unchanged;00754470 compares this word
};
using NativeGameSceneRows=ScoreNativeTable<NativeGameSceneRow>;
struct NativeGameSceneNodeControllerMethods {
    void (__thiscall* deleteOwned)(NativeGameSceneNodeController*,std::uint32_t); //+00
    void (__thiscall* evaluateNode)(NativeGameSceneNodeController*,NativeGameSectorNode*); //+04,006d6fa6
};
struct NativeGameSceneNodeController {
    const NativeGameSceneNodeControllerMethods* methods;
};
struct NativeGameSceneNodeVisitorMethods {
    std::int32_t (__thiscall* visit)(NativeGameSceneNodeVisitor*,NativeGameSectorNode*); //+00,006d7255 compares EAX with -1 and1
};
struct NativeGameSceneNodeVisitor {
    const NativeGameSceneNodeVisitorMethods* methods;
};
struct NativeGameSectorTreeMethods {
    void (__thiscall* deleteOwned)(NativeGameSectorTree*,std::uint32_t); //+00
    NativeGameSceneRows* (__thiscall* sceneRowsForNode)(NativeGameSectorTree*,NativeGameSectorNode*); //+04,006d740c
};
// Borrowed prefixes used by43702c. These are the scene-file node/geometry,
// distinct from ActorGeometryNode, whose transform is at a different offset.
// Shared prefix of the mesh view supplied by the DAG scene loader.
struct NativeGameSectorGeometry {
    ScoreNativeTable<NativeScoreVector> positions;
    ScoreNativeTable<dagor_native::shaders::ShaderMeshInputFace> faces;
};
static_assert(offsetof(NativeGameSectorGeometry, faces) == 0x10);
struct NativeGameSectorObject;
struct NativeGameSectorObjectMethods {
    void (__thiscall* destroy)(NativeGameSectorObject*, std::uint32_t);
    std::uintptr_t unknown04;
    std::uint8_t (__thiscall* isClass)(NativeGameSectorObject*, std::uint32_t); //+08
    std::uintptr_t unknown0c;
};
struct NativeGameSectorObject {
    const NativeGameSectorObjectMethods* methods;
    NativeGameSectorGeometry* geometry; //+04, borrowed
};
struct NativeGameSectorNode {
    ScoreNativeTable<NativeGameSectorNode*> children; //+00,006d7240
    NativeGameSectorNode* parent; //+10
    NativeScoreTransform local; //+14..43
    NativeScoreTransform world; //+44..73
    NativeGameSceneAnimationLinks* animation; //+74,separate animation channels,006d8648
    NativeGameSceneNodeController* controller; //+78
    NativeGameSectorObject* object; //+7c
    NativeGameMaterialSource* material; //+80,common native reference prefix
    std::uint32_t flags; //+84,mask0x1 skips this node's calculation;loaded masks0x2/0x4/0x8
    const char* name; //+88,006e79cc/006e84d8
    char* script; //+8c,current string allocator owns this text
    std::int32_t identifier; //+90
    std::int32_t sceneRowsIndex; //+94,index into Tree.sceneRows;constructor sets -1
};
struct NativeGameSectorTree {
    const NativeGameSectorTreeMethods* methods; //+00,006d72d4
    NativeGameSectorNode* root; //+04
    ScoreNativeTable<std::int32_t> nameIds; //+08,key-label registry IDs,006d8150
    ScoreNativeTable<NativeGameSceneRows*> sceneRows; //+18,outer stride4;inner headers0x10 with rows8
};
// The native local listener has an inline0x30 DataBlock at+04. This semantic
// listener deliberately keeps the existing owning DataBlock separate; it must
// never be passed as an overlay of that old allocation.
class GameApplicationBinaryDumpListener {
public:
    std::uint32_t FloatingPointTarget() const; //004354e0
    std::uint32_t TargetMode() const; //00435500
    std::uint32_t UnusedWord(std::uint32_t) const noexcept; //0048fda8,+08/+0c
    std::uint32_t AcceptsScene(std::int32_t, std::uint32_t) const noexcept; //00435520,+10
    void UnusedTwoWords(std::uint32_t, std::uint32_t) const noexcept; //0070310c,+14/+20
    void PublishSky(std::int32_t, void*); //00435538,+18
    void AddScene(std::int32_t, streaming::StreamingScene*); //00435550,+1c; loader ignores EAX
    std::uint32_t ExtraBlock(std::int32_t, std::uint32_t, foundation::ByteInput&,
        const NativeSceneFlareTextureMap*); //00435580,+24; fourth word is the texture map
    std::uint32_t UnusedLastWord() const noexcept; //007ef7e8,+28
    foundation::DataBlock definitions;
};
struct GameApplicationSceneLoadingState {
    std::uint8_t& sceneShadowPolicy; //00934848,same PhysicalRuntime byte;not loading-complete/scene-ready
    std::uint8_t& configuredFog; //00930a70, distinct actual render switch0092d17c
    std::uint8_t& effectPluginsPending; //0092a664
    std::uint32_t& rendererFlags; //0092b7b0
    float& nearClip; //0092cffc
    float& bigSphereRadiusShort; //0092b5a0
    float& bigSphereRadiusLong; //0092b5a4
    float& bigSphereVisibilityShort; //0092b5a8
    float& bigSphereVisibilityLong; //0092b5ac
    float& smallSphereRadiusShort; //0093484c
    float& smallSphereRadiusLong; //00934850
    float& smallSphereVisibilityShort; //0092b5b0
    float& smallSphereVisibilityLong; //0092b5b4
    foundation::Vector2& farClipRange; //00934854..58
    std::uint8_t& sortTransparent; //0092b5bc
    NativeScoreString& sunFlareFilename; //00930a74, captured allocator00930a80
    std::uint8_t& physicsEnabled; //00930a84
    std::uint8_t& sideLights; //0092a77c, headlights use the Factory's0092a778
    void*& sectors; //00930a88; distinct World.visibility00930a04
    NativeScoreTransform& identityTransform; //009787c8, same renderer identity
    foundation::IniSection& emptyIniSection; //009b5638, existing semantic empty-section owner
    NativeScoreString& cameraDiagnostic; //009a1e30,same Engine camera-controller String
};
// Exact, still mandatory boundaries to frozen Engine owners. The concrete
// composition must preserve these calls; no successful fallback is provided.
struct GameApplicationSceneLoadingEngine {
    virtual ~GameApplicationSceneLoadingEngine() = default;
    virtual void* LoadBinaryDump(const char*, GameApplicationBinaryDumpListener&,
        std::int32_t resourceId, NativeProcessSceneLoadingJob* progress) = 0; //006bcebc,ECX name/EDX listener,RET08;null uses009a17a8
    virtual void* LoadBinaryDump(const char*, NativeGameApplicationWorldIdentity&,
        std::int32_t resourceId, NativeProcessSceneLoadingJob* progress) = 0; //same function and default job;not loader/release flags
    //Legacy host name:006bc0c4 returns registered texture-pack context at+40,
    //whose first two words are texture-ID pointer/count. This is NOT a scene.
    virtual void* BinaryDumpScene(void*) = 0; //ECX dump,RET0
    virtual void ConstructEnvironment(void* storage, void* controller, void* resourceContext,
        const foundation::DataBlock&, const char* sceneDirectory) = 0; //006a40d8,0x5c allocation
    virtual void ConstructDiagnosticEffects(void* storage, foundation::DataBlock&) = 0; //006a8094,0x14 allocation;publishes00930b80
    virtual void RegisterBuiltinEffects() = 0; //0068b948
    virtual void LoadEffectPlugins(resources::EffectPrototypeRegistry&, const char*) = 0; //00584094,RET04
    virtual void BindEffectPlugins(resources::EffectPrototypeRegistry&, physics::CollisionFxInterface&) = 0; //00584904
    virtual std::int32_t LoadSceneFile(streaming::SceneRegistry&, const char*, std::int32_t) = 0; //006a64a4,returns slot index
    virtual void SetFarClip(float) = 0; //0067e4f0,RET04
    virtual void ConstructSky(void*) = 0; //0065c884,0xdc score allocation
    virtual void LoadSky(void*, const char*, std::uint32_t, std::int32_t) = 0; //0065d060,RET0c
    virtual void ConfigureSceneEnvironment(const foundation::IniSection&) = 0; //006a1544,ECX section contents
    virtual void LoadSunFlareTextures(const char*, std::uint32_t) = 0; //006a76d8,ECX filename/EDX0
    virtual void ConfigureSceneTransparency(streaming::StreamingScene*, const foundation::IniSection&) = 0; //00664210,section on stack
    virtual void LoadVisibilityClipMeshes(foundation::IniReader&) = 0; //006c4394
    virtual void ReleaseVisibilityClipMeshes() = 0; //006c456c
    virtual void SelectSunFlarePass(std::uint32_t) = 0; //006a7158,ECX0
    virtual void ReleaseResourceCache() = 0; //006a088c
    virtual void ShutdownSceneResources() = 0; //006a69a0
    virtual void InitializeSectorTree(NativeGameSectorTree&) = 0; //006d72d4
    virtual std::int32_t LoadSectorTree(const char*, NativeGameSectorTree&, std::uint32_t, std::uint32_t) = 0; //006d6634,ECXname/EDXtree,RET08
    virtual void UpdateSectorTree(NativeGameSectorNode*) = 0; //006d6f88
    virtual NativeGameSectorNode* FindSectorNode(NativeGameSectorNode*, const char*) = 0; //006d71e8,RET04
    virtual void DestroySectorTree(NativeGameSectorTree&) = 0; //006d7308
    virtual void* BuildSectors(NativeGameSectorGeometry&) = 0; //006ac0ac
    virtual void DestroySectors(void*) = 0; //sector object's virtual+00,no stack args
    virtual std::uint32_t LoadObjectPlacements(foundation::ByteInput&) = 0; //0069a360,OPLS extra block
    virtual void LoadFlareResources(foundation::ByteInput&, const NativeSceneFlareTextureMap&) = 0; //006a7160
    virtual std::uint32_t LoadDefinitions(foundation::DataBlock&, foundation::ByteInput&, const char*) = 0; //00682960,REpr extra block
    virtual void RegisterSpectatorObjectFactory() = 0; //00699ba0, factory00930720 in canonical009a1510
    virtual void AddPlacementClass(foundation::IniReader&) = 0; //00699c58,ECX reader
    virtual void LoadPlacements(const char*, bool saveNames, std::int32_t resourceId) = 0; //00699e58,RET08
    virtual void LoadRawPlacement(const foundation::IniSection&, const NativeScoreVector&,
        std::uint32_t flags, std::int32_t resourceId) = 0; //0069a28c,RET08
};
class GameApplicationSceneLoadingServices {
public:
    GameApplicationSceneLoadingServices(GameApplicationSceneLoadingState state,
        GameApplicationStartupServices& startup, GameApplicationSceneServices& scene,
        GameApplicationWorldServices& world, GameApplicationSceneLoadingEngine& engine,
        dagor_native::shaders::ShaderFunctionRuntime& shaderFunctions,
        resources::DefaultResourceFactories& factories, physics::CollisionFxInterface& collisionEffects,
        gui::ScreenLog& screenLog) noexcept
        : state(state), startup(startup), scene(scene), world(world), engine(engine),
          shaderFunctions(shaderFunctions), factories(factories), collisionEffects(collisionEffects), screenLog(screenLog) {}
    ~GameApplicationSceneLoadingServices();
    void Activate();
    void Deactivate() noexcept;
    static GameApplicationSceneLoadingServices& Required();
    void InitializeStorage(); //004362a7..00436344, String00930a74 +00436a48 exit
    void InitializeScene(); //0042f328,scene module00930acc
    void ShutdownScene(); //0043137c,same module's dump word00930adc
    GameApplicationSceneLoadingState state;
    GameApplicationStartupServices& startup;
    GameApplicationSceneServices& scene;
    GameApplicationWorldServices& world;
    GameApplicationSceneLoadingEngine& engine;
    dagor_native::shaders::ShaderFunctionRuntime& shaderFunctions;
    resources::DefaultResourceFactories& factories;
    physics::CollisionFxInterface& collisionEffects; //same native009a178c
    gui::ScreenLog& screenLog;
};
const char* BinarySceneFilename(foundation::IniReader&); //00430adc,ECX reader
void __fastcall LoadGameGroundDump(const foundation::IniSection* unusedSection, const char* filename,
    const NativeScoreVector* unusedLeafSize, std::int32_t unusedLevels); //00436f74,RET08
void __fastcall LoadGameSectors(const char*); //0043702c
void ClearGameSectors(); //0043151c
std::uint32_t LoadGameSectorsBlock(foundation::ByteInput&); //00435708
void __fastcall LoadGameScenePlacements(foundation::IniReader&); //00430bc4
void __fastcall InitializeGameSceneSpectators(foundation::IniReader&); //004273f0
void __fastcall AttachGameSceneProjectorRenderer(streaming::StreamingScene*, void* unusedEDX,
    NativeActorSceneRenderOwner*); //00660b3c,ECX scene/stack renderer,RET04
}
static_assert(sizeof(lrc::game::NativeGameSceneRow)==8);
static_assert(offsetof(lrc::game::NativeGameSceneRow,keyLabelId)==0);
static_assert(offsetof(lrc::game::NativeGameSceneRow,fileWord)==4);
static_assert(sizeof(lrc::game::NativeGameSceneRows)==0x10);
static_assert(offsetof(lrc::game::NativeGameSceneRows,count)==4);
static_assert(offsetof(lrc::game::NativeGameSceneRows,entries)==8);
static_assert(offsetof(lrc::game::NativeGameSceneRows,allocator)==0x0c);
static_assert(sizeof(lrc::game::NativeGameSceneNodeControllerMethods)==8);
static_assert(offsetof(lrc::game::NativeGameSceneNodeControllerMethods,deleteOwned)==0);
static_assert(offsetof(lrc::game::NativeGameSceneNodeControllerMethods,evaluateNode)==4);
static_assert(sizeof(lrc::game::NativeGameSceneNodeController)==4);
static_assert(offsetof(lrc::game::NativeGameSceneNodeController,methods)==0);
static_assert(sizeof(lrc::game::NativeGameSceneNodeVisitorMethods)==4);
static_assert(offsetof(lrc::game::NativeGameSceneNodeVisitorMethods,visit)==0);
static_assert(sizeof(lrc::game::NativeGameSceneNodeVisitor)==4);
static_assert(offsetof(lrc::game::NativeGameSceneNodeVisitor,methods)==0);
static_assert(sizeof(lrc::game::NativeGameSectorTreeMethods)==8);
static_assert(offsetof(lrc::game::NativeGameSectorTreeMethods,deleteOwned)==0);
static_assert(offsetof(lrc::game::NativeGameSectorTreeMethods,sceneRowsForNode)==4);
static_assert(sizeof(lrc::game::NativeGameSectorTree)==0x28);
static_assert(offsetof(lrc::game::NativeGameSectorTree,methods)==0);
static_assert(offsetof(lrc::game::NativeGameSectorTree,root)==4);
static_assert(offsetof(lrc::game::NativeGameSectorTree,nameIds)==8);
static_assert(offsetof(lrc::game::NativeGameSectorTree,sceneRows)==0x18);
static_assert(offsetof(lrc::game::NativeGameSectorNode,children)==0);
static_assert(offsetof(lrc::game::NativeGameSectorNode,parent)==0x10);
static_assert(offsetof(lrc::game::NativeGameSectorNode,local)==0x14);
static_assert(offsetof(lrc::game::NativeGameSectorNode,world)==0x44);
static_assert(offsetof(lrc::game::NativeGameSectorNode,animation)==0x74);
static_assert(offsetof(lrc::game::NativeGameSectorNode,controller)==0x78);
static_assert(offsetof(lrc::game::NativeGameSectorNode,object)==0x7c);
static_assert(offsetof(lrc::game::NativeGameSectorNode,material)==0x80);
static_assert(offsetof(lrc::game::NativeGameSectorNode,flags)==0x84);
static_assert(offsetof(lrc::game::NativeGameSectorNode,name)==0x88);
static_assert(offsetof(lrc::game::NativeGameSectorNode,script)==0x8c);
static_assert(offsetof(lrc::game::NativeGameSectorNode,identifier)==0x90);
static_assert(offsetof(lrc::game::NativeGameSectorNode,sceneRowsIndex)==0x94);
static_assert(sizeof(lrc::game::NativeGameSectorNode)==0x98);
static_assert(sizeof(lrc::game::NativeGameSectorObjectMethods)==0x10);
