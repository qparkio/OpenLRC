#include "GameVehiclePhysicalRuntime.h"
#include "GameVehicleFactoryHelpers.h"
#include "GameVehiclePhysicsWorld.h"
#include "GameVehicleCarStorage.h"
#include "GameCubemap.h"
#include "GamePhysicalMath.h"
#include "GamePhysicalVector.h"
#include "GameRendererRoutines.h"
#include "ScoreAffineTransform.h"
#include "car/VehicleScoreDamage.h"
#include "integration/GameApplicationSceneLoadingCalls.h"
#include "integration/GameApplicationWorld.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "integration/GameSceneShadowServices.h"
#include "include/native_dx9_texture_dispatch.h"
#include "include/native_dx9_buffer_dispatch.h"
#include "recovery/game_resources.h"
#include <algorithm>
#include <cfloat>
#include <cstring>
#include <new>
#include <windows.h>
#include <mmsystem.h>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
using vehicle_math::Vector;
using Vertex = NativePhysicalShadowVertex;
using Transform = NativeScoreTransform;
using Bounds = NativeScoreBoundingBox;

struct Projection {
    Transform uv;
    Transform gradient;
    NativeScoreVector reserved;
    Bounds bounds;
    std::uint32_t color;
};
static_assert(sizeof(Projection) == 0x88);

template<class T>
struct ScratchTable : ScoreNativeTable<T> {
    explicit ScratchTable(NativeScoreAllocator* allocator) { this->initialize(allocator); }
    ~ScratchTable() { this->release(); }
    ScratchTable(const ScratchTable&) = delete;
    ScratchTable& operator=(const ScratchTable&) = delete;
};

void projectShadow(Projection& shadow, const Transform& frame, const Transform& gradient) {
    // Stretch each edge in the direction of the projected height. If the
    // projection is negative, shift the corner instead of the far edge.
    Transform footprint = frame;
    Vector origin = vehicle_math::axis(frame, 3);
    const auto height = vehicle_math::axis(frame, 2);
    for (int i = 0; i < 2; ++i) {
        const auto edge = vehicle_math::axis(frame, i);
        const auto unit = edge.unit();
        const double stretch = unit.dot(height);
        if (stretch > 0) {
            const auto v = (edge + unit * stretch).store();
            std::memcpy(&footprint.columns[3*i], &v, sizeof(v));
        } else {
            origin = origin + unit * stretch;
            if (i == 0) origin.x = float(origin.x);
        }
    }
    footprint.columns[6] = 0;
    footprint.columns[7] = 1;
    footprint.columns[8] = 0;
    const auto inv = inverseAxes(footprint);
    auto* out = shadow.uv.columns;
    for (int i = 0; i < 9; ++i) out[i] = float(inv[i]);
    origin = origin.store();
    for (int i = 0; i < 3; ++i) {
        const double y = i ? inv[i+3] : out[i+3];
        out[i+9] = float(-inv[i+6] * origin.z - y * origin.y - double(out[i]) * origin.x);
    }
    shadow.gradient = gradient;
}

void include(Bounds& box, NativeScoreVector p) {
    auto& lo = box.minimum;
    auto& hi = box.maximum;
    lo.x = (std::min)(lo.x, p.x);
    lo.y = (std::min)(lo.y, p.y);
    lo.z = (std::min)(lo.z, p.z);
    hi.x = (std::max)(hi.x, p.x);
    hi.y = (std::max)(hi.y, p.y);
    hi.z = (std::max)(hi.z, p.z);
}

