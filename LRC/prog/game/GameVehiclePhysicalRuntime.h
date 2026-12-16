#pragma once

#include "GameVehiclePhysicalMethods.h"
#include "GameVehicleGroundTrace.h"
#include "GameCarNetwork.h"
#include "GamePhysicalMaterialViews.h"
#include "ScoreReplayServices.h"

namespace dagor_native::dx9 { struct TextureResourceRecord; struct VertexBufferRecord; }
struct NativeVehicleGroundMeshClone;
struct NativeGarageSceneNode;

namespace lrc::game {
class GameVehiclePhysicsWorld;
class GameVehiclePhysicsControls;
class GameVehicleFactory;
class GameVehicleSceneServices;
class GameVehicleWheelEffects;
class GameCubemapServices;
class GameApplicationSceneServices;
struct NativePhysicalWheelRenderOwner;
using ::NativeVehicleGroundMeshClone;

//0042d1f0 binds a stream stride of0x20 and appends three records at a time.
//The last two words are carried into the driver's second texture coordinate
//set. Their source meaning is left unclassified.
struct NativePhysicalShadowVertex {
    NativeScoreVector position;
    std::uint32_t color;
    float firstTextureCoordinates[2];
    float field18;
    std::uint32_t field1c;
};
struct NativePhysicalShadowState {
    float& heightOffset; //0092a634
    std::int32_t& firstTextureId; //0092a638
    std::int32_t& secondTextureId; //0092a63c
    std::int32_t& thirdTextureId; //0092a640
    std::uint8_t& clipFlags; //009308c0
    NativePhysicalShadowVertex (&triangle)[3]; //009308e0..0093093f
    std::uint8_t& enabled; //00930940
    dagor_native::dx9::TextureResourceRecord*& firstTexture; //00930944
    dagor_native::dx9::TextureResourceRecord*& secondTexture; //00930948
    dagor_native::dx9::TextureResourceRecord*& thirdTexture; //0093094c
    dagor_native::dx9::VertexBufferRecord*& vertexBuffer; //00930950
    ScoreNativeTable<NativePhysicalShadowVertex>& deferredVertices; //00930954..60
    std::uint32_t& field00979a2c; //original driver color restored by0042d1c8
};

// The two original contact temporaries are at00931320 and00931380. The
// unclassified words retain their native representation; initialized is a
// byte, and only the four observed FLD/FSTP fields are declared as floats.
struct NativePhysicalContactScratch {
    std::uint32_t words00[9];
    float values24[4];
    std::uint32_t words34[5];
    std::uint8_t initialized;
    std::uint8_t padding49[3];
};

// Additional discontiguous cells used by the complete physical dispatch.
// The application supplies the actual storage. In particular replayGate,
// selectedVehicle and skidThreshold must be the same cells used by camera,
// ScoreContactServices and ScoreParameters; this owner does not copy them.
struct NativePhysicalRuntimeState {
    NativeVehicleGroundRegistry& groundRegistry; //009309e0..00930a00, same Factory/World members
    NativeVehicleGroundMeshClone*& groundGatherClone; //009b7514, synchronous native traversal scratch
    const NativeScoreBoundingBox*& groundGatherBounds; //009b7518
    NativeGroundTriangleBounds*& groundGatherTriangleBounds; //009b751c
    float& field0092a730;
    std::int32_t& collisionIterationLimit; //0092a754
    std::uint32_t& collisionRandom; //0092a758, distinct from0092d8f4
    float& rendererPerspectiveScale; //0092d358, same CarViewerServices cell; saved bitwise by004a7298
    float& rendererProjectionHalfFov; //009a1f84, same CarViewerServices cell; saved bitwise by004a7298
    NativePhysicalShadowState shadows;
    NativeGameCarNetwork& carNetwork; //009310e8, getter0046a4f4
    NativeGameCarNetworkMetadata& carNetworkMetadata; //0093111c..38, same static initializer
    float& field0092a774;
    std::uint32_t& field0092a780;
    float& adrenalinMaximum; //0092a784
    float& adrenalinDrain; //0092a790
    float& field0092a794;
    float& wheelRenderDistance; //0092a7d0
    float& skidThreshold; //0092a84c
    NativeGarageSceneNode*& nitroNode; //00930fcc,owned DObject node ref;mesh+0c,not a material/enable flag
    float (&nitroScaleRanges)[4]; //00930fd0..dc,scale/zscale pairs
    std::int32_t& effectCounter; //00931050
    NativeScoreVector& gravity; //009312d0..d8
    std::uint8_t& debugGeometry; //00931304
    NativePhysicalContactScratch& firstContact; //00931320
    NativePhysicalContactScratch& secondContact; //00931380
    NativeReplaySceneGate& replayGate; //00931420, canonical camera/replay owner
    std::int32_t (&inputCodes)[2]; //00931530/34
    void*& sceneContext; //009315d0,0049d140; distinct from application930b64
    float& adrenalinCost; //009315e0
    float (&effectValues)[3]; //00931728/2c/30
    NativeScoreVector& effectOffset; //00931734/38/3c
    float& field00931740;
    std::uint8_t& renderSuppressed; //009317ec, original00476460 gate
    std::uint32_t& field009317f0;
    NativeScoreVehicle*& selectedVehicle; //00931818, same ScoreContactServices cell
    NativePhysicalWheelRenderOwner*& wheelRenderer; //00931a68
    std::uint8_t& field00934848;
};

// Owns the source binding of the physical methods, not a second world,
// allocator, camera, scene or vehicle table. All canonical owners must be
// constructed before this binding is activated.
class GameVehiclePhysicalRuntime {
public:
    GameVehiclePhysicalRuntime(NativePhysicalRuntimeState,
        GameVehiclePhysicsWorld&, GameVehiclePhysicsControls&, GameVehicleFactory&,
        GameVehicleSceneServices&, GameVehicleWheelEffects&, GameCubemapServices&,
        GameApplicationSceneServices&, physics::PhysicalMaterials&);
    ~GameVehiclePhysicalRuntime();
    void Activate();
    void Deactivate() noexcept;
    static GameVehiclePhysicalRuntime& Required();
    NativePhysicalRuntimeState state;
    GameVehiclePhysicsWorld& world;
    GameVehiclePhysicsControls& controls;
    GameVehicleFactory& factory;
    GameVehicleSceneServices& scene;
    GameVehicleWheelEffects& wheelEffects;
    GameCubemapServices& cubemap;
    GameApplicationSceneServices& applicationScene;
    GamePhysicalMaterialViews materialViews; //same VehicleScoreDamageServices.materials
};

void AdvanceGamePhysicalVehicle(NativeScoreVehicle*, float); //004780e8
void AdvanceGamePhysicalImpactEffects(NativeVehicleImpactEffects*, float); //00461f98
void ApplyGameReplayVehicleState(NativeScoreVehicle*); //004a44e8
void __fastcall ApplyReplayPhysicalSegment(NativeScoreVehicle*,std::int32_t segmentIndex); //0050bd48,RET0
float __fastcall ReplayPhysicalVehicleSpeed(NativeScoreVehicle*); //0050c8fc,RET0/liveST0
void PrepareGamePhysicalVehicles(std::int32_t unusedMilliseconds); //00476460, no native stack argument
void DrawGamePhysicalVehiclesOpaque(); //00476914
void DrawGamePhysicalVehiclesTransparent(); //0047697c
void PrepareGamePhysicalWheelEffects(); //004cc910
void DrawGamePhysicalWheelEffects(); //004ccbdc
void __fastcall DrawGamePhysicalEnvironment(std::uint32_t); //004aaf94, ECX selector
void* ActiveGameSceneContext(); //0049d140

}

static_assert(sizeof(lrc::game::NativePhysicalContactScratch) == 0x4c);
static_assert(offsetof(lrc::game::NativePhysicalContactScratch, values24) == 0x24);
static_assert(offsetof(lrc::game::NativePhysicalContactScratch, initialized) == 0x48);
static_assert(sizeof(lrc::game::NativePhysicalShadowVertex) == 0x20);
static_assert(offsetof(lrc::game::NativePhysicalShadowVertex, color) == 0x0c);
static_assert(offsetof(lrc::game::NativePhysicalShadowVertex, firstTextureCoordinates) == 0x10);
