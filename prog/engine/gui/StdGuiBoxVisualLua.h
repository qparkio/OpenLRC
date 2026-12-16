#pragma once
#include "GuiVisualLua.h"
namespace lrc::gui {
class StdGuiBoxVisual final : public GuiVisual {
public:
    explicit StdGuiBoxVisual(GuiVisualLuaContext&); // 005E60B0
    ~StdGuiBoxVisual() noexcept(false) override;
    const char* ClassName() const override;
    dagor::script::PropertyAccess& properties() override;
    void draw(void*) override; // 005E5F1C: box then base children
    std::uint32_t backColor = 0xff969696;
    std::uint32_t borderColor = 0xff101010;
    float borderThickness = 1.0f;
private:
    dagor::script::PropertyCache boxProperties_;
};
int registerStdGuiBoxVisualLuaBindings(lua_State*); // 008713A0
int registerStdGuiBoxVisualLuaBindings(lua_State*, GuiVisualLuaContext&);
StdGuiBoxVisual* readStdGuiBoxVisualLua(lua_State*, int);
}
