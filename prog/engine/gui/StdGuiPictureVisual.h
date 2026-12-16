#pragma once
#include "GuiVisualLua.h"
#include "GuiPictureResource.h"
namespace lrc::gui {
// Semantic C++17 family, with native property/cache timing and required hosts.
class StdGuiPictureVisual final : public GuiVisual {
public:
    StdGuiPictureVisual(GuiVisualLuaContext&,GuiPictureResources&,GuiPictureDrawing&);
    ~StdGuiPictureVisual() noexcept(false) override;
    const char* ClassName() const override;
    dagor::script::PropertyAccess& properties() override;
    void setPicture(const char*);
    const char* picture() const noexcept { return picture_.picture(); }
    bool getPicSize(GuiPicturePoint&);
    void setScaleFunc(GuiPictureScale*);
    void ownScaleFunc(std::unique_ptr<GuiPictureScale>);
    void setAutosize(bool);
    bool autosize() const noexcept { return autosize_; }
    void update(const WidgetGeometryMetrics*,const WidgetGeometryRectangle*) override;
    void draw(void*) override;
    void setColorMultiplier(float value) override { colorMultiplier = value; } // 005E42F0
    std::uint32_t color = 0xffffffffu;
    float scaleX = 1, scaleY = 1, rotation = 0;
    bool flipX = false, flipY = false;
    float cropLeft = 0, cropTop = 0, cropWidth = 0, cropHeight = 0;
    float colorMultiplier = 1;
    void dirtyCrop() noexcept { cropDirty_=true; positionDirty_=true; }
    WidgetGeometryExpression xPivot{},yPivot{};
private:
    void requireAlive() const;
    GuiPictureResourceSlot picture_;
    GuiPictureDrawing& drawing_;
    bool autosize_ = false;
    float pivotX_ = 0,pivotY_ = 0;
    bool positionDirty_ = true, cropDirty_ = false;
    std::array<GuiPicturePoint,4> positions_{}, croppedUv_{{{0,0},{0,1},{1,1},{1,0}}};
    void refreshCrop();
    std::unique_ptr<GuiPictureScale> ownedScale_;
    dagor::script::PropertyCache pictureProperties_;
};
}
