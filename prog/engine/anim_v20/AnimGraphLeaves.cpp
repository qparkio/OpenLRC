#include "../include/anim_v20/AnimGraphLeaves.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace dagor::animation {
namespace {
bool equalAscii(const char* a,const char* b) {
    if(!a || !b)return a==b;
    for(;;) {
        unsigned x=static_cast<unsigned char>(*a++),y=static_cast<unsigned char>(*b++);
        if(x>='A' && x<='Z')x+='a'-'A';if(y>='A' && y<='Z')y+='a'-'A';
        if(x!=y)return false;if(!x)return true;
    }
}
int labelTick(const std::shared_ptr<AnimResource>& resource,const char* name,std::vector<std::string>& diagnostics) {
    if(!resource)throw std::invalid_argument("native leaf label lookup requires a resource");
    for(const auto& label:resource->labels())if(equalAscii(label.name.c_str(),name))return label.tick;
    diagnostics.emplace_back(std::string("label <")+(name ? name : "(null)")+"> not found");
    return -1;
}
std::int32_t integer(double value) {
    if(!std::isfinite(value) || value>=2147483648.0 || value<=-2147483649.0)
        return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(std::trunc(value));
}
std::int32_t difference(std::int32_t a,std::int32_t b) {
    const auto raw=static_cast<std::uint32_t>(a)-static_cast<std::uint32_t>(b);
    std::int32_t value;std::memcpy(&value,&raw,4);return value;
}
// Typed form of 007C0210/007C01A0 with comparator 005A507C. Keeping its
// selection-sort and moving-pivot partitions preserves equal-tag order.
void sortTags(std::vector<TaggedTickRange>& values,int low,int high) {
    auto compare=[&](int a,int b) {return difference(values[a].tag,values[b].tag);};
    while(low<high) {
        const int count=high-low+1;
        if(count<=8) {
            for(int end=high;end>low;--end) {
                int largest=low;
                for(int i=low+1;i<=end;++i)if(compare(i,largest)>0)largest=i;
                std::swap(values[largest],values[end]);
            }
            return;
        }
        int pivot=low+count/2;
        if(compare(low,pivot)>0)std::swap(values[low],values[pivot]);
        if(compare(low,high)>0)std::swap(values[low],values[high]);
        if(compare(pivot,high)>0)std::swap(values[pivot],values[high]);
        int left=low,right=high;
        for(;;) {
            if(pivot>left)do {++left;}while(left<pivot && compare(left,pivot)<=0);
            if(pivot<=left)do {++left;}while(left<=high && compare(left,pivot)<=0);
            do {--right;}while(right>pivot && compare(right,pivot)>0);
            if(left>right)break;
            std::swap(values[left],values[right]);
            if(pivot==right)pivot=left;
        }
        ++right;
        if(pivot<right)do {--right;}while(right>pivot && compare(right,pivot)==0);
        if(pivot>=right)do {--right;}while(right>low && compare(right,pivot)==0);
        // Native iterates the shorter partition and stacks the longer one.
        if(right-low>=high-left) {sortTags(values,left,high);high=right;}
        else {sortTags(values,low,right);low=left;}
    }
}
std::pair<std::string,std::string> labelNames(const lrc::foundation::DataBlock& block,const char* key) {
    const std::string first=key ? std::string(key)+"_start" : "-undefined-";
    const std::string last=key ? std::string(key)+"_end" : "-undefined-";
    const char* a=block.GetStr("key_start",first.c_str());
    const char* b=block.GetStr("key_end",last.c_str());
    return {a ? a : "",b ? b : ""};
}
void configureMotion(GraphLeafNode& node,const lrc::foundation::DataBlock& block,float seconds,bool timed) {
    // The original rounds the degree-to-radian arguments to float before
    // FSINCOS. Host transcendental/extended-intermediate limits are explicit.
    constexpr float pi=3.1415927410125732421875f;
    const float h=static_cast<float>(static_cast<double>(block.GetReal("addMoveDirH",0))*pi/180.0);
    const float v=static_cast<float>(static_cast<double>(block.GetReal("addMoveDirV",0))*pi/180.0);
    const float distance=block.GetReal("addMoveDist",0);
    if(!timed && (distance==0 || std::isnan(distance)))return; // FCOM/JE includes unordered
    const double magnitude=timed ? static_cast<double>(distance)/seconds : distance;
    node.setExtraMotion(static_cast<float>(std::cos(static_cast<double>(h))*std::cos(static_cast<double>(v))*magnitude),
        static_cast<float>(std::sin(static_cast<double>(v))*magnitude),
        static_cast<float>(std::sin(static_cast<double>(h))*std::cos(static_cast<double>(v))*magnitude));
}
}

