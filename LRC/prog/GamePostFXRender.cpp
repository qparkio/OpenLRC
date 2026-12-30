#include "GamePostFXPass.h"
#include "game/GameCarPlayer.h"
#include "game/GamePhysicalVector.h"
#include "game/GameVehiclePhysicalStorage.h"
#include "game/ScoreReplayServices.h"
#include <algorithm>
#include <utility>

namespace lrc::game {
using namespace postfx;
namespace {
using vehicle_math::Vector;
NativeScoreVehicle* localCar() {
    auto* player = lrc_score_players::getLocalPlayer();
    return player && player->isLocal() ? PhysicalPlayerVehicle(player) : nullptr;
}
bool useNitroBlur() {
    const auto* car = reinterpret_cast<const NativePhysicalVehicleStorage*>(localCar());
    return car && car->boostRequested && car->torqueBoost > 0.01f &&
           !ScoreReplayServices::Required().PlaybackEnabled();
}
void updateColor(Renderer& r) {
    const auto* car = localCar();
    r.targetColor = car && (car->regenFlags & 1) ? r.regenerationColor : Color{1, 1, 1, 1};
    const double k = std::min(1.0, double(r.colorBlend) * r.dt);
    const auto blend = [&](float& channel, float target) {
        channel = float(channel + (double(target) - channel) * k);
    };
    blend(r.blendedColor.r, r.targetColor.r);
    blend(r.blendedColor.g, r.targetColor.g);
    blend(r.blendedColor.b, r.targetColor.b);
    blend(r.blendedColor.a, r.targetColor.a);
}
void drawScene(NativeGameRenderModules* modules, effect::Texture* output) {
    auto* hdr = state().hdr;
    if (hdr && hdr->floatingPoint) {
        DrawGameHdr(hdr, nullptr, modules, output);
    } else {
        if (output) effect::api().SetPrimaryTextureRenderTarget(effect::driver(), output, 0, 1);
        BeforeDrawGameRenderModules(*modules);
        DrawGameRenderModulePass(*modules);
    }
}
void filter(Renderer& r) {
    auto& s = state();
    const Point center{};
    const Color white{1, 1, 1, 1};
    ApplyGameGaussian(&s.gaussian[0], nullptr, r.textures[Scene], r.textures[LowResB], &center, &white);
    ApplyGameGaussian(&s.gaussian[2], nullptr, r.textures[LowResB], r.textures[LowResA],
                      s.horizontalOffsets.entries, s.horizontalWeights.entries);
    ApplyGameGaussian(&s.gaussian[1], nullptr, r.textures[LowResA], r.textures[LowResB],
                      s.verticalOffsets.entries, s.verticalWeights.entries);
}
void setVector(Renderer& r, Variable name, Color v) {
    const auto data = effect::vector(v.r, v.g, v.b, v.a);
    SetGameShaderMaterialVector(r.material, nullptr, r.variables[name], &data);
}
void setTexture(Renderer& r, Variable name, Target texture) {
    SetGameShaderMaterialTexture(r.material, nullptr, r.variables[name], r.textureIds[texture]);
}
void motion(Renderer& r, bool nitro) {
    auto* driver = effect::driver();
    const auto& api = effect::api();
    const float plane = nitro ? r.nitroPlaneZ : r.planeZ;
    const auto time = nitro ? r.nitroBlurTime : r.blurTime;
    setTexture(r, Source, LowResB);
    SetGameShaderMaterialInt(r.material, nullptr, r.variables[Mode], 0);
    setVector(r, TextureSize, {0.5f, -0.5f, float(0.5 + 0.5 / r.width), float(0.5 + 0.5 / r.height)});
    float sx = 0, sy = 0, nearPlane = 0, farPlane = 0;
    api.GetPerspective(driver, &sx, &sy, &nearPlane, &farPlane);

    Vector v = r.velocity;
    const double length = v.length();
    float speed = float(length);
    if (length > r.maxBlurVelocity) {
        v = v * (double(r.maxBlurVelocity) / speed);
        speed = float(v.length());
    }
    setVector(r, Velocity, {float(v.x * sx / plane), float(v.y * sy / plane), float(-v.z / plane), 0});
    const double duration = -std::max(0.0, double(time.y) * speed + time.x);
    setVector(r, Level, {0, float(duration / 3), float(2 * duration / 3), float(duration)});
    api.SetPrimaryTextureRenderTarget(driver, r.textures[LowResA], 0, 0);
    effect::drawMesh(r.mesh);
}
void composite(Renderer& r, bool nitro) {
    effect::api().RestoreBackbuffer(effect::driver());
    SetGameShaderMaterialInt(r.material, nullptr, r.variables[Mode], 1);
    setTexture(r, Source, Scene);
    setTexture(r, BlurTexture, LowResA);
    const auto side = nitro ? r.nitroBlurSide : r.blurSide;
    // The mask uses the original speed even when motion samples are capped.
    const auto blend = std::clamp(float(Vector(r.velocity).length() * side.y + side.x), 0.f, 1.f);
    setVector(r, Level, {blend, blend, blend, 0});
    setVector(r, ModColor, r.blendedColor);
    effect::drawMesh(r.mesh);
}
} // namespace

void __fastcall ActGamePostFX(NativePostFXRenderModule* module, void*, int elapsedMs) {
    auto& r = *RequiredGamePostFXRenderer();
    if (!elapsedMs) return;
    const auto& camera = state().camera;
    const double dt = elapsedMs * double(0.001f);
    r.dt = float(dt);
    const Vector velocity = -(Vector(camera.position) - module->previousCamera) / dt;
    // The original keeps the first dot product in the FPU while it stores
    // the world velocity to a single-precision vector for the next two.
    auto view = vehicle_math::rotate(camera.view, velocity.store());
    view.x = vehicle_math::rotate(camera.view, velocity).x;
    // Camera cuts must not cause a full-screen smear.
    r.velocity = view.squared() > 19290.123f ? NativeScoreVector{} : view.store();
    module->previousCamera = camera.position;
    updateColor(r);
}
void __fastcall RenderGamePostFX(Renderer* owner, void*, NativeGameRenderModules* modules) {
    auto& r = *owner;
    auto& s = state();
    if (s.target->methods->current(s.target) != 1) {
        drawScene(modules, nullptr);
        return;
    }
    const bool nitro = useNitroBlur();
    {
        ScopedTarget saved;
        if (s.reloadHdr) reloadHdr(r);
        if (s.water) DrawGameWater(s.water, nullptr, modules);
        drawScene(modules, r.textures[Scene]);
        const auto wire = [](int enabled) { effect::api().SetWireframe(effect::driver(), enabled); };
        wire(0);
        try {
            filter(r);
            motion(r, nitro);
            composite(r, nitro);
        } catch (...) {
            if (s.restorePipeline) wire(1);
            throw;
        }
        if (s.restorePipeline) wire(1);
    }
    std::swap(r.textures[Scene], r.textures[Previous]);
    std::swap(r.textureIds[Scene], r.textureIds[Previous]);
}
} // namespace lrc::game
