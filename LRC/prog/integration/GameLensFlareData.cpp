#include "GameLensFlareData.h"
#include "GameSceneFlareServices.h"
#include "recovery/foundation_datablock.h"
#include <cmath>
#include <cstring>

namespace lrc::game::lens {
namespace {
using foundation::DataBlock;
using foundation::StreamError;
using foundation::ByteInput;

template<typename T> T read(ByteInput& input) {
    T value;
    input.Read(&value, sizeof(value));
    return value;
}
int boundedCount(int n, int available) {
    if (n < 0 || n > available) throw StreamError("Invalid lens flare count");
    return n;
}
float finite(float value) {
    if (!std::isfinite(value)) throw StreamError("Non-finite lens flare field");
    return value;
}
float number(ByteInput& input) { return finite(read<float>(input)); }

Image image(ByteInput& input, const NativeSceneFlareTextureMap& textures) {
    Image result;
    result.offset = number(input);
    result.scale = number(input);
    result.color = read<std::uint32_t>(input);
    const int index = read<int>(input);
    if (!textures.entries || index < 0 || index >= textures.count || textures.entries[index] < 0)
        throw StreamError("Invalid lens flare texture index");
    result.textureId = textures.entries[index];
    return result;
}
Image image(const DataBlock& block) {
    Image result;
    result.offset = finite(block.GetReal("pos")) / 100;
    result.scale = finite(block.GetReal("rad")) / 100;
    const auto c = block.GetColor("color", {255,255,255,255});
    std::memcpy(&result.color, &c, sizeof(c));
    const auto* texture = block.GetStr("tex");
    if (!texture || !*texture) throw StreamError("Lens flare texture name is missing");
    result.textureName = texture;
    return result;
}
void finish(Definition& light, int& pointBudget) {
    if (light.rings < 0 || light.segments < 0 ||
        light.rings > 65536 || light.segments > 65536 ||
        std::int64_t(light.rings) * light.segments > pointBudget)
        throw StreamError("Invalid lens flare visibility sampling grid");
    pointBudget -= light.rings * light.segments;
    if (light.gain < 0 || light.visibility < 0 || light.source.scale < 0)
        throw StreamError("Invalid lens flare intensity or size");
    light.source.offset = 0;
    if (light.source.scale == 0) light.source.scale = 1;
    if (light.sun) {
        auto& d = light.direction;
        const double length = std::sqrt(double(d.x)*d.x + double(d.y)*d.y + double(d.z)*d.z);
        if (!std::isfinite(length) || length <= 0 || light.distance <= 0)
            throw StreamError("Invalid SunLight direction or distance");
        d = {float(d.x/length), float(d.y/length), float(d.z/length)};
    } else {
        finite(light.position.x);
        finite(light.position.y);
        finite(light.position.z);
        if (light.range <= 0 || light.radius < 0 || light.nearRadius < 0 ||
            light.farRadius < light.nearRadius)
            throw StreamError("Invalid NormalLight range or radius");
    }
}
}

// The lens list follows both ordinary scene flare tables in FLAR. The flag
// after each version is one byte, with no alignment before the next float.
Definitions ReadDefinitions(ByteInput& input, const NativeSceneFlareTextureMap& textures) {
    Definitions definitions;
    const int count = boundedCount(read<int>(input), 16384);
    int imageBudget = 16384 - count; // four vertices per image, 16-bit indices
    int pointBudget = 1 << 20;
    definitions.reserve(count);
    for (int i = 0; i < count; ++i) {
        auto& light = definitions.emplace_back();
        (void)read<std::uint32_t>(input); // per-light version
        light.sun = read<std::uint8_t>(input) != 0;
        if (light.sun) {
            light.distance = number(input);
            light.angle = number(input);
            light.direction = read<NativeScoreVector>(input);
        } else {
            light.range = number(input);
            light.brightRange = number(input);
            light.dimRange = number(input);
            light.nearRadius = number(input);
            light.farRadius = number(input);
            light.brightness = number(input);
            light.radius = number(input);
            light.position = read<NativeScoreVector>(input);
        }
        light.source = image(input, textures);
        light.visibility = number(input);
        light.gain = number(input);
        light.rings = read<int>(input);
        light.segments = read<int>(input);
        finish(light, pointBudget);
        const int extras = boundedCount(read<int>(input), imageBudget);
        imageBudget -= extras;
        light.reflections.reserve(extras);
        for (int j = 0; j < extras; ++j) light.reflections.push_back(image(input, textures));
    }
    return definitions;
}

// Standalone files use percentages for sprite offsets/radii and degrees for
// the apparent angle. Packed FLAR entries already use normalized values.
Definitions ReadDefinitions(const DataBlock& file) {
    Definitions definitions;
    int imageBudget = 16384, pointBudget = 1 << 20;
    for (int i = 0; i < file.BlockCount(); ++i) {
        const auto& group = *file.GetBlock(i);
        if (_stricmp(group.BlockName(), "LensFlares")) continue;
        auto& light = definitions.emplace_back();
        const auto* block = group.GetBlockByName("SunLight");
        light.sun = block != nullptr;
        if (block) {
            const auto dir = block->GetPoint3("dir", {1,1,1});
            light.direction = {dir.x,dir.y,dir.z};
            light.distance = finite(block->GetReal("dist", 10));
            const float angle = finite(block->GetReal("visible_angle", 1));
            if (angle > 0) light.angle = angle * 0.017453293f;
        } else {
            block = group.GetBlockByName("NormalLight");
            if (!block) throw StreamError("LensFlares requires SunLight or NormalLight");
            const auto p = block->GetPoint3("pos");
            light.position = {p.x,p.y,p.z};
            light.range = finite(block->GetReal("visible_range", 100));
            light.brightRange = finite(block->GetReal("max_bright_range", 10));
            light.dimRange = finite(block->GetReal("min_bright_range", 100));
            light.nearRadius = finite(block->GetReal("near_rad", 0.1f));
            light.farRadius = finite(block->GetReal("far_rad", 10));
            light.radius = finite(block->GetReal("light_radius", 0.5f));
        }
        light.source = image(*block);
        light.rings = block->GetInt("numLayers", 3);
        light.segments = block->GetInt("numPoints", 10);
        light.gain = finite(block->GetReal("lightPower", 1));
        finish(light, pointBudget);
        imageBudget -= boundedCount(1, imageBudget);
        for (int j = 0; j < group.BlockCount(); ++j) {
            const auto& child = *group.GetBlock(j);
            if (_stricmp(child.BlockName(), "RefFlare")) continue;
            imageBudget -= boundedCount(1, imageBudget);
            light.reflections.push_back(image(child));
        }
    }
    return definitions;
}
}
