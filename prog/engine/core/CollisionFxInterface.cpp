#include "CollisionFxInterface.h"

namespace lrc::physics {
const std::array<CollisionFxChannel, 3> CollisionFxInterface::Channels{{
    {0, 2, 0, 0}, {0, 4, 2, 0}, {0, 1, 3, 0}
}};

void CollisionFxInterface::Initialize() {
    // Allocation failure still proceeds to all shader lookups in the original.
    buffer_ = host_.CreateBuffer(Channels.data(), 3, 4000, 2000);
    textureVariable_ = host_.FindShaderVariable("tex");
    const char* names[]{"ablend_particles", "additive_trails", "addsmooth_particles"};
    for (int i = 0; i < 3; ++i)
        host_.PrepareShader(i, names[i], Channels.data(), 3, "FxInterface");
}

void CollisionFxInterface::Shutdown() {
    if (buffer_) {
        host_.DestroyBuffer(buffer_);
        buffer_ = 0;
    }
    for (int i = 0; i < 3; ++i) host_.ReleaseShader(i);
}
} // namespace lrc::physics
