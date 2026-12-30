#include "reftex.h"
#include "game/GamePlayer.h"
#include "game/GamePlayerParameters.h"
#include "game/GamePhysicalVector.h"
#include "game/GameRendererRoutines.h"
#include "game/GameVehicleGroundTrace.h"
#include "game/GameVehicleFactory.h"
#include "game/ScoreReplayServices.h"
#include "integration/GameActorStorage.h"
#include "include/native_dx9_texture_dispatch.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
using vehicle_math::axis;
using vehicle_math::Vector;
using Affine = dx9::AffineTransform;
using State = NativeGameReflectionState;
GameReflectionServices* activeReflection;
GameReflectionServices& host() {
    return GameReflectionServices::Required();
}
State& state() {
    return host().state;
}
const dx9::DriverMethods& api() {
    return dx9::Methods(*state().driver);
}
void check(bool ok, int line) {
    if (ok) return;
    auto& d = host().foundation.Diagnostics();
    d.SetContext("../..\\LRC/prog\\reftex.cpp", line);
    d.FatalImmediate("Driver3d error:\n%s", api().GetDriverDiagnostic(state().driver));
    throw std::runtime_error("Reflection texture operation failed");
}
void view(const Affine& matrix) {
    api().SetAffineTransform(state().driver, 2, &matrix);
}
Affine currentView() {
    Affine result;
    std::memcpy(result.value, state().camera.view.columns, sizeof(result.value));
    return result;
}
struct MirroredView {
    MirroredView() { api().ToggleCullFlipped(state().driver); }
    ~MirroredView() {
        view(currentView());
        api().ToggleCullFlipped(state().driver);
    }
};
template <class Draw> void submit(Draw draw) {
    EngineBeginRenderCall0064d138();
    try {
        draw();
    } catch (...) {
        EngineEndRenderCall0064d7ec();
        throw;
    }
    EngineEndRenderCall0064d7ec();
}

// Multiply the view by a reflection in the plane through 'point'. Keep
// the stored columns at float precision and the in-flight dot products
// in the precision used by the camera math.
Affine reflectedView(Vector n, Vector point) {
    const auto& camera = state().camera.view;
    const auto offset = (n * (2 * n.dot(point))).store();
    const float xx = 1.f - 2 * float(n.x * n.x);
    const float yx = -2 * float(n.x * n.y), zx = -2 * float(n.x * n.z);
    const double xy = -2 * n.x * n.y, yy = 1 - 2 * n.y * n.y;
    const float zy = -2 * float(n.y * n.z), zz = 1.f - 2 * float(n.z * n.z);
    Affine result;
    for (int row = 0; row < 3; ++row) {
        const double x = camera.columns[row], y = camera.columns[row + 3], z = camera.columns[row + 6];
        result.value[row] = float(x * xx + y * yx + z * zx);
        result.value[row + 3] =
            float(x * (row < 2 ? xy : float(xy)) + y * (row == 0 ? yy : float(yy)) + z * zy);
        result.value[row + 6] = float(x * zx + y * zy + z * zz);
        result.value[row + 9] = float(x * offset.x + camera.columns[row + 9] + y * offset.y + z * offset.z);
    }
    return result;
}
bool ground(const NativeScoreVector& p, NativeScoreVector& normal, Vector& contact) {
    constexpr NativeScoreVector down{0, -1, 0};
    int material = 0;
    float distance = 100;
    if (!TracePhysicalGroundNormal(&p, &down, &distance, &normal, &material)) return false;
    distance = 100;
    if (!TracePhysicalGround(&p, &normal, &distance, &material)) return false;
    contact = Vector(p) + Vector(normal) * distance;
    return true;
}
bool wheelPlane(NativeScoreVehicle& vehicle, float deltaTime) {
    auto& s = state();
    auto& points = s.planePoints;
    points.count = 0;
    for (int i = 0; i < vehicle.segmentCount; ++i) {
        const auto& segment = vehicle.segments[i];
        if (segment.wheelIndex < 0) continue;
        NativeScoreVector normal{};
        Vector hit;
        if (ground(axis(segment.referenceTransform, 3).store(), normal, hit))
            AppendActorRecord(points, hit.store(), 8);
    }
    NativeScoreVector normal, center;
    if (!FitGameReflectionPlane(&points, &normal, &center)) return false;
    if (!s.forcePlaneUpdate) {
        const double k = std::min(1.0, double(s.smoothingCoefficient) * deltaTime);
        const auto blend = [&](Vector a, Vector b) { return a + (b - a) * k; };
        center = blend(vehicle.reflectionPlanePosition, center).store();
        normal = blend(vehicle.reflectionPlaneNormal, normal).unit().store();
    }
    vehicle.reflectionPlaneNormal = normal;
    vehicle.reflectionPlanePosition = center;
    view(reflectedView(normal, center));
    return true;
}

