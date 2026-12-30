#pragma once

#include "ScoreReplayServices.h"
#include "integration/GameActorEngine.h"

namespace dagor_native::shaders { struct ShaderGlobalRuntime; }
struct NativeActorPresentationData;

struct NativeVehicleSceneLightOutput { float values[27]; };
struct NativeVehicleSceneLightVertex {
    NativeScoreVector position;
    NativeVehicleSceneLightOutput lighting[3]; //+0c/+78/+e4, three height samples
};
struct NativeVehicleSceneLightTriangle {
    std::int32_t vertex[3];
    float radiusSquared;
    NativeScoreVector center;
    float inverseBasis[4];
};
struct NativeVehicleSceneLightTreeNode {
    union {
        NativeVehicleSceneLightTreeNode* children[4];
        ScoreNativeTable<std::int32_t> triangleIndices;
    };
};
inline NativeVehicleSceneLightTreeNode* __fastcall sceneLightingLeaf(
    NativeVehicleSceneLightTreeNode* node, void*, std::uint32_t x, std::uint32_t z, std::uint32_t size) {
    // At the last subdivision each child holds a triangle list.
    for (auto mask = size >> 1; node && mask; mask >>= 1) {
        const unsigned quadrant = (x & mask ? 1u : 0u) | (z & mask ? 2u : 0u);
        node = node->children[quadrant];
    }
    return node;
}
struct NativeVehicleSceneLightRoot {
    NativeVehicleSceneLightTreeNode node;
    std::int32_t x, z;
};
struct NativeVehicleSceneLightmap {
    float cellSize;
    float heightBias;
    NativeVehicleSceneLightOutput defaultLighting; //+08
    ScoreNativeTable<NativeVehicleSceneLightVertex> vertices; //+74, stride0x150
    ScoreNativeTable<NativeVehicleSceneLightTriangle> triangles; //+84, stride0x2c
    float minimumHeight;
    float middleHeight;
    float maximumHeight;
    ScoreNativeTable<NativeVehicleSceneLightRoot*> roots; //+a0
    std::int32_t treeDepth;
    std::int32_t treeSpan;
    std::int32_t lastTriangle; //+b8, native writes-1 when no match
    float barycentric[2];
    NativeScoreVector lastPosition;
    float lastHeight;
};

struct NativeVehicleParameterRecord {
    std::int32_t handle;
    std::int32_t axis; //1..3 choose rotation; other values retain identity
    NativeScoreTransform initial;
    NativeScoreTransform current;
    std::uint32_t unknown68;
    float minimumAngle, maximumAngle;
};
struct NativeVehicleParameterOwner {
    std::uint8_t unknown00[0x30];
    ScoreNativeTable<NativeVehicleParameterRecord> parameters; //+30, stride0x74
};

struct NativeVehicleProjectorState {
    float transform[16]; //00930600, output of00420cec then00420b9c
    std::uint8_t enabled; //00930640
    std::uint8_t unknown41[3];
    NativeScoreVector position;
    float range;
    float absoluteBasisSums[4];
    NativeScoreVehicle* selectedVehicle; //00930664
};
struct NativeVehicleProjectorRenderer {
    NativeActorSceneRenderOwner base; //00930678,methods009bf228
    std::uint32_t field04; //constructor zero, no inferred meaning
    std::uint32_t field08; //constructor one
};
struct NativeVehicleScenePresentation;
struct NativeVehicleScenePresentationMethods {
    std::uintptr_t unknown00[9];
    void (__thiscall* setNodeTransform)(NativeVehicleScenePresentation*, std::int32_t,
        const NativeScoreTransform*); //+24
    std::uintptr_t unknown28;
    void (__thiscall* update)(NativeVehicleScenePresentation*, const NativeActorPresentationData*); //+2c, setup+18 pointer
};
struct NativeVehicleScenePresentation { const NativeVehicleScenePresentationMethods* methods; };
struct NativePhysicalVisualSetup;
struct NativePhysicalVisualSetupMethods {
    std::uintptr_t unknown00[6];
    const NativeActorPresentationData* (__thiscall* presentationValue)(NativePhysicalVisualSetup*); //+18, EAX not ST0
    std::uintptr_t unknown1c[2];
    void (__thiscall* setNodeTransform)(NativePhysicalVisualSetup*, std::int32_t,
        const NativeScoreTransform*); //+24
    std::uint8_t (__thiscall* lightingPosition)(NativePhysicalVisualSetup*, NativeScoreVector*); //+28
    void (__thiscall* applyLighting)(NativePhysicalVisualSetup*, const NativeVehicleSceneLightOutput*); //+2c
};
struct NativePhysicalVisualSetup {
    const NativePhysicalVisualSetupMethods* methods;
    std::uint8_t unknown04[0x78];
    std::int32_t rootNode; //+7c
    std::uint8_t unknown80[0x0c];
    const char* parameters; //+8c, flare INI text
};
struct NativePhysicalSceneWheel {
    std::uint8_t unknown00[0x14];
    NativeScoreTransform local;
    NativeScoreTransform alternative;
    std::int32_t node74, node78;
    std::uint8_t unknown7c[0x14];
    std::int32_t segmentIndex;
    std::uint8_t unknown94[0x81];
    std::uint8_t powered, positiveOrientation;
    std::uint8_t unknown117;
    std::int32_t effectIndex; //+118,0056af9c writes the one-based wheel index
    std::uint8_t unknown11c[0x0c];
    NativeVehicleScenePresentation* scene;
};

