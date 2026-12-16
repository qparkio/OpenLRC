#pragma once
#include <array>
#include <cstdint>

namespace dagor::animation {
class GraphControllerRegistry;
class GraphBlendNode;
class AnimationState;

struct AnimationOriginVelocity {
    std::array<float,3> linear{};
    std::array<float,3> angular{};
};

// Native 005ACCA0: AnimBlendContext thiscall(state,root,evaluateWeights).
// The caller has prepared the leaf/post weight buffers. A true final byte
// clears them and evaluates the supplied root; false consumes current weights
// and the leaf ticks/rates already produced by graph evaluation.
// The six returned floats correspond to context+28..3C. This typed return is
// not the original x86 context layout or an alternate leaf approximation.
AnimationOriginVelocity CalculateAnimationOriginVelocity(
    GraphControllerRegistry&,AnimationState&,GraphBlendNode* root,
    std::uint8_t evaluateWeights);
}