bool visible(NativeScoreVehicle& car) {
    NativeScoreTransform transform;
    car.methods->writeTransform(&car, &transform);
    const Vector pos = axis(transform, 3);
    const auto& v = state().camera.view;
    const Vector p = axis(v, 0) * pos.x + axis(v, 3) + axis(v, 1) * pos.y + axis(v, 2) * pos.z;
    const double distance = p.squared();
    if (distance > car.farDistanceSquared) {
        car.reflectionRenderState = 0;
        return false;
    }
    if (p.z <= -car.radius) {
        car.reflectionRenderState = 1;
        return false;
    }
    car.reflectionRenderState = 2;
    const double nearLimit = car.nearDistanceSquared;
    const double alpha =
        distance <= nearLimit ? 1 : 1 - (distance - nearLimit) / (car.farDistanceSquared - nearLimit);
    car.methods->updateScene(&car);
    // Faded objects are updated, but only fully opaque ones get a mirror pass.
    return alpha == 1;
}
void releaseScratch(void* context) {
    static_cast<ScoreNativeTable<NativeScoreVector>*>(context)->release();
}
} // namespace
GameReflectionServices::GameReflectionServices(NativeGameReflectionState state,
                                               GameFoundationBridge& foundation,
                                               resources::ManagedTextureManager& textures,
                                               dagor_native::shaders::ShaderNameRegistry& names,
                                               dagor_native::shaders::ShaderGlobalRuntime& shaders,
                                               GameSceneFlareServices& flares,
                                               foundation::LifecycleExitRegistration exits) noexcept
    : state(state), foundation(foundation), textures(textures), names(names), shaders(shaders),
      flares(flares), exits(exits) {}
