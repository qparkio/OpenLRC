#include "GameWorldRendering.h"
#include "GameApplicationScene.h"
#include "GameProcessCityScenes.h"
#include "game/GameVehicleFlareRenderer.h"
#include "game/ScoreAffineTransform.h"
#include <stdexcept>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
GameWorldRenderingServices* active;
// The driver stores four rows with a stride of four. The scene uses
// the three axes of the inverse view and the perspective origin.
foundation::PerspectiveFrustum reflectionFrustum(const dx9::MatrixTransform& view) {
    NativeScoreTransform affine;
    for (int i = 0; i < 12; ++i) affine.columns[i] = view.value[i+i/3];
    const auto inverse = InverseCameraTransform(affine);
    const auto column = [&](int i) {
        const auto* v = inverse.columns + 3*i;
        return foundation::Vector3{v[0], v[1], v[2]};
    };
    return {{column(0), column(1), column(2)}, column(3)};
}

dx9::AffineTransform skyView(const dx9::AffineTransform& view, const NativeScoreVector& position) {
    auto result = view;
    for (int i = 0; i < 3; ++i)
        result.value[9+i] = float(-double(view.value[i])*position.x
                                  -double(view.value[i+3])*position.y
                                  -double(view.value[i+6])*position.z);
    return result;
}
}

GameWorldRenderingServices::GameWorldRenderingServices(NativeGameWorldRenderState state,
    GameCubemapServices& cubemap, GameRenderBatchServices& batch, ScoreReplayServices& replay,
    streaming::StreamingSceneHost& scenes) noexcept
    : state(state), cubemap(cubemap), batch(batch), replay(replay), scenes(scenes) {}
GameWorldRenderingServices::~GameWorldRenderingServices() { Deactivate(); }
void GameWorldRenderingServices::Activate() {
    if (active && active != this) throw std::logic_error("Game world rendering is already active");
    active = this;
}
void GameWorldRenderingServices::Deactivate() noexcept {
    if (active == this) active = nullptr;
}
GameWorldRenderingServices& GameWorldRenderingServices::Required() {
    if (!active) throw std::logic_error("Existing Engine world rendering owners are required");
    return *active;
}
void DrawGameBackground() {
    auto& owner = GameWorldRenderingServices::Required();
    auto*& driver = owner.cubemap.state.driver;
    dx9::Methods(*driver).ClearViewport(driver, 7, 0x00404040u, 1, 0);
    if (!owner.state.sky) return;

    dx9::Methods(*driver).SetFogPipeline(driver, 0);
    dx9::Methods(*driver).SetClipPlaneMask(driver, 0);
    dx9::AffineTransform saved{};
    dx9::Methods(*driver).GetAffineTransform(driver, 2, &saved);
    const auto view = skyView(saved, owner.state.skyPosition);
    const auto restore = [&] {
        dx9::Methods(*driver).SetAffineTransform(driver, 2, &saved);
        dx9::Methods(*driver).SetFogPipeline(driver, owner.batch.state.fogPipeline);
        dx9::Methods(*driver).SetClipPlaneMask(driver, owner.batch.state.clipMask);
    };
    // Keep the host's raw lightmap references alive through both passes
    // and the batch flush, including an interrupted draw.
    try {
        dx9::Methods(*driver).SetAffineTransform(driver, 2, &view);
        owner.scenes.BeginRender();
        try {
            owner.scenes.Render(*owner.state.sky);
            owner.scenes.RenderAdditionalPass(*owner.state.sky);
        } catch (...) {
            owner.scenes.EndRender();
            throw;
        }
        owner.scenes.EndRender();
    } catch (...) {
        restore();
        throw;
    }
    restore();
}

void DrawGameRoadGeometry() {
    auto& cars = GameWorldRenderingServices::Required().replay.NativeState().vehicles;
    RenderPhysicalFactoryFlares([&] {
        for (int i = 0; i < cars.count; ++i) {
            auto* car = cars.entries[i];
            if (!car || !car->methods->impactEffects(car) || !car->methods->visible(car)) continue;
            if (std::uint8_t(car->methods->command(car, 0x10000001)) && car->resetting) continue;
            // A vehicle callback may replace the entry or its active effects.
            if (i >= cars.count) break;
            car = cars.entries[i];
            auto* effects = car ? car->methods->impactEffects(car) : nullptr;
            if (!effects) continue;
            for (int j = 0; j < effects->effects.count; ++j)
                DrawPhysicalFactoryFlare(effects->effects.entries[j]);
        }
    });
}

void __fastcall DrawGameWorld(std::int32_t vertexThreshold) { //004357bc
    auto& owner=GameWorldRenderingServices::Required();
    auto& scene=GameApplicationSceneServices::Required();
    auto* actual=dynamic_cast<GameProcessCityScenes*>(&owner.scenes);
    if(!actual)throw std::logic_error("Reflection world requires the canonical native city scene provider");
    auto*& driver=owner.cubemap.state.driver;
    float scaleX,scaleY,nearPlane,farPlane;
    dx9::Methods(*driver).GetPerspective(driver,&scaleX,&scaleY,&nearPlane,&farPlane);
    scene.engine.SetCameraFrustum(owner.cubemap.state.camera,scaleX,scaleY,nearPlane,0);
    scene.ApplyFog();
    actual->BeginRender();
    try {
        for(auto* identity:scene.state.worldScenes.Scenes())if(identity){
            dx9::Methods(*driver).SetMatrixTransform(driver,0x100,&owner.cubemap.state.worldMatrix);
            dx9::MatrixTransform projection,view;
            float extents[4];
            dx9::Methods(*driver).GetWorldViewProjection(driver,&projection,extents);
            dx9::Methods(*driver).GetMatrixTransform(driver,2,&view);
            auto frustum = reflectionFrustum(view);
            dx9::Methods(*driver).GetPerspective(driver, &scaleX, &scaleY, &frustum.nearDistance, &frustum.farDistance);
            frustum.halfWidth = frustum.nearDistance / scaleX;
            frustum.halfHeight = frustum.nearDistance / scaleY;
            actual->RenderReflection(*identity,vertexThreshold,projection,extents,frustum);
        }
        actual->EndRender();
    }catch(...){
        //Rows can borrow scene/lightmap data until the real Batch Flush ends.
        //Never abandon or discard those borrows on a submission exception.
        if(actual->RenderScopeActive())actual->EndRender();
        throw;
    }
}
}

