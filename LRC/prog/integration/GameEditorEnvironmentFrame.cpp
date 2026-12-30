#include "GameEditorEnvironmentFrame.h"
#include "GameProcessEditorEnvironment.h"
#include "GameProcessInput.h"
#include "GameProcessVideo.h"
#include "game/GamePhysicalVector.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include "drv/input/RecoveredDirectInputMouse.h"
#include "NumericConversion.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace lrc::game::editor_frame {
namespace {
namespace dx = dagor_native::dx9;
using vehicle_math::Vector;

struct FrameEvents {
    input::EventIdList list;
    ~FrameEvents() { input::ReleaseEventIdList(list); }
};

void advanceCamera(NativeGameEditorEnvironment& env, const NativeEditorEnvironmentSettings& settings,
                   const input::EventIdList& events, const NativeScoreVector& previous) {
    // The fly-mode flags are latched by input. A consumed or released key clears
    // its latch. An accelerator alone must not start motion in a different mode.
    enum Key { Forward, Backward, Left, Right, Up, Down, WorldUp, WorldDown, Turbo };
    const auto active = [&](Key key) {
        auto& latched = env.flyKeys[key == Turbo ? 0 : key + 1];
        if (!input::ContainsEventId(events, acceleratorBase | key)) latched = 0;
        return latched != 0;
    };
    const double speed = active(Turbo) ? settings.turboSpeed : settings.flySpeed;
    Vector direction;
    const auto move = [&](Key key, int axis, int sign) {
        if (active(key))
            direction = (direction + vehicle_math::axis(env.transform, axis) * sign).store();
    };
    move(Forward, 2, 1);
    move(Backward, 2, -1);
    move(Left, 0, -1);
    move(Right, 0, 1);
    move(Up, 1, 1);
    move(Down, 1, -1);
    if (active(WorldUp)) direction = (direction + Vector{0, 1, 0}).store();
    if (active(WorldDown)) direction = (direction + Vector{0, -1, 0}).store();

    const bool stopped = direction.x == 0 && direction.y == 0 && direction.z == 0;
    const double inertia = stopped ? settings.stopInertia : settings.flyInertia;
    const Vector velocity = Vector(env.flyVelocity) * inertia + direction * ((1 - inertia) * speed);
    env.flyVelocity = velocity.store();
    env.position = (Vector(env.position) + velocity).store();
    if (settings.positionFilter) settings.positionFilter(&env.position, &previous);
}

void setFogRange(dx::InitializingDriver* driver, NativeEditorEnvironmentSettings& settings, double scale) {
    const double distance = settings.fogDistance;
    settings.appliedLinearFogStart = float((1.0 - settings.fogStartFactor) * distance * scale);
    settings.appliedLinearFogEnd = float(distance * scale);
    dx::Methods(*driver).SetFogRange(driver, settings.appliedLinearFogStart, settings.appliedLinearFogEnd);
}

double fogScale(const NativeEditorEnvironmentRuntimeBindings& bindings, double projection) {
    const auto& roots = bindings.consoleBindings.process.MathTables().SqrtMantissas();
    return projection / foundation::ApproximateSqrt(float(projection * projection + 1), roots);
}

void restoreFog(const NativeEditorEnvironmentRuntimeBindings& bindings) {
    auto*& driver = bindings.camera.state.driver;
    dx::Methods(*driver).SetFogPipeline(driver, bindings.fogPipeline);
    dx::Methods(*driver).SetFogColor(driver, bindings.fogColor);
}

void applyFog(GameEditorEnvironmentRuntime& runtime) {
    const auto& bindings = runtime.Bindings();
    auto*& driver = bindings.camera.state.driver;
    if (!bindings.useFog) {
        bindings.fogPipeline = 0;
        dx::Methods(*driver).SetFogPipeline(driver, 0);
        return;
    }
    restoreFog(bindings);
    dx::Methods(*driver).SetFogMode(driver, bindings.appliedFogMode);
    const auto rangeFog = bindings.video.Globals().capability02000000;
    dx::Methods(*driver).EnableRangeFog(driver, rangeFog);
    if (bindings.appliedFogMode != 3) {
        dx::Methods(*driver).SetFogDensity(driver, bindings.appliedFogDensity);
        return;
    }

    double scale = 1;
    if (!rangeFog) {
        float sx{}, sy{}, nearZ{}, farZ{}, minZ{}, maxZ{};
        std::uint32_t width{}, height{}, x{}, y{}, w{}, h{};
        dx::Methods(*driver).GetPerspective(driver, &sx, &sy, &nearZ, &farZ);
        dx::Methods(*driver).GetRenderTargetSize(driver, &width, &height);
        dx::Methods(*driver).GetViewport(driver, &x, &y, &w, &h, &minZ, &maxZ);
        // The editor uses the left edge of the viewport for this adjustment.
        // On devices with range fog the full distance is used instead.
        if (width) scale = fogScale(bindings, double(x) * sx / width);
    }
    setFogRange(driver, runtime.Settings(), scale);
}

void drawViewport(const NativeEditorEnvironmentRuntimeBindings& bindings,
                  NativeEditorCameraSourceMethods::Draw NativeEditorCameraSourceMethods::* method) {
    const auto& state = bindings.camera.state;
    auto* viewport = state.currentViewport;
    if (!viewport) return;
    if (auto* source = viewport->source()) {
        (source->methods->*method)(source, &state.camera.view, &state.camera.inverse);
    }
    restoreFog(bindings);
}

std::uint32_t markerColor(GameEditorEnvironmentRuntime& runtime) {
    auto* controller = GameProcessEditorEnvironment::Required().CameraState().controller;
    int weight = 128;
    if (controller) {
        auto& cpu = runtime.Bindings().consoleBindings.process.MathCpuClassification();
        if (math::SelectMathBackend(cpu) == math::MathBackend::Initialize) math::InitializeMathCpu(cpu);
        std::uint32_t bits;
        std::memcpy(&bits, &controller->markerPhase, sizeof(bits));
        bits = math::SelectMathBackend(cpu) == math::MathBackend::Simd
            ? math::SinFloatSimd(bits) : math::SinFloatBaseline(bits);
        float sine;
        std::memcpy(&sine, &bits, sizeof(sine));
        weight = std::clamp(TruncateToInt((double(sine) + 1) * 128), 0, 256);
    }
    const auto& colors = runtime.Settings().pointColors;
    std::uint32_t result = 0xff000000u;
    for (int shift = 0; shift < 24; shift += 8) {
        const auto first = (colors[0] >> shift) & 255;
        const auto second = (colors[1] >> shift) & 255;
        result |= ((first * weight + second * (256 - weight)) >> 8) << shift;
    }
    return result;
}

void drawMarker(GameEditorEnvironmentRuntime& runtime, const RenderModule& module) {
    const auto& bindings = runtime.Bindings();
    auto color = markerColor(runtime);
    if (bindings.video.Globals().capabilityFlags2Bit3)
        color = (color & 0xff00ff00u) | ((color & 255) << 16) | ((color >> 16) & 255);

    const auto& p = module.marker;
    const double r = runtime.Settings().pointRadius;
    struct Vertex { NativeScoreVector position; std::uint32_t color; };
    static_assert(sizeof(Vertex) == 16);
    const auto vertex = [&](double x, double z) {
        return Vertex{(Vector(p) + Vector{x, 0, z}).store(), color};
    };
    const Vertex lines[] = {{p, color}, {{p.x, module.markerHeight, p.z}, color},
                            vertex(-r, 0), vertex(r, 0), vertex(0, -r), vertex(0, r)};
    constexpr std::uint16_t indices[] = {0, 1, 2, 3, 4, 5};
    const dx::AffineTransform identity{{1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0}};
    auto* driver = bindings.camera.state.driver;
    const auto& api = dx::Methods(*driver);
    api.SetAffineTransform(driver, 256, &identity);
    api.SetFixedVertexFormat(driver, 0x42);
    api.EnableAlphaTest(driver, 0);
    api.EnableAlphaBlend(driver, 0);
    api.BindTexture(driver, 0, nullptr);
    api.SetTextureColorOperation(driver, 0, 3);
    api.SetTextureColorArgument2(driver, 0, 0);
    api.SetTextureAlphaOperation(driver, 0, 3);
    api.SetTextureAlphaArgument2(driver, 0, 0);
    api.SetTextureColorOperation(driver, 1, 1);
    api.SetTextureCoordinateIndex(driver, 0, 0);
    api.SetTextureTransformFlags(driver, 0, 0);
    api.EnableDepth(driver, 0);
    api.DrawIndexedUP(driver, 2, 0, 6, 3, indices, lines, sizeof(Vertex));
    api.EnableDepth(driver, 1);
}
} // namespace

