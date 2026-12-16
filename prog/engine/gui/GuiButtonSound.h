#pragma once
#include "../recovery/foundation_global_names.h"
#include "../core/PhysicalSounds.h"
#include <cstddef>

namespace lrc::gui {
// Native GUI sound entry, not PhysicalSoundDefinition or a C++ FMOD overlay.
struct GuiButtonSoundEntry {std::int32_t nameId;float volume;void* sound;};
static_assert(sizeof(GuiButtonSoundEntry)==12,"GUI sound records are Win32");
static_assert(offsetof(GuiButtonSoundEntry,volume)==4&&offsetof(GuiButtonSoundEntry,sound)==8);
struct GuiButtonSoundPlaybackContext {
    foundation::RawStorage& entries; // live pointer array, count/data 00933410/14
    foundation::GlobalNameMap*& names; // current 00933424
    void* services;
    // A successful play MUST write channel. Backends/context outlive each call.
    int (*play)(void*,std::int32_t channelIndex,void* sound,bool paused,void*& channel);
    int (*setVolume)(void*,void* channel,float);
    int (*setPriority)(void*,void* channel,std::int32_t);
};
// 005C77FC: first canonical Name-pointer match; consumes one retained ID.
// Play(-1,false); successful play reloads entry, volume then priority(0).
// Miss/play failure also Release through the current map, unless ID==-1.
void PlayGuiButtonSound(std::int32_t consumedId,GuiButtonSoundPlaybackContext&);
// Direct GuiButtonControlContext.playSound endpoint; services points to context.
void GuiButtonSoundCallback(void* services,std::int32_t consumedId);

// Reuses the existing actual audio Play/SetVolume endpoints. Priority is a
// separate required operation because PhysicalAudioBackend has no such method.
struct GuiButtonSoundAudioAdapter {
    physics::PhysicalAudioBackend& audio;
    void* priorityServices;
    int (*setPriority)(void*,void* channel,std::int32_t);
};
GuiButtonSoundPlaybackContext MakeGuiButtonSoundPlaybackContext(
    foundation::RawStorage&,foundation::GlobalNameMap*&,
    GuiButtonSoundAudioAdapter&);

// Borrows a loaded shipped x86 FMOD module; resolves the exact C++ stdcall
// export only. No DLL loading, device creation or physical-sound API mutation.
struct GuiButtonSoundFmodPriorityApi {
    int (__stdcall* setPriority)(void* channel,int priority)=nullptr;
    static GuiButtonSoundFmodPriorityApi FromLoadedModule(void* module);
    // priorityServices points to a live GuiButtonSoundFmodPriorityApi.
    static int SetPriorityCallback(void* priorityServices,void* channel,std::int32_t);
};
}
