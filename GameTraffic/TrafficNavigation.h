#pragma once
#include "TrafficDrivingGeometry.h"
#include <queue>
#include <unordered_map>
#include <limits>

namespace TrafficNavigation {
inline AIBSplineLane* Nearest(const CRoadNetwork& roads,Vector3D p,Vector3D heading,bool orient) {
    AIBSplineLane* best=nullptr; float cost=1600;
    for (auto* lane : roads.GetAllLanes()) {
        if (!lane || !lane->enabled) continue;
        const auto lo=lane->spline.BoundsMin(),hi=lane->spline.BoundsMax();
        const float dx=std::max({lo.x-p.x,0.0f,p.x-hi.x}),dz=std::max({lo.z-p.z,0.0f,p.z-hi.z});
        if (dx*dx+dz*dz>cost) continue;
        const float distance=TrafficDrivingGeometry::ProjectDistance(*lane,p);
        const auto q=lane->GetPointAtDistance(distance);
        const auto f=TrafficDrivingGeometry::Forward(lane->GetTangentAtDistance(distance));
        const float score=(q.x-p.x)*(q.x-p.x)+(q.z-p.z)*(q.z-p.z)+
            (orient ? 40*(1-TrafficDrivingGeometry::Dot(heading,f)) : 0);
        if (score<cost) { cost=score; best=lane; }
    }
    return best;
}

// Uses the recovered directed RFF connections, never a straight line through
// buildings. This graph search is a recovery improvement, not a claim that the
// original AIOpponentPolice path builder has identical scoring/tie breaks.
inline std::vector<AIBSplineLane*> Route(const CRoadNetwork& roads,Vector3D from,
                                       Vector3D forward,Vector3D target) {
    auto* start=Nearest(roads,from,forward,true);
    auto* goal=Nearest(roads,target,{},false);
    if (!start || !goal) return {};
    // A single directed lane is not a route to a point already behind us.
    // Returning it used to send pursuit farther away from a nearby player.
    if (start==goal && TrafficDrivingGeometry::ProjectDistance(*start,target)+3<
        TrafficDrivingGeometry::ProjectDistance(*start,from)) return {};
    struct Node { float cost; AIBSplineLane* lane; bool operator<(const Node& b) const { return cost>b.cost; } };
    std::priority_queue<Node> open;
    std::unordered_map<AIBSplineLane*,float> distance;
    std::unordered_map<AIBSplineLane*,AIBSplineLane*> previous;
    distance[start]=0; open.push({0,start});
    while (!open.empty()) {
        const auto item=open.top(); open.pop();
        if (item.cost>distance[item.lane]) continue;
        if (item.lane==goal) break;
        for (auto* next : item.lane->nextLanes) {
            if (!next || !next->enabled) continue;
            const float candidate=item.cost+std::max(0.1f,next->lengthMeters);
            auto found=distance.find(next);
            if (found==distance.end() || candidate<found->second) {
                distance[next]=candidate; previous[next]=item.lane; open.push({candidate,next});
            }
        }
    }
    if (!distance.count(goal)) return {};
    std::vector<AIBSplineLane*> result;
    for (auto* lane=goal;lane;lane=lane==start ? nullptr : previous[lane]) result.push_back(lane);
    std::reverse(result.begin(),result.end());
    return result;
}
}
