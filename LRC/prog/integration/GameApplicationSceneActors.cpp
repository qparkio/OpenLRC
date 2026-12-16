#include "GameApplicationSceneCalls.h"
#include "../lifted/Lifted_race.h"
#include "GameActorEngine.h"
#include "GameReplayLua.h"
#include "GameState.h"
#include "game/GamePlayerActors.h"
#include "game/GameCarPlayer.h"
#include "game/GameRendererRoutines.h"
#include "game/ReplaySampling.h"

namespace lrc::game {

namespace {
// Actor callbacks can resize the registry. Read both count and entries again
// after every call and leave holes in the registration order intact.
template<class Action>
void forVisibleActors(Action action) {
    auto& actors = GamePlayerActorServices::Required().actors;
    for (std::int32_t index = 0; index < actors.count; ++index) {
        auto* actor = actors.entries[index];
        if (actor && reinterpret_cast<NativeGameActorStorage*>(actor)->visible)
            action(actor);
    }
}

void updateDriverVisibility() {
    using Active = std::uint8_t (__thiscall*)(NativeScoreVehicle*);
    for (std::int32_t n = 0; n < lrc_score_players::getActivePlayerCount(); ++n) {
        auto* player = lrc_score_players::getActivePlayer(n);
        auto* vehicle = player ? PhysicalPlayerVehicle(player) : nullptr;
        if (!vehicle || !vehicle->driver) continue;
        auto active = reinterpret_cast<Active>(vehicle->methods->unknown80[0]);
        if (!active(vehicle) || vehicle->resetting) {
            auto* driver = vehicle->driver;
            driver->methods->setVisible(driver, 0);
        }
    }
}
}

void __stdcall AdvanceSceneActors(float seconds) { // 00426a98
    forVisibleActors([seconds](NativeGamePlayerActor* actor) {
        actor->methods->advance(actor, seconds);
    });
}

void __fastcall PrepareSceneActors(std::int32_t milliseconds) { // 00426ad8
    UpdateActorFrustum();
    forVisibleActors([milliseconds](NativeGamePlayerActor* actor) {
        actor->methods->prepare(actor, milliseconds);
    });
}

void DrawSceneActorsOpaque() { // 00426b20
    EngineBeginRenderCall0064d138();
    updateDriverVisibility();
    forVisibleActors([](NativeGamePlayerActor* actor) {
        actor->methods->submit(actor, 0x3f800000u); // full opacity
    });
    EngineEndRenderCall0064d7ec();
}

void DrawSceneActorsTransparent() { // 00426bc4
    EngineBeginRenderCall0064d138();
    forVisibleActors([](NativeGamePlayerActor* actor) {
        actor->methods->secondaryRender(actor, 0x3f800000u);
    });
    EngineEndRenderCall0064d7ec();
}

// Original scene-resource frame chain. The traffic DLL is initialized at race
// entry; its native0040442c update is what activates and advances pooled cars.
__declspec(naked) void __stdcall AdvanceGameSceneResources(float) {
    __asm jmp lrcFn_0040442c
}
struct TrafficPedestrian {
    void** methods;
    NativeGamePlayerActor* actor;
    std::uint32_t field08;
    std::uint8_t hidden, padding[3];
    float elapsed;
};
struct MovingTrafficActor {
    float elapsed;
    NativeGamePlayerActor* actor;
    NativeScoreVector velocity;
    float remaining;
};
static_assert(offsetof(TrafficPedestrian, elapsed) == 0x10);
static_assert(sizeof(MovingTrafficActor) == 0x18);

namespace {
struct TrafficScene {
    void** methods;
    ScoreNativeTable<TrafficPedestrian*> pedestrians;
    std::uint8_t otherLists[0x30];
    ScoreNativeTable<MovingTrafficActor> moving;
};
static_assert(offsetof(TrafficScene, moving) == 0x44);

TrafficScene* trafficScene() {
    return raceProcess.get<void*>() ? raceProcess.get<TrafficScene*, 0x1c>() : nullptr;
}

template<class Action>
void visitTrafficActors(Action action) {
    // Advancing an actor can resize the host table or release the host.
    for (int index = 0; ; ++index) {
        auto* host = trafficScene();
        if (!host || index >= host->pedestrians.count) break;
        const auto* pedestrian = host->pedestrians.entries[index];
        if (pedestrian && !pedestrian->hidden && pedestrian->actor) action(pedestrian->actor);
    }
    for (int index = 0; ; ++index) {
        auto* host = trafficScene();
        if (!host || index >= host->moving.count) break;
        if (auto* actor = host->moving.entries[index].actor) action(actor);
    }
}
}

void __fastcall AdvanceTrafficPedestrian(TrafficPedestrian* person, void*, float dt) { // 00405810
    person->elapsed += dt;
    if (person->elapsed > 0.04f) {
        person->actor->methods->advance(person->actor, person->elapsed);
        person->elapsed = 0;
    }
}

void __fastcall AdvanceMovingTrafficActor(MovingTrafficActor* item, void*, float dt) { // 00405848
    item->elapsed += dt;
    if (item->elapsed > 0.05f) {
        item->actor->methods->advance(item->actor, item->elapsed);
        item->elapsed = 0;
    }
    NativeScoreTransform pose;
    item->actor->methods->getTransform(item->actor, &pose);
    pose.columns[9] += dt * item->velocity.x;
    pose.columns[10] += dt * item->velocity.y;
    pose.columns[11] += dt * item->velocity.z;
    item->actor->methods->setTransform(item->actor, &pose);
    item->remaining -= dt;
}

void __fastcall PrepareGameSceneResources(std::int32_t milliseconds) { // 004058ec
    visitTrafficActors([milliseconds](NativeGamePlayerActor* actor) {
        actor->methods->prepare(actor, milliseconds);
    });
}

void DrawGameSceneResourcesOpaque() { // 00405984
    if (!trafficScene()) return;
    EngineBeginRenderCall0064d138();
    visitTrafficActors([](NativeGamePlayerActor* actor) {
        actor->methods->submit(actor, 0x3f800000u);
    });
    EngineEndRenderCall0064d7ec();
}

void DrawGameSceneResourcesTransparent() { // 00405a30
    if (!trafficScene()) return;
    EngineBeginRenderCall0064d138();
    SetSceneLineTransform(&raceWorldTransform.get<NativeScoreTransform, 0xe8>());
    visitTrafficActors([](NativeGamePlayerActor* actor) {
        actor->methods->secondaryRender(actor, 0x3f800000u);
    });
    using DrawTraffic = void (__cdecl*)();
    if (auto draw = raceProcess.get<DrawTraffic, 0x14>()) draw();
    EngineEndRenderCall0064d7ec();
}

NativeScoreVector* __fastcall ReplayVehicleVelocity(NativeScoreVector* output,
    NativeScoreVehicle* vehicle) { // 0050d2bc
    if (!output) return nullptr;
    auto& replay = ScoreReplayServices::Required();
    const auto& state = replay.NativeState();
    const auto frame = state.currentFrame;
    if (frame <= 0 || !vehicle || !state.storage || GameReplayLuaServices::Required().state.paused) {
        *output = {};
        return output;
    }
    const auto key = vehicle->replayParameter;
    const auto current = replay.Sample(frame, vehicle, key)->velocity;
    const auto previous = replay.Sample(frame - 1, vehicle, key)->velocity;
    *output = InterpolateReplayVelocity(previous, current, state.interpolation);
    return output;
}

}
