#pragma once
#include "gui/StdGuiSimpleTextVisualLua.h"
#include "gui/StdGuiTextEditRenderer.h"

namespace lrc::game {
// Lua-facing counterparts of the two original startup registrars whose
// semantic implementations were absent from the recovered engine bindings.
// Both use the one live visual, font, renderer and DObject composition.
class GameProcessGuiExtensionServices final {
public:
    GameProcessGuiExtensionServices(gui::GuiVisualLuaContext&,
        gui::GuiSimpleTextLuaContext&, foundation::DObjectRegistry&,
        gui::GuiTextEditRendererServices&);
    ~GameProcessGuiExtensionServices();
    void Activate();
    void Bind(lua_State*);
    static int RegisterTextVisual(lua_State*);       // original registrar 0087288C
    static int RegisterTextEditRenderer(lua_State*); // original registrar 00867904
private:
    static int NewTextVisual(lua_State*);
    static int NewTextEditRenderer(lua_State*);
    gui::GuiVisualLuaContext& visuals_;
    gui::GuiSimpleTextLuaContext& text_;
    foundation::DObjectRegistry& objects_;
    gui::GuiTextEditRendererServices& textEdit_;
};
}
