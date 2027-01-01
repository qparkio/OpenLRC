#pragma once
#include "game/ScoreGameplayNative.h"
#include <cstdint>
#include <string>
#include <vector>

namespace lrc::foundation { class DataBlock; class ByteInput; }
namespace lrc::game {
struct NativeSceneFlareTextureMap;
namespace lens {
struct Image {
    float offset = 0, scale = 1;
    std::uint32_t color = 0xffffffffu;
    std::int32_t textureId = -1;
    std::string textureName;
};
struct Definition {
    bool sun = false;
    float distance = 10, angle = 0.017453293f;
    float range = 100, brightRange = 10, dimRange = 100;
    float nearRadius = 0.1f, farRadius = 10, radius = 0.5f;
    float brightness = 1, visibility = 1, gain = 1;
    int rings = 3, segments = 10;
    NativeScoreVector direction{}, position{};
    Image source;
    std::vector<Image> reflections;
};
using Definitions = std::vector<Definition>;

Definitions ReadDefinitions(foundation::ByteInput&, const NativeSceneFlareTextureMap&);
Definitions ReadDefinitions(const foundation::DataBlock&);
void ReplaceResources(Definitions, std::int32_t& count, void*& renderer);
void ReleaseResources(std::int32_t& count, void*& renderer);
void ReleaseQueries();
}
}
