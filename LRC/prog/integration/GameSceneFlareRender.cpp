#include "GameSceneFlarePass.h"
#include "GameDebugDrawing.h"
#include "game/GamePhysicalVector.h"
#include "include/native_dx9_buffer_dispatch.h"
#include "recovery/foundation_sort.h"
#include "recovery/foundation_lifecycle.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathDoubleSineCosine.h"
#include <cstdlib>
#include <stdexcept>

namespace lrc::game {
namespace flares {
namespace dx9 = dagor_native::dx9;

void releaseBuffers(Owner& owner) {
    if (host().state.driver) {
        if (owner.vertices) dx9::ReleaseBufferResource(owner.vertices);
        if (owner.indices) dx9::ReleaseBufferResource(owner.indices);
    }
    owner.vertices = nullptr;
    owner.indices = nullptr;
}

namespace {
using vehicle_math::Vector;
using Vertex = NativeDebugBillboardVertex;
constexpr std::uint32_t vertexFormat = 0x142;
constexpr std::uint16_t quadIndices[] = {0, 1, 2, 2, 1, 3};
static_assert(sizeof(Vertex) == 24);

int compareTextures(void*, const void* first, const void* second) {
    return int(static_cast<const Flare*>(first)->texture - static_cast<const Flare*>(second)->texture);
}

[[noreturn]] void driverError(int line) {
    auto* driver = host().state.driver;
    auto& log = host().process.Diagnostics();
    log.SetContext("../..\\prog/engine/core\\flares.cpp", line);
    log.FatalWithShutdown("Driver3d error:\n%s", dx9::Methods(*driver).GetDriverDiagnostic(driver));
    throw std::runtime_error("Flare buffer operation failed");
}

double __cdecl flareSinDouble(double value) {
    auto& classification = host().process.MathCpuClassification();
    auto backend = math::SelectMathBackend(classification);
    if (backend == math::MathBackend::Initialize) {
        math::InitializeMathCpu(classification);
        backend = math::SelectMathBackend(classification);
    }
    std::uint64_t bits;
    std::memcpy(&bits, &value, 8);
    bits = backend == math::MathBackend::Simd ? math::SinDoubleSimd(bits) : math::SinDoubleBaseline(bits);
    std::memcpy(&value, &bits, 8);
    return value;
}

std::uint32_t milliseconds() {
    return foundation::ReadEngineMilliseconds(host().process.Clock());
}

double blink(const Flare& flare) {
    if (flare.randomBlink) return double(std::rand()) * flare.blinkMultiplier / RAND_MAX + flare.blinkBias;
    if (flare.blinkPeriod == 0) return 1;
    const auto ticks = std::int32_t(2u * milliseconds());
    const double phase = double(ticks) * 3.1415927f / (double(flare.blinkPeriod) * 1000);
    return flareSinDouble(phase) * flare.blinkMultiplier + flare.blinkBias;
}

struct Billboard {
    Vector center;
    float size;
    std::uint32_t color;
};

bool project(Billboard& billboard, const Flare& f, const NativeGameCamera& camera) {
    const auto delta = Vector(f.position) - camera.position;
    const double squared = delta.squared();
    if (squared >= double(f.maximumDistance) * f.maximumDistance || squared == 0) return false;
    const double distance = std::sqrt(squared);
    const Vector direction = (Vector(delta.store()) / distance).store();
    double opacity = 1;
    if (f.minimumAngleCosine > -1 || f.maximumAngleCosine > -1) {
        const double cosine = -direction.dot(f.direction);
        if (cosine <= f.minimumAngleCosine) return false;
        if (cosine < f.maximumAngleCosine)
            opacity = (cosine - f.minimumAngleCosine) / (double(f.maximumAngleCosine) - f.minimumAngleCosine);
    }
    billboard.size = float((double(f.farSize) - f.nearSize) * distance / f.fadeDistance + f.nearSize);
    if (distance > f.fadeDistance)
        opacity *= (f.maximumDistance - distance) / (double(f.maximumDistance) - f.fadeDistance);
    billboard.color = (f.color & 0x00ffffff) | (colorByte(opacity * blink(f)) << 24);
    billboard.center = Vector(f.position) - direction * f.positionOffset;
    return true;
}

void emitQuad(Vertex* output, const Billboard& b, const NativeGameCamera& camera) {
    const auto right = vehicle_math::axis(camera.inverse, 0) * b.size;
    auto up = vehicle_math::axis(camera.inverse, 1) * b.size;
    // The second edge reuses the saved single-precision center and basis.
    up.z = float(up.z);
    const auto left = b.center - right;
    const auto other = Vector(b.center.store()) + right.store();
    auto edge = [&](Vertex* out, Vector position, float u) {
        out[0] = {(position + up).store(), b.color, u, 1};
        position.z = float(position.z);
        out[1] = {(position - up).store(), b.color, u, 0};
    };
    edge(output, left, 0);
    edge(output + 2, other, 1);
}

void draw(Owner* owner) {
    if (!owner || !owner->records.count) return;
    auto& s = host().state;
    auto* driver = s.driver;
    const auto& m = dx9::Methods(*driver);
    m.SetFixedVertexFormat(driver, vertexFormat);
    m.EnableLighting(driver, 0);
    m.SetCullMode(driver, 1);
    m.EnableDepthWrite(driver, 0);
    m.SetTextureTransformFlags(driver, 0, 0);
    m.SetTextureCoordinateIndex(driver, 0, 0);
    m.SetTextureColorOperation(driver, 0, 4);
    m.SetTextureColorArgument1(driver, 0, 2);
    m.SetTextureColorArgument2(driver, 0, 0);
    m.SetTextureAlphaOperation(driver, 0, 2);
    m.SetTextureAlphaArgument1(driver, 0, 0);
    m.SetTextureColorOperation(driver, 1, 1);
    m.SetAlphaBlend(driver, 5, 2);
    m.EnableAlphaTest(driver, 0);
    if (s.fogPipeline) m.SetFogPipeline(driver, 0);
    m.SetMatrixTransform(driver, 256, &s.world);
    owner->time = float(std::int32_t(milliseconds()));
    m.SetIndices(driver, owner->indices, 0);
    auto* vertices = owner->vertices;
    m.SetVertexSource(driver, 0, vertices, sizeof(Vertex));
    const auto& vm = *static_cast<const dx9::VertexBufferMethods*>(vertices->vtableIdentity);
    resources::RawTexture texture = 0;
    std::uint32_t count = 0;
    Vertex* destination = nullptr;
    auto flush = [&](bool final) {
        if (!count) return;
        vm.Unlock(vertices);
        m.BindTexture(driver, 0, reinterpret_cast<dx9::TextureResourceRecord*>(texture));
        if (final) m.EnableDepth(driver, 1);
        m.DrawIndexed(driver, 4, 0, 4 * count, 0, 2 * count);
        vm.Swap(vertices);
        count = 0;
        destination = nullptr;
    };

    for (int i = 0; i < owner->records.count; ++i) {
        const auto& flare = owner->records.entries[i];
        if (texture != flare.texture) {
            flush(false);
            texture = flare.texture;
        }
        Billboard billboard;
        if (!project(billboard, flare, s.camera)) continue;
        if (!destination) {
            void* buffer = nullptr;
            if (!vm.Lock(vertices, 0, 0, &buffer, 0x14) || !buffer) driverError(0x5c);
            destination = static_cast<Vertex*>(buffer);
        }
        emitQuad(destination, billboard, s.camera);
        destination += 4;
        ++count;
    }
    flush(true);
    if (s.fogPipeline) m.SetFogPipeline(driver, s.fogPipeline);
    m.EnableDepthWrite(driver, 1);
}
} // namespace
} // namespace flares

void __fastcall RebuildGameSceneFlareBuffers(NativeGameSceneFlares* owner) {
    using namespace flares;
    const int count = owner->records.count;
    if (!count) return;
    foundation::SortRecords(owner->records.entries, count, sizeof(Flare), compareTextures, nullptr);
    releaseBuffers(*owner);
    auto* driver = host().state.driver;
    auto& m = dx9::Methods(*driver);
    try {
        owner->vertices = m.CreateVertexBuffer(driver, vertexFormat, count * 4 * sizeof(Vertex), 0x60);
        if (!owner->vertices) driverError(0x155);
        auto* indices = owner->indices = m.CreateIndexBuffer(driver, count * sizeof(quadIndices), 0);
        if (!indices) driverError(0x156);
        const auto& im = *static_cast<const dx9::IndexBufferMethods*>(indices->vtableIdentity);
        void* buffer = nullptr;
        if (!im.Lock16(indices, 0, 0, &buffer, 4) || !buffer) driverError(0x158);
        auto* out = static_cast<std::uint16_t*>(buffer);
        for (int i = 0; i < count; ++i)
            for (auto index : quadIndices)
                *out++ = std::uint16_t(i * 4 + index);
        if (!im.Unlock(indices)) driverError(0x162);
    } catch (...) {
        releaseBuffers(*owner);
        throw;
    }
}

void DrawGameSceneFlares() {
    flares::draw(flares::host().state.primary);
}
void DrawGameReflectionFlares() {
    flares::draw(flares::host().state.secondary);
}
void __cdecl EngineRenderCall0069fcd0() {
    DrawGameSceneFlares();
}
} // namespace lrc::game
