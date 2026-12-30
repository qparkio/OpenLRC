#include "../include/anim_v20/AnimPostBlend.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include "AnimPostBlendMath.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>

namespace dagor::animation {
namespace {
int inlineIndex(const AnimationState& state,int parameter,int word) {
    const auto bits=state.readInlineWord(parameter,word);int value;std::memcpy(&value,&bits,4);return value;
}
int findNode(const GeometryNodeTree& tree,const std::string& name) {
    const int index=name=="::root" ? 0 : tree.find(name.c_str());
    return index>=tree.count() ? -1 : index;
}
}

PostBlendRegistry::PostBlendRegistry(std::shared_ptr<PostBlendMemory> memory)
    :memory_(memory ? std::move(memory) : DefaultPostBlendMemory()),nodeAllocator_(memory_->currentTemporary) {
    if(!nodeAllocator_ || !memory_->objectRegistry)throw std::invalid_argument("post-blend allocator context");
}
PostBlendRegistry::~PostBlendRegistry() {
    // Embedded context 005A96FA..005A97B0 frees weights BEFORE releasing
    // node owners. Concrete node destructors can reenter unregister here.
    if(nativeWeights_)memory_->currentTemporary->release(memory_->currentTemporary->context,nativeWeights_);
    nativeWeights_=nullptr;weights_.clear();
    for(int i=0;i<count();++i)unregisterNode(i,node(i));
    lifetime_.reset();
    if(nodes_.data)nodeAllocator_->release(nodeAllocator_->context,nodes_.data);
}
GraphPostBlendNode* PostBlendRegistry::node(int index) const {
    if(index<0 || index>=count())throw std::out_of_range("post-blend slot");
    return reinterpret_cast<GraphPostBlendNode* const*>(nodes_.data)[index];
}
int PostBlendRegistry::registerNode(GraphPostBlendNode* value) {
    for(int i=0;i<count();++i)if(!node(i)) {
        // The hole path constructs a temporary Ptr, assigns the slot, then
        // releases the temporary. Trace callbacks observe both increments.
        if(value)value->AddRef();
        reinterpret_cast<GraphPostBlendNode**>(nodes_.data)[i]=value;
        if(value) {value->AddRef();value->Release();}
        return i;
    }
    int index=count();
    if(nodes_.count==nodes_.capacity) {
        const auto bytes=static_cast<std::uint32_t>(((nodes_.count+16)/16)*16*sizeof(GraphPostBlendNode*));
        auto* replacement=static_cast<unsigned char*>(nodeAllocator_->reallocate(nodeAllocator_->context,nodes_.data,bytes));
        const auto actual=nodeAllocator_->getSize(nodeAllocator_->context,replacement);
        if(replacement) {nodes_.data=replacement;nodes_.capacity=static_cast<int>(actual/sizeof(GraphPostBlendNode*));}
        else index=lrc::foundation::InsertRecords(nodes_,*nodeAllocator_,index,1,sizeof(GraphPostBlendNode*),&value,16);
        if(!replacement) {
            // InsertRecords already advanced the count when successful.
            if(index>=0 && node(index))node(index)->AddRef();
            if(nativeWeights_)memory_->currentTemporary->release(memory_->currentTemporary->context,nativeWeights_);
            nativeWeights_=nullptr;weights_.assign(count(),std::nullopt);
            if(count()>0)nativeWeights_=static_cast<float*>(memory_->currentTemporary->allocate(memory_->currentTemporary->context,static_cast<std::uint32_t>(count()*4)));
            return index;
        }
    }
    reinterpret_cast<GraphPostBlendNode**>(nodes_.data)[nodes_.count++]=value;
    if(value)value->AddRef();
    if(nativeWeights_)memory_->currentTemporary->release(memory_->currentTemporary->context,nativeWeights_);
    nativeWeights_=nullptr;weights_.assign(count(),std::nullopt);
    if(count()>0)nativeWeights_=static_cast<float*>(memory_->currentTemporary->allocate(memory_->currentTemporary->context,static_cast<std::uint32_t>(count()*4)));
    return index;
}
bool PostBlendRegistry::unregisterNode(int index,const GraphPostBlendNode* expectedNode) {
    if(index<0 || index>=count()) {diagnostics_.emplace_back("invalid post-blend slot index");return false;}
    auto* previous=node(index);
    if(previous && previous!=expectedNode) {diagnostics_.emplace_back("post-blend slot identity mismatch");return false;}
    reinterpret_cast<GraphPostBlendNode**>(nodes_.data)[index]=nullptr;
    if(previous)previous->Release();
    return true;
}
void PostBlendRegistry::prepareWeights() {
    if(count() && !nativeWeights_)throw std::logic_error("native post-blend weight allocation is null");
    weights_.assign(count(),0.0f);
    if(count())std::fill_n(nativeWeights_,count(),0.0f);
}
void PostBlendRegistry::setWeight(int index,float value) {
    if(!nativeWeights_)throw std::logic_error("native post-blend weight allocation is null");
    weights_.at(index)=value;nativeWeights_[index]=value;
}
void PostBlendRegistry::accumulate(int index,float weight) {
    auto& destination=weights_.at(index);
    if(!destination)throw std::logic_error("native post-blend weight allocation has not been initialized by the caller");
    *destination += weight;
    nativeWeights_[index]=*destination;
}

GraphPostBlendNode::GraphPostBlendNode(GraphControllerKind kind,PostBlendRegistry& context,GraphParameterLayout& parameters,const char* first,const char* second)
    :DObject(*context.memory()->objectRegistry),memory_(context.memory()),kind_(kind),context_(context),contextLifetime_(context.lifetime()) {
    if(kind!=GraphControllerKind::AlignNode && kind!=GraphControllerKind::RotateNode)
        throw std::invalid_argument("invalid animation post-blend kind");
    slot_=context_.registerNode(this);
    if(kind_==GraphControllerKind::AlignNode) {
        alignmentTarget_.allocator=memory_->currentStrings ? memory_->currentStrings : memory_->fallbackStrings;
        source_.allocator=memory_->currentStrings ? memory_->currentStrings : memory_->fallbackStrings;
        inlineParameter_=parameters.addInline(first,8,5);
    } else {
        targetAllocator_=memory_->currentTemporary;
        angleParameter_=parameters.add(first,1);courseParameter_=parameters.add(second,1);
    }
}
GraphPostBlendNode::~GraphPostBlendNode() {
    releaseFields();
    if(slot_!=-1 && !contextLifetime_.expired())context_.unregisterNode(slot_,this);
    slot_=-1;
}
GraphPostBlendNode* GraphPostBlendNode::create(GraphControllerKind kind,PostBlendRegistry& context,GraphParameterLayout& parameters,const char* first,const char* second) {
    auto memory=context.memory();
    void* storage=memory->allocateObject(memory->context,kind==GraphControllerKind::AlignNode ? 104 : 60,sizeof(GraphPostBlendNode));
    if(!storage)throw std::bad_alloc();
    try {return new(storage) GraphPostBlendNode(kind,context,parameters,first,second);}
    catch(...) {memory->releaseObject(memory->context,storage);throw;}
}
void GraphPostBlendNode::DeleteThis() {
    destroyObject(1);
}
void GraphPostBlendNode::destroyObject(unsigned flags) {
    auto memory=memory_; // registry must outlive the DObject base destructor
    this->~GraphPostBlendNode();if(flags&1)memory->releaseObject(memory->context,this);
}
std::shared_ptr<StateNode> GraphPostBlendNode::retainNativeOwner() {
    AddRef();return std::shared_ptr<StateNode>(this,[](StateNode* node) {static_cast<GraphPostBlendNode*>(node)->Release();});
}
const PostBlendString& GraphPostBlendNode::target(int index) const {
    if(index<0 || index>=targetCount())throw std::out_of_range("post-blend target");
    return kind_==GraphControllerKind::AlignNode ? alignmentTarget_ : reinterpret_cast<const PostBlendString*>(targets_.data)[index];
}
std::vector<std::string> GraphPostBlendNode::targets() const {
    std::vector<std::string> result;for(int i=0;i<targetCount();++i)result.emplace_back(target(i).text());return result;
}
void GraphPostBlendNode::releaseFields() noexcept {
    if(kind_==GraphControllerKind::AlignNode) {source_.release();alignmentTarget_.release();}
    else {
        for(int i=0;i<targets_.count;++i)reinterpret_cast<PostBlendString*>(targets_.data)[i].release();
        if(targets_.data)targetAllocator_->release(targetAllocator_->context,targets_.data);
    }
}
void GraphPostBlendNode::appendTarget(const char* text) {
    PostBlendString temporary;temporary.allocator=memory_->currentStrings;
    if(!temporary.allocator)throw std::logic_error("native rotate temporary String has null allocator");
    if(text)temporary.assign(text);
    int index=targets_.count;
    if(targets_.count==targets_.capacity) {
        const auto bytes=static_cast<std::uint32_t>((targets_.capacity+8)*sizeof(PostBlendString));
        const bool resized=targets_.data && memory_->resizeInPlace && memory_->resizeInPlace(memory_->context,*targetAllocator_,targets_.data,bytes);
        if (resized) {
            targets_.capacity = int(targetAllocator_->getSize(targetAllocator_->context, targets_.data) / sizeof(PostBlendString));
            if (targets_.capacity <= index) { temporary.release(); throw std::bad_alloc(); }
            ++targets_.count;
        } else {
            index = lrc::foundation::InsertRecords(targets_, *targetAllocator_, index, 1, sizeof(PostBlendString), &temporary, 8);
        }
    } else ++targets_.count;
    if(index>=0) {
        auto& entry=reinterpret_cast<PostBlendString*>(targets_.data)[index];
        entry={};entry.allocator=temporary.allocator;
        if(temporary.storage.count) {
            entry.storage.data=static_cast<unsigned char*>(entry.allocator->allocate(entry.allocator->context,temporary.storage.count));
            const auto actual=entry.allocator->getSize(entry.allocator->context,entry.storage.data);
            if(entry.storage.data) {
                entry.storage.capacity=static_cast<int>(actual);entry.storage.count=temporary.storage.count;
                std::memcpy(entry.storage.data,temporary.storage.data,temporary.storage.count);
            }
        }
    }
    temporary.release();
}
void GraphPostBlendNode::configureAlign(const char* target,const char* source,const std::array<float,3>& euler) {
    alignmentTarget_.assign(target);source_.assign(source);
    const auto basis=postblend::eulerOffset(euler);
    std::copy(basis.begin(),basis.end(),offset_.begin());
}
void GraphPostBlendNode::configureRotate(GraphParameterLayout& parameters,const char* variable,
    std::vector<const char*> targets,float multiplier,float addition,float courseAddition) {
    for(const auto* name:targets)appendTarget(name);
    multiplier_=multiplier;angleAddition_=addition;courseAddition_=courseAddition;
    inlineParameter_=parameters.addInline(variable,targets_.count*4,5);
}
void GraphPostBlendNode::bindNodes(AnimationState& state,const GeometryNodeTree& tree) {
    if(kind_==GraphControllerKind::AlignNode) {
        state.writeInlineWord(inlineParameter_,0,static_cast<std::uint32_t>(findNode(tree,target(0).text())));
        state.writeInlineWord(inlineParameter_,1,static_cast<std::uint32_t>(findNode(tree,source_.text())));
    } else {
        std::vector<int> indices;indices.reserve(targetCount());
        for(int i=0;i<targetCount();++i)indices.push_back(findNode(tree,target(i).text()));
        // 005BAFB4 puts -1 last, then compares signed indices. Duplicates stay.
        // Equal integer records have no identity whose permutation can differ.
        std::sort(indices.begin(),indices.end(),[](int a,int b) {return b==-1 ? a!=-1 : a!=-1 && a<b;});
        for(std::size_t i=0;i<indices.size();++i)state.writeInlineWord(inlineParameter_,static_cast<int>(i),static_cast<std::uint32_t>(indices[i]));
    }
}
void GraphPostBlendNode::evaluate(AnimationState&,float weight,void*,BlendDispatcher&) {context_.accumulate(slot_,weight);}
void GraphPostBlendNode::apply(AnimationState& state,float weight,GeometryNodeTree& tree) {
    if(kind_==GraphControllerKind::AlignNode)applyAlign(state,weight,tree);else applyRotate(state,weight,tree);
}
void GraphPostBlendNode::applyAlign(AnimationState& state,float weight,GeometryNodeTree& tree) {
    // The original obtains the inline pointer even on the zero-weight branch.
    const int target=inlineIndex(state,inlineParameter_,0),source=inlineIndex(state,inlineParameter_,1);
    if(!(weight>.001f) || target==-1 || source==-1)return;
    tree.calculateThrough(target);tree.calculateThrough(source);tree.invalidateAfter(target);
    auto& node = tree.node(target);
    postblend::applyAlignment(node.world.data(), tree.node(source).world.data(),
                              offset_.data(), node.local.data(), weight);
}
void GraphPostBlendNode::applyRotate(AnimationState& state,float weight,GeometryNodeTree& tree) {
    if(!(weight>.001f) || targets_.count==0)return;
    if(inlineIndex(state,inlineParameter_,0)==-1)return;
    const float angle = float((double(state.getFloat(angleParameter_)) * multiplier_ + angleAddition_) / targets_.count);
    const double course = (double(state.getFloat(courseParameter_)) + courseAddition_) * postblend::pi / 180.0;
    const auto turn = postblend::rotateAboutAxis(angle, course);
    for (int i = 0; i < targets_.count; ++i) {
        const int target = inlineIndex(state, inlineParameter_, i);
        if (target < 0 || target >= tree.count()) continue;
        tree.calculateThrough(target);
        postblend::applyRotation(tree.node(target).world.data(), turn, weight);
        tree.invalidateAfter(target);
    }
}

bool GraphControllerRegistry::createPostBlendController(const lrc::foundation::DataBlock& block) {
    const char* name=block.GetStr("name",nullptr);
    const bool align=block.BlockName() && (block.BlockName()[0]=='a' || block.BlockName()[0]=='A');
    const char* angleName=align ? nullptr : block.GetStr("param",nullptr);
    const char* courseName=align ? nullptr : block.GetStr("axis_course",nullptr);
    if(!name)return reject("not found 'name' param");
    if(!align && !angleName)return reject("not found 'param' param");
    if(!align && !courseName)return reject("not found 'axis_course' param");
    const auto variable=std::string("var")+name;
    auto* raw=GraphPostBlendNode::create(align ? GraphControllerKind::AlignNode : GraphControllerKind::RotateNode,postBlendContext_,parameters_,align ? variable.c_str() : angleName,courseName);
    // The constructor's context reference already owns the object. This local
    // host view is borrowed; graph registration creates its separate owner.
    std::shared_ptr<GraphPostBlendNode> node(raw,[](GraphPostBlendNode*) {});
    if(align) {
        const auto euler=block.GetPoint3("rot_euler",{});
        const char* target=block.GetStr("targetNode",""),*source=block.GetStr("srcNode","");
        node->configureAlign(target,source,{{euler.x,euler.y,euler.z}});
    } else {
        const float multiplier=block.GetReal("kMul",1),addition=block.GetReal("kAdd",0),courseAddition=block.GetReal("kCourseAdd",0);
        std::vector<const char*> targets;
        for(int i=0;i<block.ParamCount();++i)if(block.GetParamType(i)==lrc::foundation::ParamType::String &&
            block.ParamName(i) && std::strcmp(block.ParamName(i),"targetNode")==0) {
            targets.push_back(block.GetStr(i));
        }
        node->configureRotate(parameters_,variable.c_str(),std::move(targets),multiplier,addition,courseAddition);
    }
    registerNode(std::move(node),name);return true;
}
} // namespace dagor::animation
