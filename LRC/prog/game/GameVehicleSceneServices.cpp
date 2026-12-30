#include "GameVehicleSceneServices.h"
#include "ScoreContactEvents.h"
#include "car/VehicleDriver.h"
#include "include/native_shader_globals.h"
#include <stdexcept>
#include <cmath>

#include "GameVehiclePhysicalFrame.h"
#include "GameVehicleCarStorage.h"
#include "GameReplayPose.h"
#include "ScoreAffineTransform.h"
#include "car/VehicleScoreDamage.h"
#include <cstring>

namespace {
lrc::game::GameVehicleSceneServices* activeSceneServices = nullptr;
}

namespace lrc::game {

GameVehicleSceneServices::GameVehicleSceneServices(NativeVehicleSceneState state,
    dagor_native::shaders::ShaderGlobalRuntime& shaders, ScoreReplayServices& replay) noexcept
    : state(state), replay(replay), shaders_(shaders) {}
GameVehicleSceneServices::~GameVehicleSceneServices() { Deactivate(); }
void GameVehicleSceneServices::Activate() {
    if (activeSceneServices && activeSceneServices != this)
        throw std::logic_error("Another native vehicle scene owner is active");
    activeSceneServices = this;
}
void GameVehicleSceneServices::Deactivate() noexcept {
    if (activeSceneServices != this) return;
    activeSceneServices = nullptr;
}
GameVehicleSceneServices& GameVehicleSceneServices::Required() {
    if (!activeSceneServices) throw std::logic_error("Native vehicle scene owner is not active");
    return *activeSceneServices;
}
bool GameVehicleSceneServices::SetShaderVector(std::int32_t name, const std::uint32_t* value) {
    return dagor_native::shaders::SetShaderGlobalVector(shaders_, name, value);
}
bool GameVehicleSceneServices::SetShaderInteger(std::int32_t name, std::int32_t value) {
    return dagor_native::shaders::SetShaderGlobalInteger(shaders_, name, value);
}

void __fastcall InvalidatePhysicalSegmentTransform(NativeReplaySegment* part) {
    part->independentTransform = 0;
}

void __fastcall ComposePhysicalSegmentTransform(NativeReplaySegment* part, void*, std::uint32_t compose) {
    part->independentTransform = 1;
    if (std::uint8_t(compose)) {
        part->referenceTransform = ComposeLocalTransform(part->transformOwner->transform, part->localTransform);
    }
}

void __fastcall ReplayPhysicalVehicleTransform(NativeScoreVehicle* vehicle, std::uint32_t index,
                                               NativeScoreTransform* result) {
    auto& replay = GameVehicleSceneServices::Required().replay;
    const auto& state = replay.NativeState();
    ReplayPose pose(*replay.SampleFromStorage(state.storage, state.currentFrame, vehicle, index));
    const auto reset = replay.ResetTransition(vehicle);
    if (state.currentFrame < state.storage->frameCount - 1 && reset != -1) {
        const auto& next = *replay.SampleFromStorage(state.storage, state.currentFrame + 1, vehicle, index);
        if (reset == 1) pose = ReplayPose(next);
        else pose.blend(next, state.interpolation, ReplayPose::Basis::Body);
    }
    *result = pose.matrix();
    // Capture encodes a right-handed quaternion. Restore the scene basis.
    for (int i = 6; i < 9; ++i) result->columns[i] = -result->columns[i];
}

namespace {
void applySceneParameter(NativeVehicleParameterRecord& record, float value) {
    const auto& identity = GameVehicleSceneServices::Required().state.identity;
    const double t = !(value <= 1) ? 1 : value < 0 ? 0 : value;
    const double low = record.minimumAngle, high = record.maximumAngle;
    if (record.axis < 1 || record.axis > 3 || !(low < high || low > high)) {
        record.current = ComposeLocalTransform(record.initial, identity);
        return;
    }
    const double angle = (low + (high - low) * t) * 3.1415927410125732f / 180;
    const double c = std::cos(angle), s = std::sin(angle);
    const int axis = record.axis - 1, u = (axis + 1) % 3, v = (axis + 2) % 3;
    NativeScoreTransform rotation{};
    rotation.columns[axis*4] = 1;
    rotation.columns[u*4] = rotation.columns[v*4] = float(c);
    if (angle != 0) {
        rotation.columns[u*3 + v] = float(-s);
        rotation.columns[v*3 + u] = float(s);
    }
    record.current = ComposeLocalTransform(record.initial, rotation);
    // Keep the live trigonometric components until their final products.
    const auto* m = record.initial.columns;
    auto* out = record.current.columns;
    if (axis < 2) {
        for (int i = 0; i < 3; ++i)
            out[6+i] = float((double(m[i]) * rotation.columns[6] + double(m[3+i]) * rotation.columns[7]) + c*m[6+i]);
    }
    if (axis == 1) out[0] = float(double(m[0])*rotation.columns[0] + s*m[6]);
    else out[3] = float((double(m[0])*rotation.columns[3] + c*m[3]) + double(m[6])*rotation.columns[5]);
}

void setIndicator(const NativeVehicleParameterBinding& binding, double value) {
    if (binding.owner)
        UpdateVehicleSceneParameter(binding.owner, nullptr, binding.handle, float(value / binding.scale));
}

void updateInstruments(NativePhysicalCarStorage& car, NativeScoreVehicle* vehicle) {
    const auto& base = car.base;
    const auto& turning = base.turning;
    const auto* bindings = car.bindings;
    auto speed = [&] { return vehicle_math::Vector(base.base.velocity).length() * 3.6f; };
    auto rpm = [&] {
        return VehicleTransferValue(vehicle, nullptr, base.transferNode) * base.replayMultiplier
            * 60 / 6.2831854820251465f;
    };
    setIndicator(bindings[5], double(turning.steeringAngle) / turning.maximumTurn + .5);
    setIndicator(bindings[0], speed());
    setIndicator(bindings[1], rpm());
    setIndicator(bindings[8], double(base.transferNode) / 6);
    setIndicator(bindings[2], base.torqueBoost);
    setIndicator(bindings[18], base.torqueBoost);
    bool first = true;
    const auto* wheels = reinterpret_cast<const NativePhysicalSceneWheel*>(base.wheels.entries);
    for (int i = 0; i < base.wheels.count; ++i) {
        if (!wheels[i].powered) continue;
        setIndicator(bindings[first ? 22 : 21],
                     1.0 - double(base.wheels.entries[i].replayValueCC) / 6.2831854820251465f);
        first = false;
    }
    setIndicator(bindings[14], rpm());
    setIndicator(bindings[17], rpm());
    setIndicator(bindings[15], speed());
}

const NativeActorPresentationData* presentation(NativePhysicalVisualSetup* setup) {
    return setup->methods->presentationValue(setup);
}

void lightPhysicalObject(NativePhysicalObjectStorage& obj, NativePhysicalVisualSetup* setup) {
    if (!obj.enabled05) return;
    NativeScoreVector position{};
    if (setup->methods->lightingPosition(setup, &position)) {
        NativeVehicleSceneLightOutput light{};
        if (ScoreContactServices::Required().CurrentState() == 1) {
            QueryVehicleSceneLighting(&position, &light);
            for (float& value : light.values) value *= 2;
        } else {
            light.values[0] = light.values[1] = light.values[2] = 1;
            light.values[3] = light.values[4] = light.values[5] = .5f;
        }
        setup->methods->applyLighting(setup, &light);
        obj.lightColor = {light.values[0], light.values[1], light.values[2]};
    }
    if (obj.flags & 1) obj.enabled05 = 0;
}
} // namespace

void __fastcall UpdateVehicleSceneParameter(NativeVehicleParameterOwner* owner, void*, int handle, float value) {
    for (int i = 0; i < owner->parameters.count; ++i) {
        auto& record = owner->parameters.entries[i];
        if (record.handle == handle) applySceneParameter(record, value);
    }
}

void __fastcall UpdatePhysicalObjectTransforms(NativeScoreVehicle* vehicle) {
    auto& obj = *reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
    for (int i = 0; i < vehicle->segmentCount; ++i)
        InvalidatePhysicalSegmentTransform(&vehicle->segments[i]);
    const bool playback = GameVehicleSceneServices::Required().replay.PlaybackEnabled();
    for (int i = 0; i < vehicle->segmentCount; ++i) {
        auto& part = vehicle->segments[i];
        auto& pose = part.referenceTransform;
        if (playback) ReplayPhysicalVehicleTransform(vehicle, i, &pose);
        else pose = PhysicalSegmentFrame(obj, part);
        if (std::uint32_t(i) == obj.replayParameter) {
            obj.position = TransformLocalPoint(pose, obj.localCenter);
            obj.direction = vehicle_math::rotate(pose, obj.localDirection).store();
        }
        using WheelPose = void (__thiscall*)(NativeScoreVehicle*, const NativeReplaySegment*);
        reinterpret_cast<WheelPose>(obj.methods->unknown58[0])(vehicle, &part);
        ComposePhysicalSegmentTransform(&part, nullptr, 0);
    }
    using Steering = void (__thiscall*)(NativeScoreVehicle*);
    reinterpret_cast<Steering>(obj.methods->unknown50)(vehicle);
    for (int i = 0; i < vehicle->segmentCount; ++i) {
        auto& part = vehicle->segments[i];
        if (!part.independentTransform)
            part.referenceTransform = ComposeLocalTransform(part.transformOwner->transform, part.localTransform);
    }
    auto* setup = static_cast<NativePhysicalVisualSetup*>(obj.setup);
    if (!setup) return;
    for (int i = 0; i < vehicle->segmentCount; ++i) {
        const auto& part = vehicle->segments[i];
        setup->methods->setNodeTransform(setup, part.visualNode, &part.referenceTransform);
    }
    lightPhysicalObject(obj, setup);
}

void __fastcall UpdatePhysicalVehicleTransforms(NativeScoreVehicle* vehicle) {
    UpdatePhysicalObjectTransforms(vehicle);
    auto& car = *reinterpret_cast<NativePhysicalVehicleStorage*>(vehicle);
    for (int i = 0; i < car.helpers.count; ++i) {
        const auto* selected = VehicleSelectedSegment(vehicle);
        auto& helper = *car.helpers.entries[i];
        helper.driverTransform = ComposeLocalTransform(selected->referenceTransform, helper.localTransform);
    }
    auto* wheels = reinterpret_cast<NativePhysicalSceneWheel*>(car.wheels.entries);
    for (int i = 0; i < car.wheels.count; ++i) {
        auto& wheel = wheels[i];
        if (!wheel.scene) continue;
        auto basis = vehicle->segments[wheel.segmentIndex].referenceTransform;
        if (!wheel.positiveOrientation)
            for (int axis = 0; axis < 3; ++axis) basis.columns[axis] = -basis.columns[axis];
        const auto suspension = ComposeLocalTransform(basis, wheel.local);
        wheel.scene->methods->setNodeTransform(wheel.scene, wheel.node78, &suspension);
        wheel.scene->methods->setNodeTransform(wheel.scene, wheel.node74, &wheel.alternative);
    }
    if ((car.base.flags & 1) && ScoreContactServices::Required().CurrentState() == 1) return;
    auto* setup = static_cast<NativePhysicalVisualSetup*>(car.base.setup);
    if (!setup) return;
    const auto* data = presentation(setup);
    for (int i = 0; i < car.wheels.count; ++i) {
        auto* scene = wheels[i].scene;
        if (scene) scene->methods->update(scene, data);
    }
}

void __fastcall UpdatePhysicalVehicleScene(NativeScoreVehicle* vehicle) {
    auto& car = *reinterpret_cast<NativePhysicalCarStorage*>(vehicle);
    UpdatePhysicalVehicleTransforms(vehicle);
    lrc::car::UpdateVehicleDriverTransform(vehicle);
    UpdateVehicleAttachedProjector(car.effects);
    auto* setup = static_cast<NativePhysicalVisualSetup*>(car.base.base.setup);
    if (!setup) return;
    if (std::uint8_t(car.resetting) && car.alternateScene && !(car.resetTimer > 0)) {
        auto* scene = car.alternateScene;
        scene->methods->setNodeTransform(scene, setup->rootNode, &VehicleSelectedSegment(vehicle)->referenceTransform);
        scene->methods->update(scene, presentation(setup));
    } else if (!(vehicle->flags250 & 1)) {
        const auto* data = presentation(setup);
        if (car.driver) car.driver->methods->setPresentation(car.driver, data);
    }
    if (car.scene) {
        car.scene->methods->setNodeTransform(car.scene, 0, &car.driverTransform->driverTransform);
        car.scene->methods->update(car.scene, presentation(setup));
    }
    updateInstruments(car, vehicle);
}

namespace {
const NativeVehicleSceneLightTreeNode* lightingCell(const NativeVehicleSceneLightmap& map,
                                                   const NativeScoreVector& position) {
    if (map.cellSize <= 0 || map.treeSpan <= 0 || map.treeDepth < 1 || map.treeDepth > 30) return nullptr;
    const int x = int(std::floor(double(position.x) / map.cellSize));
    const int z = int(std::floor(double(position.z) / map.cellSize));
    const int mask = map.treeSpan - 1;
    for (int i = 0; i < map.roots.count; ++i) {
        auto* root = map.roots.entries[i];
        if (root && root->x == (x & ~mask) && root->z == (z & ~mask))
            return sceneLightingLeaf(&root->node, nullptr, x & mask, z & mask, 1u << map.treeDepth);
    }
    return nullptr;
}

// Project the point and both triangle edges into the light grid's local basis.
// A small overlap prevents seams where two triangles share an edge.
double findLightingSurface(NativeVehicleSceneLightmap& map, const NativeScoreVector& position) {
    map.lastTriangle = -1;
    const auto* cell = lightingCell(map, position);
    if (!cell) return -100;
    const auto& indices = cell->triangleIndices;
    const float height = position.y + map.heightBias;
    for (int i = 0; i < indices.count; ++i) {
        const int index = indices.entries[i];
        if (index < 0 || index >= map.triangles.count) continue;
        const auto& tri = map.triangles.entries[index];
        const double dx = double(position.x) - tri.center.x;
        const double dz = double(position.z) - tri.center.z;
        if (height < tri.center.y || dx*dx + dz*dz > tri.radiusSquared) continue;
        const auto& a = map.vertices.entries[tri.vertex[0]].position;
        const auto& b = map.vertices.entries[tri.vertex[1]].position;
        const auto& c = map.vertices.entries[tri.vertex[2]].position;
        const float* m = tri.inverseBasis;
        const float px = position.x - a.x, pz = position.z - a.z;
        const double x = double(m[0])*px + double(m[1])*pz;
        const double z = double(m[2])*px + double(m[3])*pz;
        const double bx = double(b.x) - a.x, bz = double(b.z) - a.z;
        const double cx = double(c.x) - a.x, cz = double(c.z) - a.z;
        const double u = x*float(bx*m[0] + bz*m[1]) + z*float(bx*m[2] + bz*m[3]);
        const double v = x*(cx*m[0] + cz*m[1]) + z*(cx*m[2] + cz*m[3]);
        if (u < -0.01 || v < -0.01 || u + v > 1.02) continue;
        map.lastTriangle = index;
        map.barycentric[0] = float(u);
        map.barycentric[1] = float(v);
        return (a.y + u*(double(b.y) - a.y)) + v*(double(c.y) - a.y);
    }
    return -100;
}
}

std::uint32_t __fastcall QueryVehicleSceneLighting(const NativeScoreVector* position,
                                                   NativeVehicleSceneLightOutput* output) {
    auto* map = activeSceneServices ? activeSceneServices->state.lightmap : nullptr;
    if (!map) {
        *output = {{1, 1, 1, 0.5f, 0.5f, 0.5f}};
        return 1;
    }
    const double surface = findLightingSurface(*map, *position);
    if (activeSceneServices->state.interpolateLighting) {
        map->lastPosition = *position;
        map->lastHeight = surface == -100 ? -100.0f : float(position->y - surface);
    }
    if (map->lastTriangle < 0) {
        *output = map->defaultLighting;
        return 0;
    }
    const double height = position->y - surface;
    const float levels[] = {map->minimumHeight, map->middleHeight, map->maximumHeight};
    int layer = 0;
    float blend = 0;
    if (height >= levels[2]) layer = 2;
    else if (height >= levels[0]) {
        layer = height >= levels[1] ? 1 : 0;
        blend = float((height - levels[layer]) / (double(levels[layer+1]) - levels[layer]));
    }
    const auto& tri = map->triangles.entries[map->lastTriangle];
    const auto* vertices = map->vertices.entries;
    const double u = map->barycentric[0], v = map->barycentric[1];
    const float w = float(1 - u - v);
    for (int i = 0; i < 27; ++i) {
        auto sample = [&](int level) {
            return float(w * double(vertices[tri.vertex[0]].lighting[level].values[i]) +
                         u * vertices[tri.vertex[1]].lighting[level].values[i] +
                         v * vertices[tri.vertex[2]].lighting[level].values[i]);
        };
        const float low = sample(layer);
        output->values[i] = blend == 0 ? low : float((1.0 - blend)*low + double(blend)*sample(layer + 1));
    }
    return 1;
}

namespace {
void applyProjectorPerspective(float* transform, float scaleX, float scaleY, float nearPlane, float farPlane) {
    const double depth = double(farPlane) / (double(farPlane) - nearPlane);
    const float zScale = float(depth), zOffset = float(-depth * nearPlane);
    for (int i = 0; i < 16; i += 4) {
        const double z = transform[i+2];
        transform[i] *= scaleX;
        transform[i+1] *= scaleY;
        transform[i+2] = float(z * zScale + double(transform[i+3]) * zOffset);
        transform[i+3] = float(z);
    }
}
} // namespace

void __fastcall SetupGameVehicleProjector(const NativeScoreTransform* pose, void*,
        float scaleX, float scaleY, float nearPlane, float brightness, float farPlane) {
    auto& scene = GameVehicleSceneServices::Required();
    auto& projector = scene.state.projector;
    const auto* position = pose->columns + 9;
    const auto axes = inverseAxes(*pose);
    auto* view = projector.transform;
    for (int i = 0; i < 12; ++i)
        view[i] = i % 4 == 3 ? 0 : float(axes[(i/4)*3 + i%4]);
    // The clipping matrix and the shader uniforms use opposite addition
    // orders for the inverse translation. Keep their rounding independent.
    float shaderView[12];
    for (int i = 0; i < 9; ++i) shaderView[i] = float(axes[i]);
    for (int r = 0; r < 3; ++r) {
        const double x = -double(shaderView[r]) * position[0];
        const double y = -(r ? axes[r+3] : double(shaderView[3])) * position[1];
        const double z = -axes[r+6] * position[2];
        view[12+r] = float(x + y + z);
        const double shaderY = -(r == 1 ? axes[4] : double(shaderView[r+3])) * position[1];
        shaderView[9+r] = float(z + shaderY + x);
    }
    view[15] = 1;
    applyProjectorPerspective(view, scaleX, scaleY, nearPlane, farPlane);
    for (int i = 0; i < 4; ++i)
        projector.absoluteBasisSums[i] = float(double(std::abs(view[i])) + std::abs(view[4+i]) + std::abs(view[8+i]));
    projector.position = {position[0], position[1], position[2]};
    projector.range = farPlane;

    const auto set = [&](int slot, const float (&values)[4]) {
        std::uint32_t words[4];
        std::memcpy(words, values, sizeof(words));
        scene.SetShaderVector(scene.state.projectorShaderIds[slot], words);
    };
    const float inverseBrightness = float(1.0 / brightness);
    const float sx = float(double(scaleX) * .5 * inverseBrightness);
    const float sy = float(double(scaleY) * .5 * inverseBrightness);
    const double bias = .5 * inverseBrightness;
    const double span = double(farPlane) - nearPlane;
    float x[4], y[4], z[4], depth[4];
    for (int i = 0; i < 4; ++i) {
        const auto* column = shaderView + 3*i;
        x[i] = float(bias * column[2] + double(sx) * column[0]);
        y[i] = float(bias * column[2] + double(sy) * column[1]);
        z[i] = float(double(inverseBrightness) * column[2]);
        depth[i] = float(column[2] / span);
    }
    set(0, x);
    set(1, y);
    set(2, z);
    set(3, depth);
    set(4, {position[0], position[1], position[2], 1});
    const double farRatio = double(inverseBrightness) * farPlane;
    const double nearRatio = double(inverseBrightness) * nearPlane;
    const double farGain = 1 / (1 - farRatio);
    const double nearGain = 1 / (1 - nearRatio);
    set(5, {float(-farRatio * farGain), float(farGain), float(nearGain), float(-nearRatio * nearGain)});
}

void __fastcall UpdateVehicleAttachedProjector(NativeVehicleImpactEffects* effects) {
    if (!effects || !(reinterpret_cast<NativePhysicalObjectStorage*>(effects->vehicle)->remainingLife > 0) ||
        !effects->enabled08 || !effects->enabled09 || !effects->projectorNode) return;
    const auto& projector = GameVehicleSceneServices::Required().state.projector;
    if (effects->vehicle != projector.selectedVehicle || !projector.enabled) return;
    const auto* p = effects->projectorParameters;
    SetupGameVehicleProjector(&effects->projectorNode->driverTransform, nullptr, p[0], p[1], p[2], p[3], p[4]);
}
} // namespace lrc::game
