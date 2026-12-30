#pragma once
#include "RaceCameraSettings.h"
#include "integration/GameRaceCameraFactory.h"
#include "foundation.h"
#include "integration/GameActorResources.h"
#include <cstdio>
#include <type_traits>

namespace {
namespace camera_state {
void seedCameraNoise() {
    using Tables = lrc::foundation::MathTables;
    Tables::BuildNoise(0x123456, raceSceneShadows.get<Tables::Mantissas, 0x35c0>(),
        raceSceneShadows.get<Tables::PermutationTable, 0x13c0>(),
        raceSceneShadows.get<Tables::GradientTable, 0x24c0>());
    for (auto& phase : raceEffects.get<float[4], 0x178>()) {
        raceAnimationRandom = raceAnimationRandom * 0x41c64e6du + 0x3039u;
        phase = float((raceAnimationRandom >> 16) & 0x7fff) / 128.f;
    }
}

void initChase(Chase& c) {
    initialize(c.state, lrcVt_009cb414);
    c.clip = c.pathfind = c.rotatable = 1;
    c.rotation[0] = c.rotation[2] = 0;
    c.rotation[1] = c.rotation[3] = 1;
    c.rotateSpeed = .03f;
    c.elasticity = 1;
    c.reverseThreshold = -1.5f;
    c.forwardThreshold = 1.5f;
    c.roll = 0;
    c.velocity = {};
    c.timeDivisor = 10;
    c.friction = {.985f,.984f,.979f};
    c.spring = {300,300,300};
    c.linearSpring = 2.5f;
    c.position = {-5.7f,3};
    c.target = {0,1};
}

struct Average {
    float* samples;
    int size, cursor;
    float total;
};
struct SmoothedFollow {
    State state;
    Byte clip, reserved95[3];
    float collisionRadius;
    Vector friction, spring;
    float directionWeight, minVelocity, maxVelocity, nitroScale;
    Vector nitroOffset;
    ScoreNativeTable<lrc::foundation::Vector4> shakes;
    Average distance;
    float rotation, rotationThreshold;
    Byte active, enabled, pad[2];
    float weight;
    float history[2];
    Vector orbit; // radius, pitch, yaw
    Vector velocity;
    Vector velocityLimit, accelerationLimit, angularVelocityLimit;
    float tiltCosine, turnVelocitySquared;
    float dampingLeft;
    float damping;
    Average horizontal, vertical;
    float angle, scale;
    float clipAdjustment;
    lrc::game::NativeReplaySceneStage* alternate;
    Vector targetOffset, cameraOffset;
};
static_assert(sizeof(SmoothedFollow) == 0x19c && offsetof(SmoothedFollow, vertical) == 0x164);
static_assert(offsetof(SmoothedFollow, orbit) == 0x108);
void initSmoothed(SmoothedFollow& c, NativeScoreAllocator* heap) {
    initialize(c.state, lrcVt_009cb644);
    c.shakes.initialize(heap);
    c.active = 0;
    c.enabled = 1;
    c.weight = 1;
    std::fill_n(c.history, 2, 0.f);
    c.orbit = {};
    c.alternate = nullptr;
    c.damping = .5f;
    c.angle = 0;
    c.scale = 1;
    c.distance = c.horizontal = c.vertical = {};
    for (auto* filter : {&c.distance, &c.horizontal, &c.vertical}) {
        filter->samples = static_cast<float*>(heap->methods->allocate(heap, 5 * sizeof(float)));
        if (!filter->samples) throw std::bad_alloc();
        std::fill_n(filter->samples, 5, 0.f);
        filter->size = 5;
    }
}
using Shakes = ScoreNativeTable<lrc::foundation::Vector4>;
void loadShakes(Shakes& shakes, Settings cfg) {
    for (int i = 0; i < 16; ++i) {
        char key[16];
        std::snprintf(key, sizeof(key), "shake_%d", i);
        if (!cfg.text(key, nullptr)) continue;
        lrc::foundation::Vector4 result, fallback{};
        lrc::game::PhysicalIniSectionPoint4(cfg.section, nullptr, &result, key, &fallback);
        if (shakes.append(result) < 0) throw std::bad_alloc();
    }
}

template<class T>
void loadFollowSettings(T& c, Settings cfg) {
    loadCommon(&c.state, nullptr, cfg.section);
    c.targetOffset = cfg.point("target_offset", {0,1.5f,-1});
    c.cameraOffset = cfg.point("camera_offset", {0,2.5f,-6});
    c.clip = cfg.flag("clip", true);
    c.collisionRadius = float(cfg.real("coll_radius", .25f));
    c.spring = cfg.point("springef", {30000,10000,500000});
    c.friction = cfg.point("vfric", {.2f,.8f,.2f});
    c.rotation = float(cfg.real("rot_k", 0));
    c.rotationThreshold = float(cfg.real("rot_thres", 0));
    loadShakes(c.shakes, cfg);
    c.state.scale = cfg.scale();
}
void __fastcall loadFollow(Follow* camera, void*, const Section* section) {
    Settings cfg{section};
    loadFollowSettings(*camera, cfg);
    camera->targetOffset.x = -camera->targetOffset.x;
    camera->cameraOffset.x = -camera->cameraOffset.x;
    camera->timeDivisor = float(cfg.real("timediv", 10));
    camera->linearSpring = float(cfg.real("linear_spring", 2));
    camera->wheelAngle = float(cfg.real("wheel_angle_k", .2f));
    camera->boundToCar = cfg.flag("bound_to_char", false);
}
void __fastcall loadSmoothed(SmoothedFollow* c, void*, const Section* section) {
    Settings cfg{section};
    loadFollowSettings(*c, cfg);
    c->directionWeight = float(cfg.real("vel_dir_weight", 0));
    c->minVelocity = float(cfg.real("min_usable_vel", 10) / 3.6f);
    c->maxVelocity = float(cfg.real("max_usable_vel", 30) / 3.6f);
    const auto angular = cfg.point("maxWVel", {60,120,0});
    const auto radians = [](float angle) { return float(double(angle)*raceF_3_1415927/180.0); };
    c->angularVelocityLimit = {radians(angular.x),radians(angular.y),radians(angular.z)};
    // maxTeta goes directly to cos. Only the Y/Z components of maxvel
    // and maxacc are expressed in degrees in the source configuration.
    c->tiltCosine = float(std::cos(cfg.real("maxTeta", 45)));
    const double velocity = cfg.real("maxVelForRotY", 20) / 3.6;
    c->turnVelocitySquared = float(velocity*velocity);
    c->damping = float(cfg.real("testTimeMax", .5f));
    auto v = cfg.point("maxvel", {350,90,210});
    auto a = cfg.point("maxacc", {35,30,80});
    c->velocityLimit = {float(v.x * 3.6),radians(v.y),radians(v.z)};
    c->accelerationLimit = {a.x,radians(a.y),radians(a.z)};
    c->nitroScale = cfg.scale("nitro_fov");
    c->nitroOffset = cfg.point("nitro_cam_ofs");
    c->clipAdjustment = float(cfg.real("clipAdjustRadius", .6f));
}

using Track = NativeActorAnimationTrack;
struct CameraTracks {
    NativeActorAnimationResource* resource;
    Track* camera;
    Track* secondary;
};
struct Animated {
    Follow follow;
    float time, duration, cameraEnd, secondaryEnd;
    Byte loop, reserved121[3];
    float scale;
    Byte moveCloser, reserved129[3];
    float weight;
    CameraTracks tracks;
};
struct Direct {
    Follow follow;
    float time, duration, cameraEnd, secondaryEnd;
    Byte loop, reserved121[3];
    float scale;
    lrc::foundation::Vector4 rotation;
    Byte boundToWorld, reserved139[3];
    CameraTracks tracks;
};
static_assert(offsetof(Animated, tracks) == 0x130 && sizeof(Animated) == 0x13c);
static_assert(offsetof(Direct, tracks) == 0x13c && sizeof(Direct) == 0x148);
bool hasTicks(Track* track) { return track && track->count > 0 && track->ticks; }
template<class T>
void __fastcall loadAnimated(T* c, void*, const Section* section) {
    constexpr bool direct = std::is_same_v<T, Direct>;
    loadFollow(&c->follow, nullptr, section);
    Settings cfg{section};
    c->scale = c->follow.state.scale;
    c->duration = float(cfg.real("duration", 1));
    c->loop = cfg.flag("loop", true);
    if constexpr (direct) c->boundToWorld = cfg.flag("bound_to_world", false);
    else c->moveCloser = cfg.flag("moveCloserOnClip", false);
    const char* file = cfg.text("anim", nullptr);
    auto* resource = file ? lrc::game::LoadNativeActorAnimation(file) : nullptr;
    if (!resource) return;
    auto& pos = resource->position;
    CameraTracks tracks{resource, nullptr, nullptr};
    for (int i = 0; i < pos.count; ++i) {
        if (!_stricmp(pos.names[i], "camera")) {
            tracks.camera = &pos.tracks[i];
            if constexpr (direct)
                tracks.secondary = i < resource->rotation.count ? &resource->rotation.tracks[i] : nullptr;
        } else if (!direct && !_stricmp(pos.names[i], "target")) {
            tracks.secondary = &pos.tracks[i];
        }
        if (!direct && tracks.camera && tracks.secondary) break;
    }
    if (!hasTicks(tracks.camera) || ((direct || tracks.secondary) && !hasTicks(tracks.secondary))) {
        lrc::game::ReleaseActorReference(&resource->reference);
        return;
    }
    auto last = [](Track& track) { return float(track.ticks[track.count - 1]); };
    c->tracks = tracks;
    c->cameraEnd = last(*tracks.camera);
    c->secondaryEnd = tracks.secondary ? last(*tracks.secondary) : 0.f;
}


enum class Kind { Basic, Chase, FirstPerson, Follow, Smoothed, Animated, Direct, Directed };
struct Description {
    const char* type;
    unsigned bytes;
    void** methods;
    Kind kind = Kind::Basic;
};
const Description descriptions[] = {
    {"fixed",           0xac, lrcVt_009cb44c},
    {"chase",           sizeof(Chase), lrcVt_009cb414, Kind::Chase},
    {"scene_follow",    0xa0, lrcVt_009cb4bc},
    {"fps",             0xd4, lrcVt_009cb4f4, Kind::FirstPerson},
    {"view",            0xa0, lrcVt_009cb52c},
    {"chase2",          sizeof(Follow), lrcVt_009cb564, Kind::Follow},
    {"chase3",          sizeof(SmoothedFollow), lrcVt_009cb644, Kind::Smoothed},
    {"anim",            0x13c, lrcVt_009cb59c, Kind::Animated},
    {"direct_anim",     0x148, lrcVt_009cb5d4, Kind::Direct},
    {"replay_fixed",    0xc4, lrcVt_009cb484},
    {"directed_camera", sizeof(Animation), lrcVt_009cb60c, Kind::Directed},
};
void* create(const Description& desc, const Section* section, NativeScoreVehicleController* target) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    void* memory = heap->methods->allocate(heap, desc.bytes);
    if (!memory) return nullptr;
    auto* state = static_cast<State*>(memory);
    using Delete = void (__thiscall*)(void*, unsigned);
    try {
        switch (desc.kind) {
        case Kind::Chase: initChase(*static_cast<Chase*>(memory)); break;
        case Kind::Follow: initFollow(*static_cast<Follow*>(memory), desc.methods); break;
        case Kind::Smoothed: initSmoothed(*static_cast<SmoothedFollow*>(memory), heap); break;
        case Kind::Animated: initChaseCamera(static_cast<Follow*>(memory)); break;
        case Kind::Direct: initChaseCameraVariant(static_cast<Follow*>(memory)); break;
        case Kind::Directed: initAnimatedCamera(static_cast<Animation*>(memory)); break;
        case Kind::Basic:
        case Kind::FirstPerson:
            initialize(*state, desc.methods);
            if (desc.kind == Kind::FirstPerson) writeMember(state, 0xd0, Word{0});
            break;
        }
        guiMethod<void (__thiscall*)(void*, const Section*)>(state, 0x34)(state, section);
        if (desc.kind == Kind::Animated || desc.kind == Kind::Direct) {
            const unsigned offset = desc.kind == Kind::Animated ? 0x130 : 0x13c;
            if (!readMember<void*>(memory, offset)) {
                guiMethod<Delete>(state, 0)(state, 1);
                return nullptr;
            }
        }
        guiMethod<void (__thiscall*)(void*, NativeScoreVehicleController*)>(state, 4)(state, target);
        if (desc.kind != Kind::Directed || static_cast<Animation*>(memory)->available) return memory;
    } catch (...) {
        guiMethod<Delete>(state, 0)(state, 1);
        throw;
    }
    guiMethod<Delete>(state, 0)(state, 1);
    return nullptr;
}
} // namespace camera_state
} // namespace

extern "C" void* __fastcall createRaceCamera(const lrc::foundation::IniSection* section,
        NativeScoreVehicleController* target, unsigned char useDefault) {
    if (!section) return nullptr;
    const char* type = camera_state::Settings{section}.text("type", useDefault ? "chase2" : nullptr);
    if (!type) return nullptr;
    camera_state::seedCameraNoise();
    for (const auto& desc : camera_state::descriptions) {
        if (!_stricmp(desc.type, type)) return camera_state::create(desc, section, target);
    }
    return nullptr;
}
