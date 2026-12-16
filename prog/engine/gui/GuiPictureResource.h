#pragma once
#include <array>
#include <cstdint>
#include <string>

namespace lrc::gui {
struct GuiPicturePoint { float x, y; };
struct GuiPictureResource {
    std::int32_t id = -1, texture = -1;
    std::array<GuiPicturePoint, 4> uv{{{0,0},{0,1},{1,1},{1,0}}};
};
// A genuine picture catalog/texture provider must acquire one catalog reference,
// resolve UVs and texture dimensions, and release that reference. No defaults.
class GuiPictureResources {
public:
    virtual ~GuiPictureResources() = default;
    virtual GuiPictureResource acquire(const char* name) = 0;
    virtual void release(std::int32_t id) noexcept = 0;
    virtual bool dimensions(std::int32_t id, GuiPicturePoint& texturePixels,
                            GuiPicturePoint& uvExtent) = 0;
};
class GuiPictureScale {
public:
    virtual ~GuiPictureScale() = default;
    virtual GuiPicturePoint apply(GuiPicturePoint pixels) = 0;
};
struct GuiPictureQuad {
    std::array<GuiPicturePoint,4> position, uv;
    std::int32_t texture;
    std::uint32_t color;
};
class GuiPictureDrawing {
public:
    virtual ~GuiPictureDrawing() = default;
    virtual void submit(const GuiPictureQuad&) = 0;
};
// Semantic resource slot; neither a native object overlay nor a DObject.
// The services and optional scale callback outlive this slot.
class GuiPictureResourceSlot {
public:
    explicit GuiPictureResourceSlot(GuiPictureResources& resources) : resources_(resources) {}
    ~GuiPictureResourceSlot();
    GuiPictureResourceSlot(const GuiPictureResourceSlot&) = delete;
    GuiPictureResourceSlot& operator=(const GuiPictureResourceSlot&) = delete;
    void setPicture(const char*);
    const char* picture() const noexcept { return name_.c_str(); }
    bool size(GuiPicturePoint&);
    void setScale(GuiPictureScale* value) noexcept { scale_ = value; }
    const GuiPictureResource& resource() const noexcept { return resource_; }
private:
    GuiPictureResources& resources_;
    GuiPictureResource resource_;
    std::string name_;
    GuiPictureScale* scale_ = nullptr;
};
}
