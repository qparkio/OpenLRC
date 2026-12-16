#pragma once

#include "GameProcessFoundation.h"
#include "recovery/game_resources.h"
#include <memory>

struct NativeScoreAllocator;

namespace lrc::game {
class GameProcessFoundation;

// The original CarPaint factory (class E4471768). The returned handle is the
// actual native Tab<NativeGaragePaintPreset> consumed by the garage/Lua code.
// GameResources borrows this factory; it must outlive every resource dispatch.
class GameProcessPaletteResources final {
public:
    GameProcessPaletteResources(GameProcessFoundation& foundation, resources::GameResources& resources)
        : GameProcessPaletteResources(resources, *foundation.Bridge().RequiredScoreAllocator()) {}
    GameProcessPaletteResources(resources::GameResources&, NativeScoreAllocator&);
    ~GameProcessPaletteResources();
    GameProcessPaletteResources(const GameProcessPaletteResources&) = delete;
    GameProcessPaletteResources& operator=(const GameProcessPaletteResources&) = delete;

    void Register(); // CarPaint slice of 0055d928, before palette enumeration
    resources::GameResourceFactory& Factory() noexcept;
    void FreeUnused(); // 0054fca8: reverse instance order, shared data references
    // Call only after the garage palette groups have dropped their borrowed
    // color pointers, while the captured native score allocator still lives.
    void Shutdown() noexcept;

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