void Begin(GameEditorEnvironmentRuntime& runtime, NativeGameEditorEnvironment& env,
           foundation::ContainerAllocator& allocator) {
    const auto& bindings = runtime.Bindings();
    const auto& settings = runtime.Settings();
    auto& camera = bindings.camera.state;
    ActGameRenderModules(camera.renderModules);

    const bool zoomHeld = (bindings.input.Mouse().state.buttons & 2) != 0;
    const float limit = zoomHeld ? (env.flyKeys[0] ? settings.superZoom : settings.maximumZoom) : 1.f;
    if (!zoomHeld || env.zoom > limit) env.zoom = float(std::max(double(env.zoom) - .25, double(limit)));

    // The first pose can still be unpublished. Preserve the previous translation
    // byte-for-byte for the optional position filter, without evaluating it.
    NativeScoreVector previous;
    std::memcpy(&previous, env.transform.columns + 9, sizeof(previous));
    camera.ResolvePose(env);
    FrameEvents events{{{}, &allocator}};
    input::CollectActiveAccelerators(runtime.Accelerators(), events.list);
    advanceCamera(env, settings, events.list, previous);
    camera.ResolvePose(env);
    constexpr float fullTurn = 6.283185307179586f;
    const double phase = double(settings.pointPeriodStep) + env.markerPhase;
    env.markerPhase = float(phase > fullTurn ? phase - fullTurn : phase);
}

