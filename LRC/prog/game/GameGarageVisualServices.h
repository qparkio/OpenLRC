#pragma once

#include "GamePlayerCar.h"
#include "ScoreGameplayNative.h"
#include "recovery/foundation.h"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace dagor_native::shaders { struct ShaderNameRegistry; }
namespace dagor_native::textures { struct DxtEncoderRuntime; }
namespace lrc::resources { class ManagedTextureManager; }

struct NativeGarageColor4 { float x, y, z, w; };
struct NativeGaragePaintPreset {
    std::uint32_t packedColor;
    NativeGarageColor4 minimumReflect;
    NativeGarageColor4 maximumReflect;
    NativeGarageColor4 specularColor;
};
struct NativeGaragePaletteGroup {
    NativeScoreString name; //004ceff8 ->004ceee0 copies this String
    ScoreNativeTable<NativeGaragePaintPreset>* colors; // +10
};
struct NativeGaragePalette { ScoreNativeTable<NativeGaragePaletteGroup*> groups; };

struct NativeGarageShaderMaterial;
struct NativeGarageShaderMaterialMethods {
    std::uintptr_t unknown00[11];
    std::uintptr_t unknown2c; //ShaderMaterial+2c is0065062c: signed flags, RET0
    std::uintptr_t unknown30[3];
    void (__thiscall* setColor)(NativeGarageShaderMaterial*, std::int32_t, const NativeGarageColor4*); // +3c
    void (__thiscall* setTexture)(NativeGarageShaderMaterial*, std::int32_t, std::int32_t); //+40,0040fbf8/0040fe78 RET8
    std::uintptr_t unknown44[16];
    NativeScoreString* (__thiscall* shaderClassName)(NativeGarageShaderMaterial*, NativeScoreString*); //+84,004102c8 hidden String output/RET4
};
struct NativeGarageShaderDefinition;
struct NativeGarageShaderElement;
struct NativeGarageShaderElementMethods {
    std::uintptr_t unknown00[11];
    std::uint8_t (__thiscall* hasTexture)(NativeGarageShaderElement*, std::int32_t); //+2c,0066a50c RET4
    std::uintptr_t unknown30[2];
};
struct NativeGarageShaderMaterial {
    const NativeGarageShaderMaterialMethods* methods;
    std::uint8_t unknown04[8];
};
//A geometry row's+00 is the shader element. Its+0c code, not the
//material's descriptor, owns the channel declaration used by rasterization.
struct NativeGarageShaderElement {
    const NativeGarageShaderElementMethods* methods;
    std::uint8_t reference04[8];
    NativeGarageShaderDefinition* definition; //+0c, native element code
};
struct NativeGarageVertexData;
struct NativeGarageMeshPart {
    NativeGarageShaderElement* element; //+00
    NativeGarageShaderMaterial* material; //+04 used by SetColor
    NativeGarageVertexData* vertices; // +08
    std::uint32_t unknown0c;
    std::int32_t firstVertex, vertexCount, firstFace, faceCount; // +10..1c
};
struct NativeGarageMesh {
    ScoreNativeTable<NativeGarageMeshPart> opaque;
    ScoreNativeTable<NativeGarageMeshPart> transparent;
};
struct NativeGarageSceneNode {
    std::uint8_t unknown00[0x0c];
    NativeGarageMesh* mesh; // +0c, both paint and projection
};
struct NativeGarageSceneEntry {
    NativeGarageSceneNode* node;
    std::int32_t nameId;
    std::uint8_t excluded; // +08, filtered by0068aedc
    std::uint8_t unknown09[3];
};
struct NativeGarageSceneLod {
    ScoreNativeTable<NativeGarageSceneEntry> nodes; // +00
    ScoreNativeTable<NativeGarageSceneEntry> secondaryNodes; //+10,0068c814
    std::int32_t transformIndex; // +20, paired with each collected node
    std::uint8_t unknown24[0x14];
};
struct NativeGarageSceneResource;
struct NativeGarageSceneResourceMethods {
    void (__thiscall* destroy)(NativeGarageSceneResource*, std::uint32_t); // +00
    std::uintptr_t unknown04[3];
    const NativeScoreTransform* (__thiscall* nodeTransform)(NativeGarageSceneResource*, std::int32_t); // +10
    const char* (__thiscall* className)(NativeGarageSceneResource*); // +14, also reference tracing
    std::uintptr_t unknown18[3];
    void (__thiscall* setNodeTransform)(NativeGarageSceneResource*, std::int32_t, const NativeScoreTransform*); // +24
};
struct NativeGarageSceneResource {
    const NativeGarageSceneResourceMethods* methods;
    std::int32_t references; // +04
    std::uint8_t referenceTracing; // +08, flag1
    std::uint8_t unknown09[0x0f];
    ScoreNativeTable<NativeGarageSceneLod> lods; // +18
};
struct NativeGarageLodChoice {
    NativeGarageSceneResource* resource;
    float maximumDistance;
};

