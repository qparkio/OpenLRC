#pragma once

#include "GameReplayLua.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;

// Sole replay Lua scalars and the native smartSequence Tab00932110. This
// provides the data/service boundary; it is not the full ReplayScene009320C0
// activation object. The future scene must borrow State(), not duplicate it.
class GameProcessReplayLua final {
public:
    GameProcessReplayLua(GameProcessFoundation&, float& sharedRenderTimeScale,
        ScoreReplayServices&, ScoreRoadGeometry&);
    ~GameProcessReplayLua();
    GameProcessReplayLua(const GameProcessReplayLua&) = delete;
    GameProcessReplayLua& operator=(const GameProcessReplayLua&) = delete;

    void Activate();
    void Shutdown(); //after replay/physical callers and Lua execution finish
    static void ReleaseActiveSmartSequence(); //static replay scene teardown
    bool Active() const noexcept;
    GameReplayLuaState State(); //borrowed refs; rejects retired storage
    GameReplayLuaServices& Services(); //existing real owner, activated on access

private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
