#include "GameVehicleEngineSounds.h"
#include "GameTrackStorage.h"
#include "integration/GameFoundationBridge.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <memory>
#include <algorithm>
#include <stdexcept>
#include <string>

namespace {
using namespace lrc::game;
GameVehicleEngineSounds* activeEngineSounds;
constexpr const char* soundSource = "../..\\LRC/prog/car\\EngineSnd.cpp";

void verifySound(int result, int line, const char* expression) {
    if (!result) return;
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext(soundSource, line);
    diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n", soundSource, line,
        line == 40 ? "CarEngineSnd::init" : "CarEngineSnd::play", expression);
}

template<class Function> Function engineSoundSymbol(void* module, const char* name) {
    auto* address = GetProcAddress(static_cast<HMODULE>(module), name);
    if (!address) throw std::runtime_error(std::string("Missing shipped FMOD event export: ") + name);
    return reinterpret_cast<Function>(address);
}
}

void* NativeVehicleEngineSound::operator new(std::size_t bytes) {
    auto* heap = lrc_score_host::temporaryAllocator;
    if (heap) {
        if (auto* p = heap->methods->allocate(heap, bytes)) return p;
    }
    throw std::bad_alloc();
}
void NativeVehicleEngineSound::operator delete(void* value) noexcept {
    lrc_score_host::releaseAnyMemory(value);
}
NativeVehicleEngineSound::NativeVehicleEngineSound()
    : sampleCount(history), windowLength(history), sampleCursor(0), sampleSum(0),
      group(nullptr), event(nullptr), rpmParameter(nullptr) {
    track_storage::Initialize(name, true);
    auto* heap = lrc_score_host::requiredScoreAllocator();
    samples = static_cast<float*>(heap->methods->allocate(heap, history * sizeof(float)));
    if (!samples) throw std::bad_alloc();
    std::fill_n(samples, history, 0.f);
}
NativeVehicleEngineSound::~NativeVehicleEngineSound() {
    lrc_score_host::releaseAnyMemory(samples);
    track_storage::Release(name);
}
bool NativeVehicleEngineSound::bindEvent() {
    event = nullptr;
    rpmParameter = nullptr;
    if (!group || group->methods->getEvent(group, track_storage::Text(name), &event) || !event) {
        event = nullptr;
        return false;
    }
    const auto& api = GameVehicleEngineSounds::Required().imports;
    verifySound(api.getParameter(event, "RPM", &rpmParameter), 40,
                "event->getParameter(\"RPM\", &rpmParam) == FMOD_OK");
    return rpmParameter != nullptr;
}
void NativeVehicleEngineSound::play(float angularSpeed, const NativeScoreVector* position,
                                    const NativeScoreVector* velocity, std::uint32_t) {
    if (!event) return;
    sampleSum = float(double(sampleSum) - samples[sampleCursor] + angularSpeed);
    samples[sampleCursor] = angularSpeed;
    if (++sampleCursor == windowLength) sampleCursor = 0;
    const float average = sampleSum / windowLength;

    const auto& api = GameVehicleEngineSounds::Required().imports;
    bool playing = false;
    if (api.isPlaying(event, &playing)) {
        // FMOD can discard a voice. Refresh both borrowed handles together.
        if (!bindEvent()) return;
        playing = false;
    }
    if (!playing) {
        if (const int error = api.start(event)) {
            auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext(soundSource, 27);
            diagnostics.FatalWithShutdown("FMOD error:\n%s", GameAudioErrorString(error));
        }
    }
    const float rpm = float(double(average) * 60 / 6.28318548f);
    float minimum = 0, maximum = 0;
    verifySound(api.getRange(rpmParameter, &minimum, &maximum), 101,
                "rpmParam->getRange(&minRpm, &maxRpm) == FMOD_OK");
    const float limited = !(rpm >= minimum) ? minimum : (rpm > maximum ? maximum : rpm);
    verifySound(api.setValue(rpmParameter, limited), 106, "rpmParam->setValue(engRpm) == FMOD_OK");
    verifySound(api.set3DAttributes(event, position, velocity), 107,
                "event->set3DAttributes((FMOD_VECTOR*)&pos, (FMOD_VECTOR*)&vel) == FMOD_OK");
}
void NativeVehicleEngineSound::release() {
    if (event) GameVehicleEngineSounds::Required().imports.stop(event);
    delete this;
}

namespace lrc::game {
GameVehicleEngineSoundImports GameVehicleEngineSoundImports::FromLoadedModule(void* module) {
    if (!module) throw std::invalid_argument("The loaded shipped FMOD event module is required");
    GameVehicleEngineSoundImports result{};
    result.isPlaying = engineSoundSymbol<decltype(result.isPlaying)>(module,
        "?isPlaying@Event@FMOD@@QAG?AW4FMOD_RESULT@@PA_N@Z");
    result.getParameter = engineSoundSymbol<decltype(result.getParameter)>(module,
        "?getParameter@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBDPAPAVEventParameter@2@@Z");
    result.start = engineSoundSymbol<decltype(result.start)>(module,
        "?start@Event@FMOD@@QAG?AW4FMOD_RESULT@@XZ");
    result.getRange = engineSoundSymbol<decltype(result.getRange)>(module,
        "?getRange@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@PAM0@Z");
    result.setValue = engineSoundSymbol<decltype(result.setValue)>(module,
        "?setValue@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@M@Z");
    result.set3DAttributes = engineSoundSymbol<decltype(result.set3DAttributes)>(module,
        "?set3DAttributes@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@0@Z");
    result.stop = engineSoundSymbol<decltype(result.stop)>(module,
        "?stop@Event@FMOD@@QAG?AW4FMOD_RESULT@@XZ");
    return result;
}
GameVehicleEngineSounds::~GameVehicleEngineSounds() { Deactivate(); }
void GameVehicleEngineSounds::Activate() {
    if (activeEngineSounds && activeEngineSounds != this)
        throw std::logic_error("The native vehicle engine sound owner is already active");
    activeEngineSounds = this;
}
void GameVehicleEngineSounds::Deactivate() noexcept {
    if (activeEngineSounds == this) activeEngineSounds = nullptr;
}
GameVehicleEngineSounds& GameVehicleEngineSounds::Required() {
    if (!activeEngineSounds) throw std::logic_error("The native vehicle engine sound owner is not bound");
    return *activeEngineSounds;
}
NativeVehicleEngineSound* GameVehicleEngineSounds::create(const char* group, const char* name) const {
    if (!state.events) return nullptr;
    auto sound = std::make_unique<NativeVehicleEngineSound>();
    lrc_score_host::assignString(&sound->name, name ? name : "");
    if (state.events->methods->getGroup(state.events, group, 0, &sound->group)) return nullptr;
    if (!sound->bindEvent()) return nullptr;
    return sound.release();
}
}
