#include "GameGaussianServices.h"
#include "integration/GameActorStorage.h"
#include "include/native_dx9_buffer_dispatch.h"
#include "postfx.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
using Kernel = NativeGameGaussianKernel;
using Pass = NativeGameGaussianPass;
using Program = std::vector<std::uint32_t>;
GameGaussianServices* activeGaussian;
constexpr int samplesPerPass = 4;
constexpr std::uint32_t positionDeclaration[] = {0x20000000, 0x40010000, 0xffffffff};
constexpr NativePostFXPoint2 quad[] = {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}};

void driverError(GameGaussianServices& g, int line) {
    auto& d = g.foundation.Diagnostics();
    d.SetContext("../..\\prog/engine/Shaders\\GeneralFilterShader.cpp", line);
    d.FatalWithShutdown("Driver3d error:\n%s", dx9::Methods(*g.driver).GetDriverDiagnostic(g.driver));
    throw std::runtime_error("Gaussian filter initialization failed");
}
void releaseQuad(GameGaussianServices& g) {
    auto& state = g.state;
    if (g.driver) {
        if (state.vertices) dx9::ReleaseBufferResource(state.vertices);
        dx9::Methods(*g.driver).ReleaseVertexDeclaration(g.driver, state.vertexDeclaration);
    }
    state.vertices = nullptr;
    state.vertexDeclaration = -1;
}
void createQuad(GameGaussianServices& g) {
    auto& state = g.state;
    const auto& m = dx9::Methods(*g.driver);
    try {
        state.vertexDeclaration = m.CreateVertexDeclaration(g.driver, positionDeclaration);
        if (state.vertexDeclaration == -1) driverError(g, 0x3b);
        auto* vertices = m.CreateVertexBuffer(g.driver, 0, sizeof(quad), 0);
        state.vertices = vertices;
        if (!vertices) driverError(g, 0x3f);
        const auto& buffer = *static_cast<const dx9::VertexBufferMethods*>(vertices->vtableIdentity);
        void* data = nullptr;
        if (!buffer.Lock(vertices, 0, 0, &data, 4) || !data) driverError(g, 0x42);
        std::memcpy(data, quad, sizeof(quad));
        if (!buffer.Unlock(vertices)) driverError(g, 0x47);
    } catch (...) {
        releaseQuad(g);
        throw;
    }
}

// Engine shader tokens, in the same format as the DX9 program compiler.
// Each pass samples at most four offsets. The first weighted sample initializes
// the accumulator, the remaining samples multiply and add to it.
void pixelProgram(Program& code, unsigned count) {
    constexpr unsigned end = 3, multiplyAdd = 7, multiply = 8, texture = 14, result = 36, weight = 37;
    code = {1, 1};
    for (unsigned i = 0; i < count; ++i)
        code.insert(code.end(), {texture, texture, i});
    code.insert(code.end(), {multiply, result, 0, texture, 0, weight, 0});
    for (unsigned i = 1; i < count; ++i)
        code.insert(code.end(), {multiplyAdd, result, 0, texture, i, weight, i, result, 0});
    code.push_back(end);
}
void vertexProgram(Program& code, unsigned count) {
    // Position and the [-1,1] -> [0,1] texture transform. Constant slots
    // zero and one are local, the caller uploads offsets starting at two.
    constexpr unsigned one = 0x3f800000, half = 0x3f000000, negativeHalf = 0xbf000000;
    code = {1,    0x101, 4,  0,  0,  32, 0,  5,  30, 0,  0,  0,  one, one, 5,  30, 1,  half, negativeHalf,
            half, half,  17, 31, 0,  26, 27, 32, 0,  17, 31, 0,  28,  29,  30, 0,  17, 36,   31,
            0,    14,    31, 0,  31, 0,  30, 1,  30, 1,  28, 29, 26,  27};
    for (unsigned i = 0; i < count; ++i)
        code.insert(code.end(), {6, 38, i, 26, 27, 31, 0, 30, i + 2});
    code.push_back(3);
}
void createPass(GameGaussianServices& g, Kernel& kernel, int count, Program& code) {
    const auto& m = dx9::Methods(*g.driver);
    pixelProgram(code, count);
    auto& passes = kernel.passes;
    const int index = AppendActorRecord(passes, Pass{-1, -1}, 8);
    auto& pass = passes.entries[index];
    pass.pixelProgram = m.CreatePixelProgram(g.driver, code.data(), static_cast<int>(code.size()));
    if (m.GetDriverCapabilities(g.driver)->pixelShaderLevels && pass.pixelProgram == -1) driverError(g, 0x8b);
    if (!m.BeginStateBlock(g.driver)) driverError(g, 0x8d);
    m.BindPixelProgram(g.driver, pass.pixelProgram);
    if (index == 0) {
        m.EnableAlphaBlend(g.driver, 0);
        if (m.GetDriverCapabilities(g.driver)->flags2 & 0x400) m.EnableSeparateAlphaBlend(g.driver, 0);
        m.EnableAlphaTest(g.driver, 0);
        m.SetCullMode(g.driver, 1);
        m.EnableDepth(g.driver, 0);
        m.SetFogPipeline(g.driver, 0);
        for (int i = 0; i < count; ++i)
            m.SetTextureTransformFlags(g.driver, i, 0);
    } else if (index == 1) {
        // Subsequent passes inherit additive blending.
        m.SetAlphaBlend(g.driver, 2, 2);
    }
    pass.stateBlock = m.EndStateBlock(g.driver);
    if (pass.stateBlock == -1) driverError(g, 0xa6);
}
void releaseProgram(GameGaussianServices& g, Kernel& kernel) {
    if (g.driver) {
        const auto& m = dx9::Methods(*g.driver);
        for (int i = 0; i < kernel.passes.count; ++i) {
            const auto& pass = kernel.passes.entries[i];
            m.ReleaseStateBlock(g.driver, pass.stateBlock);
            m.ReleasePixelProgram(g.driver, pass.pixelProgram);
        }
        m.ReleaseVertexProgram(g.driver, kernel.vertexProgram);
    }
    kernel.vertexProgram = -1;
    kernel.sampleCount = 0;
    kernel.passes.release();
}
} // namespace
GameGaussianServices::GameGaussianServices(NativeGameGaussianState nativeState,
                                           GameFoundationBridge& foundation,
                                           dagor_native::dx9::InitializingDriver*& driver) noexcept
    : state(nativeState), foundation(foundation), driver(driver) {}
