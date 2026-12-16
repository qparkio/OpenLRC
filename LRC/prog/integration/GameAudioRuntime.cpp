#include "GameAudioRuntime.h"
#include "GameFoundationBridge.h"
#include "GameStartupSettings.h"
#include "LrcLog.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <stdexcept>
#include <string>

namespace {
void* __stdcall audioAllocate(std::uint32_t bytes) { //00435260
    auto* allocator = lrc_score_host::temporaryAllocator;
    return allocator->methods->allocate(allocator, bytes);
}
void* __stdcall audioReallocate(void* previous, std::uint32_t bytes) { //00435274
    auto* allocator = lrc_score_host::temporaryAllocator;
    void* result = allocator->methods->reallocate(allocator, previous, bytes);
    allocator->methods->blockSize(allocator, result);
    return result;
}
void __stdcall audioFree(void* block) { //004352a0
    auto* allocator = lrc_score_host::temporaryAllocator;
    allocator->methods->release(allocator, block);
}
template<class Function> Function audioSymbol(void* module, const char* name) {
    const auto address = GetProcAddress(static_cast<HMODULE>(module), name);
    if (!address) throw std::runtime_error(std::string("Missing shipped FMOD export: ") + name);
    return reinterpret_cast<Function>(address);
}
const char* const audioErrors[] = {
    "No errors.", //0
    "Tried to call lock a second time before unlock was called. ", //1
    "Tried to call a function on a data type that does not allow this type of functionality (ie calling Sound::lock on a streaming sound). ", //2
    "Neither NTSCSI nor ASPI could be initialised. ", //3
    "An error occurred while initialising the CDDA subsystem. ", //4
    "Couldn't find the specified device. ", //5
    "No audio tracks on the specified disc. ", //6
    "No CD/DVD devices were found. ", //7
    "No disc present in the specified drive. ", //8
    "A CDDA read error occurred. ", //9
    "Error trying to allocate a channel. ", //a
    "The specified channel has been reused to play another sound. ", //b
    "A Win32 COM related error occured. COM failed to initialize or a QueryInterface failed meaning a Windows codec or driver was not installed properly. ", //c
    "DMA Failure.  See debug output for more information. ", //d
    "DSP connection error.  Connection possibly caused a cyclic dependancy. ", //e
    "DSP Format error.  A DSP unit may have attempted to connect to this network with the wrong format. ", //f
    "DSP connection error.  Couldn't find the DSP unit specified. ", //10
    "DSP error.  Cannot perform this operation while the network is in the middle of running.  This will most likely happen if a connection or disconnection is attempted in a DSP callback. ", //11
    "DSP connection error.  The unit being connected to or disconnected should only have 1 input or output. ", //12
    "Error loading file. ", //13
    "Couldn't perform seek operation.  This is a limitation of the medium (ie netstreams) or the file format. ", //14
    "End of file unexpectedly reached while trying to read essential data (truncated data?). ", //15
    "File not found. ", //16
    "Unsupported file or audio format. ", //17
    "A HTTP error occurred. This is a catch-all for HTTP errors not listed elsewhere. ", //18
    "The specified resource requires authentication or is forbidden. ", //19
    "Proxy authentication is required to access the specified resource. ", //1a
    "A HTTP server error occurred. ", //1b
    "The HTTP request timed out. ", //1c
    "FMOD was not initialized correctly to support this function. ", //1d
    "Cannot call this command after System::init. ", //1e
    "An error occured that wasnt supposed to.  Contact support. ", //1f
    "An invalid object handle was used. ", //20
    "An invalid parameter was passed to this function. ", //21
    "An invalid speaker was passed to this function based on the current speaker mode. ", //22
    "PS2 only.  fmodex.irx failed to initialize.  This is most likely because you forgot to load it. ", //23
    "Not enough memory or resources. ", //24
    "PS2 only.  Not enough memory or resources on PlayStation 2 IOP ram. ", //25
    "Not enough memory or resources on console sound ram. ", //26
    "Tried to call a command on a 3d sound when the command was meant for 2d sound. ", //27
    "Tried to call a command on a 2d sound when the command was meant for 3d sound. ", //28
    "Tried to use a feature that requires hardware support.  (ie trying to play a VAG compressed sound in software on PS2). ", //29
    "Tried to use a feature that requires the software engine.  Software engine has either been turned off, or command was executed on a hardware channel which does not support this feature. ", //2a
    "Couldn't connect to the specified host. ", //2b
    "A socket error occurred.  This is a catch-all for socket-related errors not listed elsewhere. ", //2c
    "The specified URL couldn't be resolved. ", //2d
    "Operation could not be performed because specified sound is not ready. ", //2e
    "Error initializing output device, but more specifically, the output device is already in use and cannot be reused. ", //2f
    "Error creating hardware sound buffer. ", //30
    "A call to a standard soundcard driver failed, which could possibly mean a bug in the driver or resources were missing or exhausted. ", //31
    "Soundcard does not support the minimum features needed for this soundsystem (16bit stereo output). ", //32
    "Error initializing output device. ", //33
    "FMOD_HARDWARE was specified but the sound card does not have the resources nescessary to play it. ", //34
    "Attempted to create a software sound but no software channels were specified in System::init. ", //35
    "Panning only works with mono or stereo sound sources. ", //36
    "An unspecified error has been returned from a 3rd party plugin. ", //37
    "A requested output, dsp unit type or codec was not available. ", //38
    "A resource that the plugin requires cannot be found. (ie the DLS file for MIDI playback) ", //39
    "An error occured trying to initialize the recording device. ", //3a
    "Specified Instance in FMOD_REVERB_PROPERTIES couldn't be set. Most likely because another application has locked the EAX4 FX slot. ", //3b
    "This subsound is already being used by another sound, you cannot have more than one parent to a sound.  Null out the other parent's entry first. ", //3c
    "The specified tag could not be found or there are no tags. ", //3d
    "The sound created exceeds the allowable input channel count.  This can be increased with System::setMaxInputChannels. ", //3e
    "Something in FMOD hasn't been implemented when it should be! contact support! ", //3f
    "This command failed because System::init or System::setDriver was not called. ", //40
    "A command issued was not supported by this object.  Possibly a plugin without certain callbacks specified. ", //41
    "An error caused by System::update occured. ", //42
    "The version number of this file format is not supported. ", //43
};
const char* const audioSource = "../..\\LRC/prog\\main.cpp";
}
namespace lrc::game {
GameAudioImports GameAudioImports::FromLoadedModules(void* eventModule, void* exModule) {
    if (!eventModule || !exModule) throw std::invalid_argument("Both shipped FMOD modules are required");
    GameAudioImports result{};
    result.createEvents = audioSymbol<decltype(result.createEvents)>(eventModule,
        "?EventSystem_Create@FMOD@@YG?AW4FMOD_RESULT@@PAPAVEventSystem@1@@Z");
    result.initializeMemory = audioSymbol<decltype(result.initializeMemory)>(exModule,
        "FMOD_Memory_Initialize");
    result.preferences.setChannelVolume =
        audioSymbol<decltype(result.preferences.setChannelVolume)>(exModule,
            "?setVolume@Channel@FMOD@@QAG?AW4FMOD_RESULT@@M@Z");
    result.createStream = audioSymbol<decltype(result.createStream)>(exModule,
        "?createStream@System@FMOD@@QAG?AW4FMOD_RESULT@@PBDIPAUFMOD_CREATESOUNDEXINFO@@PAPAVSound@2@@Z");
    result.createSound = audioSymbol<decltype(result.createSound)>(exModule,
        "?createSound@System@FMOD@@QAG?AW4FMOD_RESULT@@PBDIPAUFMOD_CREATESOUNDEXINFO@@PAPAVSound@2@@Z");
    result.setSoundLoopCount = audioSymbol<decltype(result.setSoundLoopCount)>(exModule,
        "?setLoopCount@Sound@FMOD@@QAG?AW4FMOD_RESULT@@H@Z");
    result.setSound3DMinMaxDistance = audioSymbol<decltype(result.setSound3DMinMaxDistance)>(exModule,
        "?set3DMinMaxDistance@Sound@FMOD@@QAG?AW4FMOD_RESULT@@MM@Z");
    result.playSound = audioSymbol<decltype(result.playSound)>(exModule,
        "?playSound@System@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_CHANNELINDEX@@PAVSound@2@_NPAPAVChannel@2@@Z");
    result.releaseSound = audioSymbol<decltype(result.releaseSound)>(exModule,
        "?release@Sound@FMOD@@QAG?AW4FMOD_RESULT@@XZ");
    result.setChannelPriority = audioSymbol<decltype(result.setChannelPriority)>(exModule,
        "?setPriority@Channel@FMOD@@QAG?AW4FMOD_RESULT@@H@Z");
    result.setChannelLoopCount = audioSymbol<decltype(result.setChannelLoopCount)>(exModule,
        "?setLoopCount@Channel@FMOD@@QAG?AW4FMOD_RESULT@@H@Z");
    result.stopChannel = audioSymbol<decltype(result.stopChannel)>(exModule,
        "?stop@Channel@FMOD@@QAG?AW4FMOD_RESULT@@XZ");
    result.getMasterChannelGroup = audioSymbol<decltype(result.getMasterChannelGroup)>(exModule,
        "?getMasterChannelGroup@System@FMOD@@QAG?AW4FMOD_RESULT@@PAPAVChannelGroup@2@@Z");
    result.setChannelGroupVolume = audioSymbol<decltype(result.setChannelGroupVolume)>(exModule,
        "?setVolume@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@M@Z");
    result.setChannelCallback = audioSymbol<decltype(result.setChannelCallback)>(exModule,
        "?setCallback@Channel@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_CHANNEL_CALLBACKTYPE@@P6G?AW43@PAUFMOD_CHANNEL@@0HII@ZH@Z");
    result.setChannelUserData = audioSymbol<decltype(result.setChannelUserData)>(exModule,
        "?setUserData@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAX@Z");
    result.getChannelUserData = audioSymbol<decltype(result.getChannelUserData)>(exModule,
        "?getUserData@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAPAX@Z");
    result.setChannel3DAttributes = audioSymbol<decltype(result.setChannel3DAttributes)>(exModule,
        "?set3DAttributes@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@0@Z");
    result.isChannelPlaying = audioSymbol<decltype(result.isChannelPlaying)>(exModule,
        "?isPlaying@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PA_N@Z");
    result.getSoundLength = audioSymbol<decltype(result.getSoundLength)>(exModule,
        "?getLength@Sound@FMOD@@QAG?AW4FMOD_RESULT@@PAII@Z");
    result.setChannelPosition = audioSymbol<decltype(result.setChannelPosition)>(exModule,
        "?setPosition@Channel@FMOD@@QAG?AW4FMOD_RESULT@@II@Z");
    result.setChannelPaused = audioSymbol<decltype(result.setChannelPaused)>(exModule,
        "?setPaused@Channel@FMOD@@QAG?AW4FMOD_RESULT@@_N@Z");
    result.getSoundTagCount = audioSymbol<decltype(result.getSoundTagCount)>(exModule,
        "?getNumTags@Sound@FMOD@@QAG?AW4FMOD_RESULT@@PAH0@Z");
    result.getSoundTag = audioSymbol<decltype(result.getSoundTag)>(exModule,
        "?getTag@Sound@FMOD@@QAG?AW4FMOD_RESULT@@PBDHPAUFMOD_TAG@@@Z");
    return result;
}
const char* GameAudioErrorString(std::int32_t error) noexcept {
    return error >= 0 && error < 68 ? audioErrors[error] : "Unknown error.";
}
void GameAudioRuntime::Startup() {
    foundation::IniReader settings;
    GameIniFiles files(foundation_.Files());
    LoadSettingsSection(settings, files, "sound");
    if (!ReadSoundEnabled(settings)) {
        LrcLog("[AUDIO_STARTUP] Original sound_enable is off\n");
        return;
    }
    const auto createResult=imports_.createEvents(&state_.events);
    if (createResult != 0) {
        LrcLog("[AUDIO_STARTUP] Original EventSystem_Create failed: %d (%s)\n",createResult,GameAudioErrorString(createResult));
        state_.events = nullptr;
        return;
    }
    state_.soundCreationMode = ReadSoundHardwareMode(settings);
    imports_.initializeMemory(nullptr, 0, &audioAllocate, &audioReallocate, &audioFree);
    const auto initializeResult=state_.events->methods->initialize(state_.events, 64, 0, nullptr);
    if (initializeResult != 0) {
        LrcLog("[AUDIO_STARTUP] Original EventSystem::init failed: %d (%s)\n",initializeResult,GameAudioErrorString(initializeResult));
        // Original discards release's result and resets only EventSystem here.
        state_.events->methods->release(state_.events);
        state_.events = nullptr;
        return;
    }
    auto& diagnostics = foundation_.Diagnostics();
    if (state_.events->methods->getSystem(state_.events, &state_.system) != 0) {
        diagnostics.SetContext(audioSource, 2726);
        diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n",
            audioSource, 2726, "FmodRestartProc::startup",
            "fmod_eventsys->getSystemObject(&fmod_sys) == FMOD_OK");
    }
    state_.events->methods->setMediaPath(state_.events, "resources/sfx");
    const auto loaded = state_.events->methods->load(state_.events, "Sounds.fev", nullptr);
    if (loaded != 0) {
        diagnostics.SetContext(audioSource, 2731);
        diagnostics.FatalWithShutdown("FMOD error:\n%s", GameAudioErrorString(loaded));
    }
}
void GameAudioRuntime::Shutdown() {
    if (!state_.events) return;
    if (state_.events->methods->release(state_.events) != 0) {
        auto& diagnostics = foundation_.Diagnostics();
        diagnostics.SetContext(audioSource, 2761);
        diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n",
            audioSource, 2761, "FmodRestartProc::shutdown",
            "fmod_eventsys->release() == FMOD_OK");
    }
    state_.events = nullptr;
    state_.system = nullptr;
}
}
