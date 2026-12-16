#pragma once
#include "AnimPose.h"

namespace dagor::animation {
class GraphBlendNode;

// 005AA830: evaluate the root, sample every contributing leaf and reduce the
// position/scale/quaternion channels into the persistent pose buffers.
// PrepareAnimationPose must have run since the last leaf registration.
void BlendAnimationPose(GraphControllerRegistry&,AnimationState&,
                        GraphBlendNode& root,AnimationPoseBuffers&);
}