GameGaussianServices::~GameGaussianServices() {
    Deactivate();
}
void GameGaussianServices::Activate() {
    if (activeGaussian && activeGaussian != this) throw std::logic_error("Gaussian owner already active");
    activeGaussian = this;
}
void GameGaussianServices::Deactivate() noexcept {
    if (activeGaussian == this) activeGaussian = nullptr;
}
GameGaussianServices& GameGaussianServices::Required() {
    if (!activeGaussian) throw std::logic_error("Gaussian owner is not active");
    return *activeGaussian;
}

NativeGameGaussianKernel* __fastcall ConstructGameGaussian(Kernel* kernel) {
    kernel->sampleCount = 0;
    kernel->passes.initialize(GameGaussianServices::Required().foundation.RequiredScoreAllocator());
    kernel->vertexProgram = -1;
    return kernel;
}
void __fastcall DestroyGameGaussian(Kernel* kernel) {
    ReleaseGameGaussian(kernel);
}
void __fastcall ReleaseGameGaussian(Kernel* kernel) {
    auto& g = GameGaussianServices::Required();
    const bool held = kernel->vertexProgram != -1 || kernel->passes.count > 0;
    releaseProgram(g, *kernel);
    if (held && g.state.references > 0 && --g.state.references == 0) releaseQuad(g);
}

void __fastcall BuildGameGaussian(Kernel* kernel, void*, int samples) {
    auto& g = GameGaussianServices::Required();
    if (!g.state.references) createQuad(g);
    // Rebuilding a live kernel keeps its existing share of the quad.
    if (kernel->vertexProgram == -1 && !kernel->passes.count) ++g.state.references;
    releaseProgram(g, *kernel);
    kernel->sampleCount = samples;
    kernel->maxSamplesPerPass = std::min(samplesPerPass, std::max(0, samples));
    try {
        Program code;
        code.reserve(100);
        for (int remaining = samples; remaining > 0; remaining -= samplesPerPass)
            createPass(g, *kernel, std::min(samplesPerPass, remaining), code);
        vertexProgram(code, kernel->maxSamplesPerPass);
        kernel->vertexProgram =
            dx9::Methods(*g.driver).CreateVertexProgram(g.driver, code.data(), static_cast<int>(code.size()));
        if (kernel->vertexProgram == -1 && !kernel->passes.count && --g.state.references == 0) releaseQuad(g);
    } catch (...) {
        releaseProgram(g, *kernel);
        if (--g.state.references == 0) releaseQuad(g);
        throw;
    }
}

void __fastcall ApplyGameGaussian(Kernel* kernel, void*, dx9::TextureResourceRecord* source,
                                  dx9::TextureResourceRecord* destination, const NativePostFXPoint2* offsets,
                                  const NativePostFXColor* weights) {
    auto& g = GameGaussianServices::Required();
    auto* driver = g.driver;
    const auto& m = dx9::Methods(*driver);
    m.SetPrimaryTextureRenderTarget(driver, static_cast<dx9::Texture2DRecord*>(destination), 0, 0);
    for (int stage = 0; stage < kernel->maxSamplesPerPass; ++stage)
        m.BindTexture(driver, stage, source);
    m.BindVertexDeclaration(driver, g.state.vertexDeclaration);
    m.SetVertexSource(driver, 0, g.state.vertices, sizeof(NativePostFXPoint2));
    m.BindVertexProgram(driver, kernel->vertexProgram);
    int first = 0;
    for (int i = 0; i < kernel->passes.count; ++i) {
        m.ApplyStateBlock(driver, kernel->passes.entries[i].stateBlock);
        const int count = std::min(kernel->maxSamplesPerPass, kernel->sampleCount - first);
        float uv[samplesPerPass][4]{};
        for (int j = 0; j < count; ++j) {
            uv[j][0] = offsets[first + j].x;
            uv[j][1] = offsets[first + j].y;
        }
        m.SetVertexProgramConstants(driver, 2, &uv[0][0], count);
        m.SetPixelProgramConstants(driver, 0, &weights[first].r, count);
        m.Draw(driver, 5, 0, 2);
        first += count;
    }
    m.EnableDepth(driver, 1);
}
} // namespace lrc::game
