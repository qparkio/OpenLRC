#pragma once
#include "recovery/foundation_datablock.h"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace lrc::physics {
using SoundHandle = std::uintptr_t;
using ChannelHandle = std::uintptr_t;
const char* PhysicalSoundError(int result) noexcept; // 00692730
class PhysicalSound;

// FMOD is a separate DLL. Every call and return code crosses this explicit
// interface; no method pretends that an absent mixer successfully played audio.
class PhysicalAudioBackend {
public:
    virtual ~PhysicalAudioBackend() = default;
    virtual bool Available() const = 0;
    virtual int CreateSound(const char* filename, std::uint32_t mode, SoundHandle& output) = 0;
    virtual int ReleaseSound(SoundHandle) = 0;
    virtual int SetLoopCount(SoundHandle, int) = 0;
    virtual int SetDistance(SoundHandle, float minimum, float maximum) = 0;
    virtual int Play(SoundHandle, int channelIndex, bool paused, ChannelHandle& output) = 0;
    virtual int IsPlaying(ChannelHandle, std::uint8_t& output) = 0;
    virtual int Stop(ChannelHandle) = 0;
    virtual int SetUserData(ChannelHandle, PhysicalSound*) = 0;
    virtual int GetUserData(ChannelHandle, PhysicalSound*&) = 0;
    virtual int SetEndCallback(ChannelHandle, int type, int command) = 0;
    virtual int SetPaused(ChannelHandle, bool) = 0;
    virtual int Set3DAttributes(ChannelHandle, const foundation::Vector3* position, const foundation::Vector3* velocity) = 0;
    virtual int SetVolume(ChannelHandle, float) = 0;
};

struct PhysicalSoundDefinition {
    std::string name, filename;
    std::uint8_t repeat = 0, pitch = 0;
    SoundHandle sound = 0;
    float volume = 1, minimumDistance = 0, maximumDistance = 1;
};
struct PhysicalSound32 {
    std::uint32_t vtable, channel;
    std::uint8_t flag, padding09[3];
    float volume;
    std::uint8_t repeat, padding11[3];
    std::uint32_t sound;
};
static_assert(sizeof(PhysicalSound32) == 0x18);

class PhysicalAudioContext {
public:
    enum class ExponentImplementation { Sse2Table, X87 };
    explicit PhysicalAudioContext(PhysicalAudioBackend& backend) : backend(backend) {}
    void SetAttenuation(int value); // 00692304; original integer scale and cutoff
    PhysicalAudioBackend& backend;
    float volume = 1;
    ExponentImplementation exponentImplementation = ExponentImplementation::Sse2Table;
};

class PhysicalSound {
public:
    PhysicalSound(PhysicalAudioContext&, const PhysicalSoundDefinition&); // 00691614
    ~PhysicalSound(); // 00690CF0 (stop result deliberately ignored)
    PhysicalSound(const PhysicalSound&) = delete;
    PhysicalSound& operator=(const PhysicalSound&) = delete;
    bool IsPlaying(); // 006918A0: original discards FMOD's result code
    bool IsPlayingChecked(); // checked inline query used by the sound group
    void Start(bool paused); // 00690D04
    void StartAt(float volume, const foundation::Vector3* position, const foundation::Vector3* velocity); // 00690E20
    void SetPosition(const foundation::Vector3*); // 00690F90
    void SetVelocity(const foundation::Vector3*); // 00690FD4
    void SetVolume(float); // 00691018
    void Stop(); // 00692698: calls FMOD even for a zero channel
    void ChannelStopped(ChannelHandle); // 00692684
    static int EndCallback(PhysicalAudioBackend&, ChannelHandle); // 006926DC
    ChannelHandle Channel() const noexcept { return channel_; }
    SoundHandle Sound() const noexcept { return sound_; }
    float BaseVolume() const noexcept { return volume_; }
    std::uint8_t Repeat() const noexcept { return repeat_; }
private:
    PhysicalAudioContext& context_;
    ChannelHandle channel_ = 0;
    float volume_;
    std::uint8_t repeat_;
    SoundHandle sound_;
};

class PhysicalSoundRegistry {
public:
    explicit PhysicalSoundRegistry(PhysicalAudioContext& context) : context_(context) {}
    ~PhysicalSoundRegistry() { Clear(); }
    void Load(const foundation::DataBlock&); // 00691A08, file-load boundary supplied by caller
    void Clear(); // identical bodies 006918EC / 006924B8
    std::unique_ptr<PhysicalSound> Create(const char* name, std::uint8_t repeat); // 006921B0
    const std::vector<PhysicalSoundDefinition>& Definitions() const noexcept { return definitions_; }
private:
    PhysicalAudioContext& context_;
    std::vector<PhysicalSoundDefinition> definitions_;
};

// Original INI reader and material-name table are separate engine services.
// The group selects the section once, then reads __default and classes in order.
class PhysicalSoundConfiguration {
public:
    virtual ~PhysicalSoundConfiguration() = default;
    virtual void SelectSection(const char* section) = 0;
    virtual const char* GetString(const char* key, const char* fallback) = 0;
    virtual const char* MaterialClassName(int index) = 0;
};

// Ordered per-material sound slots. Original configuration binding uses an INI
// section; ownership and playback selection are independent of that parser.
class PhysicalSoundGroup {
public:
    PhysicalSoundGroup(std::uint8_t repeat, int requestedCount, int classCount); // 00691080
    ~PhysicalSoundGroup(); // 006911A4, slots first, fallback last
    void Bind(PhysicalSoundRegistry&, const std::vector<std::string>& slotNames, const char* fallback);
    void Load(PhysicalSoundRegistry&, PhysicalSoundConfiguration&, const char* section); // 0069125C
    PhysicalSound* Play(int materialClass, float volume, const foundation::Vector3* position,
                        const foundation::Vector3* velocity, bool exclusive); // 00691640
    void StopAll(); // 006925D4
    const std::vector<std::unique_ptr<PhysicalSound>>& Slots() const noexcept { return slots_; }
    PhysicalSound* Fallback() const noexcept { return fallback_.get(); }
private:
    void Clear();
    std::uint8_t repeat_;
    std::vector<std::unique_ptr<PhysicalSound>> slots_;
    std::unique_ptr<PhysicalSound> fallback_;
};
} // namespace lrc::physics
