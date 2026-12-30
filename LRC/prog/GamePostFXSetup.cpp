#include "GamePostFXPass.h"
#include "game/GamePlayerCar.h"
#include "integration/GameShaderStorage.h"
#include <new>
#include <stdexcept>
#include <utility>

namespace lrc::game {
void __fastcall BuildGamePostFXGaussianSamples(ScoreNativeTable<NativePostFXPoint2>* offsets,
                                               ScoreNativeTable<NativePostFXColor>* weights, int count,
                                               float range, float radius, const NativePostFXPoint2* axis) {
    ResizeGameShaderTable(*offsets, count);
    ResizeGameShaderTable(*weights, count);
    const float halfSpan = (count + 1) * 0.5f;
    double total = 0;
    for (int i = 0; i < count; ++i) {
        const double t = (i + 1) / double(halfSpan) - 1;
        const double x = t * range;
        const double distance = radius * x;
        offsets->entries[i] = {float(axis->x * distance), float(axis->y * distance)};
        const double falloff = math::ExpFloat(effect::host().math, float(-x * x));
        const double value = falloff * (1.0 - double(float(t)) * float(t));
        weights->entries[i].r = float(value);
        total += value;
    }
    for (int i = 0; i < count; ++i) {
        const float k = float(weights->entries[i].r / total);
        weights->entries[i] = {k, k, k, k};
    }
}

namespace postfx {
namespace {
constexpr const char* file = "../..\\LRC/prog\\postfx.cpp";
void setupBlur(Renderer& r, const foundation::IniReader& ini) {
    auto& host = effect::host();
    const auto size = ini.GetIPoint2("blur_tex_size", {512, 256});
    r.blurWidth = size.x;
    r.blurHeight = size.y;
    const auto* name = ini.GetString("blur_mask", "resources/tex/fx/blurmask.dds");
    r.textureIds[Mask] = resources::RegisterManagedTextureName(host.textures, name);
    const auto color = ini.GetColor4("regen_color", {255, 160, 160, 1});
    r.regenerationColor = {color.x / 255, color.y / 255, color.z / 255, color.w / 255};
    r.blendedColor = r.targetColor = {1, 1, 1, 1};
    const auto real = [&](const char* key, float fallback) {
        return float(ScoreIniReal(ini, key, fallback));
    };
    r.colorBlend = real("color_blend_k", 1);
    r.motionCoefficient = real("mblurk", 50);
    r.planeZ = real("plane_z", 20);
    const auto time = ini.GetPoint2("blur_dt", {0, 0.05f});
    const auto side = ini.GetPoint2("blur_side", {0, 100});
    r.maxBlurVelocity = float(ScoreIniReal(ini, "max_blur_vel", 200) / 3.6f);
    r.nitroCoefficient = real("mblurk_nitro", r.motionCoefficient);
    r.nitroPlaneZ = real("plane_z_nitro", r.planeZ);
    const auto nitroTime = ini.GetPoint2("blur_dt_nitro", time);
    // Defaults for the nitro range are taken from the stored fractional
    // values, converted back to percent for the INI reader.
    r.blurSide = {side.x / 100, side.y / 100};
    const auto nitroSide = ini.GetPoint2("blur_side_nitro", {r.blurSide.x * 100, r.blurSide.y * 100});
    // Each pair becomes an intercept and slope in m/s, calibrated at 100 km/h.
    constexpr float speed = 27.777779f;
    const auto line = [speed](float first, float last) -> Point {
        return {first, float((double(last) - first) / speed)};
    };
    r.blurTime = line(time.x, time.y);
    r.blurSide = line(r.blurSide.x, r.blurSide.y);
    r.nitroBlurTime = line(nitroTime.x, nitroTime.y);
    const double from = nitroSide.x / 100.0;
    r.nitroBlurSide = {float(from), float((nitroSide.y / 100.0 - from) / speed)};
    r.dt = 0;
    const auto samples = ini.GetIPoint2("blur_samples", {4, 4});
    const float radius = real("blur_rad", 2) / 100;
    const float range = real("blur_sample_range", 2);
    auto& s = host.state;
    BuildGameGaussian(&s.gaussian[2], nullptr, samples.x);
    BuildGameGaussian(&s.gaussian[1], nullptr, samples.y);
    BuildGameGaussian(&s.gaussian[0], nullptr, 1);
    const Point horizontal{1, 0}, vertical{0, 1};
    BuildGamePostFXGaussianSamples(&s.horizontalOffsets, &s.horizontalWeights, samples.x, range, radius,
                                   &horizontal);
    BuildGamePostFXGaussianSamples(&s.verticalOffsets, &s.verticalWeights, samples.y, range, radius / 0.75f,
                                   &vertical);
}
void createShaderMesh(Renderer& r) {
    r.material = effect::createMaterial("motion_blur");
    SetGameShaderMaterialTexture(r.material, nullptr, effect::shaderName("maskTex"), r.textureIds[Mask]);
    effect::ScreenQuad quad(effect::ScreenQuad::Layout::MotionBlur);
    r.mesh = quad.build(r.material, "postfx2 screen mesh");
    constexpr const char* names[]{"tex",   "blurTex",    "texsz_consts", "velocity",
                                  "level", "shaderMode", "modColor"};
    for (int i = 0; i < 7; ++i)
        r.variables[i] = effect::shaderName(names[i]);
}
void createTargets(Renderer& r) {
    auto* driver = effect::driver();
    const auto& api = effect::api();
    const auto* caps = api.GetDriverCapabilities(driver);
    {
        ScopedTarget saved;
        api.RestoreBackbuffer(driver);
        std::uint32_t width = 0, height = 0;
        api.GetRenderTargetSize(driver, &width, &height);
        const auto create = [&](int i, int w, int h, std::uint32_t flags, int line) {
            auto* tex = api.CreateTextureImage(driver, nullptr, w, h, flags, 1);
            r.textures[i] = tex;
            effect::check(tex != nullptr, file, line);
            effect::textureMethods(tex).SetAddress(tex, 3);
        };
        for (int i : {Scene, Previous})
            create(i, width, height, (caps->flags2 & 0x40) ? 0x3036 : 0x1036, 0x2a7);
        create(LowResA, r.blurWidth, r.blurHeight, 0x36, 0x2ae);
        create(LowResB, r.blurWidth, r.blurHeight, 0x36, 0x2b3);
        api.SetPrimaryTextureRenderTarget(driver, r.textures[Previous], 0, 1);
        api.ClearViewport(driver, 1, 0, 1, 0);
        dx9::TextureLevelInfo info{};
        auto* texture = r.textures[Scene];
        const auto& methods = *static_cast<const dx9::CompleteTexture2DMethods*>(texture->methods);
        effect::check(methods.GetLevelInfo(texture, &info, 0) != 0, file, 0x2bc);
        r.width = static_cast<std::int16_t>(info.width);
        r.height = static_cast<std::int16_t>(info.height);
    }
    constexpr const char* names[]{"postfx2@targ", "postfx2@prev", "postfx2@lowresA", "postfx2@lowresB"};
    for (int i = 0; i < 4; ++i)
        r.textureIds[i] = effect::registerTarget(names[i], r.textures[i]);
}
void releaseTargets(Renderer& r) {
    auto drop = [&](int i) {
        if (r.textureIds[i] >= 0)
            resources::UnregisterManagedTexture(effect::host().textures, r.textureIds[i]);
        r.textureIds[i] = -1;
    };
    for (int i = 0; i < 4; ++i)
        drop(i);
    for (auto*& texture : r.textures) {
        if (texture) texture->methods->Release(texture);
        texture = nullptr;
    }
    drop(Mask);
}

template <class T, class Init> T* makeOwner(Init init) {
    auto* a = lrc_score_host::temporaryAllocator;
    auto* storage = a->methods->allocate(a, sizeof(T));
    if (!storage) throw std::bad_alloc();
    auto* value = new (storage) T{};
    try {
        init(value);
        return value;
    } catch (...) {
        lrc_score_host::releaseAnyMemory(value);
        throw;
    }
}
template <class T, class Destroy> void destroyOwner(T*& value, Destroy destroy) {
    if (!value) return;
    auto* old = std::exchange(value, nullptr);
    destroy(old);
    lrc_score_host::releaseAnyMemory(old);
}
void setupEnvironment(Renderer& r, bool includeWater) {
    foundation::IniReader settings;
    settings.LoadFile("settings.ini", effect::host().files, true);
    settings.SelectSection("video");
    const std::uint8_t enabled = settings.GetBool("hdr", true);
    foundation::DataBlock params;
    LoadGameDataBlockFile(params, "GameParams.blk");
    const auto get = [&](const char* key) {
        auto* child = params.GetBlockByName(key);
        return ProfileHandle(child ? *child : GamePlayerCarServices::Required().EmptyBlock());
    };
    auto& s = state();
    s.hdr = makeOwner<NativeGameHdrTextureOwner>(
        [&](auto* h) { ConstructGameHdr(h, nullptr, get("hdr"), &enabled); });
    ResizeGameHdr(s.hdr, nullptr, r.width, r.height);
    if (includeWater) {
        s.water = makeOwner<NativeGameWaterRenderer>(
            [&](auto* water) { ConstructGameWater(water, nullptr, get("water")); });
        CreateGameWaterTargets(s.water, nullptr, EngineHdrTextureFlags00657188(s.hdr));
    }
}
} // namespace
void release(Renderer& r) {
    auto& s = state();
    RemoveGameRenderModule(s.renderModules, &s.module.module);
    if (s.activeRenderer == &r) s.activeRenderer = nullptr;
    for (auto& kernel : s.gaussian)
        ReleaseGameGaussian(&kernel);
    if (r.material) ReleaseGameShaderMaterial(std::exchange(r.material, nullptr));
    effect::destroyMesh(std::exchange(r.mesh, nullptr));
    destroyOwner(s.hdr, DestroyGameHdr);
    destroyOwner(s.water, DestroyGameWater);
    releaseTargets(r);
}
void reloadHdr(Renderer& r) {
    auto& s = state();
    s.reloadHdr = 0;
    if (!s.hdr) return;
    destroyOwner(s.hdr, DestroyGameHdr);
    try {
        setupEnvironment(r, false);
    } catch (...) {
        destroyOwner(s.hdr, DestroyGameHdr);
        throw;
    }
}
void configure(Renderer& r, foundation::IniReader& parser) {
    parser.SelectSection("postfx");
    r.mesh = nullptr;
    if (!parser.GetBool("use", false) ||
        !effect::api().GetDriverCapabilities(effect::driver())->pixelShaderLevels)
        return;
    try {
        foundation::IniReader params;
        params.LoadFileAndSelect("resources/game/game_params.cfg", nullptr, effect::host().files);
        params.SelectSection("postfx");
        setupBlur(r, params);
        createShaderMesh(r);
        createTargets(r);
        auto& s = state();
        s.activeRenderer = &r;
        RegisterGameRenderModule(s.renderModules, &s.module.module);
        setupEnvironment(r, true);
    } catch (...) {
        release(r);
        throw;
    }
}
} // namespace postfx
} // namespace lrc::game
