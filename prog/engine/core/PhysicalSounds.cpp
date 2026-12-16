#include "PhysicalSounds.h"
#include <algorithm>
#include <cmath>
#include <new>
#include <stdexcept>

namespace lrc::physics {
const char* PhysicalSoundError(int result) noexcept {
    static constexpr const char* messages[] = {
#include "PhysicalSoundErrors.inc"
    };
    return static_cast<unsigned>(result) < sizeof(messages) / sizeof(messages[0])
        ? messages[result] : "Unknown error.";
}
namespace {
#include "PhysicalSoundExpTables.inc"

// The original CRT selects this table/linear approximation on SSE2 CPUs.
// Called only for the attenuation interval (-11.55, 0); exceptional expf
// inputs and general CRT error handling do not belong to this engine method.
float AttenuationExponent(float exponent) {
    volatile float quantized = exponent * 23637.115234375f;
    const int step = static_cast<int>(std::nearbyint(quantized));
    const double fine = kExpFine[step & 15];
    const double residual = static_cast<double>(exponent) * kExpScale - step;
    const double correction = (kExpSlope * fine) * residual;
    const double scale = std::ldexp(kExpMiddle[(step >> 4) & 31] * kExpCoarse[(step >> 9) & 31], step >> 14);
    return static_cast<float>((fine + correction) * scale);
}

void Check(int result) {
    if (result) throw std::runtime_error(std::string("FMOD: ") + PhysicalSoundError(result));
}
bool EqualName(const char* left, const std::string& right) {
    if (!left) return false;
    std::size_t i = 0;
    for (; left[i] && i < right.size(); ++i) {
        auto a = static_cast<unsigned char>(left[i]), b = static_cast<unsigned char>(right[i]);
        if (a >= 'A' && a <= 'Z') a += 32;
        if (b >= 'A' && b <= 'Z') b += 32;
        if (a != b) return false;
    }
    return !left[i] && i == right.size();
}
float ConfigVolume(int percent) {
    // The original clamp contains two float stores and cancellation at one.
    // Replacing this with clamp(percent / 100.0f) changes low bits.
    volatile float scaled = static_cast<float>(static_cast<double>(percent) * 0.01f);
    if (std::signbit(scaled)) scaled = 0;
    volatile float belowOne = scaled - 1.0f;
    if (!std::signbit(belowOne)) belowOne = 0;
    return belowOne + 1.0f;
}
} // namespace

void PhysicalAudioContext::SetAttenuation(int value) {
    if (value <= -10000) volume = 0;
    else if (value >= 0) volume = 1;
    else {
        const float exponent = static_cast<float>(static_cast<double>(value) * 0.001155f);
        // The x87 branch agrees with a double-precision exponential at the
        // final float store throughout all 9,999 possible interior inputs.
        const float gain = exponentImplementation == ExponentImplementation::Sse2Table
            ? AttenuationExponent(exponent) : static_cast<float>(std::exp(static_cast<double>(exponent)));
        volume = std::clamp(gain, 0.0f, 1.0f);
    }
}

PhysicalSound::PhysicalSound(PhysicalAudioContext& context, const PhysicalSoundDefinition& definition)
    : context_(context), volume_(definition.volume), repeat_(definition.repeat), sound_(definition.sound) {}
PhysicalSound::~PhysicalSound() { if (channel_) context_.backend.Stop(channel_); }
bool PhysicalSound::IsPlaying() {
    if (!channel_) return false;
    std::uint8_t result = 0;
    context_.backend.IsPlaying(channel_, result);
    return result != 0;
}
bool PhysicalSound::IsPlayingChecked() {
    if (!channel_) return false;
    std::uint8_t result = 0;
    Check(context_.backend.IsPlaying(channel_, result));
    return result != 0;
}
void PhysicalSound::Start(bool paused) {
    if (IsPlaying()) return;
    Check(context_.backend.Play(sound_, -1, true, channel_));
    Check(context_.backend.SetUserData(channel_, this));
    Check(context_.backend.SetEndCallback(channel_, 0, 0));
    Check(context_.backend.SetPaused(channel_, paused));
}
void PhysicalSound::StartAt(float volume, const foundation::Vector3* position, const foundation::Vector3* velocity) {
    if (!(volume >= 0.001f)) { Stop(); return; }
    if (IsPlaying()) return;
    Start(true);
    SetPosition(position); SetVelocity(velocity); SetVolume(volume);
    context_.backend.SetPaused(channel_, false); // native ignores this last result
}
void PhysicalSound::SetPosition(const foundation::Vector3* value) { Check(context_.backend.Set3DAttributes(channel_, value, nullptr)); }
void PhysicalSound::SetVelocity(const foundation::Vector3* value) { Check(context_.backend.Set3DAttributes(channel_, nullptr, value)); }
void PhysicalSound::SetVolume(float value) {
    const float limited = value <= 1.0f ? value : 1.0f;
    Check(context_.backend.SetVolume(channel_, static_cast<float>(static_cast<double>(limited) * volume_ * context_.volume)));
}
void PhysicalSound::Stop() { Check(context_.backend.Stop(channel_)); channel_ = 0; }
void PhysicalSound::ChannelStopped(ChannelHandle channel) { if (channel_ == channel) channel_ = 0; }
int PhysicalSound::EndCallback(PhysicalAudioBackend& backend, ChannelHandle channel) {
    PhysicalSound* owner = nullptr; Check(backend.GetUserData(channel, owner));
    if (!owner) throw std::runtime_error("Missing physical-sound channel owner");
    owner->ChannelStopped(channel); return 0;
}

void PhysicalSoundRegistry::Clear() {
    for (auto& definition : definitions_) {
        if (definition.sound) { context_.backend.ReleaseSound(definition.sound); definition.sound = 0; }
    }
    definitions_.clear();
}
void PhysicalSoundRegistry::Load(const foundation::DataBlock& root) {
    Clear();
    const auto* presets = root.GetBlockByName("presets");
    for (int i = 0; i < root.BlockCount(); ++i) {
        const auto& block = *root.GetBlock(i);
        const char* name = block.BlockName();
        if (name && std::string(name) == "presets") continue;
        PhysicalSoundDefinition definition;
        definition.name = name ? name : "";
        const auto* filename = block.GetStr("file");
        definition.filename = filename ? filename : "";
        const foundation::DataBlock* parameters = nullptr;
        if (const auto* preset = block.GetStr("preset"))
            if (presets) parameters = presets->GetBlockByName(preset);
        if (!parameters) parameters = &block;
        // A found preset replaces the parameter source as a whole; local
        // overrides are not merged into it by the native loader.
        definition.repeat = parameters->GetBool("repeat", 0);
        definition.pitch = parameters->GetBool("pitch", 0);
        definition.minimumDistance = parameters->GetReal("mindist", 0);
        definition.maximumDistance = parameters->GetReal("maxdist", 10);
        definition.volume = ConfigVolume(parameters->GetInt("vol", 100));
        definitions_.push_back(std::move(definition));
    }
}
std::unique_ptr<PhysicalSound> PhysicalSoundRegistry::Create(const char* name, std::uint8_t repeat) {
    if (!name || !*name || !context_.backend.Available()) return {};
    for (auto& definition : definitions_) {
        if (!EqualName(name, definition.name)) continue;
        if (definition.repeat != repeat) return {}; // first name wins, even on mode mismatch
        if (!definition.sound) {
            if (context_.backend.CreateSound(definition.filename.c_str(), 0x280050, definition.sound)) {
                definition.sound = 0; return {};
            }
            context_.backend.SetLoopCount(definition.sound, repeat ? -1 : 0);
            context_.backend.SetDistance(definition.sound, definition.minimumDistance, definition.maximumDistance);
        }
        if (!definition.sound) return {};
        return std::unique_ptr<PhysicalSound>(new (std::nothrow) PhysicalSound(context_, definition));
    }
    return {};
}

PhysicalSoundGroup::PhysicalSoundGroup(std::uint8_t repeat, int requestedCount, int classCount) : repeat_(repeat) {
    const int count = requestedCount == -1 ? classCount : requestedCount;
    if (count < 0) throw std::domain_error("Negative physical-sound group size");
    slots_.resize(count);
}
PhysicalSoundGroup::~PhysicalSoundGroup() { Clear(); }
void PhysicalSoundGroup::Clear() { for (auto& sound : slots_) sound.reset(); fallback_.reset(); }
void PhysicalSoundGroup::Bind(PhysicalSoundRegistry& registry, const std::vector<std::string>& names, const char* fallback) {
    Clear(); fallback_ = registry.Create(fallback, repeat_);
    for (std::size_t i = 0; i < slots_.size() && i < names.size(); ++i)
        slots_[i] = registry.Create(names[i].c_str(), repeat_);
}
void PhysicalSoundGroup::Load(PhysicalSoundRegistry& registry, PhysicalSoundConfiguration& configuration, const char* section) {
    Clear();
    configuration.SelectSection(section);
    fallback_ = registry.Create(configuration.GetString("__default", nullptr), repeat_);
    for (std::size_t i = 0; i < slots_.size(); ++i) {
        const char* name = configuration.MaterialClassName(static_cast<int>(i));
        if (const char* sound = configuration.GetString(name, nullptr))
            slots_[i] = registry.Create(sound, repeat_);
    }
}
PhysicalSound* PhysicalSoundGroup::Play(int materialClass, float volume, const foundation::Vector3* position,
                                      const foundation::Vector3* velocity, bool exclusive) {
    const bool valid = materialClass >= 0 && static_cast<std::size_t>(materialClass) < slots_.size();
    if (exclusive && (!(volume >= 0.001f) || !valid)) { StopAll(); return nullptr; }
    auto* selected = valid ? slots_[materialClass].get() : nullptr;
    if (valid && !selected) selected = fallback_.get();
    if (exclusive)
        for (const auto& other : slots_)
            if (other && other.get() != selected && other->IsPlayingChecked()) other->Stop();
    if (selected) {
        if (!selected->IsPlaying()) selected->Start(false);
        if (selected->IsPlaying()) {
            selected->SetPosition(position); selected->SetVelocity(velocity); selected->SetVolume(volume);
        }
    }
    return selected;
}
void PhysicalSoundGroup::StopAll() {
    if (fallback_ && fallback_->IsPlaying()) fallback_->Stop();
    for (const auto& sound : slots_) if (sound && sound->IsPlayingChecked()) sound->Stop();
}
} // namespace lrc::physics
