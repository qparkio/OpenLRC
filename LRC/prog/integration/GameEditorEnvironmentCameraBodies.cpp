#include "GameEditorEnvironmentCameraBodies.h"
#include "game/GamePhysicalVector.h"
#include "game/ScoreAffineTransform.h"
#include "native_dx9_driver_dispatch.h"
#include <cmath>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameEditorEnvironmentCameraServices* activeCameraServices=nullptr;
namespace dx = dagor_native::dx9;
using vehicle_math::Vector;
using CameraState = NativeEditorEnvironmentCameraState;

NativeScoreTransform editorTransform(const NativeGameEditorEnvironment& env) {
    using vehicle_math::axis;
    const auto& base = env.identityAffine;
    const Vector right = axis(base, 0), up = axis(base, 1), forward = axis(base, 2);

    // Keep the original float stores between the three local rotations.
    const double ch = std::cos(double(env.horizontalAngle)), sh = std::sin(double(env.horizontalAngle));
    Vector x = right * float(ch) + forward * float(sh);
    Vector z = forward * ch - right * float(sh);
    x.x = right.x * ch + forward.x * sh;
    z.x = forward.x * ch - right.x * sh;
    x = x.store();
    z = z.store();

    const double sv = std::sin(double(env.verticalAngle));
    const float cv = float(std::cos(double(env.verticalAngle)));
    Vector y = (up * cv - z * float(sv)).store();
    const float forwardX = float(z.x);
    z = z * cv + up * float(sv);
    z.x = double(cv) * forwardX + up.x * sv;

    if (env.rollAngle != 0) {
        const double c = std::cos(double(env.rollAngle)), s = std::sin(double(env.rollAngle));
        const Vector originalX = x;
        x = originalX * float(c) - y * float(s);
        x.x = originalX.x * c - y.x * float(s);
        const auto rolledUp = originalX * s + y * float(c);
        y = {originalX.x * s + y.x * c, rolledUp.y, originalX.z * float(s) + y.z * float(c)};
    }
    const auto& pos = env.position;
    NativeScoreTransform pose{{float(x.x), float(x.y), float(x.z),
             float(y.x), float(y.y), float(y.z),
             float(z.x), float(z.y), float(z.z), pos.x, pos.y, pos.z}};
    // The full matrix products added a positive zero in unused components.
    for (int i = 0; i < 9; ++i)
        if (pose.columns[i] == 0) pose.columns[i] = 0;
    return pose;
}

NativeScoreVector origin(const NativeScoreTransform& pose) {
    return {pose.columns[9], pose.columns[10], pose.columns[11]};
}

void applyCamera(CameraState& state, NativeGameEditorEnvironment& env, bool prepare) {
    state.ResolvePose(env);
    env.inverse = InverseCameraTransform(env.transform, prepare);
    state.SetView(env, prepare);
}

CameraState& cameraState(NativeGameEditorEnvironment* self) {
    auto& state = GameEditorEnvironmentCameraServices::Required().state;
    if (!self) throw std::invalid_argument("Editor camera requires an environment");
    if (!state.driver || !state.driver->methods) throw std::logic_error("Editor camera requires Driver3d");
    if (!state.overridePreparation) throw std::logic_error("Camera preparation callback is missing");
    return state;
}
}
void NativeEditorEnvironmentCameraState::ResolvePose(NativeGameEditorEnvironment& env) const {
    auto* source = currentViewport ? currentViewport->source() : nullptr;
    auto* scene = currentScene;
    if (source && source->methods->writeTransform(source, &env.transform)) return;
    if (scene) {
        if (!scene->methods) throw std::logic_error("Scene camera requires a scene interface");
        const auto& methods = GameExtendedSceneDispatch(*scene);
        if (!methods.getCamera) throw std::logic_error("Scene camera method is missing");
        if (methods.getCamera(scene, &env.transform) & 0xffu) return;
    }
    env.transform = editorTransform(env);
}

void NativeEditorEnvironmentCameraState::SetView(const NativeGameEditorEnvironment& env, bool publishPose) const {
    if (publishPose) {
        camera.view = env.inverse;
        camera.inverse = env.transform;
        camera.position = origin(env.transform);
    } else {
        camera.position = env.position;
    }

    dx::AffineTransform view;
    std::memcpy(view.value, env.inverse.columns, sizeof(view.value));
    dx::Methods(*driver).SetAffineTransform(driver, 2, &view);
    const double projection = double(perspective) * env.zoom;
    dx::Methods(*driver).SetPerspective(driver, float(projection / viewportScaleX),
        float(projection / (viewportScaleY * .75)), nearPlane, farPlane);
}

GameEditorEnvironmentCameraServices::GameEditorEnvironmentCameraServices(
    NativeEditorEnvironmentCameraState cells) noexcept :state(cells) {}
GameEditorEnvironmentCameraServices::~GameEditorEnvironmentCameraServices(){Deactivate();}
void GameEditorEnvironmentCameraServices::Activate() {
    if(activeCameraServices&&activeCameraServices!=this)
        throw std::logic_error("Native editor camera cells already have an active owner");
    if(active_)return;
    activeCameraServices=this;active_=true;
}
void GameEditorEnvironmentCameraServices::Deactivate() noexcept {
    if (activeCameraServices == this) activeCameraServices = nullptr;
    active_ = false;
}
GameEditorEnvironmentCameraServices& GameEditorEnvironmentCameraServices::Required() {
    if(!activeCameraServices)throw std::logic_error("Native editor camera bindings are not active");
    return *activeCameraServices;
}
NativeEditorCameraSource* PrimaryGameEditorCameraSource() {
    auto* viewport = GameEditorEnvironmentCameraServices::Required().state.currentViewport;
    return viewport ? viewport->primary : nullptr;
}
NativeEditorCameraSource* OverrideGameEditorCameraSource() {
    auto* viewport = GameEditorEnvironmentCameraServices::Required().state.currentViewport;
    return viewport ? viewport->overrideSource : nullptr;
}
std::uint32_t __cdecl DefaultGameEditorPreparationOverride() { return 0; }

void __fastcall BindGameEditorEnvironmentCamera(NativeGameEditorEnvironment* self, void*) {
    auto& state = cameraState(self);
    auto*& driver = state.driver;
    std::uint32_t width = 0, height = 0;
    dx::Methods(*driver).GetRenderTargetSize(driver, &width, &height);
    dx::Methods(*driver).SetViewport(driver, 0, 0, width, height, 0, 1);
    applyCamera(state, *self, false);
}

void __fastcall PrepareGameEditorEnvironmentCamera(NativeGameEditorEnvironment* self, void*,
                                                   std::int32_t milliseconds) {
    auto& state = cameraState(self);
    if (!(state.overridePreparation() & 0xffu)) applyCamera(state, *self, true);
    if (milliseconds) self->previousPosition = origin(self->transform);
    PrepareGameRenderModules(state.renderModules, milliseconds);
}
}
