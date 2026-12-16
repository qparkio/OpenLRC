#include "../include/anim_v20/AnimData.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <fstream>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <utility>

namespace dagor::animation {
namespace {
bool equalName(const std::string& left,const char* right) {
    if(!right) return false;
    std::size_t i=0;
    for(;i<left.size() && right[i];++i)
        if(std::tolower(static_cast<unsigned char>(left[i]))!=
           std::tolower(static_cast<unsigned char>(right[i]))) return false;
    return i==left.size() && !right[i];
}
std::int32_t signedBits(std::uint32_t value) {
    std::int32_t result;std::memcpy(&result,&value,4);return result;
}
std::int32_t inclusiveSpan(std::int32_t start,std::int32_t end) {
    std::uint32_t difference=static_cast<std::uint32_t>(end)-static_cast<std::uint32_t>(start);
    difference+=signedBits(difference)>0 ? 1u : std::uint32_t(-1);
    return signedBits(difference);
}
class Reader {
public:
    Reader(const void* bytes,std::size_t size):bytes_(static_cast<const unsigned char*>(bytes)),size_(size) {
        if(!bytes && size) throw std::runtime_error("null A2D data");
    }
    const unsigned char* take(std::size_t count) {
        if(count>size_-position_) throw std::runtime_error("truncated A2D data");
        const auto* result=bytes_+position_;position_+=count;return result;
    }
    std::uint32_t word() { const auto* p=take(4);return std::uint32_t(p[0])|(std::uint32_t(p[1])<<8)|(std::uint32_t(p[2])<<16)|(std::uint32_t(p[3])<<24); }
    std::size_t remaining() const { return size_-position_; }
    void rewind(std::size_t count) {
        if(count>position_) throw std::runtime_error("A2D seek before start");
        position_-=count;
    }
private:
    const unsigned char* bytes_;std::size_t size_,position_=0;
};
std::size_t checkedBytes(std::uint32_t count,std::size_t stride) {
    if(count>std::numeric_limits<std::size_t>::max()/stride) throw std::runtime_error("A2D size overflow");
    return std::size_t(count)*stride;
}
std::string readName(const unsigned char* names,std::size_t size,std::uint32_t offset) {
    if(offset>=size) throw std::runtime_error("A2D string offset outside name block");
    const auto* end=static_cast<const unsigned char*>(std::memchr(names+offset,0,size-offset));
    if(!end) throw std::runtime_error("unterminated A2D name");
    return std::string(reinterpret_cast<const char*>(names+offset),reinterpret_cast<const char*>(end));
}
const Track* findTrack(const ChannelGroup* group,const char* name) {
    if(group) for(auto i=group->tracks.rbegin();i!=group->tracks.rend();++i)
        if(equalName(i->nodeName,name)) return &*i;
    return nullptr;
}
}

bool AnimData::load(const void* bytes,std::size_t size,std::string* error) {
    try {
        Reader input(bytes,size);
        if(input.word()!=0x4d494e41) throw std::runtime_error("A2D magic is not ANIM");
        const auto version=input.word();
        if(version==0x200) return loadVersion200(bytes,size,error);
        if(version<=0x150) return loadLegacy(bytes,size,error);
        throw std::runtime_error("unsupported A2D version");
    } catch(const std::exception& exception) { if(error) *error=exception.what();return false; }
}

bool AnimData::loadFile(const char* filename,std::string* error) {
    if(!filename) {if(error)*error="null A2D filename";return false;}
    std::ifstream file(filename,std::ios::binary);
    if(!file) {if(error)*error="cannot open A2D file";return false;}
    std::vector<char> bytes((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());
    return load(bytes.data(),bytes.size(),error);
}

bool AnimData::loadLegacy(const void* bytes,std::size_t size,std::string* error) {
    try {
        Reader input(bytes,size);
        if(input.word()!=0x4d494e41) throw std::runtime_error("A2D magic is not ANIM");
        auto version=input.word(),headerSize=input.word();input.word();
        const auto positionKeys=input.word(),scaleKeys=input.word(),rotationKeys=input.word();
        const auto positionNodes=input.word(),scaleNodes=input.word(),rotationNodes=input.word();
        const auto nameBytes=input.word(),labelCount=input.word();
        auto linearKeys=input.word(),angularKeys=input.word();
        if(version==0x100 && headerSize==0x30) {
            // Original deliberately reads ten words, then backs up eight
            // bytes when the earlier format only supplied eight words.
            linearKeys=angularKeys=0;input.rewind(8);version=0x150;headerSize=0x38;
        }
        if(version!=0x150 || headerSize!=0x38) throw std::runtime_error("unsupported legacy A2D header");
        const auto* sourceNames=input.take(nameBytes);
        std::vector<unsigned char> ownedNames(sourceNames,sourceNames+nameBytes);
        auto* names=ownedNames.data();
        const auto timeCount=std::size_t(positionKeys)+scaleKeys+rotationKeys;
        if(timeCount>input.remaining()/4) throw std::runtime_error("truncated legacy A2D times");
        const auto* times=input.take(timeCount*4);
        const auto* positions=input.take(checkedBytes(positionKeys,48));
        const auto* scales=input.take(checkedBytes(scaleKeys,48));
        const auto* rotations=input.take(checkedBytes(rotationKeys,64));
        AnimData loaded;
        if(labelCount>input.remaining()/8) throw std::runtime_error("truncated legacy A2D labels");
        for(std::uint32_t i=0;i<labelCount;++i) {
            const auto offset=input.word();Label label;
            label.name=readName(names,nameBytes,offset);label.tick=signedBits(input.word());
            const auto end=label.name.find_last_not_of(" \r\n\t");label.name.resize(end==std::string::npos ? 0 : end+1);
            names[offset+label.name.size()]=0;loaded.labels.push_back(std::move(label));
        }
        std::size_t timeIndex=0;
        auto track=[&](const unsigned char* keyBlock,std::size_t keyIndex,std::size_t keyCount,std::size_t capacity,std::size_t stride) {
            if(keyIndex>capacity || keyCount>capacity-keyIndex || timeIndex>timeCount || keyCount>timeCount-timeIndex)
                throw std::runtime_error("legacy A2D key/tick range outside block");
            Track result;Reader tickReader(times+timeIndex*4,keyCount*4);
            for(std::size_t i=0;i<keyCount;++i) result.ticks.push_back(signedBits(tickReader.word()));
            Reader keyReader(keyBlock+keyIndex*stride,keyCount*stride);result.coefficients.resize(keyCount*(stride/4));
            for(float& value:result.coefficients) {auto bits=keyReader.word();std::memcpy(&value,&bits,4);}
            timeIndex+=keyCount;return result;
        };
        // Legacy velocity keys precede ordinary position keys inside the same
        // block and are counted in positionKeys. Native does not initialize
        // their unused weights; owning recovery gives those weights zero.
        std::size_t positionIndex=0;
        std::vector<ChannelGroup> velocityGroups;
        for(int angular=0;angular<2;++angular) {
            const auto count=angular ? angularKeys : linearKeys;if(!count) continue;
            ChannelGroup group;group.type=KeyType::Vector;group.semantic=angular ? AngularVelocitySemantic : LinearVelocitySemantic;
            auto value=track(positions,positionIndex,count,positionKeys,48);
            value.nodeName=angular ? "origin_ang_vel_node_name" : "origin_lin_vel_node_name";
            group.tracks.push_back(std::move(value));velocityGroups.push_back(std::move(group));positionIndex+=count;
        }
        auto nodes=[&](KeyType type,std::uint32_t semantic,std::uint32_t nodeCount,const unsigned char* block,std::size_t count,std::size_t stride,std::size_t initial) {
            if(nodeCount>input.remaining()/12) throw std::runtime_error("truncated legacy A2D node descriptors");
            ChannelGroup group;group.type=type;group.semantic=semantic;std::size_t keyIndex=initial;
            for(std::uint32_t i=0;i<nodeCount;++i) {
                const auto offset=input.word(),keys=input.word(),weight=input.word();
                auto value=track(block,keyIndex,keys,count,stride);value.nodeName=readName(names,nameBytes,offset);
                std::memcpy(&value.weight,&weight,4);group.tracks.push_back(std::move(value));keyIndex+=keys;
            }
            if(keyIndex!=count) throw std::runtime_error("legacy A2D key total does not match node descriptors");
            if(count) loaded.groups.push_back(std::move(group));
        };
        nodes(KeyType::Vector,PositionSemantic,positionNodes,positions,positionKeys,48,positionIndex);
        nodes(KeyType::Vector,ScaleSemantic,scaleNodes,scales,scaleKeys,48,0);
        for(auto& group:velocityGroups) loaded.groups.push_back(std::move(group));
        nodes(KeyType::Quaternion,RotationSemantic,rotationNodes,rotations,rotationKeys,64,0);
        *this=std::move(loaded);if(error)error->clear();return true;
    } catch(const std::exception& exception) {if(error)*error=exception.what();return false;}
}

bool AnimData::loadVersion200(const void* bytes,std::size_t size,std::string* error) {
    try {
        Reader input(bytes,size);
        if(input.word()!=0x4d494e41) throw std::runtime_error("A2D magic is not ANIM");
        if(input.word()!=0x200) throw std::runtime_error("only recovered A2D version 0x200 is supported");
        const auto headerSize=input.word();input.word(); // original reserved flags
        const auto nameBytes=input.word(),timeCount=input.word(),keyBytes=input.word();
        const auto labelCount=input.word(),typeCount=input.word();
        if(headerSize!=0x24) throw std::runtime_error("A2D 0x200 header size is not 0x24");
        const auto* nameBlock=input.take(nameBytes);
        std::vector<unsigned char> ownedNames(nameBlock,nameBlock+nameBytes);
        auto* names=ownedNames.data();
        const auto* times=input.take(checkedBytes(timeCount,4));
        const auto* keys=input.take(keyBytes);
        if(labelCount>input.remaining()/8) throw std::runtime_error("truncated A2D label table");
        AnimData loaded;
        loaded.labels.reserve(labelCount);
        for(std::uint32_t i=0;i<labelCount;++i) {
            const auto offset=input.word();
            Label label;label.name=readName(names,nameBytes,offset);label.tick=signedBits(input.word());
            // 005B72D6..005B731C strips only this explicit trailing character set.
            const auto end=label.name.find_last_not_of(" \r\n\t");
            label.name.resize(end==std::string::npos ? 0 : end+1);
            // Native names alias one mutable block. Trimming a label also
            // changes a track or later label pointing at the same string.
            names[offset+label.name.size()]=0;
            loaded.labels.push_back(std::move(label));
        }
        if(typeCount>input.remaining()/16) throw std::runtime_error("truncated A2D channel type table");
        for(std::uint32_t typeIndex=0;typeIndex<typeCount;++typeIndex) {
            const auto type=static_cast<KeyType>(input.word());
            const auto keyOffset=input.word(),timeOffset=input.word(),groupCount=input.word();
            const std::size_t keyStride=type==KeyType::Vector ? 48 : type==KeyType::Quaternion ? 64 : type==KeyType::Scalar ? 16 : 0;
            // The original ignores unknown type headers without reading groups.
            if(!keyStride) continue;
            if(groupCount>input.remaining()/8) throw std::runtime_error("truncated A2D channel groups");
            // Original replaces the array when the same type appears twice.
            loaded.groups.erase(std::remove_if(loaded.groups.begin(),loaded.groups.end(),
                [type](const ChannelGroup& g){return g.type==type;}),loaded.groups.end());
            std::size_t consumedKeys=0;
            for(std::uint32_t groupIndex=0;groupIndex<groupCount;++groupIndex) {
                ChannelGroup group;group.type=type;group.semantic=input.word();
                const auto nodeCount=input.word();
                if(nodeCount>input.remaining()/12) throw std::runtime_error("truncated A2D node descriptors");
                std::vector<std::uint32_t> counts(nodeCount),nameOffsets(nodeCount),weights(nodeCount);
                for(auto& n:counts) n=input.word();
                for(auto& n:nameOffsets) n=input.word();
                for(auto& n:weights) n=input.word();
                group.tracks.reserve(nodeCount);
                for(std::uint32_t node=0;node<nodeCount;++node) {
                    Track track;track.nodeName=readName(names,nameBytes,nameOffsets[node]);
                    std::memcpy(&track.weight,&weights[node],4);
                    const auto count=std::size_t(counts[node]);
                    if(timeOffset>timeCount || consumedKeys>timeCount-timeOffset || count>timeCount-timeOffset-consumedKeys)
                        throw std::runtime_error("A2D track time range outside block");
                    if(keyOffset>keyBytes || consumedKeys>(keyBytes-keyOffset)/keyStride || count>(keyBytes-keyOffset)/keyStride-consumedKeys)
                        throw std::runtime_error("A2D track key range outside block");
                    Reader timeReader(times+4*(timeOffset+consumedKeys),4*count);
                    track.ticks.reserve(count);
                    for(std::size_t k=0;k<count;++k) track.ticks.push_back(signedBits(timeReader.word()));
                    track.coefficients.resize(count*(keyStride/4));
                    // The format and this supported engine target are little-endian IEEE float32.
                    Reader keyReader(keys+keyOffset+consumedKeys*keyStride,count*keyStride);
                    for(float& value:track.coefficients) { auto bits=keyReader.word();std::memcpy(&value,&bits,4); }
                    consumedKeys+=count;group.tracks.push_back(std::move(track));
                }
                loaded.groups.push_back(std::move(group));
            }
        }
        *this=std::move(loaded);if(error) error->clear();return true;
    } catch(const std::exception& exception) { if(error) *error=exception.what();return false; }
}

bool AnimData::loadVersion200File(const char* filename,std::string* error) {
    if(!filename) { if(error) *error="null A2D filename";return false; }
    std::ifstream file(filename,std::ios::binary);
    if(!file) { if(error) *error="cannot open A2D file";return false; }
    std::vector<char> bytes((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());
    return loadVersion200(bytes.data(),bytes.size(),error);
}

int AnimData::findLabel(const char* name,bool required) const {
    for(const auto& label:labels) if(equalName(label.name,name)) return label.tick;
    if(required) throw std::runtime_error(std::string("label <")+(name ? name : "(null)")+"> not found");
    return -1;
}
const ChannelGroup* AnimData::findGroup(KeyType type,std::uint32_t semantic) const {
    for(auto i=groups.rbegin();i!=groups.rend();++i) if(i->type==type && i->semantic==semantic) return &*i;
    return nullptr;
}
CommonChannels AnimData::commonChannels() const {
    return {findGroup(KeyType::Vector,PositionSemantic),findGroup(KeyType::Vector,ScaleSemantic),
        findGroup(KeyType::Quaternion,RotationSemantic),
        findTrack(findGroup(KeyType::Vector,LinearVelocitySemantic),"origin_lin_vel_node_name"),
        findTrack(findGroup(KeyType::Vector,AngularVelocitySemantic),"origin_ang_vel_node_name")};
}
void TimedLeafRange::setRange(std::int32_t start,std::int32_t end,float seconds) {
    if(!(static_cast<double>(seconds)>=0.0001)) throw std::domain_error("animation duration must be at least 0.0001 seconds");
    startTick=currentTick=start;span=inclusiveSpan(start,end);duration=seconds;
    ticksPerSecond=currentRate=static_cast<float>(static_cast<double>(span)/seconds);
}
void TimedLeafRange::setRange(const AnimData* data,const char* start,const char* end,float seconds) {
    if(data) setRange(data->findLabel(start,true),data->findLabel(end,true),seconds);
}
void TimedLeafRange::setSyncPoint(const AnimData* data,const char* label) {
    if(!data) return;
    const auto tick=data->findLabel(label,true);
    const auto difference=signedBits(static_cast<std::uint32_t>(tick)-static_cast<std::uint32_t>(startTick));
    syncTime=std::abs(static_cast<double>(ticksPerSecond))<0.00001 ? 0.0f :
        static_cast<float>(static_cast<double>(difference)/ticksPerSecond);
}
void ParametricLeafRange::setRange(std::int32_t start,std::int32_t end,float minimum,float maximum) {
    startTick=start;span=inclusiveSpan(start,end);parameterStart=minimum;parameterSpan=maximum-minimum;
}
void ParametricLeafRange::setRange(const AnimData* data,const char* start,const char* end,float minimum,float maximum) {
    if(data) setRange(data->findLabel(start,true),data->findLabel(end,true),minimum,maximum);
}

} // namespace dagor::animation
