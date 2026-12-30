#pragma once

#include "GameCarPlayer.h"
#include "GamePhysicalCapsule.h"

namespace lrc::foundation { class MathTables; }

struct NativeCarPathCurve final : NativeScorePathSegment {
    NativeScoreSplineSegment* coefficients = nullptr;
    float inverseLength;
    ScoreNativeTable<NativeCarPathWidth> widths{};

    ~NativeCarPathCurve() override;
    float length() const override { return coefficients->length; }
    void position(NativeScoreVector*, float) const override;
    void tangent(NativeScoreVector*, float) const override;
    void direction(NativeScoreVector*, float) const override;
    float closestParameter(const NativeScoreVector*) const override;
    void width(NativeCarPathWidth*, float) const override;
    float curvature(float) const override;
    void split(float, NativeScorePathSegment**, NativeScorePathSegment**) const override;
    void draw() const override;
};

struct NativeCarPathPiece final : NativeScorePathSegment {
    NativeScoreVector firstPoint, secondPoint;
    NativeCarPathWidth firstWidth, secondWidth;
    bool uniformWidth;
    NativeScoreVector unitDirection;
    float span, inverseLength;

    NativeCarPathPiece(NativeScoreVector from, NativeScoreVector to,
                       NativeCarPathWidth start, NativeCarPathWidth end);
    float length() const override { return span; }
    void position(NativeScoreVector*, float) const override;
    void tangent(NativeScoreVector* out, float) const override { *out = unitDirection; }
    void direction(NativeScoreVector* out, float) const override { *out = unitDirection; }
    float closestParameter(const NativeScoreVector*) const override;
    void width(NativeCarPathWidth*, float) const override;
    float curvature(float) const override { return 0; }
    void split(float, NativeScorePathSegment**, NativeScorePathSegment**) const override;
    void draw() const override;
};

struct NativeCarPathResource {
    NativeScorePath path; //0043b208 owns the segments and distances Tabs
    std::uint32_t references; //+24,0043d6f4
};
using NativeCarPathCheckpoint = lrc::game::NativePhysicalSegmentElement;
inline bool InsideCarCheckpoint(const NativeCarPathCheckpoint& gate, const NativeScoreVector& p) {
    const double x = double(p.x)-gate.firstCopy.x, y = double(p.y)-gate.firstCopy.y, z = double(p.z)-gate.firstCopy.z;
    const auto& n = gate.inverseLengthDisplacement;
    const double t = x*n.x + y*n.y + z*n.z;
    const double u = t < 0 ? 0 : t > 1 ? 1 : t;
    const double dx = x - u*gate.displacement.x, dy = y - u*gate.displacement.y, dz = z - u*gate.displacement.z;
    return !(dx*dx + dy*dy + dz*dz > gate.radiusSquared);
}
struct NativeCarPathWaypoint { //+68 registry Tab, stride0x1c
    ScoreNativeTable<std::int32_t> segments;
    NativeScoreVector position; //+10
};
struct NativeCarPathGraphNode { //441efc, stride0x48
    enum { StartToStart, EndToStart, EndToEnd, StartToEnd };
    ScoreNativeTable<NativeScorePathSegment*> neighbors[4];
    std::int32_t firstWaypoint, secondWaypoint; //+40/+44
};
struct NativeCarPathObstacle {
    NativeScoreVector center;
    float radius, radiusSquared;
    float offset, distance;
};
static_assert(sizeof(NativeCarPathObstacle) == 0x1c);
struct NativeCarPlayerPathRegistry { //00441e84 allocation0x78,00930ca0
    ScoreNativeTable<NativeScorePathSegment*> paths; //+00, piece vtable9c42f0
    ScoreNativeTable<NativeCarPathCheckpoint> checkpoints; //+10
    std::uint8_t orderedCheckpoints, preserved21[3]; //+20
    float timeBonus; //+24
    ScoreNativeTable<NativeCarPathGraphNode> graph;
    ScoreNativeTable<NativeCarPathResource*> resources;
    ScoreNativeTable<ScoreNativeTable<NativeCarPathObstacle>> obstacleGroups; //+48
    std::int32_t selectedIndex; //+58
    NativeScoreVector selectedStart; //+5c
    ScoreNativeTable<NativeCarPathWaypoint> waypoints; //+68
};

namespace lrc::game {
[[noreturn]] void ReportCarPathError(int line, const char* message, ...);
// Joining curves use the same square root table as the rest of the engine.
void BindGameCarPlayerPathMath(const foundation::MathTables&);
void UnbindGameCarPlayerPathMath(const foundation::MathTables&) noexcept;
NativeCarPlayerPathRegistry* CurrentGameCarPlayerPaths(); //0043d018
void RetainGameCarPlayerPath(NativeScorePath*);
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
namespace vehicle_math { struct Vector; }
int ClosestCarPathWaypoint(const NativeCarPlayerPathRegistry&, const vehicle_math::Vector&);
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
double __fastcall ScaleGameRoadParameter(NativeScoreRoad*, void*, float); //0045706c,RET4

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

static_assert(sizeof(NativeCarPathPiece) == 0x48);
static_assert(offsetof(NativeCarPathPiece, unitDirection) == 0x34);
static_assert(offsetof(NativeCarPathPiece, span) == 0x40);
static_assert(sizeof(NativeCarPathCurve) == 0x20);
static_assert(offsetof(NativeCarPathCurve, coefficients) == 8);
static_assert(offsetof(NativeCarPathCurve, widths) == 0x10);
static_assert(sizeof(NativeCarPathResource) == 0x28);
static_assert(offsetof(NativeCarPathResource, references) == 0x24);
static_assert(sizeof(NativeCarPathCheckpoint) == 0x98);
static_assert(sizeof(NativeCarPathWaypoint) == 0x1c);
static_assert(sizeof(NativeCarPathGraphNode) == 0x48);
static_assert(sizeof(NativeCarPlayerPathRegistry) == 0x78);
