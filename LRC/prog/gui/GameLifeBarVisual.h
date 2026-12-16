#pragma once
#include "game/ScoreNativeStorage.h"
#include "gui/GuiVisualLua.h"
#include "gui/GuiPictureResource.h"
#include "gui/GuiQuadPrimitives.h"
#include "gui/GuiRendererParameters.h"

namespace lrc::game {
class GameFoundationBridge;
// The arithmetic receives an explicit POD native view. Its layout prefix is
// copied from the existing Engine facade; no C++ object is treated as this ABI.
struct NativeLifeBarRecord {
    gui::WidgetLayoutNode layout; //+00..e3
    std::uint8_t luaOwned, untouchedE5[3]; //+e4
    ScoreNativeTable<gui::GuiTextVertex> vertices; //+e8
    ScoreNativeTable<std::int32_t> indices; //+f8
    std::int32_t pictureId, textureId; //+108,+10c
    gui::GuiPicturePoint textureCoordinates[4]; //+110
    std::uint32_t color; //+130
    std::uint32_t field134, field138;
    float centerU, centerV, firstAngle, angleRange; //+13c..148; ctor leaves untouched
    float radiusU, radiusV, field154; //+14c,+150,+154
};
class GameLifeBarServices {
public:
    GameLifeBarServices(GameFoundationBridge&, gui::GuiVisualLuaContext&,
        gui::GuiPictureResources&, gui::GuiQuadPrimitiveState,
        const gui::GuiTextDrawingBindings&, const gui::GuiTextureSelectionBindings&);
    ~GameLifeBarServices();
    void Activate();
    void Deactivate() noexcept;
    static GameLifeBarServices& Required();
    GameFoundationBridge& foundation;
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
    NativeLifeBarRecord& NativeView() noexcept { return native_; }
    static void* operator new(std::size_t, void* nativeReservation);
    static void operator delete(void*);
    static void operator delete(void*, void* nativeReservation);
private:
    GameLifeBarServices& services_;
    NativeLifeBarRecord native_; //untouched native words remain uninitialized
};
void RegisterLifeBarVisualLua(lua_State*); //LifeBar portion of0052017c
}
static_assert(sizeof(lrc::game::NativeLifeBarRecord) == 0x158);
static_assert(offsetof(lrc::game::NativeLifeBarRecord, vertices) == 0xe8);
static_assert(offsetof(lrc::game::NativeLifeBarRecord, indices) == 0xf8);
static_assert(offsetof(lrc::game::NativeLifeBarRecord, pictureId) == 0x108);
static_assert(offsetof(lrc::game::NativeLifeBarRecord, centerU) == 0x13c);
