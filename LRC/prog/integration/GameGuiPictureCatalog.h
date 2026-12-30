#pragma once
#include "GameFoundationBridge.h"
#include "game/ScoreNativeStorage.h"
#include "gui/GuiPictureResource.h"
#include "recovery/foundation_global_names.h"
#include "recovery/foundation_lifecycle.h"
#include "recovery/managed_textures.h"
#include <array>
#include <memory>

namespace dagor_native::dx9 { struct TextureResourceRecord; }

namespace lrc::game {
//PictureManager's native records, independent of the managed-texture records.
struct NativeGuiPictureRecord { //009a21d0, stride0x30
    std::int32_t textureIndex,packClass,nameClass,references;
    std::array<gui::GuiPicturePoint,4> uv;
};
struct NativeGuiPictureTexture { //009a21e0, stride0x18
    std::int32_t managedId,nameClass;
    gui::GuiPicturePoint pixels;
    std::uint8_t external,untouched11[3];
    std::int32_t pictureReferences;
};
struct NativeGuiPictureSlot { //006fd450/006fa8fc observed consumer prefix
    std::int32_t id,texture;
    std::array<gui::GuiPicturePoint,4> uv;
    std::uint32_t untouched28;
    gui::GuiPicturePoint cachedExtent;
};
struct GameGuiPictureCatalogState {
    ScoreNativeTable<NativeGuiPictureRecord>& pictures; //009a21d0
    ScoreNativeTable<NativeGuiPictureTexture>& textures; //009a21e0
    std::int32_t& placeholderClass; //009a21f0
    ScoreNativeTable<std::int32_t>& freePictures; //009a21f4
    std::array<gui::GuiPicturePoint,4>& defaultUV; //009a2204..2220
    NativeScoreString& missingPicture; //009a2224
    std::uint32_t& initializedWord0; //009a2234
    std::uint32_t& initializedWord1; //009a2238
    //Explicit semantic handle for the original009a223c cell. The actual
    //36-byte GlobalNameStorage is separate from its host ownership adapter.
    foundation::GlobalNameMap*& names;
    float& clampLow; //009a2240
    float& clampHigh; //009a2244
};

//One canonical GUI catalog. State, managed textures, foundation services and
//the CRT callback queue outlive this adapter and all GUI resource slots.
class GameGuiPictureCatalog final:public gui::GuiPictureResources {
public:
    GameGuiPictureCatalog(GameGuiPictureCatalogState,GameFoundationBridge&,
        resources::ManagedTextureManager&,foundation::LifecycleExitRegistration);
    ~GameGuiPictureCatalog();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiPictureCatalog& Required();
    void Initialize(); //006fdb00; real CRT initialization and exit registration
    void Clear(); //006fa9d4; resources, names, tables; retains placeholder/fallback
    gui::GuiPictureResource acquire(const char*) override;
    void release(std::int32_t) noexcept override;
    bool dimensions(std::int32_t,gui::GuiPicturePoint&,gui::GuiPicturePoint&) override;
    GameGuiPictureCatalogState state;
    GameFoundationBridge& foundation;
    resources::ManagedTextureManager& managedTextures;
    foundation::LifecycleExitRegistration atExit;
private:
    struct NameMapBinding;
    std::unique_ptr<NameMapBinding> ownedNames_;
};

void InitializeGameGuiPictureCatalog(); //006fdb00, before GUI resource consumers
void ClearGameGuiPictureCatalog(); //006fa9d4
std::int32_t __fastcall AcquireGameGuiPicture(const char* name,std::int32_t* texture,
    gui::GuiPicturePoint* uv); //006fac10, RET4; mandatory texture output
void __fastcall ReleaseGameGuiPicture(std::int32_t id,void* unusedEdx=nullptr); //006fa74c
void __fastcall ReleaseGameGuiPictureId(std::int32_t* id,void* unusedEdx=nullptr); //006fa744
std::uint8_t __fastcall GetGameGuiPictureDimensions(std::int32_t id,
    gui::GuiPicturePoint* texturePixels,gui::GuiPicturePoint* uvExtent); //006fa954, RET4
std::uint8_t __fastcall GetGameGuiPictureDimensionsByName(const char*,
    gui::GuiPicturePoint* texturePixels,gui::GuiPicturePoint* uvExtent); //006fabd0, RET4
gui::GuiPicturePoint* __fastcall GetGameGuiPictureCachedExtent(NativeGuiPictureSlot*,
    void* unusedEdx=nullptr); //006fa8fc, failed queries leave a zero extent
std::int32_t __fastcall WriteGameGuiPictureSlot(const char*,NativeGuiPictureSlot*); //006fd450
void __fastcall SplitGameGuiPictureName(const char*,std::int32_t* packClass,
    std::int32_t* pictureClass); //006fb33c, RET4; consumes previous IDs
std::int32_t __fastcall LoadGameGuiPicturePack(const std::int32_t* packClass,
    const std::int32_t* pictureClass); //006fb918
std::int32_t __fastcall LoadGameGuiPictureTexture(const std::int32_t* nameClass,
    void* unusedEdx=nullptr); //006fca64
std::int32_t __fastcall RegisterGameGuiPictureRect(const std::int32_t* packClass,
    const std::int32_t* nameClass,const gui::GuiPicturePoint* dimensions,
    const gui::GuiPicturePoint* position,const gui::GuiPicturePoint* extent,
    std::int32_t textureIndex); //006fcd30, RET10
std::int32_t __fastcall RegisterGameGuiPictureTexture(dagor_native::dx9::TextureResourceRecord*,
    const std::int32_t* nameClass); //006fd844
std::int32_t __fastcall RegisterGameGuiPicture(dagor_native::dx9::TextureResourceRecord*,
    const char* name); //006fd464; real external-picture registration
}
static_assert(sizeof(lrc::game::NativeGuiPictureRecord)==0x30);
static_assert(offsetof(lrc::game::NativeGuiPictureRecord,uv)==0x10);
static_assert(sizeof(lrc::game::NativeGuiPictureTexture)==0x18);
static_assert(offsetof(lrc::game::NativeGuiPictureTexture,external)==0x10);
static_assert(offsetof(lrc::game::NativeGuiPictureTexture,pictureReferences)==0x14);
static_assert(sizeof(lrc::game::NativeGuiPictureSlot)==0x34);
static_assert(offsetof(lrc::game::NativeGuiPictureSlot,cachedExtent)==0x2c);
