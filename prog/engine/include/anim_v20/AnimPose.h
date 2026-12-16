#pragma once
#include "AnimNodeTree.h"
#include <array>
#include <cstdint>
#include <vector>

namespace dagor::animation {
class GraphControllerRegistry;
class AnimationState;
using AnimationVector=std::array<float,3>;
using AnimationQuaternion=std::array<float,4>;

struct AnimationVectorAccumulator {
    std::array<AnimationVector,7> values{};
    std::array<float,7> weights{};
    float totalWeight=0;
    std::int32_t count=0;
};
struct AnimationQuaternionAccumulator {
    std::array<AnimationQuaternion,7> values{};
    std::array<float,7> weights{};
    float totalWeight=0;
    std::int32_t count=0;
};
static_assert(sizeof(AnimationVectorAccumulator)==0x78);
static_assert(sizeof(AnimationQuaternionAccumulator)==0x94);

struct AnimationLeafChannelMap {
    std::vector<int> position,scale,rotation;
};

// Actual channel accumulation data for one graph context, separated from
// native pointers/allocator headers. values[0] also stores the reduced pose.
// Values and active bytes survive later frames unless preparation is rebuilt.
struct AnimationPoseBuffers {
    lrc::foundation::NameMap names;
    std::vector<AnimationLeafChannelMap> leaves;
    std::vector<AnimationVectorAccumulator> positions,scales;
    std::vector<AnimationQuaternionAccumulator> rotations;
    std::vector<std::uint8_t> active;
    bool initialized=false;
};

void PrepareAnimationPose(GraphControllerRegistry&,AnimationPoseBuffers&); // 005A9C94
bool ReadAnimationPoseTransform(const AnimationPoseBuffers&,int index,NodeTransform& output); // 005AD3F8
void ApplyAnimationPostBlend(GraphControllerRegistry&,AnimationState&,GeometryNodeTree&); // 005AD38C
}
