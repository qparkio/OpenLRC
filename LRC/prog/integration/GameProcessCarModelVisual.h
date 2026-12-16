#pragma once

#include "GameProcessCarModelResources.h"
#include "GameProcessCarModelParameters.h"
#include "GameShaderMeshBridge.h"
#include "GameNativeVertexData.h"
#include "GameSkinnedMeshRuntime.h"
#include <memory>

namespace lrc::game {
class GameProcessActorEngine;
class GameProcessShaderLibrary;
class GameProcessShaderMaterials;
class GameProcessTextureResources;
class GameProcessPaintResources;
class GameProcessTunerResources;

// Exact static node allocation00893178. It owns either retained native input
// or a built native mesh; neither field is a semantic Engine DObject pointer.
struct NativeCarModelStaticNode {
    NativeActorReferenceObject reference;
    NativeGameShaderMesh* mesh;
    NativeGameShaderMeshData* input;
};
struct NativeCarModelSkinnedNode {
    NativeActorReferenceObject reference;
    NativeSkinnedShaderMesh* mesh;
    NativeSkinnedMeshData* input;
};
bool IsNativeCarModelSkinnedNode(const NativeActorReferenceObject*) noexcept;
NativeCarModelSkinnedNode& RequireNativeCarModelSkinnedNode(NativeActorReferenceObject&);
struct NativeCarModelScene {
    NativeActorReferenceObject reference;
    foundation::NameMap32* names[3];
    ScoreNativeTable<NativeGarageSceneLod> groups;
    ScoreNativeTable<NativeActorReferenceObject*> auxiliary;
};
//00688A98 base reservation0x28, classC03E9CC2. The DynModelB4B7D9C4 factory
//owns this actual LOD resource, not a truncated0x60 DynPaintResource.
struct NativeCarModelLodResource {
    NativeActorReferenceObject reference;
    ScoreNativeTable<NativeGarageLodChoice> lods;
    foundation::NameMap32* names[3];
};
using NativeCarModelParameter = NativeCarModelRenderParameter;
// Original0041BB88 reservation0x60. PrepareNativeData leaves paint/controller
// empty; InitializeReferenceData performs the original0055BA28 stages.
struct NativeCarModelVisual {
    NativeActorReferenceObject reference;
    ScoreNativeTable<NativeGarageLodChoice> lods;
    foundation::NameMap32* names[3];
    NativeGarageMaterialController* controller;
    NativeGaragePaintableTexture* paint;
    ScoreNativeTable<NativeCarModelParameter> parameters;
    ScoreNativeTable<std::int32_t> exclusions;
    NativeScoreString resourceName;
};

// The instance is genuine native ActorEngine data, including its transform
// array. This callback never accepts semantic SceneInstance/ShaderMesh objects.
class GameCarModelSceneRenderer {
public:
    virtual ~GameCarModelSceneRenderer() = default;
    virtual void SubmitFirst(NativeCarModelScene&, NativeActorSceneInstance&, std::uint32_t) = 0;
    virtual void SubmitSecond(NativeCarModelScene&, NativeActorSceneInstance&, std::uint32_t) = 0;
};

//00698C88 /0068C814 against this owner's genuine live0x60 graph. The NameMap
//is mesh names+20, not the primary transform names+1c. Exclusion changes the
//first matching entry in each LOD's primary and secondary node lists.
std::int32_t FindCarModelMeshNameId(NativeGarageVisualResource&, const char*);
void SetCarModelNodeExcluded(NativeGarageVisualResource&, std::int32_t nameId, bool excluded);

// Explicit native DATA preparation. This owner does not register resources or
// implement successful CreateResource before real paint and render are bound.
// Native prefixes, NameMaps, material/source references and mesh rows match
// the original actor registry and captured allocators. No semantic overlay.
class GameProcessCarModelVisual final {
public:
    GameProcessCarModelVisual(GameProcessFoundation&, GameProcessActorEngine&,
        GameProcessShaderLibrary&, GameProcessShaderMaterials&,
        dagor_native::shaders::ShaderMeshDeclarationRuntime&);
    ~GameProcessCarModelVisual();
    GameProcessCarModelVisual(const GameProcessCarModelVisual&) = delete;
    GameProcessCarModelVisual& operator=(const GameProcessCarModelVisual&) = delete;
    void Activate();
    void Shutdown(); //all native graph borrowers must first release their refs
    void BindSceneRenderer(GameCarModelSceneRenderer&);
    bool RendererBound() const noexcept;
    //Same canonical00930570 visual-class cell, borrowed by native
    //vehicle lighting/parameter users. The owner outlives every borrower.
    std::uint32_t& ParameterResourceClass() noexcept;
    void BindCloneOwners(GameProcessPaintResources&,GameProcessTunerResources&);