struct NativeGarageMaterialController;
struct NativeGarageMaterialControllerMethods {
    std::uintptr_t unknown00[18];
    void (__thiscall* clearOverrides)(NativeGarageMaterialController*); // +48
    std::uintptr_t unknown4c[7];
    void (__thiscall* collectPartNames)(NativeGarageMaterialController*,
        const NativeScoreString*, ScoreNativeTable<NativeScoreString>*); // +68, RET8
};
struct NativeGarageMaterialController { const NativeGarageMaterialControllerMethods* methods; };
struct NativeGaragePaintableTexture;
struct NativeGarageVisualResource {
    std::uint8_t unknown00[0x10];
    std::int32_t lodCount; // +10
    NativeGarageLodChoice* lods; // +14, stride8
    std::uint32_t unknown18;
    lrc::foundation::NameMap32* nodeNames; //+1c,0068cc84 scene-node owner
    lrc::foundation::NameMap32* names; // +20
    std::uint32_t unknown24;
    NativeGarageMaterialController* controller; // +28, same owner as upgrade source
    NativeGaragePaintableTexture* paint; // +2c
};
struct NativeGarageVisualSetup;
struct NativeGarageVisualSetupMethods {
    std::uintptr_t unknown00[4];
    const NativeScoreTransform* (__thiscall* nodeTransform)(NativeGarageVisualSetup*, std::int32_t); // +10
    std::uintptr_t unknown14[4];
    void (__thiscall* setNodeTransform)(NativeGarageVisualSetup*, std::int32_t, const NativeScoreTransform*); // +24
};
struct NativeGarageVisualSetup {
    const NativeGarageVisualSetupMethods* methods;
    std::uint32_t unknown04;
    NativeGarageSceneResource* scene; // +08
    NativeGarageVisualResource* resource; // +0c
};
// A borrowed view of physical Vehicle+230/+654; no semantic Vehicle overlay.
struct NativeGarageVehicleVisual {
    std::uint8_t unknown00[0x230];
    NativeGarageVisualSetup* setup;
    std::uint8_t unknown234[0x420];
    NativeGarageVisualResource* additionalResource; // +654
};

struct NativeGarageImage16 {
    std::int16_t width, height;
    // BGRA pixels follow at+04.0041f314 allocates width*height*4+8 bytes.
};
struct NativeGarageTextureInfo {
    std::uint16_t width, height;
    std::uint32_t flags;
}; // Engine TextureLevelInfo, size8; not a five-word description.
struct NativeGarageTexture;
struct NativeGarageTextureMethods {
    std::uintptr_t unknown00[17];
    bool (__thiscall* update)(NativeGarageTexture*, const void* pixels,
        std::int32_t pitch, std::int32_t level, std::uint32_t flags); // +44, RET10
    std::uintptr_t unknown48[2];
    std::uint32_t (__thiscall* updateCompressed)(NativeGarageTexture*, const void*,
        std::uint32_t bytes, std::uint32_t format, std::int32_t level); // +50, RET10
    bool (__thiscall* readPixels)(NativeGarageTexture*, void*, std::int32_t pitch,
        std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, std::uint32_t level); // +54
    bool (__thiscall* lock)(NativeGarageTexture*, void**, std::int32_t*, std::uint32_t level); // +58
    std::int32_t (__thiscall* unlock)(NativeGarageTexture*); // +5c, EAX compared with1
    bool (__thiscall* lockWritable)(NativeGarageTexture*, void**, std::int32_t*,
        std::uint32_t level, std::int32_t reserved, std::uint32_t flags); // +60
    std::uint32_t (__thiscall* unlockWritable)(NativeGarageTexture*); // +64
    std::uint32_t (__thiscall* markDirty)(NativeGarageTexture*, const void*); // +68
    std::int32_t (__thiscall* info)(NativeGarageTexture*, NativeGarageTextureInfo*, std::uint32_t level); // +6c
};
struct NativeGarageTexture { const NativeGarageTextureMethods* methods; };
// 006e4eb0 stores capacity in words, but the count is in bits. Its ABI equals
// a Tab header; ordinary Tab::append would interpret the count incorrectly.
struct NativeGarageBitMask {
    std::int32_t wordCapacity;
    std::int32_t bitCount;
    std::uint32_t* words;
    NativeScoreAllocator* allocator;
};
struct NativeGaragePaintPart {
    std::uint8_t unknown00[0x0c];
    NativeScoreString name;
    const std::uint8_t* mask; // +1c, borrowed
    std::int32_t maskBytes; // +20
    std::int32_t width, height; // +24/+28
};
struct NativeGaragePaintableTexture {
    std::uint8_t unknown00[0x0c];
    std::int32_t partCapacity; //+0c,Tab capacity including native negative-capacity branch
    std::int32_t partCount;
    NativeGaragePaintPart** parts; // +14
    NativeScoreAllocator* partAllocator; //+18
    NativeGarageImage16* original; // +1c
    NativeGarageImage16* working; // +20
    NativeGarageTexture* texture; // +24
    std::int32_t textureId; // +28
    NativeGarageBitMask pixelMask; // +2c, pointer passed to006e18cc
    std::uint8_t compressed; // +3c
    std::uint8_t resetWorking; // +3d
    std::uint8_t unknown3e[2];
};

