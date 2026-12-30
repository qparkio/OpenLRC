#include "GameHdrWaterServices.h"
#include "GameEffectTargets.h"
#include "GameTrackStorage.h"
#include "integration/GameProjectionMath.h"
#include "integration/GameRenderCache.h"
#include "integration/GameRenderBatch.h"
#include <cmath>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
using Water = NativeGameWaterRenderer;
using Matrix = dx9::MatrixTransform;
constexpr const char* waterFile = "../..\\prog/engine/Shaders\\WaterRender.cpp";

std::uint32_t colorByte(float channel) {
    const float biased = channel + 1;
    std::uint32_t bits;
    std::memcpy(&bits, &biased, sizeof(bits));
    if (bits >= 0x40000000) return 255;
    if (bits <= 0x3f800000) return 0;
    return (bits >> 15) & 255;
}
void releaseWaterTargets(Water& water) {
    effect::releaseTarget(water.reflection, water.reflectionId);
    effect::releaseTarget(water.refractionTexture, water.refractionId);
    if (water.waveTextureId < 0) return;
    // The wave image is factory-backed. The city material may still hold
    // a separate lease when the water renderer is recreated.
    auto& textures = effect::host().textures;
    const auto id = water.waveTextureId;
    water.waveTextureId = -1;
    auto* entry = textures.Record(id);
    if (entry && entry->variants[0].factory && entry->variants[0].references)
        resources::ReleaseManagedTexture(textures, id, 0);
    entry = textures.Record(id);
    if (entry && entry->variants[0].factory &&
        (entry->variants[0].references || entry->variants[1].references))
        return;
    resources::UnregisterManagedTexture(textures, id);
}
void makeWaterTarget(effect::Texture*& texture, int& id, const char* name, std::uint32_t flags, int line) {
    texture = effect::api().CreateTextureImage(effect::driver(), nullptr, 512, 512, flags | 0x1006, 1);
    effect::check(texture != nullptr, waterFile, line);
    effect::textureMethods(texture).SetAddress(texture, 3);
    id = effect::registerTarget(name, texture);
}
int queryCommand(unsigned command, void* argument) {
    return static_cast<int>(
        effect::api().ExecuteDriverCommand(effect::driver(), command, argument, nullptr, nullptr));
}
Matrix reflection(float height) {
    const auto result = foundation::PlaneReflection4x4({0, 1, 0, -height});
    Matrix matrix;
    static_assert(sizeof(matrix) == sizeof(result));
    std::memcpy(&matrix, &result, sizeof(matrix));
    return matrix;
}
dx9::ClipPlane9 waterPlane(const Matrix& view, const Matrix& projectionMatrix, float height, bool refracted) {
    const auto product = projection::multiply(view, projectionMatrix);
    foundation::Matrix4x4 transform;
    std::memcpy(&transform, &product, sizeof(transform));
    const auto inverse = foundation::Inverse4x4(transform);
    Matrix transposed;
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            transposed.value[r * 4 + c] = inverse.m[c][r];
    const float bias = refracted ? -0.05f : 0.05f;
    const auto p = projection::transform({0, 1, 0, bias - height}, transposed);
    return refracted ? dx9::ClipPlane9{-p.a, -p.b, -p.c, -p.d} : p;
}
void drawSurface(Water& water, NativeGameRenderModules& modules, const Matrix& view,
                 const Matrix& projectionMatrix, bool refracted) {
    auto plane = waterPlane(view, projectionMatrix, water.surfaceHeight, refracted);
    const auto& m = effect::api();
    auto* driver = effect::driver();
    m.SetClipPlane(driver, 0, &plane);
    m.SetClipPlaneMask(driver, 1);
    GameRenderBatchServices::Required().state.clipMask = 0;
    effect::setTarget(refracted ? water.refractionTexture : water.reflection, true, waterFile,
                      refracted ? 0x127 : 0x101);
    std::uint32_t width = 0, height = 0;
    m.GetRenderTargetSize(driver, &width, &height);
    m.ClearViewport(driver, 3, 0, 1, 0);
    m.SetViewport(driver, 0, 0, width, height, 0, 1);
    BeforeDrawGameRenderModules(modules);
}
} // namespace

