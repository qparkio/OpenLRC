#pragma once

#include "GameProcessCarModelVisual.h"
#include "GameRenderBatch.h"
#include "GameRenderCache.h"
#include "GameProcessShaderLibrary.h"

namespace lrc::game {

struct NativeModelSceneSubmitCounts {
    std::int32_t groups=0, visibleNodes=0, firstRows=0, secondRows=0;
};

// Pure native data kernels used by0068A290/0068A7E8. Lighting starts at the
// instance node's+30 and spans0x6c: twelve matrix words followed by fifteen
// presentation words. It is not a single twelve-word affine matrix.
bool BeginModelSceneBounds(NativeGarageSceneLod&, NativeActorSceneInstance&, const NativeScoreTransform&);
void ReadNativeModelLighting(const NativeActorPresentationData&,
    std::uint32_t (&harmonics)[9][4], std::uint32_t (&direction)[4]);
void ReadNativeModelSceneLighting(const NativeActorSceneInstanceNode&,
    std::uint32_t (&harmonics)[9][4],std::uint32_t (&direction)[4]);
NativeActorBoundsResult TransformNativeModelSceneBounds(
    const NativeScoreTransform&,const NativeGarageSceneLod&);
//The same preflight without driver/global checks; useful for DATA owners to
//detect a not-yet-built mesh boundary before attempting GPU submission.
NativeModelSceneSubmitCounts ValidateNativeModelStaticScene(
    const NativeCarModelScene&,const NativeActorSceneInstance&);

//0068A290/0068A7E8 static-node submission. All graphics, shader globals,
// declarations and cache storage are borrowed from the sole existing owners.
// The second argument's uint32 is the ABI word of a FLOAT opacity, not flags.
class GameProcessModelSceneRenderer final:public GameCarModelSceneRenderer {
public:
    GameProcessModelSceneRenderer(GameProcessCarModelVisual&,
        GameProcessShaderLibrary&,GameRenderBatchServices&,GameRenderCacheServices&) noexcept;
    ~GameProcessModelSceneRenderer() override;
    GameProcessModelSceneRenderer(const GameProcessModelSceneRenderer&)=delete;
    GameProcessModelSceneRenderer& operator=(const GameProcessModelSceneRenderer&)=delete;
    //After the real driver and original shader cache have loaded: resolve the
    //eleven original names through00646B18 lookup, verify their real types,
    //then bind this capability to the native visual owner. No names are added.
    void Activate();
    void Shutdown() noexcept;
    bool Active() const noexcept;
    //Read-only preflight. Unsupported auxiliary/morph/skin nodes, invalid
    //instance transforms and unbuilt visible meshes fail before any shader,
    //world/cache or bounds flag changes. Zero initial bounds are native data.
    NativeModelSceneSubmitCounts ValidateStaticScene(
        const NativeCarModelScene&,const NativeActorSceneInstance&) const;
    void SubmitFirst(NativeCarModelScene&,NativeActorSceneInstance&,std::uint32_t opacityBits) override;
    void SubmitSecond(NativeCarModelScene&,NativeActorSceneInstance&,std::uint32_t opacityBits) override;
private:
    void ValidateOwners() const;
    void ValidateGlobals() const;
    void SetOpacity(float);
    void SetLighting(const NativeActorSceneInstanceNode&);
    void SetWorld(const NativeScoreTransform&);
    void SetIdentityWorld();
    void SubmitAuxiliary(NativeCarModelScene&,NativeActorSceneInstance&,bool transparent,bool second);
    GameProcessCarModelVisual& visual_;
    GameProcessShaderLibrary& library_;
    GameRenderBatchServices& batch_;
    GameRenderCacheServices& cache_;
    std::int32_t harmonics_[9]{-1,-1,-1,-1,-1,-1,-1,-1,-1}; //009A1110..30
    std::int32_t opacity_=-1,direction_=-1; //009A110C/009A1134
    bool active_=false;
};

}
