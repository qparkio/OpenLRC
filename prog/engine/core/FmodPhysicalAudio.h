#pragma once
#include "PhysicalSounds.h"

namespace lrc::physics {
// The shipped x86 FMOD C++ exports use stdcall with an explicit first object
// pointer. In particular, isPlaying writes ONE byte; the C export writes four.
using FmodEndCallback = int (__stdcall*)(void*, int, int, unsigned, unsigned);
struct FmodPhysicalSoundApi {
    int (__stdcall* createSound)(void*, const char*, unsigned, void*, void**) = nullptr;
    int (__stdcall* releaseSound)(void*) = nullptr;
    int (__stdcall* setLoopCount)(void*, int) = nullptr;
    int (__stdcall* setDistance)(void*, float, float) = nullptr;
    int (__stdcall* play)(void*, int, void*, bool, void**) = nullptr;
    int (__stdcall* isPlaying)(void*, bool*) = nullptr;
    int (__stdcall* stop)(void*) = nullptr;
    int (__stdcall* setUserData)(void*, void*) = nullptr;
    int (__stdcall* getUserData)(void*, void**) = nullptr;
    int (__stdcall* setCallback)(void*, int, FmodEndCallback, int) = nullptr;
    int (__stdcall* setPaused)(void*, bool) = nullptr;
    int (__stdcall* setAttributes)(void*, const foundation::Vector3*, const foundation::Vector3*) = nullptr;
    int (__stdcall* setVolume)(void*, float) = nullptr;

    // Borrows an already loaded fmodex.dll. Neither loading a DLL nor creating
    // an audio device is an implicit side effect of constructing this bridge.
    static FmodPhysicalSoundApi FromLoadedModule(void* module);
};

class FmodPhysicalAudio final : public PhysicalAudioBackend {
public:
    FmodPhysicalAudio(FmodPhysicalSoundApi api, void* system);
    bool Available() const override { return system_ != nullptr; }
    int CreateSound(const char*, std::uint32_t, SoundHandle&) override;
    int ReleaseSound(SoundHandle) override;
    int SetLoopCount(SoundHandle, int) override;
    int SetDistance(SoundHandle, float, float) override;
    int Play(SoundHandle, int, bool, ChannelHandle&) override;
    int IsPlaying(ChannelHandle, std::uint8_t&) override;
    int Stop(ChannelHandle) override;
    int SetUserData(ChannelHandle, PhysicalSound*) override;
    int GetUserData(ChannelHandle, PhysicalSound*&) override;
    int SetEndCallback(ChannelHandle, int, int) override;
    int SetPaused(ChannelHandle, bool) override;
    int Set3DAttributes(ChannelHandle, const foundation::Vector3*, const foundation::Vector3*) override;
    int SetVolume(ChannelHandle, float) override;
private:
    static int __stdcall ChannelEnded(void*, int, int, unsigned, unsigned);
    FmodPhysicalSoundApi api_;
    void* system_;
};
} // namespace lrc::physics
