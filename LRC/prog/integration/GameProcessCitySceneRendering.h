#pragma once
#include "GameProcessCitySceneConstruction.h"
#include "GameProcessCitySceneLoader.h"
#include "GamePortalVisibility.h"
#include "GameApplicationScene.h"
#include "GameRenderCache.h"
#include "recovery/foundation.h"
#include <memory>

namespace lrc::game {
class NativeCitySceneResolverLease;

//Explicit references to the SAME original scalar cells. This host aggregate
//is not an overlay of the discontiguous PE addresses. The missing scene cells
//are composed once by Main; Cubemap/UserPrefs/GameMode/camera already own the
//ones identified below. Activate never resets a setting or changes gameActive.
struct NativeCitySceneRenderState {
    std::uint8_t& gameActive; //00934f94,GameMode
    NativeGameCamera& camera; //009799c0,sole Portal/Cubemap camera
    float& visibleScale; //0092b598,Cubemap; PE1
    float& visibleRange; //0092b59c,Cubemap; PE1e10
    float& transparentBigRadius; //0092b5a0,PE1e10
    float& opaqueBigRadius; //0092b5a4,PE1e10
    float& transparentBigVisibility; //0092b5a8,PE1e10
    float& opaqueBigVisibility; //0092b5ac,PE1e10
    float& transparentSmallVisibility; //0092b5b0,PE1e10
    float& opaqueSmallVisibility; //0092b5b4,PE1e10
    float& visibilityCoefficient; //0092b5b8,UserPrefs; PE1
    float& transparentSmallRadius; //0093484c,BSS0
    float& opaqueSmallRadius; //00934850,BSS0
    float& warmupViewDistance; //00934858,BSS0
    float& currentViewDistance; //0093485c,BSS0
    dagor_native::dx9::MatrixTransform& worldViewProjection; //00934ec0,NOT009350c0
    float*& projectionAxisExtents; //0092b784,POINTER to4floats
    NativeGameOpaqueRenderGate*& renderGate; //00934e4c,actual WaterRenderer0xd8 or null
    std::int32_t& transparencyName; //0092b780,Construction's sole Find(global_transp_r)
};

//Original x87 body; ECX=actual0x4c object, three STACK pointers,RET0c.
//The optional box test reuses the verified Foundation00679c7c endpoint and
//the canonical identity axes. No sphere visibility result is substituted.
std::uint8_t __fastcall CheckNativeCitySceneObjectVisibility(
    NativeCitySceneObjectData*,void*,const dagor_native::dx9::MatrixTransform*,
    const float* projectionExtents,const foundation::PerspectiveFrustum*);
void ResetNativeCitySceneLightConstants(); //006630fc,two true shader-global vector setters
void __fastcall WarmupNativeCitySceneMeshes(NativeCityShaderSceneMemberData*); //00660b7c,RET0

//Bounded actual visibility/constants/warmup component. It does not create
//another shader,cache,camera,driver,water or allocator. Warmup publishes only
//the actual complete ONE-slot raw-lightmap interface for its scoped lifetime.
//Full Render00661238/Additional00661f60/Clip0066314c remain separate endpoints;
//this owner alone never makes StreamingScene/World ready.
class GameProcessCitySceneRendering final {
public:
    GameProcessCitySceneRendering(GameProcessFoundation&,GameProcessShaderLibrary&,
        GameProcessShaderMaterials&,GameProcessCityDecals&,GameRenderCacheServices&,
        GamePortalVisibilityServices&,NativeCitySceneRenderState);
    ~GameProcessCitySceneRendering();
    GameProcessCitySceneRendering(const GameProcessCitySceneRendering&)=delete;
    GameProcessCitySceneRendering& operator=(const GameProcessCitySceneRendering&)=delete;
    void Activate();
    void Deactivate() noexcept;
    void ValidateBorrowedOwners() const;
    std::uint8_t CheckVisibility(NativeCitySceneObjectData&,
        const dagor_native::dx9::MatrixTransform&,const float*,
        const foundation::PerspectiveFrustum* = nullptr);
    void ResetLightConstants();
    //The view's object/lightmap headers must borrow the SAME live Loader.
    //Its complete ONE-slot table must have been installed by the real ctor.
    //gameActive0 returns via the original early exit; it is never assigned.
    //Nonzero requires real DX9 methods and genuine native built meshes.
    //Restores cache mode/current resolver on failure and closes any real
    //BeginScene that this call opened. All borrows survive through End/Flush.
    void Warmup(GameProcessCitySceneLoader&,NativeCityShaderSceneMemberData& view);
    //Full per-scene providers supply a SAME native0xDC/raw-LM resolver lease.
    //A genuine ENVI may have zero lightmaps. The caller retains the lease
    //through actual End/Flush; this overload never owns/restores it.
    void Warmup(NativeCityShaderSceneMemberData&,NativeCitySceneResolverLease&);
    const NativeCitySceneRenderState& Cells() const noexcept;
    GameProcessFoundation& Foundation() const noexcept;
    GameProcessShaderMaterials& Materials() const noexcept;
    GameRenderCacheServices& RenderCache() const noexcept;
    GamePortalVisibilityServices& Portals() const noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