Bounds emptyBounds() {
    return {{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
}

Bounds shadowBounds(const Transform& pose, const Bounds& local) {
    Bounds bounds = emptyBounds();
    auto& lo = local.minimum;
    auto& hi = local.maximum;
    if (lo.x <= hi.x && lo.y <= hi.y && lo.z <= hi.z) {
        for (auto x : {lo.x, hi.x}) for (auto y : {lo.y, hi.y}) for (auto z : {lo.z, hi.z})
            include(bounds, TransformLocalPoint(pose, {x,y,z}));
    }
    include(bounds, {pose.columns[9], pose.columns[10] - 10, pose.columns[11]});
    return bounds;
}

std::uint32_t neonColor(const NativeVehicleImpactEffects& effects, const Transform& pose) {
    const auto* vehicle = effects.vehicle;
    if (!(vehicle->neonFlags & 1)) return 0;
    const double seconds = ScoreReplayServices::Required().PlaybackEnabled()
        ? std::int32_t(timeGetTime()) * double(.001f) : vehicle->contactScaleGate;
    const float phase = float(seconds * effects.neonAngularFrequency);
    const float intensity = float((1.0 - nativeCos(phase)) * .5 * (std::max)(0.f, pose.columns[4]));
    auto channel = [&](int i) { return PhysicalColorByte(double(intensity) * effects.neonColor[i]); };
    return channel(3) << 24 | channel(0) << 16 | channel(1) << 8 | channel(2);
}

Transform footprintFrame(const NativePhysicalShadowHelper& shadow, const Transform& pose) {
    const auto& node = *shadow.helper;
    Transform flat = ScoreReplayServices::Required().PlaybackEnabled()
        ? ComposeLocalTransform(pose, node.localTransform) : node.driverTransform;
    const Vector lateral = Vector{flat.columns[0], 0, flat.columns[2]}.unit();
    const float x = float(lateral.x), z = float(lateral.z);
    const float axes[] = {x,0,z, z,0,-x, 0,-1,0};
    std::memcpy(flat.columns, axes, sizeof(axes));

    // The local shadow box is stored as a transformed unit cube. Fit its
    // corners in a horizontal basis before projecting it onto the road.
    const auto inverse = inverseAxes(flat);
    Transform local{};
    for (int col = 0; col < 9; col += 3) {
        const auto* v = node.driverTransform.columns + col;
        for (int row = 0; row < 3; ++row) {
            const double last = row ? float(inverse[6+row]) : inverse[6];
            local.columns[col+row] = float(last * v[2] + double(float(inverse[3+row])) * v[1]
                                                   + double(float(inverse[row])) * v[0]);
        }
    }

    Bounds box = emptyBounds();
    for (double a : {0., 1.}) for (double b : {0., 1.}) for (double c : {0., 1.}) {
        const auto& t = shadow.transform;
        const auto p = vehicle_math::axis(t,0)*a + vehicle_math::axis(t,3)
                     + vehicle_math::axis(t,1)*b + vehicle_math::axis(t,2)*c;
        include(box, vehicle_math::rotate(local, p).store());
    }
    const auto& lo = box.minimum;
    const auto size = Vector(box.maximum) - lo;
    const auto p = TransformLocalPoint(flat, lo);
    return {{float(x*size.x),0,float(z*float(size.x)),
             float(z*size.y),0,float(-x*size.y), 0,float(-size.z),0, p.x,p.y,p.z}};
}

void buildProjection(Projection& shadow, NativeScoreVehicle* vehicle) {
    Transform pose;
    vehicle->methods->writeTransform(vehicle, &pose);
    shadow.bounds = shadowBounds(pose, *vehicle->methods->segmentBounds(vehicle));
    auto& effects = *reinterpret_cast<NativePhysicalCarStorage*>(vehicle)->effects;
    shadow.color = neonColor(effects, pose);
    const auto& helper = effects.shadows.entries[0];
    const auto frame = footprintFrame(helper, pose);
    Transform gradient{};
    gradient.columns[3] = -1.f / 7.9f;
    gradient.columns[9] = float((double(pose.columns[10]) - .1f) / 7.9f);
    projectShadow(shadow, frame, gradient);
}

constexpr const char* shadowSource = "../..\\LRC/prog\\carshadow.cpp";
constexpr int trianglesPerBatch = 1024;
constexpr std::uint32_t shadowFormat = 0x342;

void driverError(GameCubemapServices& owner, int line) {
    owner.foundation.Diagnostics().SetContext(shadowSource, line);
    auto* driver = owner.state.driver;
    owner.foundation.Diagnostics().FatalWithShutdown("Driver3d error:\n%s",
        dx9::Methods(*driver).GetDriverDiagnostic(driver));
}

void loadTexture(GameCubemapServices& owner, const char* name, int& id, dx9::TextureResourceRecord*& texture) {
    if (!name) return;
    id = resources::RegisterManagedTextureName(owner.textures, name);
    if (id == -1) return;
    texture = reinterpret_cast<dx9::TextureResourceRecord*>(resources::AcquireManagedTexture(owner.textures, id, 0));
    if (texture) {
        const auto* methods = reinterpret_cast<const dx9::TextureCommonMethods*>(texture->methods);
        methods->SetAddress(texture, 3);
    }
}

void textureStage(dx9::InitializingDriver* driver, int stage, int op, int second) {
    const auto& api = dx9::Methods(*driver);
    api.SetTextureColorOperation(driver, stage, op);
    api.SetTextureColorArgument1(driver, stage, 2);
    if (second >= 0) api.SetTextureColorArgument2(driver, stage, second);
    api.SetTextureAlphaOperation(driver, stage, op);
    api.SetTextureAlphaArgument1(driver, stage, 2);
    if (second >= 0) api.SetTextureAlphaArgument2(driver, stage, second);
}

void beginShadowPass(GameCubemapServices& owner, const NativePhysicalShadowState& state) {
    auto* driver = owner.state.driver;
    const auto& api = dx9::Methods(*driver);
    api.BindPixelProgram(driver, -1);
    api.BindVertexProgram(driver, -1);
    api.EnableLighting(driver, 0);
    api.SetCullMode(driver, 3);
    api.EnableDepthWrite(driver, 0);
    api.EnableDepth(driver, 1);
    api.SetFixedVertexFormat(driver, shadowFormat);
    for (unsigned stage : {0, 1}) {
        api.SetTextureTransformFlags(driver, stage, 0);
        api.SetTextureCoordinateIndex(driver, stage, stage);
    }
    textureStage(driver, 0, 2, -1);
    textureStage(driver, 1, 4, 1);
    api.SetTextureColorOperation(driver, 2, 1);
    api.SetAlphaBlend(driver, 1, 4);
    api.SetAlphaTest(driver, 5, 0);
    api.BindTexture(driver, 0, state.firstTexture);
    api.BindTexture(driver, 1, state.secondTexture);
    api.SetMatrixTransform(driver, 0x100, &owner.state.worldMatrix);
}

void beginNeonPass(dx9::InitializingDriver* driver, const NativePhysicalShadowState& state) {
    const auto& api = dx9::Methods(*driver);
    textureStage(driver, 0, 4, 0);
    textureStage(driver, 1, 4, 1);
    api.SetTextureColorOperation(driver, 2, 1);
    api.SetAlphaBlend(driver, 2, 2);
    api.SetAlphaTest(driver, 5, 0);
    api.BindTexture(driver, 0, state.thirdTexture);
    api.SetFogColor(driver, 0xff000000);
}

struct Triangle { NativeScoreVector points[3]; };
struct Receiver;
struct ReceiverMethods {
    std::uintptr_t unknown[33];
    void (__thiscall* triangles)(Receiver*, ScoreNativeTable<Triangle>*, const Bounds*, int, int, int, int);
};
struct Receiver { const ReceiverMethods* methods; };
static_assert(offsetof(ReceiverMethods, triangles) == 0x84);

void deferTriangle(ScoreNativeTable<Vertex>& list, const Vertex* vertices) {
    const int next = list.count + 3;
    if (list.capacity < next) {
        const int requested = (next + 299) / 300 * 300;
        auto* memory = list.allocator;
        auto* replacement = static_cast<Vertex*>(memory->methods->reallocate(
            memory, list.entries, requested * sizeof(Vertex)));
        const auto size = memory->methods->blockSize(memory, replacement);
        if (!replacement) {
            if (lrc_score_host::insertArray(reinterpret_cast<void**>(&list.entries), &list.capacity,
                    &list.count, memory, list.count, 3, sizeof(Vertex), vertices, 300) < 0)
                throw std::bad_alloc();
            return;
        }
        list.entries = replacement;
        list.capacity = size / sizeof(Vertex);
    }
    std::memcpy(list.entries + list.count, vertices, 3 * sizeof(Vertex));
    list.count = next;
}

class ShadowBatch {
public:
    ShadowBatch(GameCubemapServices& owner, dx9::VertexBufferRecord* buffer, int lockLine)
        : owner(owner), buffer(buffer), methods(*static_cast<const dx9::VertexBufferMethods*>(buffer->vtableIdentity)) {
        lock(lockLine);
    }
    ~ShadowBatch() { if (data) methods.Unlock(buffer); }
    ShadowBatch(const ShadowBatch&) = delete;
    ShadowBatch& operator=(const ShadowBatch&) = delete;

    void add(const Vertex* triangle, int flushLine) {
        std::memcpy(data + count * 3, triangle, 3 * sizeof(Vertex));
        if (++count == trianglesPerBatch) {
            flush(flushLine);
            lock(flushLine + 3);
        }
    }
    void flush(int line) {
        data = nullptr;
        if (!methods.Unlock(buffer)) driverError(owner, line);
        if (count) {
            auto* driver = owner.state.driver;
            dx9::Methods(*driver).Draw(driver, 4, 0, count);
            count = 0;
        }
    }
private:
    void lock(int line) {
        void* address = nullptr;
        if (!methods.Lock(buffer, 0, 0, &address, 0x14) || !address)
            driverError(owner, line);
        data = static_cast<Vertex*>(address);
    }
    GameCubemapServices& owner;
    dx9::VertexBufferRecord* buffer;
    const dx9::VertexBufferMethods& methods;
    Vertex* data = nullptr;
    int count = 0;
};

void projectTriangle(const Projection& projection, const Triangle& source, NativePhysicalShadowState& state) {
    state.clipFlags |= 1;
    const auto* m = projection.gradient.columns;
    for (int j = 0; j < 3; ++j) {
        const auto p = source.points[j];
        const auto uv = TransformLocalPoint(projection.uv, p);
        const double y = double(p.y) + state.heightOffset;
        auto& v = state.triangle[j];
        v.position = {p.x, float(y), p.z};
        v.color = projection.color;
        v.firstTextureCoordinates[0] = uv.x;
        v.firstTextureCoordinates[1] = uv.y;
        v.field18 = float(double(m[0])*p.x + m[9] + y*m[3] + double(m[6])*p.z);
        v.field1c = 0;
    }
}

void drawProjectedShadows(Receiver* receiver, const ScoreNativeTable<Projection>& shadows) {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    auto& state = runtime.state.shadows;
    if (!state.enabled || !state.vertexBuffer || !receiver) return;
    auto& owner = runtime.cubemap;
    auto* driver = owner.state.driver;
    beginShadowPass(owner, state);
    ScratchTable<Triangle> triangles(lrc_score_host::scoreAllocator);
    auto& deferred = state.deferredVertices;
    const auto& api = dx9::Methods(*driver);
    struct RestoreState {
        const dx9::DriverMethods& api;
        dx9::InitializingDriver* driver;
        NativePhysicalShadowState& state;
        ~RestoreState() {
            state.deferredVertices.count = 0;
            api.EnableDepthWrite(driver, 1);
            api.SetFogColor(driver, state.fogColor);
        }
    } restore{api, driver, state};
    api.SetVertexSource(driver, 0, state.vertexBuffer, sizeof(Vertex));
    ShadowBatch batch(owner, state.vertexBuffer, 0xe3);
    for (int i = 0; i < shadows.count; ++i) {
        const auto& projection = shadows.entries[i];
        receiver->methods->triangles(receiver, &triangles, &projection.bounds, 1, 1, 0, 1);
        for (int j = 0; j < triangles.count; ++j) {
            projectTriangle(projection, triangles.entries[j], state);
            if (projection.color) deferTriangle(deferred, state.triangle);
            batch.add(state.triangle, 0x11a);
        }
        triangles.count = 0;
    }
    batch.flush(0x125);
    beginNeonPass(driver, state);
    ShadowBatch neon(owner, state.vertexBuffer, 0x12d);
    for (int i = 0; i < deferred.count; i += 3)
        neon.add(deferred.entries + i, 0x139);
    neon.flush(0x141);
}
} // namespace

void __fastcall ConfigureSceneEffects0042c734(foundation::IniReader& reader) {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    auto& state = runtime.state.shadows;
    reader.SelectSection("carshadows");
    state.enabled = reader.GetBool("shadows_enable", false);
    if (!state.enabled) return;
    state.heightOffset = reader.GetReal("shadows_ground", .1f);
    auto& owner = runtime.cubemap;
    loadTexture(owner, reader.GetString("shadows_texture"), state.firstTextureId, state.firstTexture);
    loadTexture(owner, reader.GetString("shadow_gradient_texture"), state.secondTextureId, state.secondTexture);
    loadTexture(owner, reader.GetString("neon_texture"), state.thirdTextureId, state.thirdTexture);
    auto* driver = owner.state.driver;
    state.vertexBuffer = dx9::Methods(*driver).CreateVertexBuffer(
        driver, shadowFormat, trianglesPerBatch * 3 * sizeof(Vertex), 0x60);
    if (!state.vertexBuffer) driverError(owner, 0x60);
}

void __fastcall DrawGamePhysicalEnvironment(std::uint32_t receiver) {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    const auto& view = runtime.cubemap.state;
    if (view.hdr && view.hdr->fieldc5) return;
    ScratchTable<Projection> projections(lrc_score_host::defaultAllocator);
    {
        ScratchTable<NativeScoreVehicle*> cars(lrc_score_host::defaultAllocator);
        const auto& visible = runtime.world.state.vehicles931290;
        for (int i = 0; i < visible.count; ++i) {
            auto* vehicle = visible.entries[i].vehicle;
            if (vehicle && std::uint8_t(vehicle->methods->command(vehicle, 0x10000001))) {
                if (cars.append(visible.entries[i].vehicle) < 0) throw std::bad_alloc();
            }
        }
        if (!runtime.state.sceneShadowsEnabled) {
            for (int i = 0; i < cars.count; ++i) {
                auto* vehicle = cars.entries[i];
                if (!vehicle->methods->visible(vehicle)) continue;
                auto* fx = reinterpret_cast<NativePhysicalCarStorage*>(vehicle)->effects;
                if (!fx || fx->shadows.count <= 0 || !fx->shadows.entries[0].helper) continue;
                const int at = projections.appendUninitialized(1);
                if (at < 0) throw std::bad_alloc();
                buildProjection(projections.entries[at], vehicle);
            }
        }
        NativeGameWorldSceneView scenes;
        SnapshotGameWorldScenes(&scenes, nullptr);
        for (int s = 0; s < scenes.count; ++s) {
            auto* scene = scenes.entries[s];
            if (!scene) continue;
            for (int i = 0; i < cars.count; ++i) {
                auto* car = reinterpret_cast<NativePhysicalCarStorage*>(cars.entries[i]);
                if ((Vector(car->base.base.position) - view.camera.position).squared() < 2500) {
                    auto* caster = reinterpret_cast<NativePhysicalSecondaryController*>(&car->secondaryController);
                    QueueGameSceneShadow(scene, nullptr, caster);
                }
            }
            DrawGameSceneShadows(scene);
        }
    }
    if (!runtime.state.sceneShadowsEnabled)
        drawProjectedShadows(reinterpret_cast<Receiver*>(receiver), projections);
}
} // namespace lrc::game
