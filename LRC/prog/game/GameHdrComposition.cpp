#include "GameHdrPass.h"
#include <algorithm>
#include <cstring>

namespace lrc::game {
using namespace hdr_pass;
namespace {
// Read the first FP16 channel of the 1x1 luminance buffer. The original
// renderer converted the bit patterns of zero, infinity and NaN as signed
// integers. Keep that behavior before the exposure limits are applied.
float readLuminance(std::uint16_t bits) {
    const auto exponent = (bits >> 10) & 31;
    const auto mantissa = bits & 1023;
    const auto sign = (bits & 0x8000u) << 16;
    if (exponent == 0 && mantissa != 0) {
        const float value = mantissa * (1.f / 16777216);
        return sign ? -value : value;
    }
    const auto expanded = exponent == 0 ? 0u : (exponent == 31 ? 255u : exponent + 112u);
    const auto word = sign | (expanded << 23) | (mantissa << 13);
    if (exponent == 0 || exponent == 31) return static_cast<float>(static_cast<std::int32_t>(word));
    float result;
    std::memcpy(&result, &word, sizeof(result));
    return result;
}

void measure(Owner& h, int slot, int channel) {
    if (!h.historyReady || !h.useAdaptation) return;
    auto* texture = h.textures[slot];
    const auto& access = *static_cast<const dx9::CompleteTexture2DMethods*>(texture->methods);
    void* data = nullptr;
    int pitch = 0;
    if (!access.Lock(texture, &data, &pitch, 0)) return;
    std::uint16_t value;
    std::memcpy(&value, data, sizeof(value));
    access.Unlock(texture);

    h.averageLuminosity = readLuminance(value);
    const double exposure = h.adaptationMultiplier / (double(h.averageLuminosity) + 0.0001f);
    services().state.measuredValues[channel] =
        float(std::max<double>(h.adaptationMin, std::min<double>(h.adaptationMax, exposure)));
    h.measured[channel] = 1;
}

void adapt(Owner& h, int channel) {
    if (!h.measured[channel]) return;
    float& current = services().state.adaptationValues[channel];
    const double target = services().state.measuredValues[channel];
    const bool belowCenter = target <= double(h.adaptationMultiplier) / h.luminosityCenter;
    const int rate = target > current ? (belowCenter ? 0 : 3) : (belowCenter ? 1 : 2);
    auto& clock = services().process.Clock();
    const float seconds = static_cast<std::int32_t>(clock.Milliseconds() - h.lastAdaptationMs) / 1000.f;
    h.lastAdaptationMs = clock.Milliseconds();
    const double blend = std::min(1.0, double(seconds) / h.adaptationTimes[rate]);
    current = float(target * blend + current * (1.0 - blend));
}

class Composition {
    Owner& h;
    void renderTo(int slot, int line) const { effect::setTarget(h.textures[slot], false, hdrFile, line); }
    void texture(Shader pass, int name, int slot) const {
        SetGameShaderMaterialTexture(h.materials[pass], nullptr, name, h.textureIds[slot]);
    }
    void scalar(Shader pass, int name, float value) const {
        SetGameShaderMaterialReal(h.materials[pass], nullptr, name, value);
    }
    void vector(Shader pass, int name, float x, float y, float z, float w) const {
        const auto value = effect::vector(x, y, z, w);
        SetGameShaderMaterialVector(h.materials[pass], nullptr, name, &value);
    }
    void source(Shader pass, int slot, int width, int height) const {
        texture(pass, h.sourceName, slot);
        vector(pass, h.sourceSizeName, 0.5f, -0.5f, float(0.5 + 0.5 / width), float(0.5 + 0.5 / height));
    }
    void grid(Shader pass, int width, int height) const {
        const float dx = 1.f / width, dy = 1.f / height;
        for (int y = 0; y < 4; ++y)
            for (int x = 0; x < 4; ++x)
                vector(pass, h.filterNames[y * 4 + x], x * dx, y * dy, 0, 0);
    }
    void draw(Shader pass) const { effect::drawMesh(h.meshes[pass]); }
    void average(int out, int in, int size, int line) const {
        renderTo(out, line);
        source(Average, in, size, size);
        grid(Average, size, size);
        draw(Average);
    }
    void blur(bool horizontal, int width, int height) const {
        renderTo(horizontal ? Bloom2 : Bloom1, horizontal ? 0x31f : 0x32b);
        source(Blur, horizontal ? Bloom1 : Bloom2, width, height);
        const float step = 1.f / (horizontal ? width : height);
        // Texture taps are ordered center, seven positive, seven negative.
        for (int j = 0; j < 15; ++j) {
            const int i = j < 8 ? j : 7 - j;
            const double radius = i * 0.125;
            const double gaussian = math::ExpFloat(effect::host().math, -(i * i) / 32.f);
            const float weight =
                float(gaussian * 0.099735573f * 1.15f * (1.0 - radius * radius * radius * radius));
            vector(Blur, h.filterNames[j], horizontal ? i * step : 0, horizontal ? 0 : i * step, weight, 0);
        }
        draw(Blur);
    }
    void tone(Shader pass, float exposure) const {
        scalar(pass, h.multiplierName, exposure);
        scalar(pass, h.inverseLuminanceName,
               float(1.0 / (double(h.scaledLuminosityMax) * h.scaledLuminosityMax)));
    }

