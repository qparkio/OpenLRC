#include "FmodPhysicalAudio.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <atomic>
#include <stdexcept>

namespace lrc::physics {
namespace {
using GetUserDataFunction = int (__stdcall*)(void*, void**);
std::atomic<GetUserDataFunction> callbackGetUserData{nullptr};
template<class Function> Function Symbol(void* module, const char* name) {
    const auto address = GetProcAddress(static_cast<HMODULE>(module), name);
    if (!address) throw std::runtime_error(std::string("Missing original FMOD export: ") + name);
    return reinterpret_cast<Function>(address);
}
void* Pointer(std::uintptr_t value) { return reinterpret_cast<void*>(value); }
}

FmodPhysicalSoundApi FmodPhysicalSoundApi::FromLoadedModule(void* module) {
    if (!module) throw std::invalid_argument("A loaded FMOD module is required");
    FmodPhysicalSoundApi api;
    api.createSound = Symbol<decltype(api.createSound)>(module, "?createSound@System@FMOD@@QAG?AW4FMOD_RESULT@@PBDIPAUFMOD_CREATESOUNDEXINFO@@PAPAVSound@2@@Z");
    api.releaseSound = Symbol<decltype(api.releaseSound)>(module, "?release@Sound@FMOD@@QAG?AW4FMOD_RESULT@@XZ");
    api.setLoopCount = Symbol<decltype(api.setLoopCount)>(module, "?setLoopCount@Sound@FMOD@@QAG?AW4FMOD_RESULT@@H@Z");
    api.setDistance = Symbol<decltype(api.setDistance)>(module, "?set3DMinMaxDistance@Sound@FMOD@@QAG?AW4FMOD_RESULT@@MM@Z");
    api.play = Symbol<decltype(api.play)>(module, "?playSound@System@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_CHANNELINDEX@@PAVSound@2@_NPAPAVChannel@2@@Z");
    api.isPlaying = Symbol<decltype(api.isPlaying)>(module, "?isPlaying@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PA_N@Z");
    api.stop = Symbol<decltype(api.stop)>(module, "?stop@Channel@FMOD@@QAG?AW4FMOD_RESULT@@XZ");
    api.setUserData = Symbol<decltype(api.setUserData)>(module, "?setUserData@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAX@Z");
    api.getUserData = Symbol<decltype(api.getUserData)>(module, "?getUserData@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAPAX@Z");
    api.setCallback = Symbol<decltype(api.setCallback)>(module, "?setCallback@Channel@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_CHANNEL_CALLBACKTYPE@@P6G?AW43@PAUFMOD_CHANNEL@@0HII@ZH@Z");
    api.setPaused = Symbol<decltype(api.setPaused)>(module, "?setPaused@Channel@FMOD@@QAG?AW4FMOD_RESULT@@_N@Z");
    api.setAttributes = Symbol<decltype(api.setAttributes)>(module, "?set3DAttributes@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@0@Z");
    api.setVolume = Symbol<decltype(api.setVolume)>(module, "?setVolume@Channel@FMOD@@QAG?AW4FMOD_RESULT@@M@Z");
    return api;
}
FmodPhysicalAudio::FmodPhysicalAudio(FmodPhysicalSoundApi api, void* system) : api_(api), system_(system) {
    if (!api.createSound || !api.releaseSound || !api.setLoopCount || !api.setDistance || !api.play ||
        !api.isPlaying || !api.stop || !api.setUserData || !api.getUserData || !api.setCallback ||
        !api.setPaused || !api.setAttributes || !api.setVolume)
        throw std::invalid_argument("Incomplete original FMOD function table");
    // A process uses one FMOD library, exactly as the original import table.
    // Keep the borrowed module loaded until all possible callbacks have ended.
    auto expected = static_cast<GetUserDataFunction>(nullptr);
    if (!callbackGetUserData.compare_exchange_strong(expected, api.getUserData) && expected != api.getUserData)
        throw std::invalid_argument("Physical sounds cannot mix different FMOD libraries");
}
int FmodPhysicalAudio::CreateSound(const char* name, std::uint32_t mode, SoundHandle& output) {
    void* sound = Pointer(output); const int result = api_.createSound(system_, name, mode, nullptr, &sound);
    output = reinterpret_cast<SoundHandle>(sound); return result;
}
int FmodPhysicalAudio::ReleaseSound(SoundHandle sound) { return api_.releaseSound(Pointer(sound)); }
int FmodPhysicalAudio::SetLoopCount(SoundHandle sound, int count) { return api_.setLoopCount(Pointer(sound), count); }
int FmodPhysicalAudio::SetDistance(SoundHandle sound, float minimum, float maximum) { return api_.setDistance(Pointer(sound), minimum, maximum); }
int FmodPhysicalAudio::Play(SoundHandle sound, int index, bool paused, ChannelHandle& output) {
    void* channel = Pointer(output); const int result = api_.play(system_, index, Pointer(sound), paused, &channel);
    output = reinterpret_cast<ChannelHandle>(channel); return result;
}
int FmodPhysicalAudio::IsPlaying(ChannelHandle channel, std::uint8_t& output) {
    bool playing = output != 0; const int result = api_.isPlaying(Pointer(channel), &playing);
    output = playing ? 1 : 0; return result;
}
int FmodPhysicalAudio::Stop(ChannelHandle channel) { return api_.stop(Pointer(channel)); }
int FmodPhysicalAudio::SetUserData(ChannelHandle channel, PhysicalSound* owner) { return api_.setUserData(Pointer(channel), owner); }
int FmodPhysicalAudio::GetUserData(ChannelHandle channel, PhysicalSound*& owner) {
    void* data = owner; const int result = api_.getUserData(Pointer(channel), &data);
    owner = static_cast<PhysicalSound*>(data); return result;
}
int FmodPhysicalAudio::SetEndCallback(ChannelHandle channel, int type, int command) { return api_.setCallback(Pointer(channel), type, ChannelEnded, command); }
int FmodPhysicalAudio::SetPaused(ChannelHandle channel, bool paused) { return api_.setPaused(Pointer(channel), paused); }
int FmodPhysicalAudio::Set3DAttributes(ChannelHandle channel, const foundation::Vector3* position, const foundation::Vector3* velocity) {
    return api_.setAttributes(Pointer(channel), position, velocity);
}
int FmodPhysicalAudio::SetVolume(ChannelHandle channel, float volume) { return api_.setVolume(Pointer(channel), volume); }
int __stdcall FmodPhysicalAudio::ChannelEnded(void* channel, int, int, unsigned, unsigned) {
    void* owner = nullptr;
    const int result = callbackGetUserData.load()(channel, &owner);
    // The engine-level callback uses its fatal-error service. At a foreign DLL
    // callback boundary we return the FMOD error instead of throwing through it.
    if (result) return result;
    if (!owner) return 33; // shipped FMOD_ERR_INVALID_PARAM
    static_cast<PhysicalSound*>(owner)->ChannelStopped(reinterpret_cast<ChannelHandle>(channel));
    return 0;
}
} // namespace lrc::physics
