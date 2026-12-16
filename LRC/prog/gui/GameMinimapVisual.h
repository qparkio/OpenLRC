#pragma once
#include "recovery/foundation_ini.h"
#include "game/ScoreNativeStorage.h"
#include "game/ScoreGameplayNative.h"
#include "gui/GuiVisualLua.h"
#include "gui/GuiPictureResource.h"
#include "gui/GuiRendererParameters.h"
#include "integration/GameGuiDrawPrimitives.h"

namespace lrc::game {
class GameFoundationBridge;
struct NativeMinimapPicture { //006fd450/006fa8fc, actual0x34 slot
    std::int32_t pictureId, textureId;
    gui::GuiPicturePoint uv[4];
    std::uint32_t color;
    gui::GuiPicturePoint size;
};
struct NativeMinimapRecord { //0053a594, allocation0x234
    gui::WidgetLayoutNode layout; //+00..e3, explicit copied POD view
    ScoreNativeTable<gui::GuiTextVertex> vertices; //+e4
    ScoreNativeTable<std::int32_t> indices; //+f4
    float minimumScale, maximumScale, minimumSpeed, maximumSpeed; //+104..110
    NativeMinimapPicture pictures[5]; //+114,+148,+17c,+1b0,+1e4
    float factorRadius; //+218
    std::uint8_t luaOwned, previewMode, padding21e[2];
    float previewParameters[5]; //+220..230
};
struct NativeMinimapMetrics { float words[15]; }; //0053aafc output0x3c
struct NativeMinimapState {
    float& mapWidth; //00932780
    float& mapHeight; //00932784
    float& mapOriginX; //00932788
    float& mapOriginZ; //0093278c
    NativeScoreString& mapName; //00932790
    float& defaultMinimumScale; //009327a0
    float& defaultMaximumScale; //009327a4
    NativeMinimapRecord*& current; //009327c8; same cell for draw/projection
};
struct NativeMinimapTrafficRecord {
    NativeScoreTransform transform; //+00, native matrix0x30
    std::uint32_t color; //+30, packed ARGB from the native traffic wrapper+10
};
static_assert(sizeof(NativeMinimapTrafficRecord) == 0x34);
//00405d48 writes native matrices together with their HUD marker selectors.
class GameMinimapTraffic {
public:
    virtual ~GameMinimapTraffic() = default;
    virtual void WriteVehicleTransforms(ScoreNativeTable<NativeMinimapTrafficRecord>&) = 0;
};
class GameMinimapServices {
public:
    GameMinimapServices(NativeMinimapState, GameFoundationBridge&,
        gui::GuiVisualLuaContext&, gui::GuiPictureResources&,
        const gui::GuiTextureSelectionBindings&,
        GameMinimapTraffic&, std::uint32_t& mathCpu);
    ~GameMinimapServices();
    void Activate();
    void Deactivate() noexcept;
    static GameMinimapServices& Required();
    //The renderer-bound GUI primitives owner, resolved when drawing (scene loading and
    //settings never touch it).
    GameGuiDrawPrimitivesServices& Primitives() const;
    NativeMinimapState state;
    GameFoundationBridge& foundation;
    gui::GuiVisualLuaContext& visuals;
    gui::GuiPictureResources& pictures;
    const gui::GuiTextureSelectionBindings& textures;
    GameMinimapTraffic& traffic;
    std::uint32_t& mathCpu; //009b7508, same Engine math dispatch classification
};
class GameMinimapVisual final : public gui::GuiVisual {
public:
    explicit GameMinimapVisual(GameMinimapServices&); //0053a594
    ~GameMinimapVisual() noexcept(false) override; //0053a2fc
    const char* ClassName() const override;
    void draw(void*) override; //0053a8a0
    void Configure(); //0053d1b0
    std::int32_t SetScaleParameters(lua_State*); //0053cc94
    std::int32_t SetTextureParameters(lua_State*); //0053cd08
    std::int32_t SetFactorRadius(lua_State*); //0053cdac
    std::int32_t SetPreviewModeParameters(lua_State*); //0053cdcc
    NativeMinimapRecord& NativeView() noexcept { return native_; }
    static void* operator new(std::size_t, void* nativeReservation);
    static void operator delete(void*);
    static void operator delete(void*, void* nativeReservation);
private:
    GameMinimapServices& services_;
    NativeMinimapRecord native_;
};
float __fastcall GameMinimapPositionScale(NativeScoreVector* optionalOutput); //0053cb90,liveST0
void __fastcall LoadGameMinimapSettings(foundation::IniReader&); //0053ce3c
void RegisterMinimapVisualLua(lua_State*); //00520fc4
void RegisterMinimapVisualLua(lua_State*, gui::GuiVisualLuaContext&);
}
static_assert(sizeof(lrc::game::NativeMinimapPicture) == 0x34);
static_assert(sizeof(lrc::game::NativeMinimapRecord) == 0x234);
static_assert(offsetof(lrc::game::NativeMinimapRecord, vertices) == 0xe4);
static_assert(offsetof(lrc::game::NativeMinimapRecord, indices) == 0xf4);
static_assert(offsetof(lrc::game::NativeMinimapRecord, pictures) == 0x114);
static_assert(offsetof(lrc::game::NativeMinimapRecord, factorRadius) == 0x218);
static_assert(offsetof(lrc::game::NativeMinimapRecord, luaOwned) == 0x21c);
static_assert(offsetof(lrc::game::NativeMinimapRecord, previewParameters) == 0x220);
