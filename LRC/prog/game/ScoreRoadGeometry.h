#pragma once
#include "ScoreGameplayNative.h"
#include <cstddef>

struct NativeCarPathWidth { float first, second; };

// Keep the original x86 dispatch order and output buffers. An obstacle
// group identifies the source segment even after a line has been split.
struct NativeScorePathSegment {
    static void* operator new(std::size_t);
    static void operator delete(void*) noexcept;
    virtual ~NativeScorePathSegment() = default;
    virtual float length() const = 0;
    virtual void position(NativeScoreVector* output, float distance) const = 0;
    virtual void tangent(NativeScoreVector* output, float distance) const = 0;
    virtual void direction(NativeScoreVector* output, float distance) const = 0;
    virtual float closestParameter(const NativeScoreVector* point) const = 0;
    virtual void width(NativeCarPathWidth* output, float distance) const = 0;
    virtual float curvature(float distance) const = 0;
    virtual void split(float distance, NativeScorePathSegment** first, NativeScorePathSegment** second) const = 0;
    virtual int obstacleGroup() const { return index; }
    virtual void setIndex(int value) { index = value; }
    virtual void draw() const = 0;

    NativeScoreVector positionAt(float distance) const {
        NativeScoreVector point;
        position(&point, distance);
        return point;
    }
    NativeCarPathWidth widthAt(float distance) const {
        NativeCarPathWidth result;
        width(&result, distance);
        return result;
    }
    int index = -1;
};
static_assert(sizeof(NativeScorePathSegment) == 8);
struct NativeScorePath {
    ScoreNativeTable<NativeScorePathSegment*> segments; // +00
    ScoreNativeTable<float> distances; // +10, segment start distances
    float length; // +20
    int segmentAt(int hint, float distance) const;
    float __thiscall curvature(std::int32_t hint, float distance); // 0043d314, live ST0
};

struct NativeScoreSplineSegment {
    float length; // +00
    float endDistance; // +04
    NativeScoreVector coefficients[4]; // +08/+14/+20/+2c
};
struct NativeScoreSpline {
    float length; // +00
    std::int32_t segmentCapacity; //+04,native Tab<segment> header
    std::int32_t segmentCount; // +08
    NativeScoreSplineSegment* segments; // +0c
    NativeScoreAllocator* segmentAllocator; //+10,captured allocator,00456178
    std::uint8_t closed; // +14
    std::uint8_t unknown15[3];
};
struct NativeScoreRoadRegistry;
struct NativeScoreRoadWidths { float left,right; }; //field00 rows,00458398 stride8
struct NativeScoreRoadTextureMarker { float parameter; std::int32_t textureId; }; //004571bc stride8
struct NativeScoreRoadConnection {
    std::int32_t roadIndex; //00457950 stride0x24
    float mainStart,mainEnd,localStart,localEnd;
    NativeScoreRoadConnection* previous[2]; //+14/+18,original permits at most two
    NativeScoreRoadConnection* next[2]; //+1c/+20
};
struct NativeScoreRoad {
    ScoreNativeTable<NativeScoreRoadWidths> widths; //+00
    std::int32_t selectAreaStart,selectAreaEnd; //+10/+14
    float mainStart,mainEnd; //+18/+1c,attachment projections from00459128
    ScoreNativeTable<NativeScoreRoadTextureMarker> textureMarkers; //+20
    NativeScoreRoadRegistry* registry; //+30
    const void* splineOwnerMethods; //+34,one-slot009c6160 owner
    ScoreNativeTable<NativeScoreSpline*> splines; // +38, first spline returned by 00458e04
    float mainRoadParameterScale; //+48,00459128; actual allocation0045a4cc=0x4c
};
struct NativeScoreRoadResetArea {
    std::int32_t roadIndex; //+00,selected by minimum distance to reset-area end
    float startParameter,endParameter; //+04/+08,00459f0c x87 spline projections
    std::uint8_t flag0c; //+0c,the original BLK bool; remaining bytes untouched
    std::uint8_t untouched0d[3];
};
struct NativeScoreRoadRegistry {
    ScoreNativeTable<NativeScoreRoadResetArea> resetAreas; //+00,stride0x10 from reset.blk
    ScoreNativeTable<NativeScoreRoad*> roads; // +10
    NativeScoreRoad* defaultRoad; // +20, roadId < 1
    ScoreNativeTable<NativeScoreRoadConnection> field24; //+24,stride0x24,00457950
    NativeScoreRoadWidths defaultWidths; // +34/+38
    float startParameter; //+3c,FSTP0045a66a;not an integer/ready flag

