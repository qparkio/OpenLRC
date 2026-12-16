#include "../include/anim_v20/AnimResourceCache.h"
#include <cstring>
#include <limits>

namespace dagor::animation {
namespace {
bool equalAscii(const char* a,const char* b) {
    for(;;) {
        unsigned x=static_cast<unsigned char>(*a++),y=static_cast<unsigned char>(*b++);
        if(x>='A' && x<='Z')x+='a'-'A';
        if(y>='A' && y<='Z')y+='a'-'A';
        if(x!=y)return false;
        if(!x)return true;
    }
}
// Keep the proven native transfer grouping, including the legacy 0x100
// look-ahead/seek-back. Parsing coefficients and descriptors remains the
// already recovered AnimData implementation; this adapter materializes its
// checked byte-input representation without adding an invented GetSize call.
class CaptureInput {
public:
    explicit CaptureInput(lrc::foundation::FileInput& input):input_(input) {}
    std::size_t read(std::uint64_t count) {
        if(count>static_cast<std::uint64_t>(std::numeric_limits<std::int32_t>::max()))
            throw lrc::foundation::StreamError("A2D read size exceeds signed native range");
        const auto at=bytes_.size();bytes_.resize(at+static_cast<std::size_t>(count));
        input_.Read(bytes_.data()+at,static_cast<std::int32_t>(count));return at;
    }
    std::uint32_t word(std::size_t offset) const {std::uint32_t n;std::memcpy(&n,bytes_.data()+offset,4);return n;}
    void back8() {input_.SeekRelative(-8);bytes_.resize(bytes_.size()-8);}
    std::vector<std::uint8_t> finish() {return std::move(bytes_);}
private:
    lrc::foundation::FileInput& input_;
    std::vector<std::uint8_t> bytes_;
};
std::vector<std::uint8_t> readNativeInput(lrc::foundation::FileInput& input) {
    CaptureInput capture(input);capture.read(16);
    if(capture.word(0)!=0x4d494e41)return capture.finish();
    auto version=capture.word(4),header=capture.word(8);
    if(version==0x200) {
        capture.read(20);if(header!=0x24)return capture.finish();
        const auto names=capture.word(16),times=capture.word(20),keys=capture.word(24);
        const auto labels=capture.word(28),types=capture.word(32);
        capture.read(std::uint64_t(names)+std::uint64_t(times)*4+keys);
        capture.read(std::uint64_t(labels)*8);
        for(std::uint32_t i=0;i<types;++i) {
            const auto at=capture.read(16);const auto type=capture.word(at),groups=capture.word(at+12);
            if(type!=static_cast<std::uint32_t>(KeyType::Vector) && type!=static_cast<std::uint32_t>(KeyType::Quaternion) &&
               type!=static_cast<std::uint32_t>(KeyType::Scalar))continue;
            for(std::uint32_t j=0;j<groups;++j) {
                capture.read(4);const auto countAt=capture.read(4);const auto count=capture.word(countAt);
                capture.read(std::uint64_t(count)*4);capture.read(std::uint64_t(count)*4);capture.read(std::uint64_t(count)*4);
            }
        }
    } else if(version<=0x150) {
        capture.read(40);
        if(version==0x100 && header==0x30){capture.back8();version=0x150;header=0x38;}
        if(version!=0x150 || header!=0x38)return capture.finish();
        const auto positions=capture.word(16),scales=capture.word(20),rotations=capture.word(24);
        const auto names=capture.word(40),labels=capture.word(44);
        const auto positionNodes=capture.word(28),scaleNodes=capture.word(32),rotationNodes=capture.word(36);
        capture.read(std::uint64_t(names)+(std::uint64_t(positions)+scales+rotations)*4+
            (std::uint64_t(positions)+scales)*48+std::uint64_t(rotations)*64);
        capture.read(std::uint64_t(labels)*8);
        capture.read(std::uint64_t(positionNodes)*12);capture.read(std::uint64_t(scaleNodes)*12);capture.read(std::uint64_t(rotationNodes)*12);
    }
    return capture.finish();
}
struct CloseFile {
    lrc::foundation::FileSystemRegistry& registry;lrc::foundation::FileHandle* handle;
    ~CloseFile(){registry.Close(handle);}
};
}
AnimResourceCache::~AnimResourceCache(){clear();}
std::shared_ptr<AnimResource> AnimResourceCache::load(const char* filename) {
    if(!filename)throw std::invalid_argument("native animation cache requires a filename");
    for(auto i=entries_.rbegin();i!=entries_.rend();++i)
        if(equalAscii(filename,i->filename.c_str()))return i->resource;
    auto* file=files_.Open(filename,0x11);if(!file)return {};
    CloseFile close{files_,file};lrc::foundation::FileInput input(file);
    const auto index=entries_.size();entries_.push_back({filename,std::make_shared<AnimResource>()});
    auto bytes=readNativeInput(input);
    // Original retains and returns this resource even when load returns false.
    // Keep indexed access after callbacks: the cache is a live process array.
    entries_.at(index).resource->load(bytes.data(),bytes.size());
    return entries_.at(index).resource;
}
std::shared_ptr<AnimResource> AnimResourceCache::loadMasked(const char* filename,
    const lrc::foundation::NameMap& mask) {
    auto source=load(filename);
    return std::make_shared<AnimResource>(std::move(source),mask);
}
void AnimResourceCache::clear() {
    for(auto& entry:entries_){entry.filename.clear();entry.resource.reset();}
    entries_.clear();entries_.shrink_to_fit();
}
} // namespace dagor::animation
