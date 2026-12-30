#pragma once

#include "game/GamePlayerActors.h"
#include "recovery/foundation_datablock.h"
#include "recovery/foundation_file_streams.h"
#include <cstdint>
namespace dagor::script { class NativeModuleLoader; class NativeModuleRegistry; }
namespace lrc::foundation { class EngineClock; }
namespace lrc::resources { class ManagedTextureManager; }
namespace dagor_native::dx9 { struct InitializingDriver; struct MatrixTransform; }
namespace dagor_native::shaders { struct RenderElementCache; }

// Borrowed DObject prefix. Its dispatch table is the actual object's native
// table, not the vtable of foundation::DObject's semantic owning class.
struct NativeActorReferenceObject;
struct NativeActorReferenceMethods {
    void (__thiscall* destroy)(NativeActorReferenceObject*, std::uint32_t); // +00
    std::uintptr_t unknown04[3];
    std::uint8_t (__thiscall* isClass)(NativeActorReferenceObject*, std::uint32_t); // +10
    const char* (__thiscall* className)(NativeActorReferenceObject*); // +14
};
struct NativeActorReferenceObject {
    const NativeActorReferenceMethods* methods;
    std::int32_t references;
    std::uint32_t flags;
};

struct NativeActorSequenceItem {
    NativeActorAnimationNode* node;
    float remaining;
    float overlap;
    std::uint32_t flags;
};
struct NativeActorSequence {
    ScoreNativeTable<NativeActorSequenceItem> items; // +00
    std::int32_t mode; // +10
    float blendStartTime; // +14
};
struct NativeActorAnimationNodeMethods {
    NativeActorReferenceMethods reference; // +00..17
    std::uint32_t (__thiscall* query18)(NativeActorAnimationNode*, std::uint32_t); // +18, observed base returns0
    void (__thiscall* evaluate)(NativeActorAnimationNode*, NativeActorAnimationState*,
                                float, struct NativeActorBlendContext*); // +1c
    void (__thiscall* initialize)(NativeActorAnimationNode*, NativeActorAnimationState*); // +20
    std::uint8_t (__thiscall* contains)(NativeActorAnimationNode*, NativeActorAnimationState*,
                                      NativeActorAnimationNode*); // +24
    float (__thiscall* duration)(NativeActorAnimationNode*, NativeActorAnimationState*); // +28
    void (__thiscall* setNormalizedTime)(NativeActorAnimationNode*, NativeActorAnimationState*, float); // +2c
    float (__thiscall* normalizedTime)(NativeActorAnimationNode*, NativeActorAnimationState*); // +30
    void (__thiscall* resetTime)(NativeActorAnimationNode*, NativeActorAnimationState*, float); // +34
    float (__thiscall* timeToSync)(NativeActorAnimationNode*, NativeActorAnimationState*, float); // +38
    void (__thiscall* resume)(NativeActorAnimationNode*, NativeActorAnimationState*, std::uint8_t); // +3c
    std::uint8_t (__thiscall* hasTag)(NativeActorAnimationNode*, NativeActorAnimationState*, std::int32_t); // +40
};
struct NativeActorAnimationNode {
    const NativeActorAnimationNodeMethods* methods;
    std::int32_t references; // +04
    std::uint32_t flags; // +08, reference tracing flag1
};
// Only Sequence/FIFO share the following derived shape. Other controllers
// start different tables/fields at+0c and must not be read through this view.
struct NativeActorSequenceController {
    NativeActorAnimationNode node;
    std::int32_t sequenceParameter; // +0c, Sequence005a5834/FIFO005a5f8c
    std::int32_t globalTimeParameter; // +10
};
struct NativeActorPostBlendNode;
struct NativeActorPostBlendNodeMethods {
    NativeActorAnimationNodeMethods node; // +00..40, native postblend base hierarchy
    const char* (__thiscall* kind)(NativeActorReferenceObject*); // +44
    void (__thiscall* bindTree)(NativeActorPostBlendNode*, NativeActorAnimationState*,
                              struct NativeActorGeometryTree*); // +48
    void (__thiscall* apply)(NativeActorPostBlendNode*, NativeActorAnimationState*, float,
                            struct NativeActorGeometryTree*); // +4c, RET0c
};
struct NativeActorPostBlendNode {
    const NativeActorPostBlendNodeMethods* methods;
    std::int32_t references;
    std::uint32_t flags;
    NativeActorAnimationGraph* graph; // +0c, borrowed
    std::int32_t weightSlot; // +10, written AFTER context registration
};
struct NativeActorEngineChannelMethods {
    std::int32_t (__thiscall* event)(const NativeActorEngineChannelMethods**, std::int32_t,
                                    NativeActorAnimationNode*, std::int32_t, std::int32_t); // +00
};
struct NativeActorAnimationStateMethods {
    void (__thiscall* setFlags)(NativeActorAnimationState*, std::int32_t, std::int32_t, std::int32_t); // +00
    std::int32_t (__thiscall* maskedFlags)(NativeActorAnimationState*, std::int32_t, std::int32_t); // +04
    float (__thiscall* getFloat)(NativeActorAnimationState*, std::int32_t); // +08
    void (__thiscall* setFloat)(NativeActorAnimationState*, std::int32_t, float); // +0c
    std::int32_t (__thiscall* timeScale)(NativeActorAnimationState*, std::int32_t); // +10
    void (__thiscall* bindTimeScale)(NativeActorAnimationState*, std::int32_t, std::int32_t); // +14
    std::uint32_t (__thiscall* getBits18)(NativeActorAnimationState*, std::int32_t); // +18
    void (__thiscall* setBits1c)(NativeActorAnimationState*, std::int32_t, std::uint32_t); // +1c
    std::uint32_t (__thiscall* getBits20)(NativeActorAnimationState*, std::int32_t); // +20
    void (__thiscall* setBits24)(NativeActorAnimationState*, std::int32_t, std::uint32_t); // +24
    std::uint32_t* (__thiscall* inlineWords)(NativeActorAnimationState*, std::int32_t); // +28
    std::uint32_t (__thiscall* getBits2c)(NativeActorAnimationState*, std::int32_t); // +2c
    void (__thiscall* setBits30)(NativeActorAnimationState*, std::int32_t, std::uint32_t); // +30
    NativeActorSequence* (__thiscall* sequence)(NativeActorAnimationState*, std::int32_t); // +34
    std::int32_t (__thiscall* event)(NativeActorAnimationState*, std::int32_t,
                                   NativeActorAnimationNode*, std::int32_t, std::int32_t); // +38
    void (__thiscall* initialize)(NativeActorAnimationState*); // +3c
    void (__thiscall* setEventHandler)(NativeActorAnimationState*, const NativeActorEngineChannelMethods**); // +40
    void (__thiscall* update)(NativeActorAnimationState*, float); //+44,005b9728
    struct NativeActorStateCell* (__thiscall* capture)(NativeActorAnimationState*); //+48,005b9a5c
    void (__thiscall* restore)(NativeActorAnimationState*, const struct NativeActorStateCell*); //+4c,005b9c8c
    void (__thiscall* releaseCapture)(NativeActorAnimationState*, struct NativeActorStateCell*); //+50,005b9ec8
};
struct NativeActorAnimationState { const NativeActorAnimationStateMethods* methods; };
struct NativeActorStateCell {
    std::uint16_t flags;
    std::int16_t timeScale;
    union { std::uint32_t bits; float real; NativeActorSequence* sequence; } value;
};
struct NativeActorStateStorage {
    NativeActorAnimationState state; // +00, real table009e3a20
    NativeActorAnimationGraph* graph; // +04, borrowed
    lrc::foundation::NameMap32* names; // +08, graph+a8
    ScoreNativeTable<std::int32_t>* types; // +0c, graph+c4
    const NativeActorEngineChannelMethods** handler; // +10, borrowed subobject address
    ScoreNativeTable<NativeActorStateCell> cells; // +14
    ScoreNativeTable<std::int32_t> timers; // +24
    ScoreNativeTable<std::int32_t> sequences; // +34
    ScoreNativeTable<std::int32_t> fifos; // +44
    std::int32_t globalTimeParameter; // +54, graph+a4
};