NativeGameWaterRenderer* __fastcall ConstructGameWater(Water* water, void*,
                                                       NativeScoreProfileBlock* profile) {
    const auto& settings = ProfileObject(*profile);
    *water = {};
    water->reflectionId = water->refractionId = water->waveTextureId = -1;
    water->queryResult = -1;
    track_storage::Initialize(water->waveTexture, true);
    try {
        water->textureNames[0] = effect::shaderName("reflectionTex");
        water->textureNames[1] = effect::shaderName("refractionTex");
        water->textureNames[2] = effect::shaderName("waveTex");
        water->colorName = effect::shaderName("waterColor");
        water->minimumReflectionName = effect::shaderName("minReflection");
        water->reflectionWaveName = effect::shaderName("reflectionWaveAmplitude");
        water->specularWaveName = effect::shaderName("specularWaveAmplitude");
        lrc_score_host::assignString(&water->waveTexture, settings.GetStr("tex", "fx/wave.tga"));
        water->refraction = settings.GetBool("refraction", 1);
        const auto color = settings.GetPoint3("color", {128, 200, 255});
        water->color[0] = color.x / 255;
        water->color[1] = color.y / 255;
        water->color[2] = color.z / 255;
        water->minimumReflection = settings.GetReal("minReflection", 0.2f);
        water->reflectionWaveAmplitude = settings.GetReal("reflectionWaveAmplitude", 0.5f);
        water->specularWaveAmplitude = settings.GetReal("specularWaveAmplitude", 0.5f);
        constexpr foundation::Vector2 sizes[] = {{7, -60}, {-10, 5}, {-5, 7}, {60, 10}};
        constexpr foundation::Vector2 speeds[] = {
            {0.09f, -0.8f}, {-0.2f, 0.08f}, {0.08f, -0.08f}, {0.6f, 0.2f}};
        for (int i = 0; i < 4; ++i) {
            const auto suffix = std::to_string(i + 1);
            water->waveScaleNames[i] = effect::shaderName(("waveScaleOffset" + suffix).c_str());
            const auto size = settings.GetPoint2(("layerSize" + suffix).c_str(), sizes[i]);
            const auto speed = settings.GetPoint2(("layerSpeed" + suffix).c_str(), speeds[i]);
            water->layerSizes[i] = {size.x, size.y};
            water->layerSpeeds[i] = {speed.x, speed.y};
        }
        water->bigSphereRadius = settings.GetReal("bigSphereRadius", 100);
        water->bigSphereVisibility = settings.GetReal("bigSphereVisRange", 50);
        water->smallSphereRadius = settings.GetReal("smallSphereRadius", 20);
        // Both reads use the radius key in the shipped water profile reader.
        water->smallSphereVisibility = settings.GetReal("smallSphereRadius", 0);
        water->linearSmallToBig = settings.GetBool("linearSmallToBig", 0);
        return water;
    } catch (...) {
        track_storage::Release(water->waveTexture);
        throw;
    }
}
void __fastcall DestroyGameWater(Water* water) {
    EndGameWater(water);
    releaseWaterTargets(*water);
    if (auto* material = water->material) {
        water->material = nullptr;
        ReleaseActorReference(&material->reference);
    }
    track_storage::Release(water->waveTexture);
}
void __fastcall ReadGameWaterSpheres(Water* water, void*, float* big, float* bigVisibility, float* small,
                                     float* smallVisibility, std::uint8_t* linear) {
    *big = water->bigSphereRadius;
    *bigVisibility = water->bigSphereVisibility;
    *small = water->smallSphereRadius;
    *smallVisibility = water->smallSphereVisibility;
    *linear = water->linearSmallToBig;
}