GameReflectionServices::~GameReflectionServices() {
    Deactivate();
}
void GameReflectionServices::Activate() {
    if (activeReflection && activeReflection != this)
        throw std::logic_error("Another native reflection adapter is active");
    activeReflection = this;
}
void GameReflectionServices::Deactivate() noexcept {
    if (activeReflection == this) activeReflection = nullptr;
}
GameReflectionServices& GameReflectionServices::Required() {
    if (!activeReflection) throw std::logic_error("Native game reflection services required");
    return *activeReflection;
}
void ApplyGameReflectionParameters() {
    const auto* parameters = GetGamePlayerParameters();
    // Native0042a480 publishes a DWORD without an x87 conversion.
    std::memcpy(&GameReflectionServices::Required().state.smoothingCoefficient,
                &parameters->reflectionNormalSmoothing, sizeof(float));
}
void __fastcall ConfigureSceneTextures0042a490(foundation::IniReader& reader) {
    reader.SelectSection("reflection");
    if (!reader.GetBool("use", false)) return;
    auto& s = state();
    if (s.texture) ReleaseSceneTextures0042a6fc();
    auto& m = api();
    std::uint32_t width = 0, height = 0;
    check(m.GetRenderTargetSize(s.driver, &width, &height) != 0, 0x3b);
    const auto flags = m.GetDriverCapabilities(s.driver)->flags2 & 0x40 ? 0x3036 : 0x1036;
    auto* texture = m.CreateTextureImage(s.driver, nullptr, width, height, flags, 1);
    check(texture != nullptr, 0x43);
    try {
        static_cast<const dx9::TextureCommonMethods*>(texture->methods)->SetAddress(texture, 3);
        const auto name = dagor_native::shaders::FindMaterialShaderName(host().names, "rtex");
        s.textureId = resources::RegisterManagedTexture(host().textures, "rtex",
                                                        reinterpret_cast<resources::RawTexture>(texture));
        s.shaderVariable = name;
        s.texture = texture;
    } catch (...) {
        texture->methods->Release(texture);
        throw;
    }
}
void ReleaseSceneTextures0042a6fc() {
    auto& s = state();
    if (s.shaderVariable != -1)
        dagor_native::shaders::SetShaderGlobalTexture(host().shaders, s.shaderVariable, -1);
    if (s.texture) {
        if (s.textureId != -1) resources::UnregisterManagedTexture(host().textures, s.textureId);
        s.texture->methods->Release(s.texture);
    }
    s.texture = nullptr;
    s.shaderVariable = -1;
}
void UpdateGameSceneTextures() {
    auto& s = state();
    if (s.shaderVariable != -1)
        dagor_native::shaders::SetShaderGlobalTexture(host().shaders, s.shaderVariable, s.textureId);
}
void AdvanceGameSceneTextures(float dt) {
    RenderGameReflectionTextures(dt);
}
void __stdcall RenderGameReflectionTextures(float dt) {
    auto& s = state();
    if (!s.texture) return;
    const auto& m = api();
    m.GetDriverCapabilities(s.driver);
    dx9::SavedRenderTarget saved{};
    m.SaveRenderTarget(s.driver, &saved);
    try {
        check(m.SetPrimaryTextureRenderTarget(s.driver, s.texture, 0, 1) != 0, 0x53);
        check(m.ClearViewport(s.driver, 3, 0, 1, 0) != 0, 0x54);
        const auto* player = lrc_score_players::getLocalPlayer();
        auto* actor = player ? player->actorBC : nullptr;
        if (s.mode->methods->current(s.mode) == 1) RenderGameReflectionEnvironment();
        DrawGameReflectionFlares();
        RenderGamePhysicalReflections(0, nullptr, dt);
        RenderGameVehicleReflection(actor, 0);
        RenderGameVehicleReflection(actor, 1);
        RenderGamePhysicalReflections(1, nullptr, dt);
    } catch (...) {
        m.ApplySavedRenderTarget(s.driver, &saved);
        throw;
    }
    m.ApplySavedRenderTarget(s.driver, &saved);
}
void RenderGameReflectionEnvironment() {
    auto& modules = state().renderModules.entries;
    for (int i = 0; i < modules.count; ++i) {
        auto* module = modules.entries[i];
        if (!module) continue;
        auto& methods = *reinterpret_cast<const NativeGameRenderModuleLifecycleMethods*>(module->methods);
        if (!methods.name) continue;
        const char* name = methods.name(module);
        if (!name || std::strcmp(name, "environment") != 0) continue;
        MirroredView restore;
        auto matrix = currentView();
        // The environment is reflected across the horizontal plane at y=0.
        const auto up = vehicle_math::rotate(state().camera.view, {0, -1, 0}).store();
        matrix.value[3] = up.x;
        matrix.value[4] = up.y;
        matrix.value[5] = up.z;
        view(matrix);
        submit([&] { methods.beforeDraw(module); });
        return;
    }
}
void __fastcall RenderGameVehicleReflection(NativeGamePlayerActor* actor, std::uint8_t phase) {
    if (!actor) return;
    NativeScoreVector position, normal;
    Vector hit;
    actor->methods->getPosition(actor, &position);
    if (!ground(position, normal, hit)) return;
    const auto matrix = reflectedView(Vector(normal).unit(), hit);
    MirroredView restore;
    view(matrix);
    constexpr std::uint32_t opaque = 0x3f800000; // actor submission carries float 1.0 in a DWORD
    submit([&] {
        if (phase)
            actor->methods->secondaryRender(actor, opaque);
        else
            actor->methods->submit(actor, opaque);
    });
}
void __fastcall RenderGamePhysicalReflections(std::uint8_t phase, void*, float dt) {
    auto& s = state();
    if (!(s.scratchInitialized & 1)) {
        s.planePoints.initialize(lrc_score_host::scoreAllocator);
        auto& exits = host().exits;
        exits.add(exits.context, &releaseScratch, &s.planePoints);
        s.scratchInitialized |= 1;
    }
    {
        MirroredView restore;
        for (int i = 0; i < s.vehicles.count; ++i) {
            auto* car = s.vehicles.entries[i];
            if (!car || !(car->methods->command(car, 0x10000000u) & 0xff)) continue;
            if (!visible(*car) || !wheelPlane(*car, dt)) continue;
            using Draw = void(__thiscall*)(NativeScoreVehicle*, float);
            auto draw = reinterpret_cast<Draw>(car->methods->unknown58[phase ? 2 : 1]);
            submit([&] { draw(car, 1.f); });
        }
    }
    s.forcePlaneUpdate = 0;
}
void ReleaseGameReflectionScratch() {
    state().planePoints.release();
}
} // namespace lrc::game
