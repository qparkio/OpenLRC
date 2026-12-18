#pragma once
#include "integration/GameActorEngine.h"
#include "include/native_dx9_driver_dispatch.h"
#include "game/GameVehicleSceneServices.h"
#include "game/GameVehiclePhysicsWorld.h"
#include "game/GameModeRoutines.h"
#include "game/ScorePresentation.h"
#include "integration/GameLuaStrings.h"

namespace {
namespace traffic {
TrafficCarController* __fastcall createTrafficController(TrafficCarController* controller, void*, NativeScoreVehicle* car) {
    createCarPlayer(&controller->player, nullptr, car, nullptr, 1);
    writeMember(controller, 0, lrcVt_009bc038);
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    controller->previousPositions.initialize(heap);
    controller->previousVelocities.initialize(heap);
    controller->active = 0;
    controller->command = {};
    auto& cmd = controller->command;
    cmd.throttle = 1;
    cmd.transform = raceWorldTransform.get<NativeScoreTransform, 0xe8>();
    std::fill_n(cmd.transform.columns + 9, 3, 0.f);
    return controller;
}
struct BonusState {
    TrafficModelView model;
    float timers[8];
    int handles[8];
};
void __fastcall setBonus(BonusState* self, void*, int id, Byte enabled, float value) {
    if (id < 0 || id >= 8) return;
    if (!enabled) {
        self->timers[id] = -1;
        return;
    }
    auto* owner = self->model.vehicle->gameOwner;
    if (id == 7) {
        if (!owner || !owner->player) return;
        owner->scorePaused = owner->resetRequested = 1;
        owner->player->raceStatus = 3;
        owner->player->penaltyCharge = value;
    } else if (id > 0) {
        if (owner && owner->player == lrc_score_players::getLocalPlayer() && self->timers[id] < 0) {
            auto* script = lrc::game::GameMenuScript();
            self->handles[id] = lrc::game::ScoreScriptBridge(script).AddHudBonus(id, value, 0);
        }
        self->timers[id] = value;
    }
}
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
NativeGarageVisualResource* visual(const TrafficCarView* car) {
    auto* setup = readMember<NativeGarageVisualSetup*>(car->vehicle, 0x230);
    return setup ? setup->resource : nullptr;
}
void __fastcall paintBody(TrafficCarView* car, void*, Word color) {
    auto* resource = visual(car);
    if (!resource || !resource->paint) return;
    {
        lrc::game::GameLuaString body("Body");
        lrc::game::GameGarageVisualServices::Required().Tint(*resource->paint, body.value, color);
    }
    uploadRacePaint(resource->paint);
}
void __fastcall signal(TrafficCarView* car, void*, const char* name, Byte enabled) {
    if (!name || !visual(car)) return;
    static constexpr const char* names[] = {
        "stopsignal", "backsignal", "headlight", "leftsignal", "rightsignal", "alarm", "alarm2"
    };
    for (int i = 0; i < 7; ++i) {
        if (std::strcmp(name, names[i])) continue;
        auto* sink = car->vehicle->resetEventSink;
        if (sink) sink->methods->emit(sink, i, enabled);
        return;
    }
}
Byte __fastcall partVisible(TrafficCarView* car, void*, const char* name) {
    auto* resource = visual(car);
    if (!resource || !resource->controller) return 0;
    auto* control = resource->controller;
    using Find = int (__thiscall*)(NativeGarageMaterialController*, const NativeScoreString*);
    using Test = Byte (__thiscall*)(NativeGarageMaterialController*, int);
    int index;
    {
        lrc::game::GameLuaString part(name);
        index = guiMethod<Find>(control, 0x50)(control, &part.value);
    }
    return index >= 0 && guiMethod<Test>(control, 0x34)(control, index)
                      && guiMethod<Test>(control, 0x38)(control, index);
}
const float* wheelCenter(const NativeScoreVehicle& car, bool front, int skip = 0) {
    const auto* wheels = reinterpret_cast<const NativePhysicalSceneWheel*>(car.wheels);
    for (int i = 0; i < car.wheelCount; ++i) {
        const auto& wheel = wheels[i];
        if ((wheel.flag116 != 0) != front) continue;
        if (skip > 0) { --skip; continue; }
        return car.segments[wheel.segmentIndex].localTransform.columns + 9;
    }
    return nullptr;
}
double distance(const float* a, const float* b) {
    const double x = double(b[0]) - a[0], y = double(b[1]) - a[1], z = double(b[2]) - a[2];
    return std::sqrt(x*x+y*y+z*z);
}
double __fastcall wheelbase(const TrafficCarView* self) {
    auto& car = *self->vehicle;
    const auto* rear = wheelCenter(car, false);
    if (!rear) return 0;
    const auto* front = wheelCenter(car, true);
    constexpr float origin[3]{};
    return distance(front ? front : origin, rear);
}
double __fastcall trackWidth(const TrafficCarView* self) {
    auto& car = *self->vehicle;
    const auto* second = wheelCenter(car, true, 1);
    return second ? distance(wheelCenter(car, true), second) : 0;
}
void __fastcall registerActiveTrafficVehicle(NativeScoreVehicle* car) {
    lrc::game::GamePlayerCarServices::Required().RegisterActiveVehicle(car);
}
void __fastcall setActive(TrafficCarView* self, void*, Byte enabled) {
    using Active = Byte (__thiscall*)(TrafficCarView*);
    if (guiMethod<Active>(self, 0x5c)(self) == enabled) return;
    auto* car = self->vehicle;
    if (!enabled) {
        const NativeScoreVector parking{1000,10000,1000};
        lrc::game::PlacePhysicalVehicle(car, nullptr, &parking);
        return;
    }
    car->flags250 &= ~0x10000u;
    auto& list = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    for (int i = 0; i < list.count; ++i) {
        if (list.entries[i] != car) continue;
        list.erase(i);
        break;
    }
    registerActiveTrafficVehicle(car);
    lrc::game::RecomputePhysicalVehicle(car);
}
struct Binding { Word value, key; };
struct Registry {
    void** methods;
    ScoreNativeTable<TrafficModelView*> groups[4];
    Byte reserved44[0x10];
    ScoreNativeTable<Binding> bindings;
};
struct Selection {
    void** methods;
    ScoreNativeTable<TrafficModelView*> entries;
};
static_assert(offsetof(Registry, bindings) == 0x54 && sizeof(Selection) == 0x14);
struct Actor {
    void** methods;
    NativeGamePlayerActor* character;
    Word type;
    Byte active, padding[3];
    Word color;
};
static_assert(sizeof(Actor) == 0x14);

template<Word Type>
Actor* __fastcall createActor(Registry* self, void*, const char* name, const NativeScoreVector* position) {
    auto* instance = lrc::game::CreateGameEngineCharacter();
    if (!instance) return nullptr;
    auto* actor = &instance->actor;
    if (!actor->methods->load(actor, name, 0, 1)) {
        actor->methods->release(actor);
        return nullptr;
    }
    const auto& transform = raceWorldTransform.get<NativeScoreTransform, 0xe8>();
    actor->methods->setTransform(actor, &transform);
    actor->methods->setPosition(actor, position);
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    auto* handle = static_cast<Actor*>(heap->methods->allocate(heap, sizeof(Actor)));
    if (!handle) {
        actor->methods->release(actor);
        return nullptr;
    }
    *handle = {lrcVt_009bc3e0, actor, Type, 0, {}, 0};
    if (self->groups[0].append(reinterpret_cast<TrafficModelView*>(handle)) < 0) {
        heap->methods->release(heap, handle);
        actor->methods->release(actor);
        return nullptr;
    }
    actor_callbacks::applyTrafficLight(actor);
    return handle;
}
Word __fastcall visibleSphere(void*, void*, const NativeScoreVector* center, float radius) {
    namespace dx = dagor_native::dx9;
    auto* driver = raceEditor.get<dx::InitializingDriver*, 0x300c>();
    dx::MatrixTransform transform;
    float extents[4];
    dx::Methods(*driver).GetWorldViewProjection(driver, &transform, extents);
    const auto* m = transform.value;
    auto project = [&](int i) {
        return double(m[i])*center->x + m[12+i] + double(m[4+i])*center->y + double(m[8+i])*center->z;
    };
    const double z = project(2), dz = double(extents[2])*radius;
    if (!(z + dz > 0)) return 0;
    const double w = project(3), dw = double(extents[3])*radius;
    if (z - dz > w - dw) return 0;
    const double x = project(0), dxRadius = double(extents[0])*radius;
    if (!(x + dxRadius > -(w + dw)) || double(float(x)) - dxRadius > w + dw) return 0;
    const double y = project(1), dyRadius = double(extents[1])*radius;
    return y + dyRadius > float(-(w + dw)) && double(float(y)) - dyRadius <= w + dw;
}
Selection* __fastcall select(Registry* self, void*, int mask) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    auto* result = static_cast<Selection*>(heap->methods->allocate(heap, sizeof(Selection)));
    if (!result) return nullptr;
    result->methods = lrcVt_009bc3d4;
    result->entries.initialize(raceEditor.get<NativeScoreAllocator*, 0x4430>());
    constexpr int groups[] = {0x30, 6, 1, 8};
    try {
        for (int i = 0; i < 4; ++i) {
            if (!(groups[i] & mask)) continue;
            const auto& group = self->groups[i];
            for (int j = 0; j < group.count; ++j) {
                auto* item = group.entries[j];
                if (i < 2 && !(item->type & mask)) continue;
                if (result->entries.append(item) < 0) throw std::bad_alloc();
            }
        }
        return result;
    } catch (...) {
        result->entries.release();
        heap->methods->release(heap, result);
        throw;
    }
}
void __fastcall bind(Registry* self, void*, Word value, Word key) {
    auto& list = self->bindings;
    for (int i = 0; i < list.count; ++i) {
        if (list.entries[i].key == key) {
            list.entries[i].value = value;
            return;
        }
    }
    if (list.append({value, key}) < 0) throw std::bad_alloc();
}
void __fastcall unbind(Registry* self, void*, Word key) {
    auto& list = self->bindings;
    for (int i = list.count - 1; i >= 0; --i)
        if (list.entries[i].key == key) list.erase(i);
}
} // namespace traffic
using traffic::refreshTrafficBonus;
} // namespace
