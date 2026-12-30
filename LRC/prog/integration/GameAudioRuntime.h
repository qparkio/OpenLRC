#pragma once
#include "UserPrefs.h"

struct NativeScoreVector;
struct NativeVehicleAudioGroup;

namespace lrc::game {
class GameFoundationBridge;
struct NativeAudioSystem;
struct NativeAudioSound;
struct NativeAudioTag {
    std::int32_t type;
    std::int32_t dataType;
    const char* name;
    void* data;
    std::uint32_t dataLength;
    std::uint8_t updated, padding15[3];
};
struct NativeAudioChannelGroup;
struct NativeAudioEventCategory;
using GameAudioChannelCallback = std::int32_t (__stdcall*)(NativePreferenceChannel*,
    std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
struct NativeAudioEventSystem;
struct NativeAudioEventMethods {
    std::int32_t (__stdcall* initialize)(NativeAudioEventSystem*, std::int32_t,
                                        std::uint32_t, void*); //+00
    std::int32_t (__stdcall* release)(NativeAudioEventSystem*); //+04
    std::int32_t (__stdcall* update)(NativeAudioEventSystem*); //+08, main.cpp0042ed81
    std::int32_t (__stdcall* setMediaPath)(NativeAudioEventSystem*, const char*); //+0c
    std::uintptr_t unknown10[2];
    std::int32_t (__stdcall* load)(NativeAudioEventSystem*, const char*, void*); //+18
    std::uintptr_t unknown1c;
    std::int32_t (__stdcall* getGroup)(NativeAudioEventSystem*, const char*, std::uint32_t,
                                      NativeVehicleAudioGroup**); //+20
    std::uintptr_t unknown24;
    std::int32_t (__stdcall* getCategory)(NativeAudioEventSystem*, const char*,
                                        NativeAudioEventCategory**); //+28
    std::uintptr_t unknown2c;
    std::int32_t (__stdcall* getSystem)(NativeAudioEventSystem*, NativeAudioSystem**); //+30
    std::uintptr_t unknown34[2];
    std::int32_t (__stdcall* set3DListenerAttributes)(NativeAudioEventSystem*, std::int32_t,
        const NativeScoreVector*, const NativeScoreVector*, const NativeScoreVector*,
        const NativeScoreVector*); //+3c, main.cpp0042ed6e
};
struct NativeAudioEventSystem { const NativeAudioEventMethods* methods; };

using GameAudioAllocate = void* (__stdcall*)(std::uint32_t);
using GameAudioReallocate = void* (__stdcall*)(void*, std::uint32_t);
using GameAudioFree = void (__stdcall*)(void*);
struct GameAudioImports {
    std::int32_t (__stdcall* createEvents)(NativeAudioEventSystem**); //0059c8cc
    std::int32_t (__stdcall* initializeMemory)(void*, std::int32_t,
        GameAudioAllocate, GameAudioReallocate, GameAudioFree); //0059c8ba
    UserPreferenceAudioBinding preferences;
    std::int32_t (__stdcall* createStream)(NativeAudioSystem*, const char*,
        std::uint32_t, void*, NativeAudioSound**); //0059c8c0
    std::int32_t (__stdcall* createSound)(NativeAudioSystem*, const char*,
        std::uint32_t, void*, NativeAudioSound**); //0059c866
    std::int32_t (__stdcall* setSoundLoopCount)(NativeAudioSound*, std::int32_t); //008006fc
    std::int32_t (__stdcall* setSound3DMinMaxDistance)(NativeAudioSound*, float, float); //00800702
    std::int32_t (__stdcall* playSound)(NativeAudioSystem*, std::int32_t,
        NativeAudioSound*, bool, NativePreferenceChannel**); //0059c86c
    std::int32_t (__stdcall* releaseSound)(NativeAudioSound*); //0059c8a8
    std::int32_t (__stdcall* setChannelPriority)(NativePreferenceChannel*, std::int32_t); //0059c872
    std::int32_t (__stdcall* setChannelLoopCount)(NativePreferenceChannel*, std::int32_t); //0059c878
    std::int32_t (__stdcall* stopChannel)(NativePreferenceChannel*); //0059c8a2
    std::int32_t (__stdcall* getMasterChannelGroup)(NativeAudioSystem*,
        NativeAudioChannelGroup**); //0059c8ae
    std::int32_t (__stdcall* setChannelGroupVolume)(NativeAudioChannelGroup*, float); //0059c8b4
    std::int32_t (__stdcall* setChannelCallback)(NativePreferenceChannel*, std::int32_t,
        GameAudioChannelCallback, std::int32_t); //shipped FMOD Channel::setCallback
    std::int32_t (__stdcall* setChannelUserData)(NativePreferenceChannel*, void*); //008006f0
    std::int32_t (__stdcall* getChannelUserData)(NativePreferenceChannel*, void**); //00800708
    std::int32_t (__stdcall* setChannel3DAttributes)(NativePreferenceChannel*,
        const NativeScoreVector*, const NativeScoreVector*); //008006f6
    std::int32_t (__stdcall* isChannelPlaying)(NativePreferenceChannel*, bool*); //0059c860
    std::int32_t (__stdcall* getSoundLength)(NativeAudioSound*, std::uint32_t*, std::uint32_t); //0059c884
    std::int32_t (__stdcall* setChannelPosition)(NativePreferenceChannel*, std::uint32_t, std::uint32_t); //0059c88a
    std::int32_t (__stdcall* setChannelPaused)(NativePreferenceChannel*, bool); //0059c890
    std::int32_t (__stdcall* getSoundTagCount)(NativeAudioSound*, std::int32_t*, std::int32_t*); //0059c896
    std::int32_t (__stdcall* getSoundTag)(NativeAudioSound*, const char*, std::int32_t, NativeAudioTag*); //0059c89c
    // Borrow already loaded shipped modules. Their lifetime exceeds all audio
    // systems, channels, callbacks and user-preference service contexts.
    static GameAudioImports FromLoadedModules(void* fmodEvent, void* fmodEx);
};

struct GameAudioState {
    NativeAudioSystem*& system;           //00930b5c
    NativeAudioEventSystem*& events;      //00930b60
    std::uint32_t& soundCreationMode;     //0092a658
};
// FmodRestartProc::startup/shutdown. The actual application restart owner
// controls this object's lifetime; destruction does not invent a second restart.
class GameAudioRuntime {
public:
    GameAudioRuntime(GameAudioState state, GameFoundationBridge& foundation,
                     GameAudioImports imports) noexcept
        : state_(state), foundation_(foundation), imports_(imports) {}
    void Startup();   //004352b4
    void Shutdown();  //0043548c
    UserPreferenceAudioBinding PreferencesBinding() const noexcept { return imports_.preferences; }
private:
    GameAudioState state_;
    GameFoundationBridge& foundation_;
    GameAudioImports imports_;
};
const char* GameAudioErrorString(std::int32_t) noexcept; //00437240
}
static_assert(offsetof(lrc::game::NativeAudioEventMethods, release) == 0x04);
static_assert(offsetof(lrc::game::NativeAudioEventMethods, load) == 0x18);
static_assert(offsetof(lrc::game::NativeAudioEventMethods, getGroup) == 0x20);
static_assert(offsetof(lrc::game::NativeAudioEventMethods, getSystem) == 0x30);
static_assert(offsetof(lrc::game::NativeAudioEventMethods, getCategory) == 0x28);
static_assert(offsetof(lrc::game::NativeAudioEventMethods, update) == 0x08);
static_assert(offsetof(lrc::game::NativeAudioEventMethods, set3DListenerAttributes) == 0x3c);
static_assert(sizeof(lrc::game::NativeAudioTag) == 0x18);
static_assert(offsetof(lrc::game::NativeAudioTag, data) == 0x0c);