struct NativeGarageVinylDefinition {
    NativeScoreVector position;
    NativeScoreVector normal;
    float size[2];
    float angle;
    std::uint8_t usePaintColor;
    std::uint8_t unknown25[3];
};
struct NativeGarageVinylRecord {
    NativeScoreString name;
    NativeGarageColor4 iconTexCoord; // +10
    std::int32_t textureId; // +20, initialized-1, cached0068df9c ID
    NativeGarageVinylDefinition parts[5]; // +24
};
struct NativeGarageVinylRegistry {
    ScoreNativeTable<NativeGarageVinylRecord*> records;
    ScoreNativeTable<std::uint32_t> colors; // +10
};
struct NativeGarageModeOwner;
struct NativeGarageModeOwnerMethods {
    std::uintptr_t unknown00;
    std::int32_t (__thiscall* mode)(NativeGarageModeOwner*); // +04
};
struct NativeGarageModeOwner { const NativeGarageModeOwnerMethods* methods; };

namespace lrc::game {

struct NativeGarageVisualState {
    NativeGaragePalette*& palette; // 00931bc0
    NativeGarageVinylRegistry*& vinyls; // 00930c94
    NativeGarageModeOwner*& mode; // 00931ec0
    std::uint8_t& lowTextureQuality; // 009305dc, owned by PaintableTexture startup
    const char*& vinylDirectory; // PTR0092a6b8
    const char*& vinylConfiguration; // PTR0092a6bc
    std::uint32_t& decalMaskInitialized; // 009a1d78
    NativeGarageBitMask& decalMask; // 009a1d7c..88
};

class GameGarageVisualServices {
public:
    GameGarageVisualServices(NativeGarageVisualState, GameFoundationBridge&,
        dagor_native::shaders::ShaderNameRegistry&,
        dagor_native::textures::DxtEncoderRuntime&,
        resources::ManagedTextureManager&) noexcept;
    ~GameGarageVisualServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGarageVisualServices& Required();
    void PaintResource(NativeGarageVisualResource&, const NativeScoreString&, const NativeGaragePaintPreset&); // 0049a748
    bool SetResourceColor(NativeGarageVisualResource&, const char* parameter, const NativeGarageColor4&);
    void ApplyTrafficReflection(NativeGarageVisualResource&);
    void ApplyPaint(NativeScoreCar&, std::int32_t part, std::int32_t group, std::int32_t color); // 004f8c94
    void Tint(NativeGaragePaintableTexture&, const NativeScoreString&, std::uint32_t); // 0041f99c
    void Upload(NativeGaragePaintableTexture&); // 0041f8c4
    bool ApplyVinyls(NativeGarageVinylHolder&); // 0045f510
    NativeGarageVinylRegistry* VinylRegistry(); // 004397d8
    void DestroyVinylRegistry(NativeGarageVinylRegistry&, std::uint32_t); // 0043962c
    NativeGarageVinylRecord* FindVinyl(NativeGarageVinylRegistry&, const NativeScoreString&); // 00439d08
    std::int32_t VinylTexture(NativeGarageVinylRecord&); // 004398dc
    void UnloadVinylTextures(NativeGarageVinylRegistry&); //00439cac
    void ReleaseProjectedVinylTextures(); //host teardown of0045f99c process-lifetime acquisitions
    NativeGarageSceneResource* SelectLod(NativeGarageVisualResource&, float); // 0068c7d4
    static NativeGarageSceneNode* FindNode(NativeGarageSceneResource&, std::int32_t); // 0068ae48
    void CollectNodes(NativeGarageSceneResource&, ScoreNativeTable<NativeGarageSceneNode*>&,
        ScoreNativeTable<std::int32_t>&, bool filtered); // 0068aedc
    void AddReference(NativeGarageSceneResource&); // 006880ec
    void ReleaseReference(NativeGarageSceneResource&); // 00688104
    bool ProjectVinyl(NativeScoreVehicle&, NativeGarageVisualSetup&, NativeGarageSceneResource*,
        NativeGaragePaintableTexture&, const NativeGarageVinylDefinition&,
        std::uint32_t color, std::int32_t texture); // 0045f99c
    NativeGarageVisualState state;

private:
    void SetNodeColor(NativeGarageVisualResource&, int nodeId, int parameter, const NativeGarageColor4&);
    bool LoadVinylRegistry(NativeGarageVinylRegistry*); // 0043ab90
    void EnumerateVinyls(NativeGarageVinylRegistry&, const NativeGarageVinylDefinition (&defaults)[5]); // 00439d98
    GameFoundationBridge& foundation_;
    dagor_native::shaders::ShaderNameRegistry& shaderNames_;
    dagor_native::textures::DxtEncoderRuntime& encoder_;
    resources::ManagedTextureManager& textures_;
    std::vector<std::int32_t> projectedVinylTextures_;
};

void ClearGarageMaterialOverrides(NativeScoreVehicle*); // 004fb182
void ResetGaragePaintableTexture(NativeGaragePaintableTexture*); //0041eba4

}