    void initialize(NativeScoreAllocator*); // 00458e14; preserves defaultRoad
    NativeScoreRoad* getRoad(std::int32_t) const; // 00456c8c
    NativeScoreSpline* findSpline(std::int32_t) const; // 00458324
    float TrackLength(std::int32_t roadId = -1) const; // 00456c1c
    float __thiscall PositionParameter(const NativeScoreVector&, std::int32_t roadId) const; //004566d4
    void __thiscall WriteTangent(NativeScoreVector*, float parameter, std::int32_t roadId) const; // 0045672c
};

namespace lrc::game {
float __fastcall RoadClosestParameter(const NativeScoreVector* point, const NativeScoreSpline* spline,
    float lower, float upper, float step, NativeScoreVector* result);
float __fastcall ClosestPointOnRoad(const NativeScoreVector* point, const NativeScoreSpline* spline,
    NativeScoreVector* result);

class ScoreRoadGeometry {
public:
    explicit ScoreRoadGeometry(NativeScoreRoadRegistry& registry) noexcept : registry_(registry) {}
    float TrackLength(std::int32_t roadId = -1) const { return registry_.TrackLength(roadId); }
    void WriteTangent(NativeScoreVector* output, float parameter, std::int32_t roadId) const {
        registry_.WriteTangent(output, parameter, roadId);
    }
    NativeScoreSpline* FindSpline(std::int32_t roadId) const { return registry_.findSpline(roadId); }
    float PositionParameter(const NativeScoreVector& position, std::int32_t roadId) const {
        return registry_.PositionParameter(position, roadId);
    }
    NativeScoreRoadRegistry& Registry() const noexcept { return registry_; }
private:
    NativeScoreRoadRegistry& registry_;
};
double __fastcall RoadSplineCurvature(NativeScoreSpline*, NativeScoreModifierOwner*);
}

static_assert(sizeof(NativeScorePath) == 0x24);
static_assert(offsetof(NativeScorePath, length) == 0x20);
static_assert(sizeof(NativeScoreSplineSegment) == 0x38);
static_assert(sizeof(NativeScoreSpline)==0x18);
static_assert(offsetof(NativeScoreSpline,segmentAllocator)==0x10);
static_assert(sizeof(NativeScoreRoadResetArea)==0x10);
static_assert(offsetof(NativeScoreRoadResetArea,flag0c)==0x0c);
static_assert(offsetof(NativeScoreSpline, closed) == 0x14);
static_assert(offsetof(NativeScoreRoad, splines) == 0x38);
static_assert(sizeof(NativeScoreRoadWidths)==8);
static_assert(sizeof(NativeScoreRoadTextureMarker)==8);
static_assert(sizeof(NativeScoreRoadConnection)==0x24);
static_assert(offsetof(NativeScoreRoadConnection,next)==0x1c);
static_assert(offsetof(NativeScoreRoad,mainRoadParameterScale)==0x48);
static_assert(sizeof(NativeScoreRoad)==0x4c);
static_assert(sizeof(NativeScoreRoadRegistry) == 0x40);
static_assert(offsetof(NativeScoreRoadRegistry, defaultRoad) == 0x20);
static_assert(offsetof(NativeScoreRoadRegistry,startParameter)==0x3c);