struct NativeActorGeometryNode {
    void* childData; // +00, packed child-list data rebased by00703678
    std::int32_t childCount; // +04
    NativeActorGeometryNode* parent; // +08
    NativeScoreTransform local; // +0c
    NativeScoreTransform world; // +3c
    const char* name; // +6c
};
struct NativeActorGeometryTree {
    void* allocation; // +00, owns nodes and their name bytes
    std::int32_t byteSize; // +04
    NativeActorGeometryNode* nodes; // +08
    std::int32_t count; // +0c
    std::int32_t invalidated; // +10, ctor=-1
};
struct NativeActorSceneInstance;
struct NativeActorSceneLevel;
struct NativeActorSceneLevelMethods {
    NativeActorReferenceMethods reference;
    std::uintptr_t unknown18[3];
    void (__thiscall* prepareInstance)(NativeActorSceneLevel*, NativeActorSceneInstance*); //+24
    void (__thiscall* submitInstance)(NativeActorSceneLevel*, NativeActorSceneInstance*, std::uint32_t); //+28
    void (__thiscall* submitSecondaryInstance)(NativeActorSceneLevel*, NativeActorSceneInstance*, std::uint32_t); //+2c
};
struct NativeActorSceneLevel { const NativeActorSceneLevelMethods* methods; };
struct NativeActorSceneLevelRecord { NativeActorSceneLevel* level; float maximumDistance; }; //native stride8
struct NativeActorSceneResource {
    NativeActorReferenceObject reference;
    std::uint32_t preserved0c;
    std::int32_t levelCount; // +10; instance node count comes from names+10
    NativeActorSceneLevelRecord* sceneLevels; // +14, first referenced object in instance ctor
    std::uint32_t preserved18;
    lrc::foundation::NameMap32* names; // +1c, referenced
};
struct NativeActorSceneWithTree {
    NativeActorReferenceObject reference;
    NativeActorSceneResource* scene; // +0c, borrowed by0059fe68 before Ptr assignment
    NativeActorGeometryTree tree; // +10
};
struct NativeActorSceneInstance;
struct NativeActorSceneInstanceNode {
    NativeScoreTransform local; // +00, native ctor identity
    NativeScoreTransform world; // +30, native ctor zero
    std::uint32_t presentationWords[15]; // +60..98, native ctor zero
    std::uint8_t enabled; // +9c, native ctor1
    std::uint8_t preserved9d[3];
};
struct NativeActorSceneRenderOwner;
struct NativeActorSceneBounds { NativeScoreVector center; float radius; };
struct NativeActorBoundsResult { NativeScoreVector center; float radius, squaredRadius; }; //0059d828
struct NativeActorSceneRenderOwnerMethods {
    std::uint32_t (__thiscall* dispatch00)(NativeActorSceneRenderOwner*, const NativeActorSceneBounds*, std::uint32_t); //RET8
    void (__thiscall* flag04)(NativeActorSceneRenderOwner*, std::uint8_t); //RET4
    void (__thiscall* flag08)(NativeActorSceneRenderOwner*, std::uint8_t); //RET4
    void (__thiscall* release)(NativeActorSceneRenderOwner*); //+0c
};
struct NativeActorSceneRenderOwner { const NativeActorSceneRenderOwnerMethods* methods; };
struct NativeActorSceneInstanceMethods {
    std::uint32_t (__thiscall* dispatch00)(NativeActorSceneInstance*, const NativeActorSceneBounds*, std::uint32_t); //0041b3d4
    void (__thiscall* flag04)(NativeActorSceneInstance*, std::uint8_t); //0041b3f0
    void (__thiscall* flag08)(NativeActorSceneInstance*, std::uint8_t); //0041e794
    void (__thiscall* releaseRenderOwner)(NativeActorSceneInstance*); //005140b4
    const NativeScoreTransform* (__thiscall* localMatrix)(NativeActorSceneInstance*, std::int32_t); //+10,0068d09c
    const NativeScoreTransform* (__thiscall* nodeMatrix)(NativeActorSceneInstance*, std::int32_t); //+14,0068d0cc
    const NativeActorPresentationData* (__thiscall* presentation)(NativeActorSceneInstance*); //+18,0041b408
    float (__thiscall* auxiliaryValue)(NativeActorSceneInstance*, std::int32_t); //+1c,0068d100
    void (__thiscall* destroy)(NativeActorSceneInstance*, std::uint32_t); // +20
    void (__thiscall* setLocalMatrix)(NativeActorSceneInstance*, std::int32_t, const NativeScoreTransform*); //+24
    std::uint8_t (__thiscall* lightingPosition)(NativeActorSceneInstance*, NativeScoreVector*); //+28
    void (__thiscall* setPresentation)(NativeActorSceneInstance*, const NativeActorPresentationData*); //+2c
    void (__thiscall* updatePresentation)(NativeActorSceneInstance*); //+30
    void (__thiscall* selectLevel)(NativeActorSceneInstance*); //+34
    void (__thiscall* prepareRender)(NativeActorSceneInstance*); //+38
    void (__thiscall* submitRender)(NativeActorSceneInstance*, std::uint32_t); //+3c
    void (__thiscall* submitSecondaryRender)(NativeActorSceneInstance*, std::uint32_t); //+40,0068d4e4
};
struct NativeActorSceneInstance {
    const NativeActorSceneInstanceMethods* methods;
    NativeActorSceneRenderOwner* renderOwner; //+04, ctorNULL; separately released by+0c
    NativeActorReferenceObject* sceneLevel; // +08, referenced first LOD
    NativeActorSceneResource* resource; // +0c, referenced
    std::uint32_t presentationWords[27]; // +10..78
    std::int32_t centerIndex; // +7c
    std::uint32_t nodeCapacity; // +80, actual node table
    std::int32_t nodeCount; // +84
    NativeActorSceneInstanceNode* nodes; // +88
    NativeScoreAllocator* nodeAllocator; // +8c
    ScoreNativeTable<std::uint32_t> auxiliary; // +90
    std::int32_t level; // +a0
};
struct NativeActorSceneNodeMapping {
    std::int32_t sceneIndex;
    NativeActorGeometryNode* node;
};
struct NativeActorGraphNodeMapping {
    NativeActorGeometryNode* node;
    std::int32_t graphIndex;
};
struct NativeActorAttachment {
    NativeActorSceneResource* resource; // +00, referenced
    NativeActorSceneInstance* instance; // +04
    NativeActorGeometryTree tree; // +08
    NativeActorGeometryNode* binding; // +1c, parent character node selected by bind
    ScoreNativeTable<NativeActorSceneNodeMapping> sceneNodes; // +20
    NativeActorReferenceObject* names; // +30, actual scene name-map owner
    NativeScoreString name; // +34
    std::uint8_t visible; // +44
    std::uint8_t preserved45[3];
};
struct NativeActorExtra {
    ScoreNativeTable<const NativeActorEngineChannelMethods**> handlers;
}; //00611e64 captured Tab destructor;005a2ee8 invokes each handler's slot00
struct NativeActorPdlTranslatorMethods {
    std::int32_t (__stdcall* addParameter)(NativeActorAnimationGraph*, const char*, std::int32_t); // +00
    std::int32_t (__stdcall* addInline)(NativeActorAnimationGraph*, const char*, std::int32_t, std::int32_t); // +04
    std::int32_t (__stdcall* findGraphNode)(NativeActorAnimationGraph*, const char*); // +08
    NativeActorAnimationNode* (__stdcall* findAnimation)(NativeActorAnimationGraph*, const char*); // +0c
    void (__stdcall* enqueueFifo)(NativeActorAnimationNode*, NativeActorAnimationState*,
                                 NativeActorAnimationNode*, float, float); // +10
    std::uint8_t (__stdcall* isFifo)(NativeActorAnimationNode*); // +14
    std::uint8_t (__stdcall* contains)(NativeActorAnimationNode*, NativeActorAnimationState*,
                                     NativeActorAnimationNode*); // +18
    void (__stdcall* clearFifo)(NativeActorAnimationNode*, NativeActorAnimationState*, std::uint8_t); // +1c
    float (__stdcall* duration)(NativeActorAnimationNode*, NativeActorAnimationState*); // +20
    void (__stdcall* resume)(NativeActorAnimationNode*, NativeActorAnimationState*, std::uint8_t); // +24
};
struct NativeActorPdlTranslator { const NativeActorPdlTranslatorMethods* methods; }; //00933354, actual allocation4
struct NativeActorAnimationResource;
struct NativeActorResourceFactory;
// FileInput is an explicit adapter to the existing recovered stream owner;
// registered source factories consume its typed API, never its C++ vtable as
// the old IGenLoad layout. This remains the registered factory-owner boundary.
struct NativeActorResourceFactoryMethods {
    void (__thiscall* resourceId)(NativeActorResourceFactory*, std::uint32_t*); // +00
    std::uintptr_t unknown04[2];
    NativeActorReferenceObject* (__thiscall* load)(NativeActorResourceFactory*,
        lrc::foundation::FileInput*, std::uint32_t); // +0c
};
struct NativeActorResourceFactory { const NativeActorResourceFactoryMethods* methods; };
struct NativeActorSceneCacheRecord { char* name; NativeActorReferenceObject* object; };
struct NativeActorGraphCacheRecord { char* name; char* blockName; NativeActorAnimationGraph* graph; };
struct NativeActorDirectorCacheRecord {
    NativeScoreString name; // +00
    std::int32_t module; // +10
    std::int32_t references; // +14, reusable slot=-1
    NativeActorAnimationDirector* (__cdecl* create)(); // +18, real make_graph export
};
struct NativeActorDestructionObserver;
struct NativeActorDestructionObserverMethods {
    void (__thiscall* attached)(NativeActorDestructionObserver*, NativeActorEngineCharacter*); //+00
    void (__thiscall* destroying)(NativeActorDestructionObserver*, NativeActorEngineCharacter*); // +04
    void (__thiscall* update)(NativeActorDestructionObserver*, float, NativeActorGeometryTree*); //+08, RET8
};
struct NativeActorDestructionObserver { const NativeActorDestructionObserverMethods* methods; };
struct NativeActorGeometryController;
struct NativeActorGeometryCallback;
struct NativeActorGeometryCallbackMethods {
    std::uintptr_t unknown00;
    void (__thiscall* bind)(NativeActorGeometryCallback*, NativeActorGeometryController*); //+04
    void (__thiscall* update)(NativeActorGeometryCallback*, NativeActorGeometryController*); //+08
};
struct NativeActorGeometryCallback { const NativeActorGeometryCallbackMethods* methods; };
struct NativeActorGeometryController {
    const void* methods; //+00, owner not implied by this borrowed prefix
    std::uint32_t preserved04;
    NativeActorGeometryTree* tree; //+08,00703eec
    float delta; //+0c,00703ea8
    NativeActorGeometryCallback** first; //+10
    std::int32_t firstCount; //+14
    NativeActorGeometryCallback** second; //+18
    std::int32_t secondCount; //+1c
};
struct NativeActorBeforeBlend;
struct NativeActorBeforeBlendMethods {
    void (__thiscall* attached)(NativeActorBeforeBlend*, NativeActorEngineCharacter*, void*); //+00
    void (__thiscall* detached)(NativeActorBeforeBlend*, NativeActorEngineCharacter*, void*); //+04
    void (__thiscall* evaluate)(NativeActorBeforeBlend*, void*); //+08
};
struct NativeActorBeforeBlend { const NativeActorBeforeBlendMethods* methods; };

