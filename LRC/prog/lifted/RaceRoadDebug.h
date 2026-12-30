#pragma once
#include "game/GameAIBehavior.h"
#include "game/GameAIPlayer.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "integration/GameDebugDrawing.h"
#include <vector>

namespace {
namespace road_debug {
using namespace lrc::game;
using Point = NativeScoreVector;
using Color = std::uint32_t;
using Points = std::vector<Point>;
constexpr Color red = 0xffff0000, green = 0xff00ff00, blue = 0xff0000ff;
constexpr Color cyan = 0xff00ffff, yellow = 0xffffff00, white = 0xffffffff;

Point offset(const Point& p, const Point& v, double amount) {
    return {float(p.x+v.x*amount),float(p.y+v.y*amount),float(p.z+v.z*amount)};
}
Point unit(const Point& p) {
    const double n = std::sqrt(double(p.x)*p.x + double(p.y)*p.y + double(p.z)*p.z);
    return n ? Point{float(p.x/n),float(p.y/n),float(p.z/n)} : Point{};
}
Point lateral(const Point& tangent) { return unit({-tangent.z,0,tangent.x}); }
void line(const Point& a, const Point& b, Color color) {
    drawRaceLine(a.x,a.y,a.z,b.x,b.y,b.z,color);
}
void polyline(const Point* points, int count, Color color, Color behind) {
    if (!count) return;
    auto* driver = raceEditor.get<void*,0x300c>();
    using SetDepth = void (__thiscall*)(void*,int);
    auto depth = guiMethod<SetDepth>(driver,0x1e0);
    EngineDrawDebugPolyline0067f820(points,count,color);
    depth(driver,5);
    EngineDrawDebugPolyline0067f820(points,count,behind);
    depth(driver,4);
}
void outline(const Points& points, Color color) {
    const Color dim = (color & 0xff000000u) | ((color >> 2) & 0x003f3f3fu);
    polyline(points.data(),int(points.size()),color,dim);
}
struct Section { Point left, right; };
Section crossSection(NativeScoreRoadRegistry& roads, float distance) {
    Point center{}, tangent{};
    WriteGameRoadFrame(&roads,nullptr,distance,&center,&tangent,-1);
    const auto side = lateral(tangent);
    const auto* widths = aiRoadCurve(&roads,nullptr,distance,-1);
    return {offset(center,side,widths->left),offset(center,side,widths->right)};
}
void drawRoad(NativeScoreRoadRegistry& roads, int id) {
    const auto* spline = roads.findSpline(id);
    if (!spline || !spline->segments || spline->segmentCount<1 || !(spline->length>0)) return;
    const auto count = int(std::ceil(spline->length));
    Points center, left, right;
    center.reserve(count);
    left.reserve(count);
    right.reserve(count);
    for (int i=0; i<count; ++i) {
        const float distance = float(i);
        const auto location = track::locate(*spline,distance);
        const Point point = location.position();
        const auto side = lateral(location.tangent());
        const auto* widths = aiRoadCurve(&roads,nullptr,distance,id);
        center.push_back(point);
        left.push_back(offset(point,side,widths->left));
        right.push_back(offset(point,side,widths->right));
    }
    const Color axis = id ? blue : red;
    outline(center,axis);
    outline(left,id ? cyan : green);
    outline(right,id ? cyan : green);
    if (!id) return;
    const auto& road = *roads.getRoad(id);
    for (float distance : {road.mainStart,road.mainEnd}) {
        const auto ends = crossSection(roads,distance);
        line(ends.left,ends.right,axis);
    }
    const auto a = crossSection(roads,float(road.selectAreaStart));
    const auto b = crossSection(roads,float(road.selectAreaEnd));
    const Point selection[]{a.left,a.right,b.right,b.left,a.left};
    polyline(selection,5,yellow,yellow);
}
void markers(const NativeScoreSpline& spline, float startParameter) {
    if (!(spline.length>0) || spline.segmentCount<1) return;
    auto stripe = [&](float distance, Color color, bool start) {
        if (spline.closed) {
            if (distance > spline.length) {
                distance = std::fmod(distance,spline.length);
                if (distance==0) distance = spline.length;
            }
            if (distance<0) distance = std::fmod(distance,spline.length) + spline.length;
        } else if (distance>spline.length) distance = spline.length-.0001f;
        else if (distance<0) distance = 0;
        const auto location = track::locate(spline,distance);
        const auto center = location.position();
        const auto tangent = location.tangent();
        const auto side = lateral(tangent);
        auto draw = [&](const Point& point,Color ink) {
            line(offset(point,side,-3),offset(point,side,3),ink);
        };
        draw(center,color);
        if (start) draw(offset(center,unit(tangent),.4f),white);
    };
    stripe(std::trunc(startParameter),green,true);
    stripe(0,red,false);
    stripe(std::trunc(spline.length),red,false);
}

void playerRoad(NativeScoreRoadRegistry& roads, NativeScoreModifierOwner& owner, NativeScoreVehicle& car) {
    const auto& player = reinterpret_cast<const NativeGameCarPlayer&>(owner);
    Point center{}, tangent{}, position{};
    WriteGameRoadFrame(&roads,nullptr,player.mainRoadPosition,&center,&tangent,-1);
    aiVehiclePosition(&car,nullptr,&position);
    NativeScoreTransform basis;
    car.methods->writeTransform(&car,&basis);
    const auto* forward = basis.columns+6;
    line(center,position,blue);
    if (owner.methods->roadId(&owner)>0) {
        const float t = owner.methods->roadParameter(&owner);
        Point branch{};
        WriteGameRoadPosition(&roads,nullptr,&branch,t,owner.methods->roadId(&owner));
        line(branch,position,0xffff00ff);
    }
    line(center,offset(center,unit(tangent),4),green);
    line(position,offset(position,unit({forward[0],forward[1],forward[2]}),4),white);
}
bool isAI(NativeScoreModifierOwner* owner) {
    return owner && Byte(owner->methods->query(owner,0x24f815d4u));
}
void activePath() {
    auto* context = ActiveGameSceneContext();
    if (!context) return;
    auto* controller = guiMethod<void* (__thiscall*)(void*)>(context,8)(context);
    if (!controller) return;
    auto* car = reinterpret_cast<NativeScoreVehicle*>(static_cast<Byte*>(controller) -
        offsetof(NativeScoreVehicle,controller));
    auto* owner = car->collisionOwner;
    if (!owner || Byte(owner->methods->query(owner,0x434364eb)) || !isAI(owner)) return;
    if (auto* planner = reinterpret_cast<NativeAIPlayer*>(owner)->planner)
        DrawAIPathPlanner(planner,nullptr);
}
void target(NativeAIPlayer& player, NativeScoreVehicle& car) {
    const auto* tracking = player.pathTracking;
    if (!tracking) return;
    Point point = tracking->target;
    if (tracking->targetMode) {
        WriteAIPlayerTarget(&player,nullptr,&point,tracking->lateral,tracking->reverse);
    }
    Point position;
    aiVehiclePosition(&car,nullptr,&position);
    const Color ink = tracking->targetMode ? 0xff78fa78 : 0xffc8fa14;
    line(position,point,ink);
    EngineDrawDebugSphere0067f3fc(&point,nullptr,.5f,ink);
}
void __fastcall draw(void*) {
    const bool paths = raceFactories.get<Byte,0x15c>() != 0;
    const bool sections = raceFactories.get<Byte,0x160>() != 0;
    const bool targets = raceFactories.get<Byte,0x164>() != 0;
    if (!paths && !sections && !targets) return;
    auto* driver = raceEditor.get<void*,0x300c>();
    using Transform = void (__thiscall*)(void*,Word,const NativeScoreTransform*);
    guiMethod<Transform>(driver,0x100)(driver,0x100,&raceWorldTransform.get<NativeScoreTransform,0xe8>());
    if (sections) {
        DrawRoadSections(&raceVinyls.get<NativeAIRoadMarkupCache,0x318>());
        DrawJumpSections(&raceVinyls.get<NativeAIJumpMarkupCache,0x348>());
    }
    auto eachPlayer = [](auto&& render) {
        for (int i=0;i<aiActivePlayerCount();++i) {
            auto* player = aiActivePlayer(i);
            if (!player || !player->liveCar) continue;
            if (auto* car = aiPlayerVehicle(player,nullptr)) render(*player->liveCar,*car);
        }
    };
    if (paths) {
        auto& roads = *aiRoadRegistry();
        if (roads.roads.count>0) {
            for (int i=0; i<roads.roads.count; ++i) drawRoad(roads,i);
            if (auto* main = roads.findSpline(0)) markers(*main,roads.startParameter);
            eachPlayer([&](auto& owner,auto& car) { playerRoad(roads,owner,car); });
        }
    }
    if (targets) {
        activePath();
        eachPlayer([](auto& owner,auto& car) {
            if (isAI(&owner)) target(reinterpret_cast<NativeAIPlayer&>(owner),car);
        });
    }
}
} // namespace road_debug
} // namespace