    //Fresh genuine0x60 DObject, refs0. Caller immediately retains with
    //AddActorReference and releases through its actual native deleting slot.
    //The returned graph is DATA, never a ready ResourceHandle: both original
    //flag policies still require BuildMeshes/paint initialization separately.
    NativeCarModelVisual* PrepareNativeData(const CarModelPreparedData&,
        dagor_native::shaders::MaterialTextureResolver&);
    //The same native graph/NameMap/material/source owners, actual base class
    //and0x28 allocation. DATA only, refs0; caller immediately retains it.
    NativeCarModelLodResource* PrepareNativeLodData(const CarModelSceneData&,
        std::uint32_t loadFlags,dagor_native::shaders::MaterialTextureResolver&);
    //0068CA80/0068C9A0/0068B410/0068B184/00893C00. Static nodes only, just
    //as admitted by the shared reader. The native outer/scene copy objects are
    //unregistered; copied nodes use ConstructActorReference. No GPU is created
    //and no ResourceHandle is published by this separately named DATA stage.
    NativeCarModelLodResource* CloneNativeLodData(const NativeCarModelLodResource&);
    //0041B4F4 prefix through0041B8E6: deep native static LOD/node copies plus
    //the original POD parameters/exclusions/String, but no paint/controller.
    //DATA only; cannot be published as the result of cloneVisual+2c.
    NativeCarModelVisual* PrepareNativeVisualCopyData(const NativeCarModelVisual&);
    //0041B468/0041B4F4, genuine full0x60 copy. Requires built meshes, real
    //shader/material/paint/texture owners and the original source paint.
    //Detaches only paint materials, clones controller via+3c, creates a new
    //real paint texture, and remaps its genuine managed ID. Returns refs0.
    NativeCarModelVisual* CloneNativeVisual(const NativeCarModelVisual&);
    void ValidateBorrowedLod(const NativeCarModelLodResource*) const;
    NativeActorSceneResource& LodSceneResource(NativeCarModelLodResource&) const;
    void BuildLodMeshes(NativeCarModelLodResource&,NativeGameMaterialElementProgress* = nullptr);
    bool ReplaceLodTexture(NativeCarModelLodResource&,std::int32_t oldId,std::int32_t newId);
    bool NativeDriverBound() const noexcept;
    //Uses actual0064C4C4 and native materials/vertices. Throws before mutation
    //when the real driver is absent; no empty GPU geometry is returned.
    void BuildMeshes(NativeGarageVisualResource&, NativeGameMaterialElementProgress* = nullptr);
    //0068C62C/00894524: visit genuine retained-input and built-mesh materials,
    //calling their actual texture-remap virtual+70 (006519F0), including cached
    //elements. Returns the native OR of replacements, not merely row presence.
    bool ReplaceTexture(NativeGarageVisualResource&, std::int32_t oldId, std::int32_t newId);
    //0041BD38: retain the genuine0x40 paint DObject and substitute its real
    //managed textureId+28. An uncreated texture or null paint is rejected.
    void AttachPaint(NativeGarageVisualResource&, std::int32_t sourceTextureId,
        NativeGaragePaintableTexture*);
    //0041BAA4: detach old controller+1c(nullptr), assign native refs, then bind
    //new controller+1c(visual). The controller must provide its real binder.
    //The host restores the old owner if the new binder throws.
    void AttachController(NativeGarageVisualResource&, NativeGarageMaterialController*);
    //0055BA28 after the native instance has retained its definition's visual:
    //register exact #n placeholders, remap real Texture resource IDs, attach
    //genuine PaintDiffuse and tuner refs, add optional PaintMask parts, finalize
    //the pixel mask, then load render parameters. The owners and original GRP
    //reference array are explicit; CPU-only prepared paints are not accepted.
    //This stage alone does not supply mesh/GPU submission or publish a factory.
    void InitializeReferenceData(NativeGarageVisualResource&, const CarModelPreparedData&,
        resources::GameResources&, const std::int32_t* references, std::int32_t referenceCount,
        GameProcessTextureResources&, GameProcessPaintResources&, GameProcessTunerResources&,
        resources::ManagedTextureManager&);
    //0041C360/0041C7CC data slice only. The caller chooses the original
    //0055BA28 order; this does not imply paint/tuner/render initialization.
    void LoadRenderParameters(NativeGarageVisualResource&, const CarModelPreparedData&);
    std::size_t LiveGraphObjects() const noexcept;
    GameNativeVertexDataServices& VertexServices() noexcept;
    GameShaderMeshServices& MeshServices() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeCarModelStaticNode) == 0x14);
static_assert(sizeof(NativeCarModelSkinnedNode) == 0x14);
static_assert(offsetof(NativeCarModelStaticNode, mesh) == 0x0c);
static_assert(sizeof(NativeCarModelScene) == 0x38);
static_assert(offsetof(NativeCarModelScene, groups) == 0x18);
static_assert(sizeof(NativeCarModelLodResource) == 0x28);
static_assert(offsetof(NativeCarModelLodResource, lods) == 0x0c);
static_assert(offsetof(NativeCarModelLodResource, names) == 0x1c);
static_assert(sizeof(NativeGarageLodChoice) == sizeof(NativeActorSceneLevelRecord));
static_assert(sizeof(NativeCarModelVisual) == 0x60);
static_assert(offsetof(NativeCarModelVisual, names) == 0x1c);
static_assert(offsetof(NativeCarModelVisual, controller) == 0x28);
static_assert(offsetof(NativeCarModelVisual, resourceName) == 0x50);
}