namespace lrc::game {

struct NativeVehicleSceneState {
    NativeScoreTransform& identity; //009787c8, actual mutable math singleton
    NativeVehicleProjectorState& projector; //00930600..68
    std::int32_t (&projectorShaderIds)[6]; //0092a608..1c
    NativeVehicleSceneLightmap*& lightmap; //009306a0, optional native world owner
    std::uint8_t& interpolateLighting; //009306a4
    NativeVehicleProjectorRenderer& projectorRenderer; //00930678..84,separate native owner
    std::int32_t (&projectorTextureIds)[4]; //00930668/6c/70/74,ctor-1
    std::int32_t& projectorFlagShaderId; //0092a604,420acc/421d70
    std::uint32_t& parameterResourceClass; //00930570,0041bb58 resource isClass query
};

class GameVehicleSceneServices {
public:
    GameVehicleSceneServices(NativeVehicleSceneState,
        dagor_native::shaders::ShaderGlobalRuntime&, ScoreReplayServices&) noexcept;
    ~GameVehicleSceneServices();
    void Activate();
    void Deactivate() noexcept;
    static GameVehicleSceneServices& Required();
    bool SetShaderVector(std::int32_t, const std::uint32_t*); //existing Engine00653c0c
    bool SetShaderInteger(std::int32_t, std::int32_t); //existing Engine00653b4c
    NativeVehicleSceneState state;
    ScoreReplayServices& replay;
private:
    dagor_native::shaders::ShaderGlobalRuntime& shaders_;
};

// Scene entry points shared by live vehicles, replay and the garage.
void __fastcall UpdatePhysicalVehicleScene(NativeScoreVehicle*); //004a73f0,+54
void __fastcall UpdatePhysicalVehicleTransforms(NativeScoreVehicle*); //004a7868
void __fastcall UpdatePhysicalObjectTransforms(NativeScoreVehicle*); //004844fc
void __fastcall UpdateVehicleSceneParameter(NativeVehicleParameterOwner*, void*,
    std::int32_t, float); //0041bde0, RET08
std::uint32_t __fastcall QueryVehicleSceneLighting(const NativeScoreVector*,
    NativeVehicleSceneLightOutput*); //00422220
void __fastcall UpdateVehicleAttachedProjector(NativeVehicleImpactEffects*); //00462598
void __fastcall SetupGameVehicleProjector(const NativeScoreTransform*, void*,
    float scaleX, float scaleY, float nearPlane, float brightness, float farPlane); //00420CEC,RET14
void __fastcall ComposePhysicalSegmentTransform(NativeReplaySegment*, void*,
    std::uint32_t); //0046f6b0,RET04
void __fastcall InvalidatePhysicalSegmentTransform(NativeReplaySegment*); //00471aa0
void __fastcall ReplayPhysicalVehicleTransform(NativeScoreVehicle*,std::uint32_t,
    NativeScoreTransform*); //00509208,ECX/EDX and one stack pointer

}

static_assert(sizeof(NativeVehicleSceneLightOutput) == 0x6c);
static_assert(sizeof(NativeVehicleSceneLightVertex) == 0x150);
static_assert(sizeof(NativeVehicleSceneLightTriangle) == 0x2c);
static_assert(sizeof(NativeVehicleSceneLightRoot) == 0x18);
static_assert(sizeof(NativeVehicleSceneLightmap) == 0xd4);
static_assert(offsetof(NativeVehicleSceneLightmap, vertices) == 0x74);
static_assert(offsetof(NativeVehicleSceneLightmap, roots) == 0xa0);
static_assert(offsetof(NativeVehicleSceneLightmap, lastTriangle) == 0xb8);
static_assert(sizeof(NativeVehicleParameterRecord) == 0x74);
static_assert(offsetof(NativeVehicleParameterRecord, current) == 0x38);
static_assert(offsetof(NativeVehicleParameterOwner, parameters) == 0x30);
static_assert(sizeof(NativeVehicleProjectorState) == 0x68);
static_assert(sizeof(NativeVehicleProjectorRenderer) == 0x0c);
static_assert(offsetof(NativeVehicleProjectorState, selectedVehicle) == 0x64);
static_assert(offsetof(NativePhysicalVisualSetupMethods, presentationValue) == 0x18);
static_assert(offsetof(NativePhysicalVisualSetupMethods, setNodeTransform) == 0x24);
static_assert(offsetof(NativePhysicalVisualSetup, rootNode) == 0x7c);
static_assert(sizeof(NativePhysicalSceneWheel) == 0x12c);
static_assert(offsetof(NativePhysicalSceneWheel, segmentIndex) == 0x90);
static_assert(offsetof(NativePhysicalSceneWheel, powered) == 0x115);
static_assert(offsetof(NativePhysicalSceneWheel, effectIndex) == 0x118);
static_assert(offsetof(NativePhysicalSceneWheel, scene) == 0x128);
