#pragma once
#include "AnimResource.h"
#include "../../recovery/foundation_vfs.h"

namespace dagor::animation {
// Resource cache corresponding to native process-global Tab 009332E0..EC.
// It uses the recovered registry and FileInput; packed and physical mounts
// therefore use their real existing backends, with original open flags 0x11.
class AnimResourceCache final {
public:
    struct Entry {std::string filename;std::shared_ptr<AnimResource> resource;};
    explicit AnimResourceCache(lrc::foundation::FileSystemRegistry& files):files_(files) {}
    ~AnimResourceCache();
    std::shared_ptr<AnimResource> load(const char* filename); // 005B6274
    std::shared_ptr<AnimResource> loadMasked(const char* filename,
        const lrc::foundation::NameMap& mask); // 005B6224
    void clear(); // 005B90C8
    const std::vector<Entry>& entries() const noexcept {return entries_;}
private:
    lrc::foundation::FileSystemRegistry& files_;
    std::vector<Entry> entries_;
};
} // namespace dagor::animation
