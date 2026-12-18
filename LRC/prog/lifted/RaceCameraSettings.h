#pragma once
#include "RaceCameraState.h"
#include "game/GamePhysicalIniBindings.h"
#include "game/NativeNameString.h"
#include <string>
#include <cstdlib>

namespace {
namespace camera_state {
using Section = lrc::foundation::IniSection;
struct Settings {
    const Section* section;
    const char* text(const char* key, const char* fallback = "") const {
        return lrc::game::PhysicalIniSectionString(section, nullptr, key, fallback);
    }
    int integer(const char* key, int fallback = 0) const {
        const auto* value = text(key, nullptr);
        return value ? std::strtol(value, nullptr, 0) : fallback;
    }
    Byte flag(const char* key, bool fallback) const {
        return lrc::game::PhysicalIniSectionBool(section, nullptr, key, fallback) != 0;
    }
    double real(const char* key, float fallback) const {
        return lrc::game::PhysicalIniSectionReal(section, nullptr, key, fallback);
    }
    Vector point(const char* key, Vector defaults = {}) const {
        lrc::foundation::Vector3 result, fallback{defaults.x, defaults.y, defaults.z};
        lrc::game::PhysicalIniSectionPoint3(section, nullptr, &result, key, &fallback);
        return {result.x, result.y, result.z};
    }
    lrc::foundation::Vector2 pair(const char* key, lrc::foundation::Vector2 fallback) const {
        lrc::foundation::Vector2 result;
        lrc::game::PhysicalIniSectionPoint2(section, nullptr, &result, key, &fallback);
        return result;
    }
    float scale(const char* key = "fov") const {
        return float(1.0 / std::tan(real(key, 61.f) * .5 * raceF_3_1415927 / 180.0));
    }
};
Word cameraMode(const char* value, Word previous) {
    if (!std::strcmp(value, "fps")) return 0;
    if (!std::strcmp(value, "fps_back")) return 0x8000;
    if (!std::strcmp(value, "tps")) return 1;
    if (!std::strcmp(value, "tps_back")) return 0x8001;
    return previous;
}
void __fastcall loadCommon(State* camera, void*, const Section* section) {
    Settings cfg{section};
    std::string use = cfg.text("use_mode", "def");
    for (char& ch : use) if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    camera->usage = 0;
    if (use == "def" || use == "all") camera->usage = 3;
    else if (use != "off")
        for (auto flag : raceViewFlags) if (use.find(flag.name) != std::string::npos) camera->usage |= flag.mask;
    camera->mode = cameraMode(cfg.text("camera"), camera->mode);
    camera->mask = cameraMode(cfg.text("back_cam"), camera->mask);
    lrc::game::AssignNativeName(camera->name, cfg.text("name"));
}
enum class Placement { Fixed, Scene, View };
template<Placement Kind>
void __fastcall loadPosition(State* camera, void*, const Section* section) {
    loadCommon(camera, nullptr, section);
    Settings cfg{section};
    const Vector fallback = Kind == Placement::View ? Vector{} : Vector{5,1,0};
    writeMember(camera, 0x94, cfg.point("campos", fallback));
    if constexpr (Kind == Placement::Fixed) writeMember(camera, 0xa0, cfg.point("targpos"));
    camera->scale = cfg.scale();
}
void __fastcall loadReplayMount(State* camera, void*, const Section* section) {
    loadCommon(camera, nullptr, section);
    Settings cfg{section};
    auto* forward = camera->transform.columns + 6;
    const double s = std::sin(double(raceF_3_1415927)), c = std::cos(double(raceF_3_1415927));
    const auto point = cfg.point("campos", {5,1,0});
    Transform mount{{float(c), 0, float(s), 0,1,0,
        float(-c*forward[0] + s*forward[2]), -forward[1], float(-s*forward[0] - c*forward[2]),
        point.x, point.y, point.z}};
    writeMember(camera, 0x94, mount);
    camera->scale = cfg.scale();
}
void __fastcall loadFirstPerson(State* camera, void*, const Section* section) {
    loadCommon(camera, nullptr, section);
    Settings cfg{section};
    const auto point = cfg.point("campos", {5,1,0});
    writeMember(camera, 0x94, point);
    Transform mount{{1,0,0, 0,1,0, 0,0,1, point.x,point.y,point.z}};
    if (cfg.integer("front")) {
        const float s = float(std::sin(double(raceF_3_1415927)));
        const float c = float(std::cos(double(raceF_3_1415927)));
        mount.columns[0] = mount.columns[8] = c;
        mount.columns[2] = s;
        mount.columns[6] = -s;
    }
    writeMember(camera, 0xa0, mount);
    camera->scale = cfg.scale();
}
void __fastcall loadDirected(Animation* camera, void*, const Section* section) {
    loadCommon(&camera->state, nullptr, section);
    camera->catalog = raceEffects.get<lrc::game::NativeTrackCameraCatalog*, 0x170>();
    camera->available = camera->catalog != nullptr;
    if (camera->catalog) camera->position = lrc::game::CreateNewGamePreviewPosition();
}

struct Chase {
    State state;
    Byte clip, pathfind, rotatable, pad;
    float rotation[4];
    float rotateSpeed, elasticity, reverseThreshold, forwardThreshold;
    float turnDiv, turnRotation, turnThreshold, rollInertia;
    float roll;
    Vector velocity;
    float timeDivisor;
    Vector friction, spring;
    float linearSpring;
    lrc::foundation::Vector2 position, target, clipTarget;
    float verticalRadius, radius;
};
static_assert(sizeof(Chase) == 0x118 && offsetof(Chase, friction) == 0xdc);
void __fastcall loadChase(Chase* c, void*, const Section* section) {
    loadCommon(&c->state, nullptr, section);
    Settings cfg{section};
    c->friction = cfg.point("vfric", {.985f,.984f,.979f});
    c->timeDivisor = float(cfg.real("timediv", 10));
    c->spring = cfg.point("springef", {3000,3000,3000});
    c->linearSpring = float(cfg.real("linear_spring", 2.5f));
    c->turnDiv = float(cfg.real("turn_div_k", .6f));
    c->turnRotation = float(cfg.real("turn_rot_k", .08f));
    c->turnThreshold = float(cfg.real("turn_rot_thres", .04f));
    c->position = cfg.pair("campos", {5.7f,3});
    c->target = cfg.pair("targpos", {1,.7f});
    c->clipTarget = cfg.pair("cliptargpos", {1,.7f});
    c->clip = cfg.flag("clip", true);
    c->pathfind = cfg.flag("pathfind", true);
    c->rotateSpeed = float(cfg.real("rotate_speed", .03f));
    c->elasticity = float(cfg.real("rotate_ek", 1));
    c->reverseThreshold = float(cfg.real("thres_from_forw_to_back", -1.5f));
    c->forwardThreshold = float(cfg.real("thres_from_back_to_forw", 1.5f));
    c->rotatable = cfg.flag("rotatable", true);
    c->rollInertia = float(cfg.real("roll_inert", .8f));
    c->radius = float(cfg.real("cliprad", .1f));
    c->verticalRadius = float(cfg.real("vclipradk", 3) * c->radius);
    c->state.scale = cfg.scale();
}
} // namespace camera_state
} // namespace
