#pragma once
#include <vector>
#include "gui/GuiVisualLua.h"
#include "gui/GuiPictureResource.h"
#include "gui/GuiQuadPrimitives.h"
#include "gui/GuiRendererParameters.h"

namespace lrc::game {
class GameLifeBarServices {
public:
    GameLifeBarServices(gui::GuiVisualLuaContext&,
        gui::GuiPictureResources&, gui::GuiQuadPrimitiveState,
        const gui::GuiTextDrawingBindings&, const gui::GuiTextureSelectionBindings&);
    ~GameLifeBarServices();
    void Activate();
    void Deactivate() noexcept;
    static GameLifeBarServices& Required();
    gui::GuiVisualLuaContext& visuals;
    gui::GuiPictureResources& pictures;
    gui::GuiQuadPrimitiveState quads;
    const gui::GuiTextDrawingBindings& drawing;
    const gui::GuiTextureSelectionBindings& textures;
};
class GameLifeBarVisual final : public gui::GuiVisual {
public:
    explicit GameLifeBarVisual(GameLifeBarServices&); //005191b8
    ~GameLifeBarVisual() noexcept(false) override; //00518ea4
    const char* ClassName() const override;
    void draw(void*) override; //00519288
    std::int32_t SetParameters(lua_State*); //005196d4, after removing self
private:
    GameLifeBarServices& services_;
    gui::GuiPictureResource picture_;
    gui::GuiPicturePoint center_{}, radius_{};
    float firstAngle_ = 0, angleRange_ = 0;
    std::vector<gui::GuiTextVertex> vertices_;
    std::vector<std::int32_t> indices_;
};
void RegisterLifeBarVisualLua(lua_State*); //LifeBar portion of0052017c
}
