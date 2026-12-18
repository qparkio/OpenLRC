#pragma once

#include "GameCarPlayer.h"

namespace lrc::foundation { class MathTables; }

// Borrowed extension of the same segment pointer used by ScoreRoadGeometry.
// Each slot is taken from its actual native call site. +18 writes two width
// coordinates, whereas +0c/+10 write the normalized direction.
struct NativeCarPathPiece;
struct NativeCarPathWidth { float first, second; };
struct NativeCarPathSegmentMethods {
    void (__thiscall* destroy)(NativeScorePathSegment*, std::uint32_t);
    float (__thiscall* length)(NativeScorePathSegment*);
    void (__thiscall* position)(NativeScorePathSegment*, NativeScoreVector*, float);
    void (__thiscall* tangent)(NativeScorePathSegment*, NativeScoreVector*, float);
    void (__thiscall* direction)(NativeScorePathSegment*, NativeScoreVector*, float);
    float (__thiscall* closestParameter)(NativeScorePathSegment*, const NativeScoreVector*);
    void (__thiscall* width)(NativeScorePathSegment*, NativeCarPathWidth*, float);
    float (__thiscall* curvature)(NativeScorePathSegment*, float);
    void (__thiscall* split)(NativeScorePathSegment*, float, NativeScorePathSegment**, NativeScorePathSegment**);
    std::int32_t (__thiscall* obstacleGroup)(NativeScorePathSegment*);
    void (__thiscall* setIndex)(NativeScorePathSegment*, std::int32_t); //+28,00772858
    void (__thiscall* draw)(NativeScorePathSegment*); //+2c
};
struct NativeCarPathCurve { //009c4320, actual joining-curve owner0x20
    const NativeCarPathSegmentMethods* methods;
    std::int32_t index;
    NativeScoreSplineSegment* coefficients; //+08, owned one cubic record0x38
    float inverseLength; //+0c
    ScoreNativeTable<float> parameters; //+10
};
struct NativeCarPathPiece { //009c42f0, actual line allocation0x48
    const NativeCarPathSegmentMethods* methods;
    std::int32_t index;
    NativeScoreVector firstPoint, secondPoint; //+08/+14
    NativeCarPathWidth firstWidth, secondWidth; //+20/+28
    std::uint8_t uniformWidth, preserved31[3];
    NativeScoreVector direction; //+34
    float length, inverseLength; //+40/+44
};
struct NativeCarPathResource {
    NativeScorePath path; //0043b208 owns the segments and distances Tabs
    std::int32_t references; //+24,0043d6f4
};
struct NativeCarPathCheckpoint { //441efc/468874, stride0x98
    std::uint32_t words00[9];
    NativeScoreVector start, end, direction; //+24/+30/+3c
    NativeScoreVector normalizedDirection; //+48
    NativeScoreVector projection; //+54
    float radius;
    float radiusSquared; //+64,00468874
    float length, lengthSquared; //+68/+6c
    float firstPlane, secondPlane, firstPlaneCopy, secondPlaneCopy;
    NativeScoreVector minimum, maximum; //+80/+8c
};
inline bool InsideCarCheckpoint(const NativeCarPathCheckpoint& gate, const NativeScoreVector& p) {
    const double x = double(p.x)-gate.start.x, y = double(p.y)-gate.start.y, z = double(p.z)-gate.start.z;
    const auto& n = gate.projection;
    const double t = x*n.x + y*n.y + z*n.z;
    const double u = t < 0 ? 0 : t > 1 ? 1 : t;
    const double dx = x - u*gate.direction.x, dy = y - u*gate.direction.y, dz = z - u*gate.direction.z;
    return !(dx*dx + dy*dy + dz*dz > gate.radiusSquared);
}
struct NativeCarPathWaypoint { //+68 registry Tab, stride0x1c
    ScoreNativeTable<std::int32_t> segments;
    NativeScoreVector position; //+10
};
struct NativeCarPathGraphNode { //441efc, stride0x48
    ScoreNativeTable<NativeScorePathSegment*> neighbors[4];
    std::int32_t firstWaypoint, secondWaypoint; //+40/+44
};
struct NativeCarPathObstacle { std::uint32_t words[7]; }; //registry+48 inner Tab, stride0x1c
struct NativeCarPlayerPathRegistry { //00441e84 allocation0x78,00930ca0
    ScoreNativeTable<NativeScorePathSegment*> paths; //+00, piece vtable9c42f0
    ScoreNativeTable<NativeCarPathCheckpoint> checkpoints; //+10
    std::uint8_t orderedCheckpoints, preserved21[3]; //+20
    float timeBonus; //+24
    ScoreNativeTable<NativeCarPathGraphNode> table28;
    ScoreNativeTable<NativeCarPathResource*> table38;
    ScoreNativeTable<ScoreNativeTable<NativeCarPathObstacle>> obstacleGroups; //+48
    std::int32_t selectedIndex; //+58
    NativeScoreVector selectedStart; //+5c
    ScoreNativeTable<NativeCarPathWaypoint> waypoints; //+68
};

