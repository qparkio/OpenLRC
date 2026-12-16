#include "../include/anim_v20/AnimResource.h"
#include <stdexcept>

namespace dagor::animation {
namespace {
bool equalAscii(const char* a,const char* b) {
    if(!a || !b)return a==b;
    for(;;) {
        unsigned x=static_cast<unsigned char>(*a++),y=static_cast<unsigned char>(*b++);
        if(x>='A' && x<='Z')x+='a'-'A';
        if(y>='A' && y<='Z')y+='a'-'A';
        if(x!=y)return false;
        if(!x)return true;
    }
}
}
AnimResource::AnimResource()=default;
AnimResource::AnimResource(std::shared_ptr<AnimResource> source,
                           const lrc::foundation::NameMap& mask):source_(std::move(source)) {
    if(!source_)throw std::invalid_argument("native masked AnimData requires a source resource");
    channels_.reserve(source_->channels_.size());
    for(const auto& group:source_->channels_) {
        ResourceChannel filtered;filtered.type=group.type;filtered.semantic=group.semantic;
        for(const auto& track:group.tracks)
            if(mask.Find(track.name)!=-1)filtered.tracks.push_back(track);
        channels_.push_back(std::move(filtered));
    }
    selectCommonChannels();
}
AnimResource::~AnimResource()=default;
bool AnimResource::load(const void* bytes,std::size_t size,std::string* error) {
    if(source_)return false;
    const bool loaded=owned_.load(bytes,size,error);
    if(loaded)rebuildViews();
    return loaded;
}
const std::vector<Label>& AnimResource::labels() const noexcept {
    return source_ ? source_->labels() : owned_.labels;
}
int AnimResource::findLabel(const char* name,bool required) const {
    return source_ ? source_->findLabel(name,required) : owned_.findLabel(name,required);
}
void AnimResource::rebuildViews() {
    channels_.clear();channels_.reserve(owned_.groups.size());
    for(const auto& group:owned_.groups) {
        ResourceChannel view;view.type=group.type;view.semantic=group.semantic;
        for(const auto& track:group.tracks)
            view.tracks.push_back({track.nodeName.c_str(),track.weight,track.ticks.data(),
                                  track.coefficients.data(),track.ticks.size()});
        channels_.push_back(std::move(view));
    }
    selectCommonChannels();
}
void AnimResource::selectCommonChannels() {
    common_={};
    auto find=[&](KeyType type,std::uint32_t semantic)->const ResourceChannel* {
        for(auto i=channels_.rbegin();i!=channels_.rend();++i)
            if(i->type==type && i->semantic==semantic)return &*i;
        return nullptr;
    };
    if(const auto* value=find(KeyType::Vector,PositionSemantic))common_.position=*value;
    if(const auto* value=find(KeyType::Vector,ScaleSemantic))common_.scale=*value;
    if(const auto* value=find(KeyType::Quaternion,RotationSemantic))common_.rotation=*value;
    auto velocity=[&](std::uint32_t semantic,const char* name)->std::optional<ResourceTrack> {
        if(const auto* group=find(KeyType::Vector,semantic))
            for(auto i=group->tracks.rbegin();i!=group->tracks.rend();++i)
                if(equalAscii(i->name,name))return *i;
        return {};
    };
    common_.linearVelocity=velocity(LinearVelocitySemantic,"origin_lin_vel_node_name");
    common_.angularVelocity=velocity(AngularVelocitySemantic,"origin_ang_vel_node_name");
}
} // namespace dagor::animation