static_assert(sizeof(NativeGaragePaintPreset) == 0x34);
static_assert(sizeof(NativeGarageMeshPart) == 0x20);
static_assert(offsetof(NativeGarageShaderElement, definition) == 0x0c);
static_assert(offsetof(NativeGarageShaderElementMethods, hasTexture) == 0x2c);
static_assert(offsetof(NativeGarageMeshPart, element) == 0x00);
static_assert(offsetof(NativeGarageMeshPart, material) == 0x04);
static_assert(offsetof(NativeGarageShaderMaterialMethods, setTexture) == 0x40);
static_assert(offsetof(NativeGarageShaderMaterialMethods, shaderClassName) == 0x84);
static_assert(offsetof(NativeGarageSceneNode, mesh) == 0x0c);
static_assert(sizeof(NativeGarageSceneEntry) == 0x0c);
static_assert(sizeof(NativeGarageSceneLod) == 0x38);
static_assert(offsetof(NativeGarageSceneLod, secondaryNodes) == 0x10);
static_assert(offsetof(NativeGarageSceneResource, lods) == 0x18);
static_assert(offsetof(NativeGarageSceneResourceMethods, setNodeTransform) == 0x24);
static_assert(offsetof(NativeGarageMaterialControllerMethods, clearOverrides) == 0x48);
static_assert(offsetof(NativeGarageMaterialControllerMethods, collectPartNames) == 0x68);
static_assert(offsetof(NativeGarageVisualResource, names) == 0x20);
static_assert(offsetof(NativeGarageVisualResource, nodeNames) == 0x1c);
static_assert(offsetof(NativeGarageVisualResource, controller) == 0x28);
static_assert(offsetof(NativeGarageVisualResource, paint) == 0x2c);
static_assert(offsetof(NativeGarageVisualSetupMethods, nodeTransform) == 0x10);
static_assert(offsetof(NativeGarageVisualSetupMethods, setNodeTransform) == 0x24);
static_assert(offsetof(NativeGarageVisualSetup, resource) == 0x0c);
static_assert(offsetof(NativeGarageVehicleVisual, additionalResource) == 0x654);
static_assert(offsetof(NativeGarageTextureMethods, update) == 0x44);
static_assert(offsetof(NativeGarageTextureMethods, updateCompressed) == 0x50);
static_assert(offsetof(NativeGarageTextureMethods, lockWritable) == 0x60);
static_assert(offsetof(NativeGarageTextureMethods, info) == 0x6c);
static_assert(sizeof(NativeGarageTextureInfo) == 8);
static_assert(sizeof(NativeGarageBitMask) == 0x10);
static_assert(offsetof(NativeGaragePaintPart, mask) == 0x1c);
static_assert(offsetof(NativeGaragePaintableTexture, partCapacity) == 0x0c);
static_assert(offsetof(NativeGaragePaintableTexture, parts) == 0x14);
static_assert(offsetof(NativeGaragePaintableTexture, partAllocator) == 0x18);
static_assert(offsetof(NativeGaragePaintableTexture, pixelMask) == 0x2c);
static_assert(offsetof(NativeGaragePaintableTexture, compressed) == 0x3c);
static_assert(sizeof(NativeGarageVinylDefinition) == 0x28);
static_assert(sizeof(NativeGarageVinylRecord) == 0xec);
static_assert(sizeof(NativeGarageVinylRegistry) == 0x20);