BlendLeafRegistry::~BlendLeafRegistry() {
    // A leaf destructor can unregister itself. Clear the slot before release,
    // as the original pointer wrapper does, and keep the table until done.
    for(auto& leaf:leaves_)leaf.reset();
    lifetime_.reset();
}
int BlendLeafRegistry::registerLeaf(std::shared_ptr<GraphBlendNode> node) {
    prepared_=false;
    for(std::size_t i=0;i<leaves_.size();++i)if(!leaves_[i]) {leaves_[i]=std::move(node);return static_cast<int>(i);}
    leaves_.push_back(std::move(node));return static_cast<int>(leaves_.size()-1);
}
bool BlendLeafRegistry::unregisterLeaf(int index,const GraphBlendNode* identity) {
    if(index<0 || index>=count()) {diagnostics_.emplace_back("invalid leaf slot index");return false;}
    if(leaves_[index] && leaves_[index].get()!=identity) {diagnostics_.emplace_back("leaf slot identity mismatch");return false;}
    leaves_[index].reset();return true;
}
void BlendLeafRegistry::prepareWeights() {weights_.assign(leaves_.size(),0);prepared_=true;}

GraphLeafNode::GraphLeafNode(GraphControllerKind kind,GraphParameterLayout& parameters,BlendLeafRegistry& context,
    std::shared_ptr<AnimResource> resource,const char* parameter,int tick)
    :kind_(kind),parameters_(parameters),context_(context),contextLifetime_(context.lifetime()),resource_(std::move(resource)),stillTick_(tick) {
    if(kind==GraphControllerKind::Continuous || kind==GraphControllerKind::Single) {
        auto& leaf=body_.emplace<TimedLeaf>();leaf.range.span=1;
        leaf.timeParameter=parameters_.add(parameter,3);
        if(kind==GraphControllerKind::Single)setRewindOnResume(1);
    } else if(kind==GraphControllerKind::Still)body_.emplace<StaticLeaf>();
    else if(kind==GraphControllerKind::Parametric) {
        auto& leaf=body_.emplace<ParametricLeaf>();leaf.range.span=1;leaf.range.parameterSpan=1;
        leaf.parameter=parameters_.add(parameter,1);
    } else throw std::invalid_argument("invalid A2D leaf type");
}
GraphLeafNode::~GraphLeafNode() {
    releaseResource();
    if(slot_!=-1 && !contextLifetime_.expired())context_.unregisterLeaf(slot_,this);
}
void GraphLeafNode::attach(const std::shared_ptr<GraphLeafNode>& owner) {
    if(owner.get()!=this || slot_!=-1)throw std::invalid_argument("leaf owner attachment");
    slot_=context_.registerLeaf(owner);std::visit([&](auto& leaf){leaf.weightSlot=slot_;},body_);
}
void GraphLeafNode::releaseResource() noexcept {resource_.reset();}
int GraphLeafNode::currentTick() const noexcept {
    if(const auto* leaf=std::get_if<TimedLeaf>(&body_))return leaf->range.currentTick;
    if(const auto* leaf=std::get_if<ParametricLeaf>(&body_))return leaf->currentTick;
    return stillTick_;
}
float GraphLeafNode::currentRate() const noexcept {
    const auto* leaf=std::get_if<TimedLeaf>(&body_);return leaf ? leaf->range.currentRate : 0;
}
void GraphLeafNode::setTimeScaleParameter(const char* name) {
    timeScaleParameter_=name ? parameters_.add(name,1) : -1;
    if(auto* leaf=std::get_if<TimedLeaf>(&body_))leaf->speedParameter=timeScaleParameter_;
}
void GraphLeafNode::enableOriginVelocity(std::uint8_t enabled) {disableOriginVelocity_=enabled==0;}
void GraphLeafNode::setAdditive(std::uint8_t value) {
    additive_=value;if(auto* leaf=std::get_if<TimedLeaf>(&body_))leaf->suppressWeight=value!=0;
}
void GraphLeafNode::setExtraMotion(float x,float y,float z) {extraMotion_={x,y,z};}
void GraphLeafNode::setNotifyOnLoop(std::uint8_t value) {notify_=value;std::get<TimedLeaf>(body_).notifyOnLoop=value!=0;}
void GraphLeafNode::setRewindOnResume(std::uint8_t value) {rewind_=value;std::get<TimedLeaf>(body_).rewindOnResume=value!=0;}
void GraphLeafNode::setLoop(std::uint8_t value) {looping_=value;std::get<ParametricLeaf>(body_).setLoop(value!=0);}
const std::vector<TaggedTickRange>& GraphLeafNode::tags() const noexcept {
    if(const auto* leaf=std::get_if<TimedLeaf>(&body_))return leaf->taggedRanges;
    if(const auto* leaf=std::get_if<ParametricLeaf>(&body_))return leaf->taggedRanges;
    return stillTags_;
}
void GraphLeafNode::loadTags(const lrc::foundation::DataBlock* block,lrc::foundation::NameMap& names,std::vector<std::string>& diagnostics) {
    auto& tags=const_cast<std::vector<TaggedTickRange>&>(this->tags());tags.clear();if(!block)return;
    for(int i=0;i<block->BlockCount();++i)if(const char* name=block->GetBlock(i)->BlockName())names.Add(name);
    for(int i=0;i<block->BlockCount();++i) {
        const auto& child=*block->GetBlock(i);const char* name=child.BlockName();
        const char* first=child.GetStr("start"),*last=child.GetStr("end");
        // Original reserves one record for every named child, but leaves
        // malformed records uninitialized before qsort. Do not invent data.
        if(!name || !first || !last)throw std::invalid_argument("native tag record contains uninitialized fields");
        const int a=labelTick(resource_,first,diagnostics),b=labelTick(resource_,last,diagnostics);
        const double start=child.GetReal("relative_start",0),end=child.GetReal("relative_end",1);
        tags.push_back({integer(a*(1-start)+b*start),integer(a*(1-end)+b*end),names.Find(name)});
    }
    if(!tags.empty())sortTags(tags,0,static_cast<int>(tags.size()-1));
}
void GraphLeafNode::evaluate(AnimationState& state,float weight,void*,BlendDispatcher&) {
    if(contextLifetime_.expired())throw std::logic_error("animation leaf outlived its graph context");
    if(auto* leaf=std::get_if<TimedLeaf>(&body_)) {
        if(kind_==GraphControllerKind::Single)leaf->evaluateSingle(state,weight,context_.weights());
        else leaf->evaluateLoop(state,weight,context_.weights());
    } else if(auto* parametric=std::get_if<ParametricLeaf>(&body_))parametric->evaluate(state,weight,context_.weights());
    else std::get<StaticLeaf>(body_).evaluate(weight,context_.weights());
}
void GraphLeafNode::initialize(AnimationState& state) {if(auto* leaf=std::get_if<TimedLeaf>(&body_))leaf->initializeTimeScale(state);}
bool GraphLeafNode::contains(AnimationState&,const void* identity,BlendNodeQueries&) {return identity==this;}
float GraphLeafNode::duration(AnimationState&,BlendNodeQueries&) {const auto* leaf=std::get_if<TimedLeaf>(&body_);return leaf ? leaf->range.duration : 0;}
void GraphLeafNode::setNormalizedTime(AnimationState& state,float phase) {if(auto* leaf=std::get_if<TimedLeaf>(&body_))leaf->setNormalizedTime(state,phase);}
float GraphLeafNode::normalizedTime(AnimationState& state) {const auto* leaf=std::get_if<TimedLeaf>(&body_);return leaf ? leaf->normalizedTime(state) : 0;}
void GraphLeafNode::resetTime(AnimationState& state,float offset) {
    if(auto* leaf=std::get_if<TimedLeaf>(&body_)) {
        if(kind_==GraphControllerKind::Single)leaf->resetSingleTime(state,offset);else leaf->resetTime(state,offset);
    }
}
float GraphLeafNode::timeToSync(AnimationState& state,float offset) {const auto* leaf=std::get_if<TimedLeaf>(&body_);return leaf ? leaf->timeToSync(state,offset) : offset;}
void GraphLeafNode::resume(AnimationState& state,bool rewind) {
    if(auto* leaf=std::get_if<TimedLeaf>(&body_)) {
        if(kind_==GraphControllerKind::Single)leaf->resumeSingle(state,rewind);else leaf->resumeLoop(state,rewind);
    }
}
bool GraphLeafNode::hasTag(AnimationState& state,int tag,BlendNodeQueries&) {
    if(const auto* leaf=std::get_if<TimedLeaf>(&body_))return leaf->hasTag(state,tag);
    if(const auto* leaf=std::get_if<ParametricLeaf>(&body_))return leaf->hasTag(state,tag);
    return false;
}
const void* GraphLeafNode::controllerIdentity() const noexcept {return std::visit([](const auto& leaf)->const void* {return &leaf;},body_);}

