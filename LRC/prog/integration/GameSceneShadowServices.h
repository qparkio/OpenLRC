#pragma once
#include "GameShaderSceneGeometry.h"
#include "GameRenderCache.h"
#include "game/GameVehiclePhysicalLifecycle.h"

namespace lrc::streaming { class StreamingScene; }
namespace lrc::game {
class GameProcessFoundation;
class GameApplicationWorldServices;
class GameVehiclePhysicalRuntime;

// Receiver geometry is borrowed from its scene. Only triangleIndices owns
// storage.0066AE04/0066AE11 write the true VB and declaration stride; neither
// buffer gains a reference here. declaration is the driver handle,not index.
struct NativeGameSceneShadowSourceGeometry {
    dagor_native::dx9::VertexBufferRecord* vertices;
    std::int32_t declaration; //+04 = 0066AE11 stores 0064C1C4 (declaration entry +08, the driver handle)
    dagor_native::dx9::IndexBufferRecord* indices;
    std::int32_t stride; //+0C = 0066AE2A stores 0064C1D0 (declaration entry +0C, the byte stride) - SetStreamSource reads this one
    std::uint32_t flags;
    ScoreNativeTable<std::uint16_t> triangleIndices;
};
struct NativeGameSceneShadowTree {
    NativeScoreBoundingBox bounds;
    union {
        NativeGameSceneShadowTree* children[4];
        ScoreNativeTable<NativeGameSceneShadowSourceGeometry> geometry;
    };
};
struct NativeGameSceneShadowGroup {
    ScoreNativeTable<NativePhysicalSecondaryController*> casters;
    NativePhysicalControllerBounds bounds;
};
struct NativeGameSceneShadowGeometry {
    dagor_native::dx9::IndexBufferRecord* indices; // owned subset of the source triangles
    dagor_native::dx9::VertexBufferRecord* vertices; // borrowed
    std::int32_t declaration, stride, faceCount;
};
struct NativeGameSceneShadowGeometryCache {
    std::int32_t expires;
    NativeScoreBoundingBox bounds;
    ScoreNativeTable<NativeGameSceneShadowGeometry> geometry;
};
struct NativeGameSceneShadowRenderer {
    std::uint8_t jointEnabled,padding01[3];
    float jointCasterRadius;
    dagor_native::dx9::Texture2DRecord* target;
    std::int32_t targetId;
    NativeGameShaderMaterial* material;
    NativeGameShaderElement* element;
    std::int32_t declaration;
    NativeGameShaderMaterial* dynamicLightMaterial;
    NativeGameShaderElement* dynamicLightElement;
    std::int32_t dynamicLightNames[5];
    dagor_native::dx9::Texture2DRecord* blurredTarget;
    std::int32_t blurredTargetId;
    NativeGameShaderMaterial* blurMaterial;
    NativeGameDrawCall blurQuad;
    struct {
        std::int32_t worldToTexture[3], blurOrigin, blurAxis;
        std::int32_t textureToBlur, texture, blurredTexture, footPoint;
        std::int32_t intensity, blurness, fade, type, renderModel, backProjectionOffset;
    } shadowNames;
    std::int32_t references;
};
struct NativeGameSceneShadowState {
    std::uint8_t& scratchInitialized; //00935020, original lazy bit0
    ScoreNativeTable<NativeGameSceneShadowSourceGeometry*>& scratch; //00935024..30
    NativeGameSceneShadowRenderer*& renderer; //0093503c, shared native0xa8 owner
};
class GameSceneShadowServices {
public:
    GameSceneShadowServices(NativeGameSceneShadowState,GameProcessFoundation&,
        GameApplicationWorldServices&,GameVehiclePhysicalRuntime&,
        GameRenderCacheServices&,GameShaderMaterialServices&) noexcept;
    ~GameSceneShadowServices();
    void Activate();
    void Deactivate() noexcept;
    static GameSceneShadowServices& Required();
    NativeGameSceneShadowState state;
    GameProcessFoundation& process;
    GameApplicationWorldServices& world;
    GameVehiclePhysicalRuntime& physical;
    GameRenderCacheServices& render;
    GameShaderMaterialServices& materials;
};
// Semantic StreamingScene is resolved by the canonical world adapter before
// the two native kernels consume its actual ShaderScene payload.
void __fastcall QueueGameSceneShadow(streaming::StreamingScene*,void*,
    NativePhysicalSecondaryController*); //0066af2c, native RET04
void __fastcall DrawGameSceneShadows(streaming::StreamingScene*); //0066b664
void __fastcall QueueNativeGameSceneShadow(NativeGameShaderScene*,void*,
    NativePhysicalSecondaryController*);
void __fastcall DrawNativeGameSceneShadows(NativeGameShaderScene*);
void __fastcall ClearNativeGameSceneShadows(NativeGameShaderScene*); //0066d6c8
NativeGameSceneShadowRenderer* AcquireGameSceneShadowRenderer(); //0066e1fc
void __fastcall DestroyGameSceneShadowRenderer(NativeGameSceneShadowRenderer*,void*,std::uint32_t); //0066e2a0
}
static_assert(sizeof(lrc::game::NativeGameSceneShadowSourceGeometry)==0x24);
static_assert(offsetof(lrc::game::NativeGameSceneShadowSourceGeometry,vertices)==0x00);
static_assert(offsetof(lrc::game::NativeGameSceneShadowSourceGeometry,declaration)==0x04);
static_assert(offsetof(lrc::game::NativeGameSceneShadowSourceGeometry,indices)==0x08);
static_assert(offsetof(lrc::game::NativeGameSceneShadowSourceGeometry,stride)==0x0c);
static_assert(offsetof(lrc::game::NativeGameSceneShadowSourceGeometry,flags)==0x10);
static_assert(offsetof(lrc::game::NativeGameSceneShadowSourceGeometry,triangleIndices)==0x14);
static_assert(sizeof(lrc::game::NativeGameSceneShadowTree)==0x28);
static_assert(sizeof(lrc::game::NativeGameSceneShadowGroup)==0x24);
static_assert(sizeof(lrc::game::NativeGameSceneShadowGeometry)==0x14);
static_assert(sizeof(lrc::game::NativeGameSceneShadowGeometryCache)==0x2c);
static_assert(offsetof(lrc::game::NativeGameSceneShadowGeometryCache,geometry)==0x1c);
static_assert(sizeof(lrc::game::NativeGameSceneShadowRenderer)==0xa8);
static_assert(offsetof(lrc::game::NativeGameSceneShadowRenderer,blurQuad)==0x44);
static_assert(offsetof(lrc::game::NativeGameSceneShadowRenderer,shadowNames)==0x68);
static_assert(offsetof(lrc::game::NativeGameSceneShadowRenderer,references)==0xa4);
