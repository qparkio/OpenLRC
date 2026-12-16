#pragma once
#include "integration/GameOggVideo.h"
#include "gui/GuiNodeLua.h"
#include "gui/WidgetLayoutNode.h"
#include "core/GuiFontGlyphs.h"
#include "GameGuiTextureQuad.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeGuiVideoPlayer { //005e2044, default allocator0x1c8
    gui::WidgetEventFallbackRecord node;
    std::uint8_t luaOwned,untouched1ad[3];
    NativeGameVideo* player;
    NativeScoreString filename;
    std::uint32_t untouched1c4;
};
struct GameGuiVideoClassState {
    std::int32_t& classWord0; //00933b64
    std::int32_t& classWord1; //00933b68
    std::int32_t& classId; //00933b6c
    std::int32_t& instanceCount; //00933b70
    foundation::GlobalNameMap*& handlerClasses; //009a1e28, same GuiNode owner
};
class GameGuiVideoServices {
public:
    GameGuiVideoServices(GameGuiVideoClassState,GameFoundationBridge&,GameOggVideoServices&,
        gui::GuiNodeLuaContext&,gui::WidgetEventFallbackContext&,gui::WidgetLayoutContext&,
        gui::GuiRendererParameters,GameGuiTextureQuadServices&,foundation::LifecycleExitRegistration);
    GameGuiVideoServices(GameGuiVideoClassState,GameFoundationBridge&,GameOggVideoServices&,
        gui::GuiNodeLuaContext&,gui::WidgetEventFallbackContext&,gui::WidgetLayoutContext&,
        gui::GuiRendererParameters,foundation::LifecycleExitRegistration,
        void* drawContext,void (*drawFrame)(void*,dagor_native::dx9::Texture2DRecord*,
            const gui::WidgetGeometryRectangle&));
    ~GameGuiVideoServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiVideoServices& Required();
    void InitializeClass(); //005e2254, lazy shared handler name map + exit release
    void InstallLuaRoutes(lua_State*); //semantic family adapter, same native owners
    GameGuiVideoClassState state;
    GameFoundationBridge& foundation;
    GameOggVideoServices& videos;
    gui::GuiNodeLuaContext& nodes;
    gui::WidgetEventFallbackContext& fallback;
    gui::WidgetLayoutContext& drawing;
    gui::GuiRendererParameters renderer;
    GameGuiTextureQuadServices* textureQuads;
    void* hostDrawContext=nullptr;
    void (*hostDrawFrame)(void*,dagor_native::dx9::Texture2DRecord*,
        const gui::WidgetGeometryRectangle&)=nullptr;
    foundation::LifecycleExitRegistration atExit;
private:
    struct NameMapBinding;
    std::unique_ptr<NameMapBinding> ownedNames_;
};
class GameGuiVideoPlayer final:public gui::GuiNode {
public:
    const char* ClassName() const override { return "GuiVideoPlayer"; } //005e1d20
    NativeGuiVideoPlayer& NativeView() noexcept;
    void setLuaWrapperOwned(bool) override; //005e18f0 writes derived1ac
    std::int32_t acquireHandlerClass() override; //005e1d00
    bool isHandlerClass(std::int32_t consumed) override; //005e1a50
    void initControlHandlers() override; //005e2390, append draw handler growth8
    std::int32_t dispatch(events::EventRecord&) override; //00701304→005e111c
    void RetainNativeReservation() noexcept; //destroy record without freeing1c8
private:
    struct Storage;
    Storage* storage_=nullptr;
    GameGuiVideoPlayer(GameGuiVideoServices&,std::shared_ptr<Storage>);
    friend GameGuiVideoPlayer* CreateGameGuiVideoPlayer();
};
GameGuiVideoPlayer* CreateGameGuiVideoPlayer();
void ConstructGameGuiVideoPlayer(NativeGuiVideoPlayer&); //005e2044
void DestroyGameGuiVideoPlayer(NativeGuiVideoPlayer&); //005e1838
void ReleaseGameGuiVideoPlayerMovie(NativeGuiVideoPlayer&); //005e18d0
void InitializeGameGuiVideoPlayerClass(); //005e2254
void ReleaseGameGuiVideoPlayerClass(); //005e2334
void RegisterGuiVideoPlayerLua(lua_State*); //0052f3c0; class extends GuiNode
// Same canonical node map. Required by LRC dispatch of the additional9e8500
// family; Engine's narrower Lua resolver remains read-only.
gui::GuiNode& ResolveGameGuiVideoNode(gui::WidgetEventFallbackRecord&);
gui::GuiNode* ReadGameGuiNodeLua(lua_State*,int index);
//LRC GUI dispatch preserves each derived record's original table token. Bind
//these endpoints to the application widget/route callbacks so a base parent
//can forward to the additional GuiVideoPlayer family without retagging it.
std::int32_t DispatchGameGuiWidgetEvent(gui::WidgetEventFallbackRecord&,events::EventRecord&);
std::int32_t DispatchGameGuiRouteEvent(gui::WidgetRouteHub&,events::EventRecord&);
events::EventHandlerLuaBinding GameGuiNodeFromBinding();
}
static_assert(sizeof(lrc::game::NativeGuiVideoPlayer)==0x1c8);
static_assert(offsetof(lrc::game::NativeGuiVideoPlayer,player)==0x1b0);
static_assert(offsetof(lrc::game::NativeGuiVideoPlayer,filename)==0x1b4);
