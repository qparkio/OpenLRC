#include "streaming_resources.h"
#include <cstring>
#include <limits>

namespace lrc::streaming {
namespace {
std::uint32_t ReadWord(foundation::ByteInput& input) {
    std::uint8_t bytes[4];input.Read(bytes,4);
    return std::uint32_t(bytes[0]) | (std::uint32_t(bytes[1])<<8) |
        (std::uint32_t(bytes[2])<<16) | (std::uint32_t(bytes[3])<<24);
}
constexpr std::uint32_t PackMagic=0x50425444;
constexpr std::uint32_t PackVersion1111=0x31313131,PackVersion1112=0x32313131;
}

TexturePack::TexturePack(TexturePackHost& host,const char* path):host_(host) {
    auto input=host_.OpenIndex(path);
    if(input) {
        status_=PackIndexStatus::BadMagic;
        if(ReadWord(*input)==PackMagic) {
            const auto version=ReadWord(*input);
            if(version!=PackVersion1111 && version!=PackVersion1112) {
                status_=PackIndexStatus::UnsupportedVersion;
                return;
            }
            const auto count=ReadWord(*input),poolSize=ReadWord(*input);
            // Native trusts these lengths and offsets. Reject malformed input
            // at the host boundary instead of reproducing an out-of-bounds read.
            if(count>std::uint32_t(std::numeric_limits<std::int32_t>::max()/16) ||
                poolSize>std::uint32_t(std::numeric_limits<std::int32_t>::max()))
                throw foundation::StreamError("DTBP invalid directory size");
            std::vector<char> names(poolSize);
            input->Read(names.data(),static_cast<std::int32_t>(poolSize));
            entries_.reserve(count);
            for(std::uint32_t index=0;index<count;++index) {
                const auto nameOffset=ReadWord(*input);
                const auto offset=ReadWord(*input),length=ReadWord(*input),reserved=ReadWord(*input);
                if(nameOffset>=poolSize)
                    throw foundation::StreamError("DTBP invalid name offset");
                const auto* end=static_cast<const char*>(std::memchr(names.data()+nameOffset,0,poolSize-nameOffset));
                if(!end) throw foundation::StreamError("DTBP unterminated name");
                entries_.push_back({std::string(names.data()+nameOffset,
                    static_cast<std::size_t>(end-(names.data()+nameOffset))),offset,length,reserved});
            }
            status_=PackIndexStatus::Loaded;
        }
    }
    input.reset(); // Native closes the index BEFORE resolving/opening async I/O.
    alignment_=1;
    if(entries_.empty()) return;
    std::string resolved=path?path:"";
    host_.ResolvePath(resolved);
    file_=host_.OpenAsync(resolved.c_str(),true);
    if(!file_) {
        file_=host_.OpenAsync(resolved.c_str(),false);
        return;
    }
    alignment_=host_.SectorSize(resolved.c_str());
    void* trial=host_.AllocateAligned(*alignment_,*alignment_);
    if(!*alignment_ || !trial) {
        host_.CloseAsync(file_);
        file_=host_.OpenAsync(resolved.c_str(),false);
        alignment_=1;
    }
    if(trial) host_.FreeAligned(trial);
}

TexturePack::~TexturePack() {host_.CloseAsync(file_);}

TextureHandle TexturePack::CreateTexture(std::int32_t id) {
    const char* name=host_.TextureName(id);
    if(!name || !*name) return 0;
    for(const auto& entry:entries_) {
        if(_stricmp(entry.name.c_str(),name)!=0) continue;
        return host_.DecodePackedTexture(file_,alignment_.value_or(1),entry.offset,
            entry.length,-1,0x4C0,0,true,false);
    }
    return 0;
}
void TexturePack::ReleaseTexture(TextureHandle texture) {
    if(texture) host_.ReleaseTexture(texture);
}

RegisteredTexturePack::RegisteredTexturePack(TexturePackHost& host,const char* path)
    :factory_(std::make_unique<TexturePack>(host,path)) {
    ids_.reserve(factory_->Entries().size());
    for(const auto& entry:factory_->Entries())
        ids_.push_back(host.RegisterTexture(entry.name.c_str(),factory_.get()));
}
RegisteredTexturePack::~RegisteredTexturePack() {
    // Native deletes the factory before releasing its ID array. No implicit
    // texture-name removal or texture destruction is performed here.
    factory_.reset();ClearTextureIds();
}
void RegisteredTexturePack::ClearTextureIds() {std::vector<std::int32_t>().swap(ids_);}

SceneRegistry::SceneRegistry(StreamingSceneHost& host):host_(host) {}
SceneRegistry::~SceneRegistry() {Clear();}
std::int32_t SceneRegistry::Add(StreamingScene* scene,std::int32_t resourceId) {
    std::size_t slot=0;
    while(slot<scenes_.size() && scenes_[slot]) ++slot;
    if(slot==scenes_.size()) {
        if(scenes_.size()==scenes_.capacity()) scenes_.reserve((scenes_.size()/8+1)*8);
        if(resourceIds_.size()==resourceIds_.capacity()) resourceIds_.reserve((resourceIds_.size()/8+1)*8);
        scenes_.push_back(nullptr);resourceIds_.push_back(-1);
    }
    resourceIds_[slot]=resourceId;scenes_[slot]=scene;
    return static_cast<std::int32_t>(slot);
}
void SceneRegistry::Load(foundation::ByteInput& input,std::int32_t resourceId) {
    Add(host_.CreateScene(input,true,2),resourceId);
}
void SceneRegistry::Remove(std::int32_t resourceId) {
    for(std::size_t index=0;index<scenes_.size();++index) {
        auto* scene=scenes_[index];
        if(!scene || resourceIds_[index]!=resourceId) continue;
        resourceIds_[index]=-1;scenes_[index]=nullptr;
        host_.DestroyScene(scene);
        while(!scenes_.empty() && !scenes_.back()) {
            scenes_.pop_back();resourceIds_.pop_back();
        }
        return;
    }
}
void SceneRegistry::Render() {
    host_.BeginRender();
    for(int group=0;group<2;++group) {
        for(std::size_t index=0;index<scenes_.size();++index) {
            auto* scene=scenes_[index];
            if(!scene || scene->secondRenderGroup!=(group!=0)) continue;
            if(clipEnabled_) host_.SetClip(*scene,clip_);
            // The original reloads the slot after the clip callback.
            host_.Render(*scenes_[index]);
        }
    }
    host_.EndRender();
}
void SceneRegistry::RenderAdditionalPass() {
    host_.BeginRender();
    for(std::size_t index=0;index<scenes_.size();++index)
        if(scenes_[index]) host_.RenderAdditionalPass(*scenes_[index]);
    host_.EndRender();
}
void SceneRegistry::Clear() {
    for(std::size_t index=scenes_.size();index>0;--index)
        if(scenes_[index-1]) host_.DestroyScene(scenes_[index-1]);
    std::vector<StreamingScene*>().swap(scenes_);
    std::vector<std::int32_t>().swap(resourceIds_);
}

} // namespace lrc::streaming