namespace lrc::game {
//The native joining-curve quadrature reads009385e0 three times. Bind the
//same readonly table initialized by0067ae9c; never read the original PE VA.
void BindGameCarPlayerPathMath(const foundation::MathTables&);
void UnbindGameCarPlayerPathMath(const foundation::MathTables&) noexcept;
NativeCarPlayerPathRegistry* CurrentGameCarPlayerPaths(); //0043d018
void __fastcall ReleaseGameCarPlayerPath(NativeScorePath*); //0043d6f4,RET0
void DestroyGameCarPlayerPath(NativeScorePath*, std::uint32_t); //0043b208,RET4

void __fastcall WriteGameCarPathPosition(NativeScorePath*, void*, NativeScoreVector*,
    std::int32_t hint, float distance); //0043d020,RET0c
void __fastcall WriteGameCarPathTangent(NativeScorePath*, void*, NativeScoreVector*,
    std::int32_t hint, float distance); //0043d11c,RET0c
NativeCarPathWidth* __fastcall WriteGameCarPathWidth(NativeScorePath*, void*, NativeCarPathWidth*,
    std::int32_t hint, float distance); //0043d218,RET0c
std::int32_t __fastcall FindGameCarPathParameter(NativeScorePath*, void*,
    const NativeScoreVector*, NativeScoreVector*, float*); //0043d400,RET0c
std::int32_t __fastcall FindGameCarPathParameterInRange(NativeScorePath*, void*,
    std::int32_t hint, float distance, float range, const NativeScoreVector*,
    NativeScoreVector*, float*); //0043d4ec,RET18
std::int32_t __fastcall FindGameCarPathWaypoint(NativeCarPlayerPathRegistry*, void*,
    const NativeScoreVector*); //0043d70c,RET4
void __fastcall WriteGameCarCheckpointCenter(NativeCarPlayerPathRegistry*, void*,
    NativeScoreVector*, std::int32_t); //0043d78c,RET8

std::int32_t __fastcall FindGameCarPlayerNearestRoad(NativeScoreRoadRegistry*, void*,
    const NativeScoreVector*); //00456d88,RET4
void __fastcall WriteGameRoadPosition(NativeScoreRoadRegistry*, void*, NativeScoreVector*,
    float parameter, std::int32_t roadId); //00456e84,RET0c
std::uint32_t __fastcall WriteGameRoadFrame(NativeScoreRoadRegistry*, void*, float parameter,
    NativeScoreVector*, NativeScoreVector*, std::int32_t roadId); //004568f4,RET10
float __fastcall ScaleGameRoadParameter(NativeScoreRoad*, void*, float); //0045706c,RET4

void __fastcall UpdateGameCarPlayerSplineProgress(NativeGameCarPlayer*, void*, float); //00468dd4
void __fastcall UpdateGameCarPlayerPathProgress(NativeGameCarPlayer*, void*, float); //00469864
//0044403c always allocates/publishes a new0x78 registry, including null paths;
//00453994 is the observed empty callback, so the old registry is not released.
void LoadGameCarPlayerPaths(const char* filename, std::int32_t requestedPathCount,
    std::int32_t raceMode); //ECX,EDX,one stack word RET04 in the native entry
NativeCarPlayerPathRegistry* ConstructGameCarPlayerPaths(NativeCarPlayerPathRegistry*); //00441e84
void __fastcall BuildGameCarPathGraph(NativeCarPlayerPathRegistry*, void*, float); //00441efc
void __fastcall MapGameCarPathCheckpoints(NativeCarPlayerPathRegistry*); //00443030
void __fastcall BuildGameCarPathObstacles(NativeCarPlayerPathRegistry*); //004434ac
void __fastcall GenerateGameCarPlayerPaths(std::int32_t requested); //00441a54
void GenerateSelectedGameCarPlayerPath(); //0043f224
void DestroyGameCarPlayerPaths(NativeCarPlayerPathRegistry*, std::uint32_t flags); //0043b2c8/0043b2e8
void ClearGameCarPlayerPaths(); //0043cff8, clears00930ca0 only after successful destruction
}

static_assert(sizeof(NativeCarPathSegmentMethods) == 0x30);
static_assert(offsetof(NativeCarPathSegmentMethods, width) == 0x18);
static_assert(offsetof(NativeCarPathSegmentMethods, obstacleGroup) == 0x24);
static_assert(sizeof(NativeCarPathPiece) == 0x48);
static_assert(offsetof(NativeCarPathPiece, direction) == 0x34);
static_assert(offsetof(NativeCarPathPiece, length) == 0x40);
static_assert(sizeof(NativeCarPathCurve) == 0x20);
static_assert(sizeof(NativeCarPathResource) == 0x28);
static_assert(offsetof(NativeCarPathResource, references) == 0x24);
static_assert(sizeof(NativeCarPathCheckpoint) == 0x98);
static_assert(sizeof(NativeCarPathWaypoint) == 0x1c);
static_assert(sizeof(NativeCarPathGraphNode) == 0x48);
static_assert(sizeof(NativeCarPlayerPathRegistry) == 0x78);
