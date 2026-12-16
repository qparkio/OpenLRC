#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace dagor::animation {

// Original A2D values. These identifiers are data-format IDs, not the invented
// sequential enums in the older AnimTypes compatibility model.
enum class KeyType : std::uint32_t {
    Vector=0x577084e5, Quaternion=0x39056464, Scalar=0xee0bd66a
};
constexpr std::uint32_t PositionSemantic=0xe66cf0cc;
constexpr std::uint32_t ScaleSemantic=0x48d43d77;
constexpr std::uint32_t RotationSemantic=0x8d490ae4;
constexpr std::uint32_t LinearVelocitySemantic=0x31de5f48;
constexpr std::uint32_t AngularVelocitySemantic=0x09fd7093;

struct Label { std::string name;std::int32_t tick=0; };
struct Track {
    std::string nodeName;
    float weight=0;
    std::vector<std::int32_t> ticks;
    // Each native key contains four values (vector: 12 floats, quaternion:
    // 16, scalar: 4). Preserve every coefficient; do not reduce to one pose.
    std::vector<float> coefficients;
};
struct ChannelGroup {
    KeyType type=KeyType::Vector;
    std::uint32_t semantic=0;
    std::vector<Track> tracks;
};
struct CommonChannels {
    const ChannelGroup* position=nullptr;
    const ChannelGroup* scale=nullptr;
    const ChannelGroup* rotation=nullptr;
    const Track* linearVelocity=nullptr;
    const Track* angularVelocity=nullptr;
};

class AnimData {
public:
    // Recovered 0x005B6644 dispatch, 0x005B66C4 and 0x005B770C. A checked
    // owning representation replaces the native allocator/pointer storage.
    bool load(const void* bytes,std::size_t size,std::string* error=nullptr);
    bool loadFile(const char* filename,std::string* error=nullptr);
    bool loadVersion200(const void* bytes,std::size_t size,std::string* error=nullptr);
    bool loadVersion200File(const char* filename,std::string* error=nullptr);
    bool loadLegacy(const void* bytes,std::size_t size,std::string* error=nullptr);
    int findLabel(const char* name,bool required=false) const; // 0x005B61A8
    CommonChannels commonChannels() const; // 0x005B7374
    const ChannelGroup* findGroup(KeyType type,std::uint32_t semantic) const;
    std::vector<Label> labels;
    std::vector<ChannelGroup> groups;
};

// Leaf range arithmetic recovered separately from the still-unrecovered full
// blend graph. Native storage is at +48/+4C/+50/+54/+58 and +18/+14.
struct TimedLeafRange {
    std::int32_t startTick=0,span=0,currentTick=0;
    float ticksPerSecond=0,duration=0,syncTime=0,currentRate=0;
    void setRange(std::int32_t start,std::int32_t end,float seconds); // 0x005A87E4
    void setRange(const AnimData* data,const char* start,const char* end,float seconds); // 0x005A87A4
    void setRange(const AnimData& data,const char* start,const char* end,float seconds) { setRange(&data,start,end,seconds); }
    void setSyncPoint(const AnimData* data,const char* label); // 0x005A8860
};
struct ParametricLeafRange {
    std::int32_t startTick=0,span=0;
    float parameterStart=0,parameterSpan=0;
    void setRange(std::int32_t start,std::int32_t end,float minimum,float maximum); // 0x005A9178
    void setRange(const AnimData* data,const char* start,const char* end,float minimum,float maximum); // 0x005A9134
    void setRange(const AnimData& data,const char* start,const char* end,float minimum,float maximum) { setRange(&data,start,end,minimum,maximum); }
};

} // namespace dagor::animation
