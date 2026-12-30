#include <cstdio>
#include "GameDynamicActors.h"
#include "GameActorEngine.h"
#include "GameFoundationBridge.h"
#include "game/GamePlayerActors.h"
#include "game/GameVehicleFactory.h"
#include <new>
#include <cmath>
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
namespace {
void loadMarker(NativeGameDynamicActorEntry& entry, const char* resource) {
    auto* character = CreateGameEngineCharacter();
    if (!character) return;
    auto* actor = &character->actor;
    entry.actor = actor;
    if (!(actor->methods->load(actor, resource, 0, 1) & 0xff)) {
        entry.actor = nullptr;
        actor->methods->release(actor);
        return;
    }
    auto* director = actor->methods->animationDirector(actor);
    auto* lookup = actor->methods->animationDirector(actor);
    if (director && lookup) {
        const auto idle = lookup->methods->findState(lookup, "idle");
        director->methods->setState(director, idle);
    }
}

enum class MarkerType { Checkpoint, Finish };

NativeScoreVector groundMarker(NativeScoreVector position, MarkerType type) {
    const NativeScoreVector down{0, -1, 0};
    float distance = 10;
    std::int32_t material = -1;
    if (TracePhysicalGround(&position, &down, &distance, &material)) {
        // The finish applies the complete vertical offset to the pose. Keep the
        // two evaluation orders distinct even at single-precision x87 settings.
        position.y = type == MarkerType::Finish
            ? float((.5 - distance) + position.y)
            : float(double(position.y) + .5 - distance);
    }
    return position;
}

NativeScoreVector checkpointMarker(NativeCarPlayerPathRegistry* paths, int index) {
    NativeScoreVector center;
    WriteGameCarCheckpointCenter(paths, nullptr, &center, index);
    const int waypoint = FindGameCarPathWaypoint(paths, nullptr, &center);
    if (waypoint >= 0 && waypoint < paths->waypoints.count) {
        const auto& position = paths->waypoints.entries[waypoint].position;
        if (InsideCarCheckpoint(paths->checkpoints.entries[index], position))
            return groundMarker(position, MarkerType::Checkpoint);
    }
    return groundMarker(center, MarkerType::Checkpoint);
}

struct Direction {
    double x, y, z;
    double squared() const { return x*x + y*y + z*z; }
    Direction unit() const {
        const auto length = std::sqrt(squared());
        return length > 0 ? Direction{x/length, y/length, z/length} : Direction{};
    }
    NativeScoreVector stored() const { return {float(x), float(y), float(z)}; }
};

NativeScoreTransform finishMarker(NativeScorePath* path) {
    NativeScoreVector first, a, last, b;
    const auto end = path->segments.count - 1;
    WriteGameCarPathPosition(path, nullptr, &first, 0, 0);
    WriteGameCarPathTangent(path, nullptr, &a, 0, 0);
    WriteGameCarPathPosition(path, nullptr, &last, end, path->length);
    WriteGameCarPathTangent(path, nullptr, &b, end, path->length);
    const auto start = Direction{a.x, a.y, a.z}.unit().stored();
    const auto finish = Direction{b.x, b.y, b.z}.unit();
    const Direction delta{double(first.x)-last.x, double(first.y)-last.y, double(first.z)-last.z};
    const double alignment = start.x*finish.x + start.y*finish.y + start.z*finish.z;
    NativeScoreVector forward;
    auto position = last;
    // Join the endpoints of a circuit only when the tangents agree.
    if (delta.squared() < 100 && alignment > 0) {
        const Direction average{(double(first.x)+last.x)*.5, (double(first.y)+last.y)*.5,
                                (double(first.z)+last.z)*.5};
        position = average.stored();
        const Direction along{(start.x+finish.x)*.5, (start.y+finish.y)*.5, (start.z+finish.z)*.5};
        const auto length = std::sqrt(along.squared());
        const auto stored = along.stored();
        forward = {float(stored.x/length), float(stored.y/length), float(stored.z/length)};
    } else {
        forward = finish.unit().stored();
    }
    position = groundMarker(position, MarkerType::Finish);
    return {{forward.z, 0, -forward.x, 0, 1, 0, forward.x, forward.y, forward.z,
             position.x, position.y, position.z}};
}
} // namespace

void InitializeCheckpointActors() {
    auto& state = GameDynamicActorServices::Required().state;
    state.elapsed = 0;
    if (state.actors.count || state.finishActor) ClearCheckpointActors();
    auto* player = lrc_score_players::getLocalPlayer();
    if (!player) return;
    auto* paths = CurrentGameCarPlayerPaths();
    if (!paths) return;
    try {
        auto& actors = state.actors;
        for (int i = 0; i < paths->checkpoints.count; ++i) {
            if (actors.append(NativeGameDynamicActorEntry{}) < 0) throw std::bad_alloc();
            auto& marker = actors.entries[i];
            loadMarker(marker, "resources/characters/checkpoint.anim.blk");
            if (auto* actor = marker.actor) {
                const auto position = checkpointMarker(paths, i);
                actor->methods->setPosition(actor, &position);
            }
        }
        if (actors.count || !player->liveCar) return;
        auto* path = GameCarPlayerStorage(player->liveCar)->path;
        if (!path || !path->segments.count) return;
        auto* heap = GameFoundationBridge::Required().TemporaryAllocator();
        if (!heap) throw std::bad_alloc();
        auto* storage = heap->methods->allocate(heap, sizeof(NativeGameDynamicActorEntry));
        if (!storage) throw std::bad_alloc();
        state.finishActor = new(storage) NativeGameDynamicActorEntry{};
        loadMarker(*state.finishActor, "resources/characters/finish_line.anim.blk");
        if (auto* actor = state.finishActor->actor) {
            const auto pose = finishMarker(path);
            actor->methods->setTransform(actor, &pose);
        } else {
            ClearCheckpointActors();
        }
    } catch (...) {
        ClearCheckpointActors();
        throw;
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
        if (!entry.actor) { entry.enabled = 0; continue; }
        entry.enabled = paths->orderedCheckpoints
            ? static_cast<std::uint8_t>(i == car->rankingCounter)
            : static_cast<std::uint8_t>(car->visitedCheckpoints.entries[i] == 0);
        if (entry.enabled) {
            auto* actor = entry.actor;
            actor->methods->advance(actor, state.elapsed);
        }
    }
    if (state.finishActor) {
        state.finishActor->enabled = 0;
        if (NativeTrackCatalog().getCurrentRace() && !car->scorePaused) {
            auto* race = NativeTrackCatalog().getCurrentRace();
            if ((race->laps <= 0 || race->laps == car->currentLap) && car->path &&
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
