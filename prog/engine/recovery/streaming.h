#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace lrc::streaming {

struct Position { float x, y, z; };
struct Region {
    Position center;              // native region +00
    float radius;                 // +0C
    float loadRadiusSquared;      // +10
    float unloadRadiusSquared;    // +14
    std::int32_t nameIndex;       // +18
    std::int32_t resourceHandle;  // +1C
    std::uint32_t selectorId;      // +20: original selector-object identity
};
static_assert(sizeof(Region) == 0x24);
static_assert(offsetof(Region, resourceHandle) == 0x1C);

// Logical boundary for the two observed original callback slots. This host
// adapter is not a claim about the native callback object's complete vtable.
class ObserverListener {
public:
    virtual ~ObserverListener() = default;
    virtual void OnObserverChanged() = 0;            // native +00
    virtual void OnPreloadRequested(float margin) = 0;// native +04
};

// 006A59C8 calls the CRT's locale-aware in-place lowercasing function before
// substring matching. Supply that policy explicitly; no guessed locale or
// Unicode case folding is embedded in resource-path behavior.
using LowercasePath = void (*)(std::string& path);

class ResourceProvider {
public:
    virtual ~ResourceProvider() = default;
    virtual void PrepareNamedResources() = 0; // native +18, no arguments
    virtual std::int32_t RequestSynchronous(const char* name) = 0; // native +0C
    virtual std::int32_t RequestAsynchronous(const char* name) = 0;// native +10
    virtual void ReleaseByName(const char* name) = 0; // native +14
    virtual bool IsRequested(std::int32_t handle) = 0; // native +1C
    virtual bool IsReady(std::int32_t handle) = 0; // native +20
};

class DebugDraw {
public:
    virtual ~DebugDraw()=default;
    virtual void Begin(bool depthTest,bool depthWrite)=0;
    virtual void Circle(const Position& center,const Position& firstAxis,const Position& secondAxis,
        float radius,std::uint32_t color,int segments)=0;
    virtual void End()=0;
};

// The original constructor adds the sphere radius to each configured margin.
// Only this arithmetic range of 006A40D8 is represented here (006A463C..46A0).
Region MakeRegion(Position center,float radius,float loadMargin,float unloadMargin,
    std::int32_t nameIndex,std::uint32_t selectorId);

// Readable recovered controller state. Native x86 field map is documented in
// STREAMING_AUDIT.md; std::vector replaces allocation plumbing, not ordering.
// These are the original controller operations, not the former facade's
// invented universal 250/350-metre sector model.
class Controller {
public:
    Position observer{0,0,0};
    std::vector<std::string> zClipExclusions;
    std::vector<std::string> resourceNames;
    std::vector<Region> regions;
    std::vector<ObserverListener*> listeners;

    void PreloadAt(const Position&,float margin); // 006A5824
    void MoveObserver(const Position&);           // 006A5880
    bool IsExcludedFromZClip(const char*,LowercasePath) const; // 006A59C8
    void PrimeResources(ResourceProvider&);            // 006A5A6C
    void UpdateResidency(std::uint32_t selectorId,ResourceProvider&); // 006A39CC
    void Preload(std::uint32_t selectorId,float margin,ResourceProvider&); // 006A3D10
    float NearestActiveDistanceSquared(std::int32_t handle) const; // 006A61F0
    void DrawRegions(ResourceProvider&,DebugDraw&) const; // 006A58D4

private:
    friend class LodSelector;
    const char* ResourceName(std::int32_t index) const;
};

struct LodLevel {
    float loadRadiusSquared;        // native +00
    float unloadRadiusSquared;      // +04
    std::int32_t nameIndex;          // +08
    std::int32_t resourceHandle;     // +0C
    bool transitionFinished;        // +10
};
static_assert(sizeof(LodLevel)==0x14);

// The optional per-region selector chooses one stream level using two sets of
// hysteresis thresholds. The selector identity is the native region owner token.
class LodSelector {
public:
    std::uint32_t identity=0;
    Position center{0,0,0};
    std::vector<LodLevel> levels;
    std::int32_t currentLevel=-1;

    void Update(Controller&,ResourceProvider&,bool asynchronous); // 006A3DC8
};

} // namespace lrc::streaming
