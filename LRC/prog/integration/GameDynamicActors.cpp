#include <cstdio>
#include "GameDynamicActors.h"
#include "game/GameCarPlayerPaths.h"
#include "game/GameRendererRoutines.h"
#include "game/LadaGameMode.h"
#include "game/TrackInfo.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameDynamicActorServices* activeDynamicActors;
const float nativeUpdateInterval = 0.1f; //008f9540
const float nativeHalf = 0.5f; //008f9544
const float nativeFinishOffset = -3.0f; //008f9548

bool accumulateElapsed(float& elapsed, float deltaTime) {
    auto* storedElapsed = &elapsed;
    std::uint8_t advance;
    //00407235 uses FST before comparing the still-extended sum. JBE also
    //skips unordered values; a comparison of the stored float changes it.
    __asm {
        mov edx, storedElapsed
        fld dword ptr [edx]
        fadd dword ptr [deltaTime]
        fst dword ptr [edx]
        fcomp dword ptr [nativeUpdateInterval]
        fnstsw ax
        sahf
        seta advance
    }
    return advance != 0;
}
bool finishPathWindow(float pathLength, float parameter) {
    std::uint8_t accepted = 0;
    //0040730b retains pathLength and parameter through both comparisons. The
    //two JNC branches deliberately accept the original unordered CF result.
    __asm {
        fld dword ptr [pathLength]
        fld dword ptr [parameter]
        fld dword ptr [nativeHalf]
        fmul st(0), st(2)
        fcomp st(1)
        fnstsw ax
        sahf
        jnc outsideFirstHalf
        fld dword ptr [nativeFinishOffset]
        faddp st(2), st(0)
        fcompp
        fnstsw ax
        sahf
        setb accepted
        jmp finishedPathWindow
    outsideFirstHalf:
        fstp st(0)
        fstp st(0)
    finishedPathWindow:
    }
    return accepted != 0;
}
void drawDynamicActors(bool transparent) {
    auto& state = GameDynamicActorServices::Required().state;
    if (state.actors.count == 0 && !state.finishActor) return;
    EngineBeginRenderCall0064d138();
    auto count = state.actors.count;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto& entry = state.actors.entries[i];
        if (entry.enabled) {
            auto* actor = entry.actor;
            if (transparent) actor->methods->secondaryRender(actor, 0x3f800000u);
            else actor->methods->submit(actor, 0x3f800000u);
            count = state.actors.count;
        }
    }
    auto* finish = state.finishActor;
    if (finish && finish->enabled) {
        auto* actor = finish->actor;
        if (transparent) actor->methods->secondaryRender(actor, 0x3f800000u);
        else actor->methods->submit(actor, 0x3f800000u);
    }
    EngineEndRenderCall0064d7ec();
}
}
GameDynamicActorServices::~GameDynamicActorServices() { Deactivate(); }
void GameDynamicActorServices::Activate() {
    if (activeDynamicActors && activeDynamicActors != this)
        throw std::logic_error("GameDynamicActorServices already active");
    activeDynamicActors = this;
}
void GameDynamicActorServices::Deactivate() noexcept {
    if (activeDynamicActors == this) activeDynamicActors = nullptr;
}
GameDynamicActorServices& GameDynamicActorServices::Required() {
    if (!activeDynamicActors) throw std::logic_error("GameDynamicActorServices not active");
    return *activeDynamicActors;
}
void ClearCheckpointActors() {
    auto& state = GameDynamicActorServices::Required().state;
    auto& actors = state.actors;
    for (int index = 0; index < actors.count; ++index) {
        if (auto* actor = actors.entries[index].actor) {
            actor->methods->release(actor);
            actors.entries[index].actor = nullptr;
        }
    }
    actors.release();
    if (state.finishActor) {
        if (auto* actor = state.finishActor->actor) actor->methods->release(actor);
        lrc_score_host::releaseAnyMemory(state.finishActor);
        state.finishActor = nullptr;
    }
}
void __stdcall AdvanceGameDynamicScene(float deltaTime) { //004071f8
    //The original repeats the local-player getter, allowing its native lazy
    //initialization at each observed call rather than caching its first result.
    if (!lrc_score_players::getLocalPlayer()) return;
    if (!lrc_score_players::getLocalPlayer()->liveCar) return;
    if (GameModeServices::Required().state.quickRace) return;
    auto* car = GameCarPlayerStorage(lrc_score_players::getLocalPlayer()->liveCar);
    auto& state = GameDynamicActorServices::Required().state;
    if (!accumulateElapsed(state.elapsed, deltaTime)) return;
    auto* paths = CurrentGameCarPlayerPaths();
    for (std::int32_t i = 0; i < state.actors.count; ++i) {
        auto& entry = state.actors.entries[i];
        entry.enabled = paths->orderedCheckpoints
            ? static_cast<std::uint8_t>(i == car->rankingCounter)
            : static_cast<std::uint8_t>(car->table48.entries[i] == 0);
        if (entry.enabled) {
            auto* actor = entry.actor;
            actor->methods->advance(actor, state.elapsed);
        }
    }
    if (state.finishActor) {
        state.finishActor->enabled = 0;
        if (NativeTrackCatalog().getCurrentRace() && !car->scorePaused) {
            auto* race = NativeTrackCatalog().getCurrentRace();
            if ((race->laps <= 0 || race->laps == car->mode38) && car->path &&
                finishPathWindow(car->path->length, car->pathParameter))
                state.finishActor->enabled = 1;
        }
    }
    state.elapsed = 0.0f;
}
void __fastcall PrepareGameDynamicScene(std::int32_t milliseconds) { //00407350
    auto& state = GameDynamicActorServices::Required().state;
    auto count = state.actors.count;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto& entry = state.actors.entries[i];
        if (entry.enabled) {
            auto* actor = entry.actor;
            actor->methods->prepare(actor, static_cast<std::uint32_t>(milliseconds));
            count = state.actors.count;
        }
    }
    auto* finish = state.finishActor;
    if (finish && finish->enabled) {
        auto* actor = finish->actor;
        actor->methods->prepare(actor, static_cast<std::uint32_t>(milliseconds));
    }
}
void DrawGameDynamicSceneOpaque() { drawDynamicActors(false); } //004073b4
void DrawGameDynamicSceneTransparent() { drawDynamicActors(true); } //0040742c
}