struct NativeActorPresentationData {
    std::uint32_t words[27]; //0059d8e4 copies this borrowed0x6c record into character+78..e0
};
static_assert(sizeof(NativeActorPresentationData) == 0x6c);

// Actual allocation005a35d4. No blanket zero initialization is performed:
// byte+fb, attachment scratch words and some resource fields retain native data.
struct NativeActorEngineCharacter {
    NativeGamePlayerActor actor; // +00, observed Engine table009e0cc0
    std::int32_t references; // +04
    const NativeActorEngineChannelMethods* channels; // +08, table009e0d80
    NativeActorSceneResource* resource; // +0c
    NativeActorSceneInstance* instance; // +10
    ScoreNativeTable<NativeActorSceneNodeMapping> sceneNodes; // +14
    NativeActorReferenceObject* sceneNames; // +24
    NativeActorGeometryTree tree; // +28
    NativeActorGeometryNode* center; // +3c
    ScoreNativeTable<NativeActorAttachment> attachments; // +40
    NativeActorAnimationGraph* graph; // +50, referenced
    NativeActorAnimationState* state; // +54, owned
    NativeActorAnimationDirector* director; // +58
    std::int32_t directorResource; // +5c
    NativeActorBeforeBlend* callback; // +60
    void* callbackArgument; // +64
    ScoreNativeTable<NativeActorGraphNodeMapping> graphNodes; // +68
    std::uint32_t presentationWords[27]; // +78..e0
    NativeScoreVector* originVelocityTarget; //+e4,0059db18/0059ebcc
    NativeScoreVector* angularVelocityTarget; //+e8
    float noAnimationDistanceSquared; // +ec
    float noRenderDistance; // +f0
    float boundingSphereRadius; // +f4
    std::uint8_t poseReady;
    std::uint8_t visible; // +f9
    std::uint8_t inView;
    std::uint8_t preservedFB;
    ScoreNativeTable<NativeActorExtra*> extras; // +fc
    NativeActorGeometryController* geometryController; //+10c,0059c904
    float geometryDelta; //+110, accumulated until0059ea6c
    NativeActorDestructionObserver* destructionObserver; // +114
};

