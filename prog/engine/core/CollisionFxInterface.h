#pragma once
#include <array>
#include <cstdint>

namespace lrc::physics {
struct CollisionFxChannel {
    std::uint16_t stream, type;
    std::uint32_t usage, index;
};
static_assert(sizeof(CollisionFxChannel) == 12);
using CollisionFxBuffer = std::uintptr_t;

// Explicit dependencies of the original FxInterface initialization. The
// dynamic buffer and shader implementations live in the rendering subsystem.
class CollisionFxRenderHost {
public:
    virtual ~CollisionFxRenderHost() = default;
    virtual CollisionFxBuffer CreateBuffer(const CollisionFxChannel* channels, int count,
                                           int vertexCapacity, int faceCapacity) = 0;
    virtual void DestroyBuffer(CollisionFxBuffer buffer) = 0;
    virtual int FindShaderVariable(const char* name) = 0;
    virtual void PrepareShader(int slot, const char* name, const CollisionFxChannel* channels,
                               int count, const char* owner) = 0;
    virtual void ReleaseShader(int slot) = 0;
};

class CollisionFxInterface {
public:
    explicit CollisionFxInterface(CollisionFxRenderHost& host) : host_(host) {}
    void Initialize(); // 006BB324
    void Shutdown();   // 006BB40C
    CollisionFxBuffer Buffer() const noexcept { return buffer_; }
    int TextureVariable() const noexcept { return textureVariable_; }
    static const std::array<CollisionFxChannel, 3> Channels;
private:
    CollisionFxRenderHost& host_;
    CollisionFxBuffer buffer_ = 0;
    int textureVariable_ = 0;
};
} // namespace lrc::physics
