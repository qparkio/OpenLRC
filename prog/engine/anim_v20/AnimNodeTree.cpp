#include "../include/anim_v20/AnimNodeTree.h"
#include "ExtendedFloat.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace dagor::animation {
namespace {
bool equalAscii(const char* a,const char* b) {
    for(;;) {
        unsigned left=static_cast<unsigned char>(*a++),right=static_cast<unsigned char>(*b++);
        if(left>='A' && left<='Z')left+=32;if(right>='A' && right<='Z')right+=32;
        if(left!=right)return false;if(!left)return true;
    }
}
std::uint32_t word(const std::vector<std::uint8_t>& bytes,std::size_t offset) {
    if(offset>bytes.size() || bytes.size()-offset<4)throw lrc::foundation::StreamError("geometry node payload offset");
    std::uint32_t value;std::memcpy(&value,bytes.data()+offset,4);return value;
}
}
int GeometryNodeTree::find(const char* name) const {
    if(!name)throw std::invalid_argument("native geometry name lookup requires a nonnull name");
    for(int i=0;i<count();++i)if(equalAscii(nodes_[i].name.c_str(),name))return i;
    return -1;
}
void GeometryNodeTree::calculateNode(int index) {
    auto& target=nodes_.at(index);
    if(target.parent<0 || target.parent>=count())throw std::out_of_range("nonroot geometry node parent");
    const auto& parent=nodes_[target.parent].world;const auto& local=target.local;NodeTransform world;
    // Preserve both the original sum order and the x87 64-bit intermediates.
    // Native stores binary32 only once each complete component is available.
    // The compiler caches some operands in x87 registers, while other local
    // coefficients are FMUL memory sources. These forms differ for SNaNs:
    // FLD first quiets a signalling input; a direct memory source does not.
    // Indexed by output column, output row, then dot-product term.
    static constexpr bool memorySource[4][3][3]={
        {{false,false,true},{false,false,true},{false,false,false}},
        {{true,true,true},{true,true,true},{false,false,false}},
        {{true,true,false},{true,false,false},{false,false,false}},
        {{false,true,true},{false,true,true},{false,true,true}}};
    for(int column=0;column<4;++column)for(int row=0;row<3;++row) {
        const auto product=[&](int term) {
            const auto left=parent[term*3+row],right=local[column*3+term];
            return memorySource[column][row][term] ? detail::ExtendedFloat::productMemory(left,right)
                : detail::ExtendedFloat::product(left,right);
        };
        auto value=product(0);
        if(column==3)value=value.addMemory(parent[9+row]);
        value=value.add(product(1));value=value.add(product(2));
        world[column*3+row]=value.toFloat();
    }
    target.world=world;
}
void GeometryNodeTree::calculateAll() {
    if(validThrough_>=count() || nodes_.empty())return;
    if(validThrough_<0) {nodes_[0].world=nodes_[0].local;validThrough_=0;}
    for(int i=validThrough_+1;i<count();++i)calculateNode(i);
    validThrough_=count();
}
void GeometryNodeTree::calculateThrough(int index) {
    if(validThrough_>=count() || nodes_.empty())return;
    if(validThrough_<0) {nodes_[0].world=nodes_[0].local;validThrough_=0;}
    if(index<=validThrough_)return;
    if(index>=count())throw std::out_of_range("native geometry calculateThrough exceeds node storage");
    for(int i=validThrough_+1;i<=index;++i)calculateNode(i);
    validThrough_=index;
}
void GeometryNodeTree::invalidateAfter(int index) noexcept {
    validThrough_=std::min(std::max(index,-1),validThrough_);
}
void GeometryNodeTree::invalidateAll() noexcept {validThrough_=-1;}
void GeometryNodeTree::load(lrc::foundation::ByteInput& input) {
    std::int32_t size,count;input.Read(&size,4);input.Read(&count,4);
    if(size<0 || count<0 || static_cast<std::uint64_t>(count)*112>static_cast<std::uint32_t>(size))
        throw lrc::foundation::StreamError("geometry node payload size");
    // Retain the original packed child-list/auxiliary payload; only fields
    // interpreted by the native relocation body become semantic host values.
    payload_.resize(static_cast<std::size_t>(size));input.Read(payload_.data(),size);
    std::vector<GeometryNode> nodes(static_cast<std::size_t>(count));
    for(int i=0;i<count;++i) {
        auto& node=nodes[i];const auto base=static_cast<std::size_t>(i)*112;
        node.childDataOffset=word(payload_,base);node.childCount=word(payload_,base+4);
        const auto parent=word(payload_,base+8);
        if(parent!=0xffffffffu && (parent%112 || parent/112>=static_cast<unsigned>(count)))
            throw lrc::foundation::StreamError("geometry parent relocation");
        node.parent=parent==0xffffffffu ? -1 : static_cast<int>(parent/112);
        std::memcpy(node.local.data(),payload_.data()+base+12,48);
        std::memcpy(node.world.data(),payload_.data()+base+60,48);
        const auto name=word(payload_,base+108);
        if(name>=payload_.size())throw lrc::foundation::StreamError("geometry name relocation");
        const auto* first=reinterpret_cast<const char*>(payload_.data()+name);
        const auto* end=static_cast<const char*>(std::memchr(first,0,payload_.size()-name));
        if(!end)throw lrc::foundation::StreamError("unterminated geometry node name");
        node.name.assign(first,end);
    }
    nodes_=std::move(nodes);validThrough_=-1;
}
} // namespace dagor::animation