namespace lrc::game {

struct NativeActorEngineState {
    ScoreNativeTable<NativeActorReferenceObject*>& objects; //009a10ec..f8, canonical DObject registry
    std::uint32_t& objectClass; //009a10fc
    std::uint32_t& graphClass; //00933274
    std::uint32_t& fifoClass; //00933340
    ScoreNativeTable<NativeActorResourceFactory*>& resourceFactories; //009a1fa4..b0
    NativeScoreString& resourceDirectory; //009a1fc4..d0
    const char*& loadingFilename; //00934fd0, borrowed filename00664f8c
    ScoreNativeTable<NativeActorSceneCacheRecord>& scenes; //00933164..70
    std::uint32_t& sceneClass; //00933160, IsClass check
    std::uint32_t& sceneResourceClass; //00933174, file resource reader argument
    ScoreNativeTable<NativeActorGraphCacheRecord>& graphs; //009332c8..d4
    ScoreNativeTable<NativeActorDirectorCacheRecord>& directors; //00933344..50
    NativeActorPdlTranslator*& translator; //00933354
    NativeScoreVector& viewPosition; //009799c0..c8, same canonical renderer camera state
    const NativeScoreTransform& invalidLocalMatrix; //009787c8, actual global storage
    const NativeScoreTransform& invalidNodeMatrix; //009b2580, actual global storage
    dagor_native::dx9::InitializingDriver*& driver; //009b560c, canonical graphics owner
    const dagor_native::dx9::MatrixTransform& frustumWorld; //009786e0, actual global matrix
    dagor_native::dx9::MatrixTransform& frustumMatrix; //00933120..5f
    float (&frustumPlaneScale)[4]; //009331d8..e7,GetWorldViewProjection extents
};
class GameActorEngineServices {
public:
    GameActorEngineServices(NativeActorEngineState,
        dagor::script::NativeModuleLoader&, dagor::script::NativeModuleRegistry&,
        foundation::EngineClock&, resources::ManagedTextureManager&,
        dagor_native::shaders::RenderElementCache&);
    ~GameActorEngineServices();
    void Activate();
    void Deactivate() noexcept;
    static GameActorEngineServices& Required();
    NativeActorSceneWithTree* Scene(const char*); //005a13ec/005a1414, full cache
    NativeActorAnimationGraph* Graph(const char*, const char* blockName); //005b53dc, full cache
    std::int32_t LoadDirector(const char*); //005ba57c
    NativeActorAnimationDirector* CreateDirector(std::int32_t); //005baa08
    NativeActorAnimationDirector* CloneDirector(std::int32_t, NativeActorAnimationDirector*, NativeActorAnimationState*); //005baa3c
    void ReleaseDirector(std::int32_t, NativeActorAnimationDirector*); //005baa84
    void ReleaseDirectorId(std::int32_t); //005baaa4
    NativeActorReferenceObject* ReadResource(const char*, std::uint32_t expectedClass, std::uint8_t fatal); //006f9298
    NativeActorReferenceObject* ReadResourceStream(foundation::FileInput&, const char*,
        std::uint32_t expectedClass, std::uint32_t unusedWord, std::uint8_t fatal); //006f948c
    NativeActorEngineState state;
    dagor::script::NativeModuleLoader& moduleLoader;
    dagor::script::NativeModuleRegistry& modules;
    foundation::EngineClock& clock;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::RenderElementCache& renderCache;
    NativeGamePlayerActorMethods characterMethods; //complete source table009e0cc0
};

NativeActorEngineCharacter* __cdecl CreateGameEngineCharacter(); //005a35d4, actual0x118
NativeActorEngineCharacter* ConstructGameEngineCharacter(NativeActorEngineCharacter*); //005a35d4 placement body
std::uint32_t LoadGameEngineCharacter(NativeActorEngineCharacter*, const char*, std::uint32_t,
                                    std::uint8_t); //0059fe68
std::uint32_t LoadGameEngineAnimations(NativeActorEngineCharacter*, const char*); //0059f47c
std::uint32_t SetGameEngineSceneResource(NativeActorEngineCharacter*, NativeActorSceneResource*, std::uint8_t); //0059ed38
std::uint32_t BuildGameEngineCharacter(NativeActorEngineCharacter*, float, float, float,
    NativeActorSceneResource*, const NativeActorGeometryTree*, NativeActorAnimationGraph*, std::uint8_t); //005a171c
NativeActorEngineCharacter* CloneGameEngineCharacter(NativeActorEngineCharacter*, std::uint8_t); //005a2134
void DestroyGameEngineCharacter(NativeActorEngineCharacter*, std::uint32_t); //005a2f90
NativeActorSceneInstance* CreateActorSceneInstance(NativeActorSceneResource*); //0068cc84
NativeActorSceneInstance* ConstructActorSceneInstance(NativeActorSceneInstance*, NativeActorSceneResource*); //0068cc84 placement body
void DestroyActorSceneInstance(NativeActorSceneInstance*, std::uint32_t); //006887cc/006887ec
std::int32_t FindActorSceneNode(NativeActorSceneInstance*, const char*); //0068d078
const NativeActorSceneInstanceMethods& ActorSceneInstanceMethods(); //canonical source table009f9680
void UpdateActorFrustum(); //005a35a0, native driver+104/+114 and borrowed renderer state
void BindGameEngineCharacterMethods(NativeGamePlayerActorMethods&);
const NativeGamePlayerActorMethods& BaseGameActorMethods(); //009bf820, actual CRT purecall/base lifetime
void RegisterActorReference(ScoreNativeTable<NativeActorReferenceObject*>&,
    NativeActorReferenceObject&, NativeScoreAllocator*);
void UnregisterActorReference(ScoreNativeTable<NativeActorReferenceObject*>&,
    NativeActorReferenceObject&);
void ConstructActorReference(NativeActorReferenceObject&); //00687ed4, canonical registry
const NativeActorReferenceMethods& ActorReferenceMethods(); //canonical source table,00688090/00687ed4
void DestroyActorReference(NativeActorReferenceObject&); //00688090, unregister and diagnose live refs
void InitializeActorNameMap(foundation::NameMap32&, NativeScoreAllocator*, std::uint8_t graphMap); //00698a50
std::int32_t AddNativeGameName(foundation::NameMap32&, const char*); //00698cf0
void ClearActorNameMap(foundation::NameMap32&); //00698a7c
void DestroyActorNameMap(foundation::NameMap32&); //00698988
NativeActorAnimationGraph* ConstructActorAnimationGraph(NativeActorAnimationGraph*); //005adc54/005add90
void DestroyActorAnimationGraph(NativeActorAnimationGraph*, std::uint32_t); //005a92f8/005a9318
std::int32_t AddActorGraphParameter(NativeActorAnimationGraph&, const char*, std::int32_t); //005ad650
std::int32_t AddActorGraphInline(NativeActorAnimationGraph&, const char*, std::int32_t bytes,
                               std::int32_t type); //005ad7a4
void EnqueueActorFifo(NativeActorAnimationNode*, NativeActorAnimationState*, NativeActorAnimationNode*,
                      float duration, float unusedTime); //005a7c8c
void ClearActorFifo(NativeActorAnimationNode*, NativeActorAnimationState*, std::uint8_t preserve); //005a60ec

NativeActorAnimationState* CreateActorAnimationState(NativeActorAnimationGraph*); //005b9364
void InitializeActorAnimationState(NativeActorStateStorage&); //005ba00c
void ResetActorAnimationState(NativeActorStateStorage&); //005b95b4
void UpdateActorAnimationState(NativeActorStateStorage&, float); //005b9728
NativeActorStateCell* CaptureActorAnimationState(NativeActorStateStorage&); //005b9a5c
void RestoreActorAnimationState(NativeActorStateStorage&, const NativeActorStateCell*); //005b9c8c
void ReleaseActorAnimationCapture(NativeActorStateStorage&, NativeActorStateCell*); //005b9ec8
void DestroyActorAnimationState(NativeActorAnimationState*, std::uint32_t); //005b945c/005a2f70
void DestroyActorSequence(NativeActorSequence*, std::uint32_t); //005b91f0

// Actual Engine file loader selection00682160: name, name+".blk",
// name+".bin", name+".blk.bin", before opening the selected VFS file.
// The caller ignores the Boolean in native AnimChar/character load.
bool LoadActorDataBlock(foundation::DataBlock&, const char*);
bool LoadActorDataBlockStream(foundation::DataBlock&, foundation::FileInput&, const char*);
void ActorPathDirectory(NativeScoreString&); //00692d20, canonicalize then trim
void AssignActorString(NativeScoreString&, const char*);
const char* ActorStringText(const NativeScoreString&) noexcept;
void AddActorReference(NativeActorReferenceObject*); //006880ec
void ReleaseActorReference(NativeActorReferenceObject*); //00688104
void EnqueueActorAnimation(NativeActorAnimationNode*, NativeActorAnimationState*,
                          NativeActorAnimationNode*, float overlap, float remaining,
                          std::uint8_t synchronize); //005a5c04, native storage/refs
void InitializeActorGeometryTree(NativeActorGeometryTree&) noexcept; //007035f8
void CopyActorGeometryTree(NativeActorGeometryTree&, const NativeActorGeometryTree&); //00703678
NativeActorGeometryNode* FindActorGeometryNode(NativeActorGeometryTree&, const char*); //007037a8
void __fastcall CalculateActorGeometryTransforms(NativeActorGeometryTree*, void* unusedEdx); //0070385c
void DestroyActorGeometryTree(NativeActorGeometryTree&); //00703610

}