  public:
    explicit Composition(Owner& owner) : h(owner) {}
    void luminance(int channel) const {
        renderTo(Average256, 0x297);
        source(LogLuminance, Color256, 256, 256);
        draw(LogLuminance);
        average(Average64, Average256, 256, 0x2a2);
        average(Average16, Average64, 64, 0x2ae);
        average(Average4, Average16, 16, 0x2ba);
        // Four frames of delay avoid stalling the GPU on a fresh render target.
        const int history = sample(h.historyIndex, channel);
        measure(h, history, channel);
        average(history, Average4, 4, 0x2ec);
        if (h.historyIndex == 3) h.historyReady = 1;
        h.historyIndex = (h.historyIndex + 1) & 3;
    }
    void bloom(float exposure) const {
        const bool quarter = h.bloomScale == 16;
        renderTo(quarter ? Quarter : Bloom1, quarter ? 0x2ff : 0x301);
        source(Bright, Scene, h.width, h.height);
        scalar(Bright, h.thresholdName, h.brightPassThreshold / exposure);
        scalar(Bright, h.multiplierName, exposure * h.bloomMultiplier);
        scalar(Bright, h.bloomSourceName, h.bloomSourceMax / exposure);
        grid(Bright, h.width, h.height);
        draw(Bright);
        // The extra reduction uses the horizontal stride in both axes.
        if (quarter) average(Bloom1, Quarter, h.width / 4, 0x312);
        const int width = h.width / h.bloomScale, height = h.height / h.bloomScale;
        blur(true, width, height);
        blur(false, width, height);
        renderTo(BloomRgb, 0x337);
        source(ToneMap, Bloom1, width, height);
        tone(ToneMap, exposure * h.bloomMultiplier);
        scalar(ToneMap, h.tonemappingName, h.tonemappingOffset);
        draw(ToneMap);
    }
    void combine(float exposure) const {
        source(Compose, Scene, h.width, h.height);
        tone(Compose, exposure);
        scalar(Compose, h.thresholdName, h.brightPassThreshold);
        texture(Compose, h.bloomName, BloomRgb);
        scalar(Compose, h.tonemappingName, h.tonemappingOffset);
        draw(Compose);
    }
};
} // namespace

void __fastcall ComposeGameHdr(Owner* owner, void*, Texture* output, int x, int y, int width, int height,
                               float zmin, float zmax) {
    auto& h = *owner;
    if (!h.floatingPoint) return;
    CreateGameHdrResources(owner);
    auto* driver = effect::driver();
    const auto& m = effect::api();
    m.SetWireframe(driver, 0);
    m.CopyTextureSurface(driver, h.textures[Scene], h.textures[Color256]);
    const int channel = h.currentAdaptation;
    Composition passes(h);
    passes.luminance(channel);
    const float exposure = services().state.adaptationValues[channel];
    if (h.bloom) passes.bloom(exposure);
    destination(output, false, 0x347, 0x349);
    m.SetViewport(driver, x, y, width, height, zmin, zmax);
    passes.combine(exposure);
    if (effect::host().state.restorePipeline) m.SetWireframe(driver, 1);
    adapt(h, channel);
}
} // namespace lrc::game
