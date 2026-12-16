#include "GameProcessReplayLua.h"
#include "GameProcessFoundation.h"
#include "GameState.h"
#include <stdexcept>

namespace lrc::game {

struct GameProcessReplayLua::Storage {
    static Storage* canonicalActive;
    struct ExitTicket { Storage* owner; };
    GameProcessFoundation& foundation;
    float& renderTimeScale; //borrowed existing009A14A0, never a second scalar
    std::uint8_t& stopRequested = raceStopRequested;
    std::uint8_t& progressSuppressed = raceSuppressProgress;
    std::uint8_t& smartMode = raceSmartMode;
    std::uint8_t& paused = raceReplay.get<std::uint8_t, 0x98>();
    float& currentTime = raceReplay.get<float, 0x9c>();
    float& otherTime = raceReplay.get<float, 0xa0>();
    ScoreNativeTable<NativeReplaySmartStep>& smartSequence =
        raceReplay.get<ScoreNativeTable<NativeReplaySmartStep>, 0x70>();
    GameReplayLuaServices services;
    bool active = false;
    bool retired = false;
    ExitTicket* ticket = nullptr;

    GameReplayLuaState View() noexcept {
        return {stopRequested, progressSuppressed, smartMode, paused,
            currentTime, otherTime, renderTimeScale, smartSequence};
    }

    Storage(GameProcessFoundation& memory, float& timeScale,
        ScoreReplayServices& replay, ScoreRoadGeometry& roads)
        : foundation(memory), renderTimeScale(timeScale), services(View(), replay, roads) {
        //Inline ReplayScene ctor0050ED58..0050ED6F captures [009B6A30]
        //directly, zeros entries/count/capacity and writes captured allocator.
        //No scene methods, camera or controller array is fabricated here.
        smartSequence.initialize(foundation.Bridge().ScoreAllocator());
        auto entry = std::make_unique<ExitTicket>();
        entry->owner = this;
        const auto exits = foundation.Exits();
        exits.add(exits.context, &Storage::Exit, entry.get());
        ticket = entry.release();
    }

    ~Storage() {
        Destroy();
        if (ticket) ticket->owner = nullptr;
    }

    static void Exit(void* context) {
        std::unique_ptr<ExitTicket> entry(static_cast<ExitTicket*>(context));
        if (entry->owner) {
            auto& owner = *entry->owner;
            owner.ticket = nullptr;
            owner.Destroy();
        }
    }

    void Destroy() {
        if (retired) return;
        services.Deactivate();
        active = false;
        if (canonicalActive == this) canonicalActive = nullptr;
        ReleaseSmartSequence();
        retired = true;
    }

    void ReleaseSmartSequence() {
        if (smartSequence.entries)
            smartSequence.allocator->methods->release(smartSequence.allocator, smartSequence.entries);
        smartSequence.entries = nullptr;
        smartSequence.count = smartSequence.capacity = 0;
    }
};
GameProcessReplayLua::Storage* GameProcessReplayLua::Storage::canonicalActive = nullptr;

GameProcessReplayLua::GameProcessReplayLua(GameProcessFoundation& foundation,
    float& timeScale, ScoreReplayServices& replay, ScoreRoadGeometry& roads)
    : storage_(std::make_unique<Storage>(foundation, timeScale, replay, roads)) {}

GameProcessReplayLua::~GameProcessReplayLua() = default;

void GameProcessReplayLua::Activate() {
    if (storage_->retired)
        throw std::logic_error("Native replay Lua storage has already been destroyed");
    if (Storage::canonicalActive && Storage::canonicalActive != storage_.get())
        throw std::logic_error("Another canonical replay Lua storage owner is already active");
    storage_->services.Activate();
    storage_->active = true;
    Storage::canonicalActive = storage_.get();
}

void GameProcessReplayLua::Shutdown() { storage_->Destroy(); }
void GameProcessReplayLua::ReleaseActiveSmartSequence() {
    if (auto* owner=Storage::canonicalActive)
        owner->ReleaseSmartSequence();
}
bool GameProcessReplayLua::Active() const noexcept { return storage_->active && !storage_->retired; }
GameReplayLuaState GameProcessReplayLua::State() {
    if (storage_->retired)
        throw std::logic_error("Native replay Lua state cannot be borrowed after destruction");
    return storage_->View();
}
GameReplayLuaServices& GameProcessReplayLua::Services() {
    Activate();
    return storage_->services;
}
}
