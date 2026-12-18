#pragma once
#include "GameState.h"
#include "game/ScoreNativeStorage.h"
#include "lifted/Lifted_race.h"
#include <algorithm>
#include <cstdint>

// The host owns shutdown and controls the lifetime of the native allocators.
// Use its cleanup hook, never the process CRT after the game has shut down.
extern "C" int __cdecl lrcHost_007be280(void*);

namespace lrc::game::race_modules {
using Word = std::uint32_t;
using Bytes = ScoreNativeTable<unsigned char>;
struct DialogFile { int modified; Bytes name; };
static_assert(sizeof(DialogFile) == 0x14);
using Files = ScoreNativeTable<DialogFile>;

inline void onShutdown(void (__cdecl* cleanup)()) {
    lrcHost_007be280(reinterpret_cast<void*>(cleanup));
}
template<class T>
void seed(T& state) {
    constexpr Word initial[] = {0, 1, 0xd89b17a4, 0x37db46e3, 0x20cb50ae,
                                0x7ae6fd70, 0xc03e9cc2, 0x44594e50};
    static_assert(sizeof(T) <= sizeof(initial) && sizeof(T) % sizeof(Word) == 0);
    std::copy_n(initial, sizeof(T) / sizeof(Word), state);
}
template<auto& Owner, unsigned Offset>
void __cdecl releaseTable() { Owner.template get<Bytes, Offset>().release(); }

inline void initScene() {
    // This module places the two trailing random words before the other six.
    seed(raceGameAudio.get<Word[6], 0x2f4>());
    raceGameAudio.get<Word, 0x2ec>() = 0xc03e9cc2;
    raceGameAudio.get<Word, 0x2f0>() = 0x44594e50;
    raceGameAudio.get<Bytes, 0x30c>().initialize(raceEditor.get<NativeScoreAllocator*, 0x4430>());
    onShutdown(releaseTable<raceGameAudio, 0x30c>);
}

inline void __cdecl releaseFiles() {
    auto& files = raceWidgets.get<Files, 0x14>();
    for (int i = 0; i < files.count; ++i) files.entries[i].name.release();
    files.release();
}
inline void initDialogs() {
    seed(raceWidgets.get<Word[7], 0x34>());
    raceWidgets.get<Bytes, 0x24>().initialize(raceEditor.get<NativeScoreAllocator*, 0x4434>());
    onShutdown(releaseTable<raceWidgets, 0x24>);
    raceWidgets.get<Files, 0x14>().initialize(raceEditor.get<NativeScoreAllocator*, 0x4428>());
    onShutdown(releaseFiles);
}

inline void initPause() {
    seed(raceGameAudio.get<Word[8], 0x44>());
    raceGameAudio.get<Bytes, 0x24>().initialize(raceEditor.get<NativeScoreAllocator*, 0x4430>());
    onShutdown(releaseTable<raceGameAudio, 0x24>);
    raceGameAudio.get<Bytes, 0x34>().initialize(raceEditor.get<NativeScoreAllocator*, 0x4430>());
    onShutdown(releaseTable<raceGameAudio, 0x34>);
    raceGameAudio.get<void**, 4>() = lrcVt_009be070;
    raceGameAudio.get<int, 8>() = 300;
    raceGameAudio.get<int, 0x10>() = raceGameAudio.get<int, 0x14>() = 3;
    raceGameAudio.get<Word, 0x18>() = 0;
}

inline void __cdecl releaseEndRace() {
    auto& methods = raceReplay.get<void**, 0x1a0>();
    methods = lrcVt_009d32f8;
    if (auto* scene = raceReplay.get<void***, 0x1a4>())
        reinterpret_cast<void (__thiscall*)(void*)>((*scene)[3])(scene);
    methods = lrcVt_009c93d8;
}
inline void initEndRace() {
    seed(raceReplay.get<Word[7], 0x200>());
    raceReplay.get<void**, 0x1a0>() = lrcVt_009d32f8;
    raceReplay.get<void*, 0x1a4>() = nullptr;
    raceReplay.get<unsigned char, 0x1bc>() = 1;
    raceReplay.get<unsigned char, 0x1bd>() = 0;
    raceReplay.get<unsigned char, 0x1c4>() = 0;
    onShutdown(releaseEndRace);
}

struct FrameModule {
    void** methods;
    int id;
    Word reserved;
    int mode, flags;
};
static_assert(sizeof(FrameModule) == 0x14);
inline void initNetwork() {
    seed(raceNetwork.get<Word[8], 0x100>());
    auto& input = raceNetwork.get<FrameModule, 0xb8>();
    input.methods = lrcVt_009d861c;
    input.id = 101;
    input.mode = 3;
    input.flags = 11;
    std::fill_n(raceNetwork.get<int[5], 0xcc>(), 5, -1);
    raceNetwork.get<int, 0xe0>() = 0;
    raceNetwork.get<int, 0xe4>() = 50;
    auto& output = raceNetwork.get<FrameModule, 0xec>();
    output.methods = lrcVt_009d8638;
    output.id = 1001;
    output.mode = 3;
    output.flags = 11;
}
} // namespace lrc::game::race_modules
