#pragma once

#include "ScoreGameplayNative.h"
#include "integration/GameAudioRuntime.h"

struct NativeVehicleAudioEvent;
struct NativeVehicleAudioParameter;
struct NativeVehicleAudioGroup;
struct NativeVehicleAudioGroupMethods {
    std::uintptr_t unknown00[5];
    std::int32_t (__stdcall* getEvent)(NativeVehicleAudioGroup*, const char*,
        NativeVehicleAudioEvent**); //+14, explicit FMOD receiver on the stack
};
struct NativeVehicleAudioGroup { const NativeVehicleAudioGroupMethods* methods; };

struct NativeVehicleEngineSound final {
    static constexpr int history = 20;
    NativeVehicleEngineSound();
    ~NativeVehicleEngineSound();
    NativeVehicleEngineSound(const NativeVehicleEngineSound&) = delete;
    NativeVehicleEngineSound& operator=(const NativeVehicleEngineSound&) = delete;
    static void* operator new(std::size_t);
    static void operator delete(void*) noexcept;
    virtual void play(float angularSpeed, const NativeScoreVector* position,
                      const NativeScoreVector* velocity, std::uint32_t = 1);
    virtual void release();
    bool bindEvent();
    NativeScoreString name;
    std::int32_t sampleCount; //+14,constructor20
    float* samples; //+18,owned0x50 bytes through score allocator
    std::int32_t windowLength; //+1c,constructor20
    std::int32_t sampleCursor; //+20,constructor0
    float sampleSum; //+24,constructor0
    NativeVehicleAudioGroup* group; //+28,FMOD owns group/event/parameter
    NativeVehicleAudioEvent* event; //+2c
    NativeVehicleAudioParameter* rpmParameter; //+30
};

namespace lrc::game {
struct GameVehicleEngineSoundImports {
    std::int32_t (__stdcall* isPlaying)(NativeVehicleAudioEvent*, bool*);
    std::int32_t (__stdcall* getParameter)(NativeVehicleAudioEvent*, const char*,
        NativeVehicleAudioParameter**);
    std::int32_t (__stdcall* start)(NativeVehicleAudioEvent*);
    std::int32_t (__stdcall* getRange)(NativeVehicleAudioParameter*, float*, float*);
    std::int32_t (__stdcall* setValue)(NativeVehicleAudioParameter*, float);
    std::int32_t (__stdcall* set3DAttributes)(NativeVehicleAudioEvent*,
        const NativeScoreVector*, const NativeScoreVector*);
    std::int32_t (__stdcall* stop)(NativeVehicleAudioEvent*);
    static GameVehicleEngineSoundImports FromLoadedModule(void* fmodEvent);
};
struct NativeVehicleEngineSoundState {
    NativeAudioEventSystem*& events; //00930b60,the same canonical GameAudioRuntime owner
};
class GameVehicleEngineSounds {
public:
    GameVehicleEngineSounds(NativeVehicleEngineSoundState state,
        const GameVehicleEngineSoundImports& imports) noexcept : state(state), imports(imports) {}
    ~GameVehicleEngineSounds();
    void Activate();
    void Deactivate() noexcept;
    static GameVehicleEngineSounds& Required();
    NativeVehicleEngineSound* create(const char* group, const char* event) const;
    NativeVehicleEngineSoundState state;
    const GameVehicleEngineSoundImports& imports;
};
}

static_assert(sizeof(NativeVehicleEngineSound) == 0x34);
static_assert(offsetof(NativeVehicleEngineSound, name) == 0x04);
static_assert(offsetof(NativeVehicleEngineSound, samples) == 0x18);
static_assert(offsetof(NativeVehicleEngineSound, sampleCursor) == 0x20);
static_assert(offsetof(NativeVehicleEngineSound, sampleSum) == 0x24);
static_assert(offsetof(NativeVehicleEngineSound, group) == 0x28);
static_assert(offsetof(NativeVehicleEngineSound, event) == 0x2c);
static_assert(offsetof(NativeVehicleEngineSound, rpmParameter) == 0x30);
static_assert(offsetof(NativeVehicleAudioGroupMethods, getEvent) == 0x14);
