#pragma once
#include "GameFoundationBridge.h"
#include "core/RecoveredFontTextures.h"
#include "core/UserInputDrivers.h"
#include "gui/GuiTextFonts.h"
#include "recovery/foundation_lifecycle.h"
#include "recovery/managed_textures.h"
#include <memory>

namespace lrc::game {
struct NativeGameGuiFontConfiguration {
    foundation::ModuleRecord module; //0060a62c, mask21/priority100
    NativeScoreString filename; //10, captured009b6a34
    std::uint8_t enabled,untouched21[3]; //20, ctor leaves untouched
};
struct GameGuiFontCatalogState {
    gui::GuiTextFontState fonts; //canonical00933a00 catalog, not core009a1410
    foundation::ContainerAllocator*& catalogAllocator; //00933a0c
    NativeGameGuiFontConfiguration*& configuration; //00933c2c
};
// The two font catalogs and their allocators are distinct. This service borrows
// the GUI catalog and reuses the recovered Engine binary-font/texture owner.
class GameGuiFontServices {
public:
    GameGuiFontServices(GameGuiFontCatalogState,GameFoundationBridge&,
        fonts::FontTextureContext&,resources::ManagedTextureManager&,
        input::TextDriverSelection&,foundation::ModuleRegistry&);
    ~GameGuiFontServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiFontServices& Required();
    void RegisterConfiguration(const char*); //0060a62c
    void InitializeConfiguration(NativeGameGuiFontConfiguration&); //0060a584
    void ShutdownConfiguration(); //0060a61c
    GameGuiFontCatalogState state;
    GameFoundationBridge& foundation;
    fonts::FontTextureContext& textures;
    resources::ManagedTextureManager& managedTextures;
    input::TextDriverSelection& textDriver;
    foundation::ModuleRegistry& modules;
private:
    struct Bindings;
    std::unique_ptr<Bindings> bindings_;
};
void __fastcall RegisterGameGuiFonts(const char* filename); //005cb2d4
void __fastcall RegisterGameGuiFontConfiguration(const char* filename); //0060a62c
void DestroyGameGuiFontConfiguration(NativeGameGuiFontConfiguration*,std::uint32_t); //0060a4dc
void LoadGameGuiFontCatalog(const foundation::DataBlock&); //005d0fcc
void ClearGameGuiFontCatalog(); //005cce2c
void ClearGameGuiFontManagedTextures(gui::GuiTextFont&); //005ccd8c

// GUI module/render owners provide these real entries. They share the same
// font/catalog/renderer storage and must be composed before registration.
void RegisterGameGuiRuntimeModule(); //005cb2da..005cb320,009334d8
void RegisterGameGuiSimpleFontInput(); //007055ec
void InitializeGameGuiFontRenderer(); //005d0e8c
void ClearGameGuiShader(); //005ccf70
}
static_assert(sizeof(lrc::game::NativeGameGuiFontConfiguration)==0x24);
static_assert(offsetof(lrc::game::NativeGameGuiFontConfiguration,filename)==0x10);
static_assert(offsetof(lrc::game::NativeGameGuiFontConfiguration,enabled)==0x20);
