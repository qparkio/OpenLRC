#include "../include/anim_v20/AnimGraphControllers.h"
#include <cstring>
#include <stdexcept>
#include <type_traits>

namespace dagor::animation {
namespace {
template<class T> using Is=std::decay_t<T>;
std::shared_ptr<GraphControllerServices> sharedServices() {
    static auto services=std::make_shared<GraphControllerServices>();return services;
}
bool equalAscii(const char* left,const char* right) {
    if (!left || !right)return left==right;
    for (;;) {
        unsigned a=static_cast<unsigned char>(*left++),b=static_cast<unsigned char>(*right++);
        if (a>='A' && a<='Z')a+='a'-'A';
        if (b>='A' && b<='Z')b+='a'-'A';
        if (a!=b)return false;
        if (!a)return true;
    }
}
bool blockNamed(const lrc::foundation::DataBlock& block,const char* name) {
    return block.BlockName() && std::strcmp(block.BlockName(),name)==0;
}
GraphBlendNode& checkedNode(StateNode& node) {
    auto* typed=dynamic_cast<GraphBlendNode*>(&node);
    if (!typed)throw std::invalid_argument("animation graph requires a registered node adapter");
    return *typed;
}
}
void GraphControllerNode::evaluate(AnimationState& state,float weight,void* context,BlendDispatcher& dispatcher) {
    std::visit([&](auto& body) {
        using T=Is<decltype(body)>;
        if constexpr(std::is_same_v<T,BitSwitchController>)body.evaluate(state,weight,context);
        else if constexpr(!std::is_same_v<T,std::monostate>)body.evaluate(state,weight,context,dispatcher);
    },body_);
}
void GraphControllerNode::initialize(AnimationState& state) {
    std::visit([&](auto& body) {
        using T=Is<decltype(body)>;
        if constexpr(std::is_same_v<T,Fifo3Controller> || std::is_same_v<T,KeyedBlendController> ||
            std::is_same_v<T,RandomSelectorController> || std::is_same_v<T,HubController> ||
            std::is_same_v<T,BitSwitchController>)body.initialize(state);
    },body_);
}
bool GraphControllerNode::contains(AnimationState& state,const void* target,BlendNodeQueries& queries) {
    return std::visit([&](auto& body)->bool {
        using T=Is<decltype(body)>;const void* translated=target==this ? &body : target;
        if constexpr(std::is_same_v<T,HubController>)return body.contains(state,translated,queries);
        else if constexpr(std::is_same_v<T,KeyedBlendController> || std::is_same_v<T,RandomSelectorController>)
            return body.contains(state,translated);
        else if constexpr(std::is_same_v<T,TimedTransitionController>)return body.contains(translated);
        else return target==this;
    },body_);
}
float GraphControllerNode::duration(AnimationState& state,BlendNodeQueries& queries) {
    return std::visit([&](auto& body)->float {
        using T=Is<decltype(body)>;
        if constexpr(std::is_same_v<T,KeyedBlendController> || std::is_same_v<T,RandomSelectorController>)
            return body.duration(state,queries);
        else if constexpr(std::is_same_v<T,TimedTransitionController>)return body.duration();
        else return 1;
    },body_);
}
void GraphControllerNode::setNormalizedTime(AnimationState& state,float value) {
    if(auto* body=std::get_if<TimedTransitionController>(&body_))body->setNormalizedTime(state,value);
}
float GraphControllerNode::normalizedTime(AnimationState& state) {
    if(auto* body=std::get_if<TimedTransitionController>(&body_))return body->normalizedTime(state);
    return 0;
}
void GraphControllerNode::resetTime(AnimationState& state,float offset) {
    std::visit([&](auto& body) {
        using T=Is<decltype(body)>;
        if constexpr(std::is_same_v<T,HubController> || std::is_same_v<T,RandomSelectorController> ||
            std::is_same_v<T,TimedTransitionController>)body.resetTime(state,offset);
    },body_);
}
float GraphControllerNode::timeToSync(AnimationState& state,float offset) {
    return std::visit([&](auto& body)->float {
        using T=Is<decltype(body)>;
        if constexpr(std::is_same_v<T,RandomSelectorController> || std::is_same_v<T,TimedTransitionController>)
            return body.timeToSync(state,offset);
        else return offset;
    },body_);
}
void GraphControllerNode::resume(AnimationState& state,bool rewind) {
    std::visit([&](auto& body) {
        using T=Is<decltype(body)>;
        if constexpr(std::is_same_v<T,RandomSelectorController>)body.resume(state,rewind,services_->randomSeed);
        else if constexpr(std::is_same_v<T,HubController> || std::is_same_v<T,KeyedBlendController> ||
            std::is_same_v<T,TimedTransitionController>)body.resume(state,rewind);
    },body_);
}
bool GraphControllerNode::hasTag(AnimationState& state,int tag,BlendNodeQueries& queries) {
    return std::visit([&](auto& body)->bool {
        using T=Is<decltype(body)>;
        if constexpr(std::is_same_v<T,HubController> || std::is_same_v<T,RandomSelectorController> ||
            std::is_same_v<T,TimedTransitionController>)return body.hasTag(state,tag,queries);
        else return false;
    },body_);
}
const void* GraphControllerNode::controllerIdentity() const noexcept {
    return std::visit([](const auto& body)->const void* {return &body;},body_);
}

GraphControllerRegistry::GraphControllerRegistry(std::shared_ptr<GraphControllerServices> services,std::shared_ptr<PostBlendMemory> postMemory)
    :postBlendContext_(std::move(postMemory)),services_(services ? std::move(services) : sharedServices()) {}
GraphControllerRegistry::~GraphControllerRegistry() {
    // 005A93C1..005A94CB: named node owners are released in ascending
    // order, then the root, then the embedded blend context.
    for(auto& node:nodes_)node.reset();
    root_.reset();
}
int GraphControllerRegistry::registerNode(std::shared_ptr<GraphBlendNode> node,const char* name) {
    const int index=names_.Add(name);
    if(index<0)throw std::invalid_argument("native graph node registration requires a name");
    if(index>=static_cast<int>(nodes_.size()))nodes_.resize(static_cast<std::size_t>(index)+1);
    auto temporary=RetainStateNode(std::move(node));
    nodes_[index]=std::dynamic_pointer_cast<GraphBlendNode>(RetainStateNode(temporary));return index;
}
void GraphControllerRegistry::setRoot(std::shared_ptr<GraphBlendNode> node) {root_=std::dynamic_pointer_cast<GraphBlendNode>(RetainStateNode(std::move(node)));}
std::shared_ptr<GraphBlendNode> GraphControllerRegistry::find(const char* name) const {
    const int index=names_.Find(name);return index<0 ? nullptr : nodes_.at(index);
}
const char* GraphControllerRegistry::nameOf(const GraphBlendNode* node) const {
    for(std::size_t i=nodes_.size();i>0;--i)if(nodes_[i-1].get()==node)return names_.Name(static_cast<int>(i-1));
    return nullptr;
}
GraphBlendNode* GraphControllerRegistry::nodeForController(const void* identity) const noexcept {
    for(const auto& node:nodes_)if(node && (node.get()==identity || node->controllerIdentity()==identity))return node.get();
    for(const auto& node:unregistered_)if(node && (node.get()==identity || node->controllerIdentity()==identity))return node.get();
    return root_ && (root_.get()==identity || root_->controllerIdentity()==identity) ? root_.get() : nullptr;
}
void GraphControllerRegistry::initialize(AnimationState& state) {
    for(std::size_t i=0;i<nodes_.size();++i) {
        if(!nodes_[i])throw std::logic_error("native graph initialization dereferences a null registered node");
        nodes_[i]->initialize(state);
    }
}
bool GraphControllerRegistry::reject(const char* message,std::shared_ptr<GraphControllerNode> node) {
    diagnostics_.emplace_back(message);
    if(node)unregistered_.push_back(std::move(node));
    return false;
}

bool GraphControllerRegistry::createController(const lrc::foundation::DataBlock& block) {
    const char* type=block.BlockName();
    if(equalAscii(type,"planar"))return false; // actual empty native branch
    if(equalAscii(type,"alignNode") || equalAscii(type,"rotateNode"))
        return createPostBlendController(block);
    const bool sequence=equalAscii(type,"fifo"),fifo=equalAscii(type,"fifo3");
    const bool null=equalAscii(type,"null") || equalAscii(type,"stub");
    const bool linear=equalAscii(type,"linear"),keyed=equalAscii(type,"linearPoly");
    const bool random=equalAscii(type,"randomSwitch"),hub=equalAscii(type,"hub");
    const bool direct=equalAscii(type,"directSync"),transition=equalAscii(type,"blender"),bits=equalAscii(type,"BIS");
    if(!(sequence||fifo||null||linear||keyed||random||hub||direct||transition||bits))return false;
    const char* name=block.GetStr("name");
    const char* explicitParameter=(null||hub) ? nullptr : block.GetStr("varname");
    if(sequence||fifo) {
        if(!explicitParameter)return reject("not found 'varname' param");
    } else if(!name)return reject("not found 'name' param");
    if(null) {
        if(std::strcmp(type,"stub")==0 && names_.Find(name)!=-1)return false;
        registerNode(std::make_shared<GraphControllerNode>(services_),name);return true;
    }
    const std::string parameter=explicitParameter ? explicitParameter : std::string("var")+name;
    std::shared_ptr<GraphControllerNode> result;
    if(sequence)result=std::make_shared<GraphControllerNode>(GraphControllerKind::Sequence,services_,
        std::in_place_type<SequenceController>,parameters_,parameter.c_str());
    else if(fifo)result=std::make_shared<GraphControllerNode>(GraphControllerKind::Fifo3,services_,
        std::in_place_type<Fifo3Controller>,parameters_,parameter.c_str());
    else if(linear)result=std::make_shared<GraphControllerNode>(GraphControllerKind::Linear,services_,
        std::in_place_type<LinearRangeController>,parameters_,parameter.c_str());
    else if(keyed)result=std::make_shared<GraphControllerNode>(GraphControllerKind::Keyed,services_,
        std::in_place_type<KeyedBlendController>,parameters_,parameter.c_str());
    else if(random)result=std::make_shared<GraphControllerNode>(GraphControllerKind::Random,services_,
        std::in_place_type<RandomSelectorController>,parameters_,parameter.c_str());
    else if(hub)result=std::make_shared<GraphControllerNode>(GraphControllerKind::Hub,services_,
        std::in_place_type<HubController>,parameters_,block.GetBool("const",0) ? nullptr : parameter.c_str());
    else if(direct)result=std::make_shared<GraphControllerNode>(GraphControllerKind::DirectSync,services_,
        std::in_place_type<DirectSyncController>,parameters_,parameter.c_str(),services_->directSyncSources);
    else if(transition)result=std::make_shared<GraphControllerNode>(GraphControllerKind::Transition,services_,
        std::in_place_type<TimedTransitionController>,parameters_,parameter.c_str());
    else result=std::make_shared<GraphControllerNode>(GraphControllerKind::BitSwitch,services_,
        std::in_place_type<BitSwitchController>,parameters_,parameter.c_str(),
        static_cast<std::uint32_t>(block.GetInt("maskAnd",0)),static_cast<std::uint32_t>(block.GetInt("maskEq",0)));
    auto missing=[&](const char* childName) {
        const auto message=std::string("blend node <")+childName+"> not found!";
        return reject(message.c_str(),result);
    };
    if(hub||linear||keyed||direct) {
        for(int i=0;i<block.BlockCount();++i) {
            const auto& child=*block.GetBlock(i);if(!blockNamed(child,"child"))continue;
            const char* childName=child.GetStr("name");
            const char* sourceName=direct ? child.GetStr("linked_to") : nullptr;
            if(!childName)return reject(direct ? "<name> is not defined in DirectSync child" : "<name> is not defined in hub child",result);
            if(direct && !sourceName)return reject("<linked_to> is not defined in DirectSync child",result);
            auto childNode=find(childName);if(!childNode)return missing(childName);
            if(hub)result->controller<HubController>().addChild(childNode,child.GetBool("enabled",1),child.GetReal("weight",1));
            else if(linear)result->controller<LinearRangeController>().addChild(childNode,child.GetReal("start",0),child.GetReal("end",1));
            else if(keyed)result->controller<KeyedBlendController>().addChild(childNode,child.GetReal("val",0));
            else result->controller<DirectSyncController>().addChild(childNode,sourceName,child.GetReal("offset",0),
                child.GetReal("scale",1),child.GetReal("clamp0",0),child.GetReal("clamp1",.999f));
        }
    } else if(random) {
        if(const auto* weights=block.GetBlockByName("weight")) {
            const auto* repeats=block.GetBlockByName("maxrepeat");
            for(int i=0;i<weights->ParamCount();++i) {
                if(weights->GetParamType(i)!=lrc::foundation::ParamType::Real)continue;
                auto child=find(weights->ParamName(i));if(!child)continue;
                const int maximum=repeats ? repeats->GetInt(nameOf(child.get()),1) : 1;
                result->controller<RandomSelectorController>().addChild(child,weights->GetReal(i),maximum);
            }
        }
        result->controller<RandomSelectorController>().transformWeights(false);
    } else if(transition||bits) {
        std::array<std::shared_ptr<GraphBlendNode>,2> children;
        for(int i=0;i<2;++i) {
            const char* childName=block.GetStr(i ? "node2" : "node1");
            if(!childName) {if(bits)return reject("node1 not defined!",result);continue;}
            children[i]=find(childName);if(!children[i])return missing(childName);
            if(transition)result->controller<TimedTransitionController>().setChild(i,children[i]);
        }
        if(transition) {
            result->controller<TimedTransitionController>().setDuration(block.GetReal("duration",1));
            result->controller<TimedTransitionController>().setBlendDuration(block.GetReal("morph",1));
        } else {
            const char* fifoName=block.GetStr("fifo");
            if(!fifoName)return reject("node1 not defined!",result);
            auto owner=find(fifoName);
            if(!owner)return reject((std::string("blend node <")+fifoName+"> (fifo) not found!").c_str(),result);
            if(owner->kind()!=GraphControllerKind::Fifo3)
                return reject((std::string("blend node <")+fifoName+"> is not fifo3!").c_str(),result);
            auto& controller=result->controller<BitSwitchController>();
            controller.setChildren(children[0],block.GetReal("morph1",0),children[1],block.GetReal("morph2",0));
            auto& fifoBody=dynamic_cast<GraphControllerNode&>(*owner).controller<Fifo3Controller>();
            controller.setFifo(std::shared_ptr<Fifo3Controller>(owner,&fifoBody));
        }
    }
    if(!name) {unregistered_.push_back(std::move(result));return false;}
    registerNode(std::move(result),name);return true;
}

bool GraphControllerRegistry::loadControllerGraph(const lrc::foundation::DataBlock& block) {
    return loadGraph(block,nullptr,nullptr,nullptr);
}

void GraphControllerRegistry::evaluate(StateNode& node,AnimationState& state,float weight,void* context) {
    checkedNode(node).evaluate(state,weight,context,*this);
}
bool GraphControllerRegistry::contains(StateNode& node,AnimationState& state,const void* target) {
    return checkedNode(node).contains(state,target,*this);
}
float GraphControllerRegistry::duration(StateNode& node,AnimationState& state) {return checkedNode(node).duration(state,*this);}
bool GraphControllerRegistry::hasTag(StateNode& node,AnimationState& state,int tag) {return checkedNode(node).hasTag(state,tag,*this);}
} // namespace dagor::animation