bool GraphControllerRegistry::createLeaf(const lrc::foundation::DataBlock& block,std::shared_ptr<AnimResource> resource) {
    const char* type=block.BlockName();
    const bool continuous=equalAscii(type,"continuous"),single=equalAscii(type,"single"),still=equalAscii(type,"still"),parametric=equalAscii(type,"parametric");
    if(!(continuous||single||still||parametric))return false;
    const char* name=block.GetStr("name");const char* key=block.GetStr("key",name);
    const char* variable=nullptr;std::string timer;int stillTick=0;
    if(parametric) {variable=block.GetStr("varname");if(!variable)return reject("not found 'varname' param");}
    else if(still) {stillTick=block.GetInt("start",-1);if(stillTick<0)stillTick=labelTick(resource,key,diagnostics_);}
    else {
        if(block.GetBool("own_timer",single ? 1 : 0)) {timer=std::string(name ? name : "")+"::timer";variable=timer.c_str();}
        else variable=block.GetStr("timer","::GlobalTime");
    }
    const auto kind=continuous ? GraphControllerKind::Continuous : single ? GraphControllerKind::Single : still ? GraphControllerKind::Still : GraphControllerKind::Parametric;
    auto node=std::make_shared<GraphLeafNode>(kind,parameters_,leafContext_,std::move(resource),variable,stillTick);
    node->attach(node);
    node->enableOriginVelocity(block.GetBool("disable_origin_vel",0)==0);
    if(still)configureMotion(*node,block,1,false);
    else if(parametric) {
        const auto labels=labelNames(block,key);auto& leaf=node->leaf<ParametricLeaf>();
        if(node->resource()) {
            const int first=labelTick(node->resource(),labels.first.c_str(),diagnostics_);
            const int last=labelTick(node->resource(),labels.second.c_str(),diagnostics_);
            leaf.range.setRange(first,last,block.GetReal("p_start",0),block.GetReal("p_end",1));
        }
        node->setLoop(block.GetBool("looping",0));configureMotion(*node,block,1,false);
        leaf.setTransform(block.GetReal("mulk",1),block.GetReal("addk",0));
    } else {
        const auto labels=labelNames(block,key);auto& leaf=node->leaf<TimedLeaf>();
        const int start=block.GetInt("start",-1),end=block.GetInt("end",-1);const float seconds=block.GetReal("time",1);
        if(start<0 || end<0) {
            if(node->resource()) {
                const int first=labelTick(node->resource(),labels.first.c_str(),diagnostics_);
                const int last=labelTick(node->resource(),labels.second.c_str(),diagnostics_);
                leaf.range.setRange(first,last,seconds);
                const int sync=labelTick(node->resource(),block.GetStr("sync_time",labels.first.c_str()),diagnostics_);
                leaf.range.syncTime=std::abs(static_cast<double>(leaf.range.ticksPerSecond))<.00001 ? 0.0f :
                    static_cast<float>(static_cast<double>(difference(sync,first))/leaf.range.ticksPerSecond);
            }
        } else leaf.range.setRange(start,end,seconds);
        node->loadTags(block.GetBlockByName("labels"),tagNames_,diagnostics_);
        node->setAdditive(block.GetBool("additive",0));
        if(seconds>0)configureMotion(*node,block,seconds,true);
        if(continuous) {
            node->setNotifyOnLoop(block.GetBool("eoa_irq",0));node->setRewindOnResume(block.GetBool("rewind",1));
            node->setTimeScaleParameter(block.GetStr("timeScaleParam"));
        }
    }
    if(name) {registerNode(std::move(node),name);return true;}
    return false; // context still owns the unnamed leaf
}
} // namespace dagor::animation
