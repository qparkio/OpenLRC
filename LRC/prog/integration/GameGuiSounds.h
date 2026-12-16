#pragma once
#include "GameAudioRuntime.h"
#include "game/ScoreNativeStorage.h"
#include "recovery/foundation_global_names.h"
#include <memory>

namespace lrc::game {
struct GuiSoundNameMapBinding;
struct NativeGameGuiSound {
    std::int32_t classId; //+00, owned name-map reference
    float volume; //+04
    NativeAudioSound* sound; //+08
};
class GameGuiSoundServices {
public:
    GameGuiSoundServices(ScoreNativeTable<NativeGameGuiSound*>&, foundation::GlobalNameMap*&,
                        NativeAudioSystem*&, std::uint32_t& soundCreationMode,
                        const GameAudioImports&) noexcept;
    ~GameGuiSoundServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiSoundServices& Required();
    void InitializeNameMap(); //005c7ce4: allocate0x24 then existing Engine006df4a4
    ScoreNativeTable<NativeGameGuiSound*>& sounds; //0093340c..1b
    foundation::GlobalNameMap*& names; //00933424, distinct from input-shortcut name cell009a1e24
    NativeAudioSystem*& system; //00930b5c, same FMOD owner as GameAudioRuntime
    std::uint32_t& soundCreationMode; //0092a658, shared with GameAudioRuntime
    const GameAudioImports& imports;
private:
    // One host lifetime binding for the canonical semantic Engine name map.
    // The native allocation is0x24; no C++ owner is overlaid on that prefix.
    std::unique_ptr<GuiSoundNameMapBinding> ownedNames_;
};
void __stdcall PlayGameGuiSound(std::int32_t ownedClassId); //005c77fc,RET4, consumes caller's ClassId
void __fastcall DestroyGameGuiSound(NativeGameGuiSound*, void*, std::uint8_t); //005c777c,RET4
void ReleaseGameGuiSounds(); //005c7bc4
void __fastcall LoadGameGuiSoundDefinition(const foundation::DataBlock&); //005c795c,ECX
void __fastcall LoadGameGuiSounds(const char*); //005c7c28,ECX
void InitializeGameGuiSoundNameMap(); //005c7ce4
}
static_assert(sizeof(lrc::game::NativeGameGuiSound) == 0x0c);