static_assert(sizeof(NativeActorReferenceObject) == 0x0c);
static_assert(sizeof(NativeActorStateCell) == 8);
static_assert(sizeof(NativeActorStateStorage) == 0x58);
static_assert(offsetof(NativeActorStateStorage, cells) == 0x14);
static_assert(offsetof(NativeActorStateStorage, globalTimeParameter) == 0x54);
static_assert(offsetof(NativeActorAnimationNodeMethods, resetTime) == 0x34);
static_assert(offsetof(NativeActorAnimationStateMethods, sequence) == 0x34);
static_assert(sizeof(NativeActorSequenceItem) == 0x10);
static_assert(sizeof(NativeActorGeometryNode) == 0x70);
static_assert(sizeof(NativeActorGeometryTree) == 0x14);
static_assert(sizeof(NativeActorAttachment) == 0x48);
static_assert(sizeof(NativeActorExtra) == 0x10);
static_assert(sizeof(NativeActorSceneInstanceNode) == 0xa0);
static_assert(offsetof(NativeActorSceneInstanceNode, enabled) == 0x9c);
static_assert(sizeof(NativeActorPdlTranslatorMethods) == 0x28);
static_assert(offsetof(NativeActorAnimationNodeMethods, contains) == 0x24);
static_assert(sizeof(NativeActorAnimationNodeMethods) == 0x44);
static_assert(sizeof(NativeActorAnimationNode) == 0x0c);
static_assert(sizeof(NativeActorSequenceController) == 0x14);
static_assert(sizeof(NativeActorSceneInstance) == 0xa4);
static_assert(sizeof(NativeActorSceneInstanceMethods) == 0x44);
static_assert(offsetof(NativeActorSceneInstanceMethods, destroy) == 0x20);
static_assert(offsetof(NativeActorSceneInstanceMethods, setPresentation) == 0x2c);
static_assert(sizeof(NativeActorEngineCharacter) == 0x118);
static_assert(offsetof(NativeActorEngineCharacter, tree) == 0x28);
static_assert(offsetof(NativeActorEngineCharacter, graph) == 0x50);
static_assert(offsetof(NativeActorEngineCharacter, graphNodes) == 0x68);
static_assert(offsetof(NativeActorEngineCharacter, presentationWords) == 0x78);
static_assert(offsetof(NativeActorEngineCharacter, extras) == 0xfc);
static_assert(offsetof(NativeActorEngineCharacter, destructionObserver) == 0x114);
