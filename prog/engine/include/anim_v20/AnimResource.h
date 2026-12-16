#pragma once
#include "AnimData.h"
#include "../../recovery/foundation.h"
#include <memory>
#include <optional>

namespace dagor::animation {
// A native channel descriptor copies pointers/count/weight, not the pointed-to
// keys. The resource owner below keeps those arrays and names alive. Resizing
// or replacing their backing arrays while a view exists is not a valid native
// operation either; editing a key in place remains observable through masks.
struct ResourceTrack {
    const char* name=nullptr;
    float weight=0;
    const std::int32_t* ticks=nullptr;
    const float* coefficients=nullptr;
    std::size_t keyCount=0;
};
struct ResourceChannel {
    KeyType type=KeyType::Vector;
    std::uint32_t semantic=0;
    std::vector<ResourceTrack> tracks;
};
struct ResourceCommonChannels {
    std::optional<ResourceChannel> position,scale,rotation;
    std::optional<ResourceTrack> linearVelocity,angularVelocity;
};

// Semantic counterpart of the native 0x88-byte AnimData resource. Host owners
// are not native DObject pointers. Original backing-data and source fields are
// +80/+84; a mask owns the source but only owns its descriptor arrays itself.
class AnimResource final {
public:
    AnimResource(); // 005B6550
    AnimResource(std::shared_ptr<AnimResource> source,
                 const lrc::foundation::NameMap& mask); // 005B86E0
    ~AnimResource(); // ownership path 005B5C44, host allocator boundary
    AnimResource(const AnimResource&)=delete;
    AnimResource& operator=(const AnimResource&)=delete;

    // 005B6644 refuses to load into a masked resource before reading input.
    // The established checked AnimData parser handles ordinary resources.
    bool load(const void*,std::size_t,std::string* error=nullptr);
    const std::vector<ResourceChannel>& channels() const noexcept {return channels_;}
    const ResourceCommonChannels& commonChannels() const noexcept {return common_;}
    const std::vector<Label>& labels() const noexcept;
    int findLabel(const char* name,bool required=false) const;
    const std::shared_ptr<AnimResource>& source() const noexcept {return source_;}
private:
    void rebuildViews();
    void selectCommonChannels();
    std::shared_ptr<AnimResource> source_;
    AnimData owned_;
    std::vector<ResourceChannel> channels_;
    ResourceCommonChannels common_;
};
} // namespace dagor::animation