void __fastcall BindGameWaterMaterial(Water* water, void*, NativeGameShaderMaterial* material) {
    SetGameShaderMaterialTexture(material, nullptr, water->textureNames[0], water->reflectionId);
    SetGameShaderMaterialTexture(material, nullptr, water->textureNames[1], water->refractionId);
    SetGameShaderMaterialTexture(material, nullptr, water->textureNames[2], water->waveTextureId);
    const auto& c = water->color;
    effect::setVector(water->colorName, c[0], c[1], c[2], 1);
    const auto minimum = water->minimumReflection;
    effect::setVector(water->minimumReflectionName, 1 - minimum, minimum, 0, 0);
    effect::setReal(water->reflectionWaveName, water->reflectionWaveAmplitude);
    effect::setReal(water->specularWaveName, water->specularWaveAmplitude);
    auto& clock = GameHdrWaterServices::Required().process.Clock();
    const auto phase = [&](float speed, float size) {
        const auto ms = static_cast<int>(clock.Milliseconds());
        return double(speed) / size * ms / 1000;
    };
    for (int i = 0; i < 4; ++i) {
        const auto size = water->layerSizes[i], speed = water->layerSpeeds[i];
        const float u = static_cast<float>(phase(speed.x, size.x));
        const double v = phase(speed.y, size.y);
        const auto value =
            effect::vector(1 / size.x, 1 / size.y, u - std::floor(u), static_cast<float>(v - std::floor(v)));
        SetGameShaderMaterialVector(material, nullptr, water->waveScaleNames[i], &value);
    }
}
void __fastcall PrepareGameWater(Water* water) {
    if (!water->occlusionQuery || water->queryPending) return;
    if (GameRenderCacheEnabled()) FlushGameRenderCache();
    queryCommand(4, water->occlusionQuery);
    water->queryPending = 1;
}
void __fastcall BeginGameWater(Water* water, void*, std::uint32_t, float surfaceHeight) {
    if (water->suppressed) {
        water->alternate = 1;
        return;
    }
    water->active = 1;
    water->surfaceHeight = surfaceHeight;
    if (!water->queryPending) {
        if (GameRenderCacheEnabled()) FlushGameRenderCache();
        queryCommand(3, &water->occlusionQuery);
    }
}
void __fastcall EndGameWater(Water* water) {
    if (water->occlusionQuery) queryCommand(6, &water->occlusionQuery);
    water->occlusionQuery = nullptr;
}
void __fastcall CreateGameWaterTargets(Water* water, void*, std::uint32_t flags) {
    releaseWaterTargets(*water);
    try {
        makeWaterTarget(water->reflection, water->reflectionId, "water@hdrReflection", flags, 0x50);
        makeWaterTarget(water->refractionTexture, water->refractionId, "water@hdrRefraction", flags, 0x55);
        if (!water->refraction) {
            dx9::SavedRenderTarget saved{};
            const auto& m = effect::api();
            auto* driver = effect::driver();
            m.SaveRenderTarget(driver, &saved);
            try {
                effect::setTarget(water->refractionTexture, true, waterFile, 0x5d);
                const auto& c = water->color;
                const auto color =
                    0xff000000u | (colorByte(c[0]) << 16) | (colorByte(c[1]) << 8) | colorByte(c[2]);
                m.ClearViewport(driver, 3, color, 1, 0);
            } catch (...) {
                m.ApplySavedRenderTarget(driver, &saved);
                throw;
            }
            effect::check(m.ApplySavedRenderTarget(driver, &saved) != 0, waterFile, 0x5f);
        }
        auto& textures = effect::host().textures;
        water->waveTextureId =
            resources::RegisterManagedTextureName(textures, track_storage::Text(water->waveTexture));
        resources::AcquireManagedTexture(textures, water->waveTextureId, 0);
    } catch (...) {
        releaseWaterTargets(*water);
        throw;
    }
}
void __fastcall DrawGameWater(Water* water, void*, NativeGameRenderModules* modules) {
    if (!water->active) return;
    if (!water->alternate && water->occlusionQuery) {
        if (water->queryPending) {
            const int result = queryCommand(5, water->occlusionQuery);
            if (result >= 0) {
                water->queryResult = result;
                water->queryPending = 0;
            }
        }
        if (!water->queryResult) {
            water->active = 0;
            return;
        }
    }
    water->suppressed = 1;
    auto* driver = effect::driver();
    const auto& m = effect::api();
    Matrix view, projectionMatrix;
    dx9::SavedRenderTarget saved{};
    m.SaveRenderTarget(driver, &saved);
    m.GetMatrixTransform(driver, 2, &view);
    m.GetMatrixTransform(driver, 3, &projectionMatrix);
    auto restore = [&] {
        m.SetClipPlaneMask(driver, 0);
        GameRenderBatchServices::Required().state.clipMask = 0;
        m.SetMatrixTransform(driver, 2, &view);
        water->suppressed = water->active = water->alternate = 0;
        return m.ApplySavedRenderTarget(driver, &saved);
    };
    try {
        const auto mirror =
            projection::multiply(projection::multiply(reflection(water->surfaceHeight), view), reflection(0));
        m.SetMatrixTransform(driver, 2, &mirror);
        drawSurface(*water, *modules, mirror, projectionMatrix, false);
        m.SetMatrixTransform(driver, 2, &view);
        if (water->refraction) drawSurface(*water, *modules, view, projectionMatrix, true);
    } catch (...) {
        restore();
        throw;
    }
    effect::check(restore() != 0, waterFile, 0x136);
}
} // namespace lrc::game
