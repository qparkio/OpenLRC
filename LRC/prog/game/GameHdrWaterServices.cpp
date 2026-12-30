#include "GameHdrPass.h"
#include "integration/GameGuiRenderer.h"
#include "integration/GameGuiSimpleFontInput.h"
#include "recovery/foundation_string_format.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <string>

namespace lrc::game {
using namespace hdr_pass;
namespace {
GameHdrWaterServices* activeHdrWater;
void target(Owner& h, int slot, int width, int height, std::uint32_t flags, int line) {
    auto* texture = effect::api().CreateTextureImage(effect::driver(), nullptr, width, height, flags | 6, 1);
    h.textures[slot] = texture;
    effect::check(texture != nullptr, hdrFile, line);
    const auto& m = effect::textureMethods(texture);
    m.SetAddress(texture, 3);
    if (slot != BloomRgb) m.SetFilter(texture, 1);
}
void createTargets(Owner& h) {
    const auto format = [&] { return EngineHdrTextureFlags00657188(&h); };
    const auto targetFlags = [&] { return format() | GameHdrTextureFlags(&h); };
    target(h, Scene, h.width, h.height, targetFlags() | 0x1000, 0xd8);
    target(h, Opaque, h.width, h.height, targetFlags(), 0xdd);
    if (h.bloomScale == 16) target(h, Quarter, h.width / 4, h.height / 4, targetFlags(), 0xe5);
    const auto w = h.width / h.bloomScale, y = h.height / h.bloomScale;
    target(h, Bloom1, w, y, targetFlags(), 0xeb);
    target(h, Bloom2, w, y, targetFlags(), 0xf0);
    target(h, BloomRgb, w, y, GameHdrTextureFlags(&h) | 0x30, 0xf5);
    target(h, Color256, 256, 256, format(), 0xf9);
    target(h, Average256, 256, 256, format(), 0xfe);
    target(h, Average64, 64, 64, format(), 0x103);
    target(h, Average16, 16, 16, format(), 0x108);
    target(h, Average4, 4, 4, format(), 0x10d);
    for (int channel = 0; channel < 4; ++channel)
        for (int frame = 0; frame < 4; ++frame)
            target(h, sample(frame, channel), 1, 1, format(), 0x114 + 5 * frame);
    const auto bind = [&](int slot, const char* name) {
        h.textureIds[slot] = effect::registerTarget(name, h.textures[slot]);
    };
    bind(Scene, "postfx@hdrTarget");
    bind(Opaque, "postfx@targetOpaquePart");
    if (h.bloomScale == 16) bind(Quarter, "postfx@hdrBloomDownsample4x");
    bind(Bloom1, "postfx@hdrBloomTemp1");
    bind(Bloom2, "postfx@hdrBloomTemp2");
    bind(BloomRgb, "postfx@hdrBloomTempRgb8");
    bind(Color256, "postfx@hdrColorDownsample256");
    bind(Average256, "postfx@hdrDownsample256");
    bind(Average64, "postfx@hdrDownsample64");
    bind(Average16, "postfx@hdrDownsample16");
    bind(Average4, "postfx@hdrDownsample4");
    for (int channel = 0; channel < 4; ++channel)
        for (int frame = 0; frame < 4; ++frame) {
            auto name =
                "postfx@hdrDownsample1[" + std::to_string(frame) + "][" + std::to_string(channel) + "]";
            bind(sample(frame, channel), name.c_str());
        }
}
void createMaterials(Owner& h) {
    h.sourceName = effect::shaderName("tex");
    h.sourceSizeName = effect::shaderName("texsz_consts");
    h.opaqueName = effect::shaderName("target_opaque_part");
    h.multiplierName = effect::shaderName("hdrMultiplier");
    h.inverseLuminanceName = effect::shaderName("MaxLumSqRcp");
    for (int i = 0; i < 16; ++i)
        h.filterNames[i] = effect::shaderName(("filterOffsetWeight" + std::to_string(i)).c_str());
    h.thresholdName = effect::shaderName("bloomThreshold");
    h.bloomName = effect::shaderName("bloomTexture");
    h.tonemappingName = effect::shaderName("tonemappingOffset");
    h.bloomSourceName = effect::shaderName("bloomSourceMax");
    constexpr struct {
        const char* shader;
        const char* label;
    } passes[] = {{"color_post_fx_loglum", "postfx log(lum) screen mesh"},
                  {"color_post_fx_average", "postfx average screen mesh"},
                  {"bright_pass_filter", "postfx bright_pass_filter screen mesh"},
                  {"bloom_blur", "postfx bloom_blur screen mesh"},
                  {"bloom_tone_mapping", "postfx bloom_tone_mapping screen mesh"},
                  {"hdr_composing", "postfx composing screen mesh"}};
    effect::ScreenQuad quad;
    for (int i = 0; i < 6; ++i) {
        h.materials[i] = effect::createMaterial(passes[i].shader);
        h.meshes[i] = quad.build(h.materials[i], passes[i].label);
    }
    effect::setTexture(h.opaqueName, h.textureIds[Opaque]);
}
void releaseResources(Owner& h) {
    auto release = [&](int slot) { effect::releaseTarget(h.textures[slot], h.textureIds[slot]); };
    for (auto slot : {Scene, Opaque, Quarter, Bloom1, Bloom2, BloomRgb, Color256, Average256, Average64,
                      Average16, Average4})
        release(slot);
    for (int channel = 0; channel < 4; ++channel)
        for (int frame = 0; frame < 4; ++frame)
            release(sample(frame, channel));
    for (auto& material : h.materials) {
        if (material) ReleaseGameShaderMaterial(material);
        material = nullptr;
    }
    for (auto& mesh : h.meshes) {
        effect::destroyMesh(mesh);
        mesh = nullptr;
    }
    h.resourcesCreated = 0;
}
} // namespace
GameHdrWaterServices::~GameHdrWaterServices() {
    Deactivate();
}
void GameHdrWaterServices::Activate() {
    if (activeHdrWater && activeHdrWater != this)
        throw std::logic_error("A different native HDR/water owner is active");
    activeHdrWater = this;
}
void GameHdrWaterServices::Deactivate() noexcept {
    if (activeHdrWater == this) {
        activeHdrWater = nullptr;
    }
}
GameHdrWaterServices& GameHdrWaterServices::Required() {
    if (!activeHdrWater) throw std::logic_error("Canonical HDR/water service owners are required");
    return *activeHdrWater;
}

NativeGameHdrTextureOwner* __fastcall ConstructGameHdr(Owner* h, void*, NativeScoreProfileBlock* profile,
                                                       const std::uint8_t* forceEnabled) {
    *h = {};
    std::fill_n(h->textureIds, 27, -1);
    const auto& settings = ProfileObject(*profile);
    h->floatingPoint = forceEnabled ? *forceEnabled : settings.GetBool("enabled", 0);
    if (dagor_native::shaders::CurrentPixelShaderProfile(GameShaderMaterialServices::Required().stateBlocks) <
        4)
        h->floatingPoint = 0;
    h->bloom = (settings.GetBool("bloom", 1) & h->floatingPoint) != 0;
    h->brightPassThreshold = settings.GetReal("brightPassThreshold", 0.7f);
    h->bloomMultiplier = settings.GetReal("bloomMultiplier", 2);
    h->adaptationTimes[0] = settings.GetReal("adaptationTimeHighToNorm", 2);
    h->adaptationTimes[1] = settings.GetReal("adaptationTimeNormToHigh", 2);
    h->adaptationTimes[2] = settings.GetReal("adaptationTimeLowToNorm", 2);
    h->adaptationTimes[3] = settings.GetReal("adaptationTimeNormToLow", 2);
    h->luminosityCenter = settings.GetReal("luminosityCenter", 0.25f);
    h->adaptationMax = settings.GetReal("adaptationMax", 3);
    h->adaptationMin = settings.GetReal("adaptationMin", 0.1f);
    h->adaptationMultiplier = settings.GetReal("adaptationMultiplier", 0.5f);
    h->scaledLuminosityMax = settings.GetReal("scaledLuminosityMax", 0.8f);
    h->bloomScale = settings.GetInt("bloomScale", 16);
    if (h->bloomScale != 4 && h->bloomScale != 8 && h->bloomScale != 16) {
        auto& d = services().process.Bridge().Diagnostics();
        d.SetContext(hdrFile, 0x87);
        d.FatalImmediate("bloomScale should be 4,8 or 16");
        throw std::invalid_argument("Invalid bloomScale");
    }
    h->tonemappingOffset = settings.GetReal("tonemappingOffset", 1);
    h->bloomSourceMax = settings.GetReal("bloomSourceMax", 1);
    h->debug = settings.GetBool("debug", 0);
    h->useAdaptation = settings.GetBool("useAdaptation", 1);
    for (auto& value : services().state.adaptationValues)
        value = settings.GetReal("adaptationValue", 1);
    services().state.maxEmission = settings.GetReal("maxEmission", 1.0e10f);
    h->averageLuminosity = 0.5f;
    using Encoding = dagor_native::textures::HdrEncoding;
    textures::SetDtxHdrSettings(
        services().textureSettings, h->floatingPoint ? Encoding::SquareRoot : Encoding::ToneMappedDxt,
        settings.GetReal("textureTonemapAdaptation", 1), h->scaledLuminosityMax, h->tonemappingOffset);
    effect::setInteger(effect::shaderName("hdr"), h->floatingPoint != 0);
    effect::setInteger(effect::shaderName("hdr_bloom"), h->bloom != 0);
    h->shader = effect::shaderName("hdr_pass");
    effect::setInteger(h->shader, 0);
    EngineEndRenderCall0064d7ec();
    return h;
}
void __fastcall DestroyGameHdr(Owner* h) {
    EngineEndRenderCall0064d7ec();
    if (!h->resourcesCreated) return;
    effect::setInteger(h->shader, 0);
    effect::setInteger(effect::shaderName("hdr"), 0);
    effect::setInteger(effect::shaderName("hdr_bloom"), 0);
    releaseResources(*h);
}
std::uint32_t __fastcall GameHdrTextureFlags(Owner*) {
    return effect::api().GetDriverCapabilities(effect::driver())->flags2 & 0x40 ? 0x2000 : 0;
}
void __fastcall CreateGameHdrResources(Owner* h) {
    if (h->resourcesCreated) return;
    h->resourcesCreated = 1;
    try {
        createTargets(*h);
        createMaterials(*h);
    } catch (...) {
        releaseResources(*h);
        throw;
    }
}
void __fastcall ResizeGameHdr(Owner* h, void*, int w, int height) {
    h->width = w;
    h->height = height;
    if (h->floatingPoint) CreateGameHdrResources(h);
}
void __fastcall BeginGameHdrTextures(Owner* h) {
    if (!h->floatingPoint) return;
    CreateGameHdrResources(h);
    effect::api().CopyTextureSurface(effect::driver(), h->textures[Scene], h->textures[Opaque]);
    effect::setTexture(h->opaqueName, h->textureIds[Opaque]);
}

void __fastcall DrawGameHdr(Owner* h, void*, NativeGameRenderModules* modules, Texture* output) {
    if (!h->floatingPoint) return;
    CreateGameHdrResources(h);
    auto* driver = effect::driver();
    const auto& m = effect::api();
    std::uint32_t x = 0, y = 0, width = 0, height = 0;
    float zMin = 0, zMax = 1;
    m.GetViewport(driver, &x, &y, &width, &height, &zMin, &zMax);
    const auto draw = [&](int pass, std::uint8_t& active) {
        effect::setInteger(h->shader, pass);
        active = 1;
        try {
            BeforeDrawGameRenderModules(*modules);
            if (pass == 1) BeginGameHdrTextures(h);
            DrawGameRenderModulePass(*modules);
        } catch (...) {
            active = 0;
            effect::setInteger(h->shader, 0);
            throw;
        }
        effect::setInteger(h->shader, 0);
        active = 0;
    };
    effect::setTarget(h->textures[Scene], true, hdrFile, 0x25d);
    std::uint32_t w = 0, t = 0;
    m.GetRenderTargetSize(driver, &w, &t);
    m.SetViewport(driver, 0, 0, w, t, zMin, zMax);
    try {
        draw(1, h->fieldc5);
        ComposeGameHdr(h, nullptr, output, x, y, width, height, zMin, zMax);
    } catch (...) {
        if (output)
            m.SetPrimaryTextureRenderTarget(driver, output, 0, 1);
        else
            m.RestoreBackbuffer(driver);
        m.SetViewport(driver, x, y, width, height, zMin, zMax);
        throw;
    }
    destination(output, true, 0x278, 0x27a);
    m.SetViewport(driver, x, y, width, height, zMin, zMax);
    draw(2, h->fieldc6);
}

void __fastcall DrawGameHdrDiagnostics(Owner* h) {
    if (!h->debug || !h->floatingPoint) return;
    auto& host = services().process.Bridge();
    auto& state = services().state;
    foundation::StringBuffer text(host.StringBackend());
    foundation::StringPrintf(text, host.FormatWorkspace(), 128,
                             "averageLuminosity=%.2f,currentAdaptation=%.2f", h->averageLuminosity,
                             state.adaptationValues[h->currentAdaptation]);
    const auto length = std::min(text.Length(), 1023);
    std::memcpy(state.diagnosticText, text.CStr(), length);
    state.diagnosticText[length] = 0;
    BeginGameGuiDrawing(0, 0);
    const auto label = [&](gui::GuiTextPoint position, std::uint32_t color) {
        SetGameGuiTextCursor(&position);
        SetGameGuiDrawColor(&color);
        DrawGameGuiText(state.diagnosticText, -1);
    };
    label({11, 21}, 0xff000000u);
    label({10, 20}, 0xffffffffu);
    EndGameGuiDrawing();
}
} // namespace lrc::game
