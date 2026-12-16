#pragma once
#include "GameProcessCitySceneRendering.h"
#include "GameProcessCityLightmapBinding.h"
#include "GameProcessCitySceneResolverLease.h"
#include "GameRenderBatch.h"
#include "recovery/streaming_resources.h"
#include <memory>

namespace lrc::game {

//References to the original additional scene cells; Main owns them once.
//Neither Activate nor a pass resets the renderer policy or camera state.
struct NativeCityScenePassState {
    float& opaqueViewDistance; //00934854,BSS0;s_farClipRange.x
    dagor_native::dx9::MatrixTransform& extraMatrix; //00934e60,BSS16floats0
    std::uint8_t& extraMatrixValid; //00934ea0,BSS0,NOT float
    std::uint8_t& orderedSecondPolicy; //0092b5bc,PE1,NOT float
    ScoreNativeTable<NativeCitySceneObjectData>*& sortObjects; //00934f50,BSSnullptr
    std::int32_t& clipClock; //0092b788,PE-1
    float (&clipPlanes)[20]; //00934f00..4f,BSS0,five4-word planes
    const std::uint32_t& rendererFlags; //0092b7b0,SAME Construction policy
};

//Direct original methods. ShaderScene's native interface still has exactly
//ONE lightmap getter; these are not invented virtual renderer/dtor slots.
void __fastcall RenderNativeCityScene(NativeCityShaderSceneMemberData*); //00661238,RET0
void __fastcall RenderAdditionalNativeCityScene(NativeCityShaderSceneMemberData*); //00661f60,RET0
void __fastcall SubmitNativeCityReflectionObject(NativeCitySceneObjectData*,void*,
    const dagor_native::dx9::MatrixTransform*,const float*,
    const foundation::PerspectiveFrustum*); //00663ca0,RET0c
void __fastcall ClipNativeCityScene(NativeCityShaderSceneMemberData*,void*,
    const streaming::SceneClip*); //0066314c,RET4
std::int32_t __fastcall CompareNativeCitySceneObjects(const void*,const void*); //0065c228,RET0
void __fastcall SubmitNativeCitySceneDecals(NativeCityShaderSceneMemberData*,void*,
    const dagor_native::dx9::MatrixTransform*,const float*); //00661c2c,RET8

//Actual Render/Additional/Clip leaf composition. Uses the existing rendering,
//Batch,cache,material,matrix,decal,driver,clock and allocator owners. The caller
//keeps its raw-lightmap lease AND scene graph alive through actual Flush/End;
//a queued submission is not a completed draw. This component never publishes
//a full scene/World or completes ctor/read/warmup/destruction on their behalf.
class GameProcessCityScenePasses final {
public:
    GameProcessCityScenePasses(GameProcessCitySceneRendering&,GameRenderBatchServices&,
        GameProcessCityDecals&,NativeCityScenePassState);
    ~GameProcessCityScenePasses();
    GameProcessCityScenePasses(const GameProcessCityScenePasses&)=delete;
    GameProcessCityScenePasses& operator=(const GameProcessCityScenePasses&)=delete;
    void Activate();
    void Deactivate() noexcept;
    void ValidateBorrowedOwners() const;
    void Render(NativeCityShaderSceneMemberData&,NativeCitySceneResolverLease&);
    void Additional(NativeCityShaderSceneMemberData&,NativeCitySceneResolverLease&);
    //Finite genuine Loader witnesses use its existing scoped resolver. No
    //scope is closed/restored by these overloads; its caller owns Flush/End.
    void Render(NativeCityShaderSceneMemberData&,GameProcessCitySceneLoader&,
        ScopedNativeCityLightmaps&);
    void Additional(NativeCityShaderSceneMemberData&,GameProcessCitySceneLoader&,
        ScopedNativeCityLightmaps&);
    void Clip(NativeCityShaderSceneMemberData&,const streaming::SceneClip&);
    //CPU comparator test uses the original global object-table/camera inputs
    //and original00795360 sorter; restores the previous table on exception.
    void SortObjects(ScoreNativeTable<NativeCitySceneObjectData>&,
        std::int32_t* indices,std::int32_t count);
    const NativeCityScenePassState& Cells() const noexcept;
    GameProcessCitySceneRendering& Rendering() const noexcept;
    GameRenderBatchServices& Batch() const noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
