#include "GameApplicationSceneCalls.h"
#include "GameRaceTraffic.h"
#include "game/GameVehicleSceneServices.h"
#include "game/GameModeRoutines.h"
#include <cmath>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lua.h"
}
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
    for (std::int32_t n = 0; n < lrc_score_players::getActivePlayerCount(); ++n) {
        auto* player = lrc_score_players::getActivePlayer(n);
        auto* vehicle = player ? PhysicalPlayerVehicle(player) : nullptr;
        if (!vehicle || !vehicle->driver) continue;
        if (!vehicle->methods->visible(vehicle) || vehicle->resetting) {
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

namespace {
void __fastcall refreshTrafficBonus(int handle, int value, int count) {
    auto* script = lrc::game::GameMenuScript();
    if (!script) return;
    lua_getglobal(script, "refreshHudBonus");
    if (lua_type(script, -1) == LUA_TNIL) {
        lua_pop(script, 1);
        return;
    }
    lua_pushnumber(script, handle);
    lua_pushnumber(script, value);
    lua_pushnumber(script, count);
    lua_call(script, 3, 0);
}

// A stationary pedestrian is the zero-length case of a swept sphere.
// Project its center onto the finite vehicle capsule after the AABB test.
bool touchesVehicle(const NativeReplaySegment& body, const NativeScoreVector& p) {
    constexpr float radius = .5f;
    const auto overlaps = [radius](float x, float lo, float hi) {
        return x - radius <= hi && x + radius >= lo;
    };
    const auto& lo = body.capsule.minimum;
    const auto& hi = body.capsule.maximum;
    if (!overlaps(p.x, lo.x, hi.x) || !overlaps(p.y, lo.y, hi.y) || !overlaps(p.z, lo.z, hi.z)) return false;
    const auto& origin = body.capsule.firstCopy;
    const auto& axis = body.capsule.normalizedDisplacement;
    const double x = double(p.x)-origin.x, y = double(p.y)-origin.y, z = double(p.z)-origin.z;
    const float projection = float(x*axis.x + y*axis.y + z*axis.z);
    const double t = projection < 0 ? 0 : projection > body.capsule.length ? body.capsule.length : projection;
    const double dx = p.x - (origin.x + t*axis.x);
    const double dy = p.y - (origin.y + t*axis.y);
    const double dz = p.z - (origin.z + t*axis.z);
    return std::sqrt(dx*dx + dy*dy + dz*dz) < double(body.capsule.radius) + radius;
}

NativeScoreVector impactVelocity(const NativeScoreVehicle& car, const NativeScoreVector& p) {
    const double x = double(p.x)-car.position.x, y = double(p.y)-car.position.y, z = double(p.z)-car.position.z;
    const double distance = std::sqrt(x*x + y*y + z*z);
    if (!distance) return {};
    const auto& v = car.velocity;
    const double speed = std::sqrt(double(v.z)*v.z + (double(v.y)*v.y + double(v.x)*v.x));
    return {float(float(x/distance)*speed), 0, float(float(float(z)/distance)*speed)};
}

NativeScoreVector turnAfterImpact(NativeScoreTransform& pose, NativeScoreVector direction) {
    const double magnitude = std::sqrt(double(direction.x)*direction.x + double(direction.z)*direction.z);
    const float x = magnitude ? float(direction.x / magnitude) : 0;
    const float z = magnitude ? float(direction.z / magnitude) : 0;
    const double length = std::sqrt(double(x)*x + double(z)*z);
    const float rightX = length ? float(z/length) : 0;
    const float rightZ = length ? float(-x/length) : 0;

    raceAnimationRandom = raceAnimationRandom * 1103515245u + 12345u;
    const int value = int((raceAnimationRandom >> 16) & 32767) * 2 - 32768;
    const double angle = double(value) / 32768 * 3.1415927f * .25;
    const double c = std::cos(angle), s = std::sin(angle);
    auto* m = pose.columns;
    m[0] = float(rightX*c + x*s);
    m[1] = 0;
    m[2] = float(rightZ*c + z*s);
    m[3] = 0;
    m[4] = 1;
    m[5] = 0;
    m[6] = float(x*c - rightX*s);
    m[7] = 0;
    m[8] = float(z*c - rightZ*s);
    const float vx = .1f*direction.x, vz = .1f*direction.z;
    return {float(double(float(c))*vx - double(float(s))*vz), 0, float(double(float(s))*vx + double(float(c))*vz)};
}

void copyAnimation(NativeGamePlayerActor* from, NativeGamePlayerActor* to) {
    using State = NativeActorAnimationState;
    using Capture = void* (__thiscall*)(State*);
    using Transfer = void (__thiscall*)(State*, void*);
    auto* source = from->methods->animationState(from);
    auto* saved = reinterpret_cast<Capture>(traffic::field<void**>(source, 0)[0x48/4])(source);
    auto* dest = to->methods->animationState(to);
    reinterpret_cast<Transfer>(traffic::field<void**>(dest, 0)[0x4c/4])(dest, saved);
    source = from->methods->animationState(from);
    reinterpret_cast<Transfer>(traffic::field<void**>(source, 0)[0x50/4])(source, saved);
    auto* director = to->methods->animationDirector(to);
    director->methods->setState(director, director->methods->findState(director, "death"));
}

void handleImpact(TrafficScene& scene, TrafficPedestrian& person, traffic::PlayerVehicle& car,
                  const NativeScoreVector& position) {
    const auto velocity = impactVelocity(*car.vehicle, position);
    using Show = void (__thiscall*)(TrafficPedestrian*, int);
    reinterpret_cast<Show>(person.methods[4])(&person, 0);
    auto* actor = person.actor->methods->clone(person.actor, 1);
    NativeScoreVector location;
    actor->methods->getPosition(actor, &location);
    NativeVehicleSceneLightOutput light{};
    QueryVehicleSceneLighting(&location, &light);
    for (float& channel : light.values) channel *= 2;
    actor->methods->setPresentation(actor, reinterpret_cast<NativeActorPresentationData*>(&light));
    copyAnimation(person.actor, actor);
    NativeScoreTransform pose;
    actor->methods->getTransform(actor, &pose);
    const auto motion = turnAfterImpact(pose, velocity);
    actor->methods->setTransform(actor, &pose);
    scene.moving.append({0, actor, motion, 3});
    using Notify = int (__cdecl*)(int, void*);
    if (auto notify = raceProcess.get<Notify, 0x18>()) notify(0, &car);
}

void showBonuses(traffic::PlayerVehicle& car) {
    const auto* owner = car.vehicle->gameOwner;
    if (!owner || owner->player != lrc_score_players::getLocalPlayer()) return;
    for (int i = 0; i < 8; ++i)
        if (car.timers[i] >= 0) refreshTrafficBonus(car.handles[i], int(car.timers[i]), 0);
}
} // namespace

void __stdcall AdvanceGameSceneResources(float dt) {
    if (!trafficScene() || raceVehiclePhysics.get<std::uint8_t, 8>()) return;
    for (int i = 0; ; ++i) {
        auto* scene = trafficScene();
        if (!scene || i >= scene->pedestrians.count) break;
        AdvanceTrafficPedestrian(scene->pedestrians.entries[i], nullptr, dt);
    }
    auto* scene = trafficScene();
    if (!scene) return;
    for (int i = scene->moving.count-1; i >= 0; --i) {
        auto& item = scene->moving.entries[i];
        AdvanceMovingTrafficActor(&item, nullptr, dt);
        if (item.remaining < 0) {
            item.actor->methods->release(item.actor);
            scene->moving.erase(i);
        }
    }

    for (int i = 0; ; ++i) {
        auto* host = traffic::current();
        if (!host || i >= host->objects.count) break;
        auto& car = *static_cast<traffic::PlayerVehicle*>(host->objects.entries[i]);
        if (!car.vehicle) continue;
        showBonuses(car);
        for (int j = 0; ; ++j) {
            scene = trafficScene();
            if (!scene || j >= scene->pedestrians.count) break;
            auto* person = scene->pedestrians.entries[j];
            using Active = std::uint8_t (__thiscall*)(TrafficPedestrian*);
            if (person->field08 != 16 || !reinterpret_cast<Active>(person->methods[5])(person)) continue;
            NativeScoreVector position;
            person->actor->methods->evaluatePosition(person->actor, &position, 0);
            const auto* shape = VehicleSelectedSegment(car.vehicle);
            if (shape && touchesVehicle(*shape, position)) handleImpact(*scene, *person, car, position);
        }
    }
    if (auto act = raceProcess.get<void (__cdecl*)(float), 0xc>()) act(dt);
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
