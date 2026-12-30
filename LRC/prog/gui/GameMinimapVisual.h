#pragma once
#include "recovery/foundation_ini.h"
#include "game/ScoreGameplayNative.h"
#include "gui/GuiVisualLua.h"
#include "gui/GuiPictureResource.h"
#include "gui/GuiRendererParameters.h"
#include <array>
#include <string>
#include <vector>

namespace lrc::game {
struct MinimapScale {
    float minimumScale = 250, maximumScale = 400;
    float minimumSpeed = 30, maximumSpeed = 130;

    double radius(float speed) const;
};
struct MinimapSettings {
    float mapWidth = 0, mapHeight = 0, mapOriginX = 0, mapOriginZ = 0;
    std::string mapName;
    MinimapScale defaults;
    const MinimapScale* current = nullptr;
};
struct NativeMinimapTrafficRecord {
    NativeScoreTransform transform;
    std::uint32_t color;
};
class GameMinimapTraffic {
public:
    virtual ~GameMinimapTraffic() = default;
    virtual void WriteVehicleTransforms(std::vector<NativeMinimapTrafficRecord>&) = 0;
};
class GameMinimapServices {
public:
    GameMinimapServices(gui::GuiVisualLuaContext&, gui::GuiPictureResources&,
        const gui::GuiTextureSelectionBindings&, GameMinimapTraffic&, std::uint32_t& mathCpu);
    ~GameMinimapServices();
    void Activate();
    void Deactivate() noexcept;
    static GameMinimapServices& Required();
    MinimapSettings state;
    gui::GuiVisualLuaContext& visuals;
    gui::GuiPictureResources& pictures;
    const gui::GuiTextureSelectionBindings& textures;
    GameMinimapTraffic& traffic;
    std::uint32_t& mathCpu;
};

struct MinimapPicture {
    gui::GuiPictureResource resource;
    gui::GuiPicturePoint size{};
    void replace(gui::GuiPictureResources&, const char* name);
    gui::GuiPicturePoint dimensions(gui::GuiPictureResources&);
};
struct MinimapView {
    enum Icon { Map, Player, Opponent, Checkpoint, Arrow, Count };
    std::array<MinimapPicture, Count> icons;
    MinimapScale scale;
    float factorRadius = 1;
    bool preview = false;
    float scaleX = 1, scaleY = 1, offsetX = 0, offsetY = 0, angle = 0;
    std::vector<NativeMinimapTrafficRecord> traffic;
};

class GameMinimapVisual final : public gui::GuiVisual {
public:
    explicit GameMinimapVisual(GameMinimapServices&);
    ~GameMinimapVisual() noexcept(false) override;
    const char* ClassName() const override;
    void draw(void*) override;
    void Configure();
    std::int32_t SetScaleParameters(lua_State*);
    std::int32_t SetTextureParameters(lua_State*);
    std::int32_t SetFactorRadius(lua_State*);
    std::int32_t SetPreviewModeParameters(lua_State*);
private:
    GameMinimapServices& services_;
    MinimapView view_;
};
float GameMinimapPositionScale(NativeScoreVector* optionalOutput);
void LoadGameMinimapSettings(foundation::IniReader&);
void RegisterMinimapVisualLua(lua_State*);
void RegisterMinimapVisualLua(lua_State*, gui::GuiVisualLuaContext&);
}
