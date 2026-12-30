#include "GameVehiclePhysicalDisplay.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicalFrame.h"
#include "GameVehicleSceneServices.h"
#include "GameVehicleGroundClone.h"
#include "GameVehicleCarStorage.h"
#include "GamePhysicalVector.h"
#include "GameAISourceBindings.h"
#include "GameCubemap.h"
#include "GameRendererRoutines.h"
#include "car/VehicleScoreDamage.h"
#include "integration/GameActorEngine.h"
#include "integration/GameDebugDrawing.h"
#include "integration/GameNativeNoise.h"
#include "integration/GameRenderBatch.h"
#include "integration/GameShaderMeshBridge.h"
#include "ScoreAffineTransform.h"
#include <cstring>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
namespace dx9 = dagor_native::dx9;

void line(NativeScoreVector a, NativeScoreVector b, std::uint32_t color) {
    EngineDrawDebugLine0067f8e8(a.x, a.y, a.z, b.x, b.y, b.z, color);
}

void drawCapsule(const NativePhysicalSegmentElement& e, std::uint32_t color) {
    EngineDrawDebugSphere0067f3fc(&e.first, nullptr, e.radius, color);
    EngineDrawDebugSphere0067f3fc(&e.second, nullptr, e.radius, color);
    line(e.first, e.second, color);

    // Build an orthogonal pair around the segment. Switch reference axis
    // near the X axis, where its cross product would be too small.
    const Vector axis = e.direction;
    const Vector side = std::abs(axis.x) < .999f ? Vector{0, axis.z, -axis.y}
                                                    : Vector{axis.z, 0, -axis.x};
    const Vector radial = Vector(side.unit().store()) * e.radius;
    const Vector across = radial.cross(axis);
    const double length = across.length();
    Vector other;
    if (length > 0) other = Vector{across.x, float(across.y), float(across.z)} / length;
    const Vector a = radial.store();
    const Vector b = (Vector(other.store()) * e.radius).store();
    for (Vector offset : {a, -a, b, -b})
        line((Vector(e.first) + offset).store(), (Vector(e.second) + offset).store(), color);
}

void drawCollisionGeometry(NativeScoreVehicle* vehicle, NativePhysicalObjectStorage& object) {
    auto& view = GameVehiclePhysicalRuntime::Required().cubemap.state;
    auto world = [&] {
        dx9::Methods(*view.driver).SetMatrixTransform(view.driver, 0x100, &view.worldMatrix);
    };
    EngineEndRenderCall0064d7ec();
    world();
    for (int i = 0; i < object.bodies.count; ++i) {
        const auto& p = object.bodies.entries[i].position;
        EngineDrawDebugSphere0067eb70(p.x, p.y, p.z, .01f, 0xffff4040);
    }
    for (int i = 0; i < object.constraints.count; ++i) {
        const auto& c = object.constraints.entries[i];
        const auto* points = object.bodies.entries;
        line(points[c.first].position, points[c.second].position, 0xffffff40);
    }
    for (int i = 0; i < object.segments.count; ++i) {
        auto& segment = object.segments.entries[i];
        NativeScoreTransform pose;
        if (ScoreReplayServices::Required().PlaybackEnabled())
            ReplayPhysicalVehicleTransform(vehicle, i, &pose);
        else
            pose = PhysicalSegmentFrame(object, segment);
        if (std::uint32_t(i) == object.replayParameter) {
            object.position = TransformLocalPoint(pose, object.localCenter);
            object.direction = vehicle_math::rotate(pose, object.localDirection).store();
        }
        dx9::Methods(*view.driver).SetAffineTransform(view.driver, 0x100,
            reinterpret_cast<const dx9::AffineTransform*>(&pose));
        for (int j = 0; j < segment.elementCount; ++j) {
            const bool collides = (segment.storage[j].flags & object.collisionMask) != 0;
            drawCapsule(segment.elements[j], collides ? 0xff40ff40 : 0xff401040);
        }
        if (segment.capsule.radius != 0) drawCapsule(segment.capsule, 0xff4000ff);
    }
    world();
    NativeScoreVector p;
    aiVehiclePosition(vehicle, nullptr, &p);
    const unsigned color = 0xff004000 | (object.flags & 1 ? 0 : 0xff0000) |
                           (object.flags & 0x800 ? 0 : 0x80);
    EngineDrawDebugSphere0067f3fc(&p, nullptr, object.field1b0, color);
    if (object.ground) {
        const auto& cache = object.ground->base;
        const NativeScoreBoundingBox ground{cache.minimum, cache.maximum};
        EngineDrawDebugBox0067f288(&ground, nullptr, 0xffff40ff);
    }
    const auto& lo = object.minimum;
    const auto& hi = object.maximum;
    if (!(lo.x > hi.x || lo.y > hi.y || lo.z > hi.z)) {
        const NativeScoreBoundingBox box{lo, hi};
        EngineDrawDebugBox0067f288(&box, nullptr, 0xff000000);
    }
    EngineBeginRenderCall0064d138();
}

void drawNitro(const NativeVehicleImpactEffects& effects) {
    auto& state = GameVehiclePhysicalRuntime::Required().state;
    if (!state.nitroNode) return;
    EngineEndRenderCall0064d7ec();
    EngineBeginRenderCall0064d138();

    float time = effects.elapsed * state.nitroNoiseFrequency;
    float noise = 0;
    for (float amplitude : {1.f, .5f, .25f}) {
        noise = float(noise + double(NativeGameNoise1D(time)) * amplitude);
        time *= 2;
    }
    const auto& scales = state.nitroScaleRanges;
    const float width = float(scales[0] + double(scales[1]) * noise);
    const float length = float(scales[2] + double(scales[3]) * noise);
    NativeScoreTransform pose;
    effects.vehicle->methods->writeTransform(effects.vehicle, &pose);
    for (int i = 0; i < effects.exhaustTransforms.count; ++i) {
        auto placement = ComposeLocalTransform(pose, effects.exhaustTransforms.entries[i]);
        const float depth = scales[0] * length;
        for (int j = 0; j < 9; ++j)
            placement.columns[j] *= j < 6 ? width : depth;
        dagor_native::shaders::ShaderAffineMatrix matrix;
        std::memcpy(matrix.value, placement.columns, sizeof(matrix.value));
        SetGameShaderWorldTransform(&matrix);
        SubmitSecondGameShaderMesh(reinterpret_cast<NativeGameShaderMesh*>(state.nitroNode->mesh));
    }
}
} // namespace

void __fastcall SubmitPhysicalObjectSecondary(NativeScoreVehicle* vehicle, void*, std::uint32_t pass) {
    auto& object = *reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
    if (vehicle->methods->visible(vehicle)) {
        auto* scene = static_cast<NativeActorSceneInstance*>(object.setup);
        scene->methods->submitSecondaryRender(scene, pass);
    }
    if (GameVehiclePhysicalRuntime::Required().state.debugGeometry)
        drawCollisionGeometry(vehicle, object);
}

void __fastcall SubmitPhysicalCarSecondary(NativeScoreVehicle* vehicle, void*, std::uint32_t pass) {
    SubmitPhysicalObjectSecondary(vehicle, nullptr, pass);
    auto& car = *reinterpret_cast<NativePhysicalCarStorage*>(vehicle);
    if (car.base.boostRequested && car.base.torqueBoost > 0 && car.effects)
        drawNitro(*car.effects);
    if (auto* events = car.eventSink) events->methods->update(events);
}
} // namespace lrc::game