void ConfigureFog(GameEditorEnvironmentRuntime& runtime) {
    const auto& bindings = runtime.Bindings();
    auto& settings = runtime.Settings();
    auto& camera = bindings.camera.state;
    auto*& driver = camera.driver;
    std::uint32_t color{};
    dx::Methods(*driver).QuantizeBackbufferColor(driver, &color, settings.backgroundColor);
    bindings.fogPipeline = (dx::Methods(*driver).GetDriverCapabilities(driver)->flags & 0x01000000u) ? 2 : 1;
    bindings.fogColor = color;
    double scale = 1;
    if (!bindings.video.Globals().capability02000000) {
        const auto* env = GameProcessEditorEnvironment::Required().CameraState().controller;
        scale = fogScale(bindings, double(camera.perspective) * (env ? env->zoom : 1.f));
    }
    setFogRange(driver, settings, scale);
}

void __fastcall BeforeRender(NativeGameEditorRenderCallback* callback, void*) {
    auto& runtime = GameEditorEnvironmentRuntime::Required();
    const auto& camera = runtime.Bindings().camera.state;
    if (camera.overridePreparation() & 255) return;
    auto*& driver = camera.driver;
    std::uint32_t width{}, height{};
    dx::Methods(*driver).GetRenderTargetSize(driver, &width, &height);
    const auto& settings = runtime.Settings();
    const auto edge = [](double fraction, std::uint32_t size) {
        return TruncateToInt(std::nearbyint(float(fraction * size)));
    };
    const double x = settings.viewportOriginX, y = settings.viewportOriginY;
    const auto left = std::max(0, edge(x, width));
    const auto top = std::max(0, edge(y, height));
    const auto right = std::min(int(width), edge(x + camera.viewportScaleX, width));
    const auto bottom = std::min(int(height), edge(y + camera.viewportScaleY, height));
    dx::Methods(*driver).SetViewport(driver, left, top, std::uint32_t(right) - left, std::uint32_t(bottom) - top, 0, 1);
    camera.SetView(*callback->environment, true);
}

void __fastcall AfterRender(NativeGameEditorRenderCallback*, void*) {
    auto& runtime = GameEditorEnvironmentRuntime::Required();
    applyFog(runtime);
    auto& camera = runtime.Bindings().camera.state;
    auto*& driver = camera.driver;
    dx::Methods(*driver).SetDepthFunction(driver, 4);
    DrawGameRenderModules(camera.renderModules);
    dx::Methods(*driver).SetFogPipeline(driver, 0);
}

void __fastcall BeforeFrame(NativeGameRenderModule* base, void*, std::int32_t) {
    auto& module = *reinterpret_cast<RenderModule*>(base);
    if (module.markerFrames) --module.markerFrames;
    const auto* viewport = GameEditorEnvironmentRuntime::Required().Bindings().camera.state.currentViewport;
    auto* source = viewport ? viewport->source() : nullptr;
    if (source) source->methods->beforeFrame(source);
}

void __fastcall BeforeDraw(NativeGameRenderModule* base, void*) {
    auto& runtime = GameEditorEnvironmentRuntime::Required();
    const auto& bindings = runtime.Bindings();
    auto*& driver = bindings.camera.state.driver;
    dx::Methods(*driver).EnableLighting(driver, 0);
    drawViewport(bindings, &NativeEditorCameraSourceMethods::beforeDraw);
    dx::Methods(*driver).EnableLighting(driver, 0);
    const auto& module = *reinterpret_cast<RenderModule*>(base);
    if (module.markerFrames) drawMarker(runtime, module);
}

void __fastcall Draw(NativeGameRenderModule*, void*) {
    const auto& bindings = GameEditorEnvironmentRuntime::Required().Bindings();
    auto* driver = bindings.camera.state.driver;
    dx::Methods(*driver).EnableLighting(driver, 0);
    drawViewport(bindings, &NativeEditorCameraSourceMethods::draw);
}
} // namespace lrc::game::editor_frame
