#include "../include/anim_v20/AnimPostBlend.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include "ExtendedFloat.h"
#include "PostBlendReal.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>

namespace dagor::animation {
namespace {
using Real=detail::PostBlendReal;
using Matrix3=std::array<float,9>;
using IntermediateMatrix3=std::array<Real,9>;
using Quaternion=std::array<Real,4>; // x,y,z,w
constexpr float pi=3.1415927410125732421875f;
constexpr Matrix3 identity{{1,0,0,0,1,0,0,0,1}};
constexpr Matrix3 exchangeXZ{{0,0,1,0,1,0,1,0,0}};

// The native routines are expanded x87 code. Algorithms are typed C++, with
// explicit float/double stores and actual 80-bit scalar intermediates on
// MSVC x86. Finite fixtures are compared word-for-word with complete original
// functions on the processor. Arbitrary nonfinite payload/control-word/exception
// behavior remains a documented boundary.
Matrix3 multiply(const Matrix3& left,const Matrix3& right) {
    Matrix3 out{};
    for(int column=0;column<3;++column)for(int row=0;row<3;++row)
        out[column*3+row]=static_cast<float>(
            static_cast<Real>(left[row])*right[column*3]+
            static_cast<Real>(left[3+row])*right[column*3+1]+
            static_cast<Real>(left[6+row])*right[column*3+2]);
    return out;
}
Matrix3 rotation(const NodeTransform& matrix) {
    Matrix3 result;std::copy_n(matrix.begin(),9,result.begin());return result;
}
std::array<Real,2> sineCosine(Real angle) {
    // FCOM/JE takes the identity shortcut for both zero and unordered.
    if(angle==0 || !(angle==angle))return {{0,1}};
    return {{Real::sine(angle),Real::cosine(angle)}};
}
Matrix3 multiply(const IntermediateMatrix3& left,const Matrix3& right) {
    Matrix3 out{};
    for(int column=0;column<3;++column)for(int row=0;row<3;++row)
        out[column*3+row]=static_cast<float>(
            (left[row]*right[column*3]+left[3+row]*right[column*3+1])+left[6+row]*right[column*3+2]);
    return out;
}
Matrix3 eulerOffset(const std::array<float,3>& degrees) {
    const auto stored=[](Real value)->Real {return static_cast<float>(value);};
    const auto z=sineCosine(Real(degrees[2])*pi/180.0);
    const Real sz=stored(z[0]),cz=stored(z[1]);
    const auto y=sineCosine(Real(degrees[1])*pi/180.0);
    const Real sy=stored(y[0]),negativeSy=stored(-y[0]),cy=y[1];
    // Rz(-z)*Ry(-y). The expanded native product keeps cos(y) live
    // across the first two columns (005BD237/005BD2BF), while sin(y)
    // comes from its float spill. Materializing three float rotation matrices
    // loses this distinction and can reverse the later quaternion sign choice.
    const Matrix3 first{{
        static_cast<float>(((cy*cz)+(sz*0))+(y[0]*0)),
        static_cast<float>(((cy*-sz)+(cz*0))+(sy*0)),
        static_cast<float>(((stored(cy)*0)+(Real(0)*0))+(sy*1)),
        static_cast<float>(((cz*0)+(Real(1)*sz))+(Real(0)*0)),
        static_cast<float>(((-sz*0)+(Real(1)*cz))+(Real(0)*0)),
        static_cast<float>((Real(0)*1)+((Real(0)*0)+(Real(1)*0))),
        static_cast<float>(((negativeSy*cz)+(sz*0))+(cy*0)),
        static_cast<float>(((cz*0)+(negativeSy*-sz))+(cy*0)),
        static_cast<float>(((Real(0)*0)+(negativeSy*0))+(cy*1))}};
    // Only X's degree conversion is stored before FSINCOS. Subsequent stores
    // of sin/cos coexist with live extended values used in the third column.
    const auto x=sineCosine(stored(Real(degrees[0])*pi/180.0));
    const Real sx=stored(x[0]),negativeSx=stored(-x[0]),cx=stored(x[1]);
    return {{
        static_cast<float>(((Real(first[6])*0)+(Real(first[3])*0))+(Real(first[0])*1)),
        static_cast<float>(((Real(first[7])*0)+(Real(first[4])*0))+(Real(first[1])*1)),
        static_cast<float>(((Real(0)*first[8])+(Real(0)*first[5]))+(Real(1)*first[2])),
        static_cast<float>(((Real(first[6])*negativeSx)+(Real(first[3])*cx))+(Real(first[0])*0)),
        static_cast<float>(((Real(first[7])*negativeSx)+(Real(first[4])*cx))+(Real(first[1])*0)),
        static_cast<float>(((cx*first[5])+(negativeSx*first[8]))+(Real(0)*first[2])),
        static_cast<float>(((Real(first[6])*x[1])+(Real(first[3])*x[0]))+(Real(first[0])*0)),
        static_cast<float>(((x[1]*first[7])+(Real(first[4])*sx))+(Real(first[1])*0)),
        static_cast<float>((Real(0)*first[2])+((cx*first[8])+(sx*first[5])))}};
}
Real determinant(const Matrix3& m) {
    return ((static_cast<Real>(m[3])*m[7]*m[2]+static_cast<Real>(m[1])*m[5]*m[6]+
        static_cast<Real>(m[0])*m[4]*m[8])-static_cast<Real>(m[2])*m[4]*m[6])-
        static_cast<Real>(m[1])*m[3]*m[8]-static_cast<Real>(m[5])*m[7]*m[0];
}
enum class QuaternionInput {Desired,Current};
Quaternion matrixQuaternion(Matrix3 m,QuaternionInput input) {
    if(determinant(m)<0)for(int row=0;row<3;++row)m[6+row]=-m[6+row];
    auto magnitude=[](Real value) {
        return value>=0 ? static_cast<float>(Real::squareRoot(value)*.5) : 0.0f;
    };
    const float x=magnitude(((1.0+m[0])-m[4])-m[8]);
    const float y=magnitude((1.0-m[0]+m[4])-m[8]);
    const float z=magnitude(((1.0-m[0])-m[4])+m[8]);
    const float w=magnitude(static_cast<Real>(m[8])+m[4]+1.0+m[0]);
    Quaternion best{};float bestError=std::numeric_limits<float>::max();
    // The native loops enumerate 16 signs and keep the FIRST strict minimum.
    // Replacing this with a trace-based quaternion conversion changes ties,
    // reflected matrices and scaled/singular inputs.
    for(int sx=0;sx<2;++sx)for(int sy=0;sy<2;++sy)for(int sz=0;sz<2;++sz) {
        const Real qx=sx ? -x : x,qy=sy ? -y : y,qz=sz ? -z : z;
        for(int sw=0;sw<2;++sw) {
            const Real qw=sw ? -w : w;
            const Real xy=qx*qy*2,xz=qx*qz*2,yz=qy*qz*2;
            const auto stored=[](Real value)->Real {return static_cast<float>(value);};
            const Real e01=stored(xy-m[3])-2*qw*qz,e10=stored(xy-m[1])+2*qw*qz;
            Real e02,e12,e20,e21,error;
            if(sw) {
                e02=(input==QuaternionInput::Desired ? stored(xz-m[6]) : stored(xz)-m[6])+stored(2*qw*qy);
                e12=(input==QuaternionInput::Desired ? stored(yz-m[7]) : stored(yz)-m[7])+stored(-2*qw*qx);
                e20=(xz-m[2])+stored(-2*qw*qy);e21=(yz-m[5])+stored(2*qw*qx);
                error=((((e01*e01+e02*e02)+e10*e10)+e12*e12)+e20*e20)+e21*e21;
            } else if(input==QuaternionInput::Desired) {
                e02=(xz-m[6])+stored(2*qw*qy);e12=(yz-m[7])+stored(-2*qw*qx);
                e20=(xz-m[2])+stored(-2*qw*qy);e21=(yz-m[5])+stored(2*qw*qx);
                error=((e12*e12+((e01*e01+e02*e02)+stored(e10*e10)))+e20*e20)+e21*e21;
            } else {
                e02=xz+stored(2*qw*qy-m[6]);e12=yz+stored(-2*qw*qx-m[7]);
                e20=xz+stored(-2*qw*qy-m[2]);e21=yz+stored(2*qw*qx-m[5]);
                error=e21*e21+((e12*e12+((e01*e01+e02*e02)+stored(e10*e10)))+e20*e20);
            }
            // The two expanded native searches spill different residual
            // pieces to float. These stores affect which equal-cost sign wins,
            // especially when a scaled matrix produces a zero quaternion W.
            // FCOM observes the extended candidate but FST keeps the winning
            // error as binary32. A later equal mathematical candidate can
            // replace it when that stored error rounded upward.
            if(error<bestError) {bestError=static_cast<float>(error);best={{qx,qy,qz,qw}};}
        }
    }
    return best;
}
Quaternion blendQuaternion(const Quaternion& oldValue,Quaternion desired,float weight,bool align) {
    Real dot=oldValue[3]*desired[3]+oldValue[2]*desired[2]+oldValue[1]*desired[1]+oldValue[0]*desired[0];
    if(dot<0) {for(auto& value:desired)value=-value;dot=-dot;}
    constexpr float shape=-.822796881198883056640625f,amount=.585492193698883056640625f;
    const Real bend=1.0+shape*dot,k=amount*bend*bend;
    Real t;
    if(weight>.5f) {
        const Real u=1.0-weight;t=1.0-(((-3.0+u+u)*u*k+1.0+k)*u);
    } else t=(k+(-3.0+weight+weight)*weight*k+1.0)*weight;
    if(!align)t=static_cast<double>(t); // rotate 005BF2C8 / 005BF467 / 005BF4B4
    Quaternion result;
    for(int i=0;i<4;++i)result[i]=oldValue[i]+(desired[i]-oldValue[i])*t;
    const Real lengthSquared=result[3]*result[3]+result[2]*result[2]+result[1]*result[1]+result[0]*result[0];
    // Rotate calculates the length from the live W, but later normalizes its
    // double-spilled copy (005BF33C / 005BF509 -> 005BF3CF / 005BF5A2).
    if(!align)result[3]=static_cast<double>(result[3]);
    constexpr float a=1.02143514156341552734375f,b=-.532515585422515869140625f,c=-.959065973758697509765625f;
    Real reciprocal=(c+lengthSquared)*b+a;
    if(lengthSquared<=.91521198) {
        const Real storedLength=align ? static_cast<float>(lengthSquared) : lengthSquared; // align 005BC58D; rotate keeps ST
        reciprocal=((reciprocal*reciprocal*storedLength+c)*b+a)*reciprocal;
        if(storedLength<=.6521197)
            reciprocal=((reciprocal*reciprocal*storedLength+c)*b+a)*reciprocal;
    }
    for(auto& value:result)value*=reciprocal;
    if(!align)result[3]=static_cast<double>(result[3]);
    return result;
}
Matrix3 quaternionMatrix(const Quaternion& q,Real scale) {
    const Real x=q[0],y=q[1],z=q[2],w=q[3],ww=w*w,cachedW=static_cast<double>(w);
    const float storedSquare=static_cast<float>(ww); // 005BC7FD, remaining diagonal entries reload it
    return {{static_cast<float>((x*x-.5+ww)*2*scale),static_cast<float>((y*x+z*w)*2*scale),
        static_cast<float>((x*z-y*w)*2*scale),static_cast<float>((x*y-z*w)*2*scale),
        static_cast<float>((y*y-.5+storedSquare)*2*scale),static_cast<float>((y*z+cachedW*x)*2*scale),
        static_cast<float>((x*z+y*w)*2*scale),static_cast<float>((y*z-cachedW*x)*2*scale),
        static_cast<float>((z*z-.5+storedSquare)*2*scale)}};
}
Real firstColumnLength(const Matrix3& m) {
    return Real::squareRoot((static_cast<Real>(m[0])*m[0]+static_cast<Real>(m[1])*m[1])+static_cast<Real>(m[2])*m[2]);
}
IntermediateMatrix3 rotateAboutAxis(float angle,Real course) {
    const auto stored=[](Real value)->Real {return static_cast<float>(value);};
    Real x=0,y=0,z=1;
    if(course!=0 && (course==course)) {x=static_cast<float>(-Real::sine(course));z=static_cast<float>(Real::cosine(course));}
    const Real length=Real::squareRoot((x*x+y*y)+z*z);
    if(length==0 || !(length==length))return {{1,0,0,0,1,0,0,0,1}};
    x/=length;y/=length;z/=length;
    const float s=static_cast<float>(Real::sine(static_cast<Real>(angle))),c=static_cast<float>(Real::cosine(static_cast<Real>(angle)));
    const Real oneMinus=1.0-c;
    // 005BDF87..005BDFB9 cache these products in binary32. The [1] entry
    // survives FST at 005BE021 and remains extended through multiplication
    // by all three world columns; every other entry is reloaded from a float.
    const Real yy=stored(y*y),zz=stored(z*z),yz=stored(z*y),xs=stored(x*s);
    return {{stored(x*x*oneMinus+c),s*z+y*x*oneMinus,
        stored(x*z*oneMinus-y*s),stored(y*x*oneMinus-s*z),
        stored(yy*oneMinus+c),stored(yz*oneMinus+xs),
        stored(y*s+x*z*oneMinus),stored(yz*oneMinus-xs),stored(c+oneMinus*zz)}};
}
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
    destination=detail::ExtendedFloat::fromFloat(*destination).addMemory(weight).toFloat();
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
        const bool resized=memory_->resizeInPlace && memory_->resizeInPlace(memory_->context,*targetAllocator_,targets_.data,bytes);
        targetAllocator_->getSize(targetAllocator_->context,targets_.data);
        // Native 005C00A8 stores the boolean success value as the pointer.
        // Keep this invalid-memory branch explicit instead of claiming that
        // a repaired in-place allocator path is original behavior.
        if(resized) {temporary.release();throw std::logic_error("native rotate resize success stores invalid pointer 1");}
        index=lrc::foundation::InsertRecords(targets_,*targetAllocator_,index,1,sizeof(PostBlendString),&temporary,8);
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
    detail::PostBlendPrecisionScope precision;
    alignmentTarget_.assign(target);source_.assign(source);
    const auto basis=eulerOffset(euler);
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
    detail::PostBlendPrecisionScope precision;
    if(kind_==GraphControllerKind::AlignNode)applyAlign(state,weight,tree);else applyRotate(state,weight,tree);
}
void GraphPostBlendNode::applyAlign(AnimationState& state,float weight,GeometryNodeTree& tree) {
    // The original obtains the inline pointer even on the zero-weight branch.
    const int target=inlineIndex(state,inlineParameter_,0),source=inlineIndex(state,inlineParameter_,1);
    if(!(weight>.001f) || target==-1 || source==-1)return;
    tree.calculateThrough(target);tree.calculateThrough(source);tree.invalidateAfter(target);
    auto& destination=tree.node(target).world;
    const auto desired=multiply(multiply(rotation(tree.node(source).world),rotation(offset_)),rotation(tree.node(target).local));
    auto result=desired;
    if(weight<.999f)result=quaternionMatrix(blendQuaternion(matrixQuaternion(multiply(rotation(destination),exchangeXZ),QuaternionInput::Current),
        matrixQuaternion(desired,QuaternionInput::Desired),weight,true),firstColumnLength(desired));
    result=multiply(result,exchangeXZ);
    std::copy(result.begin(),result.end(),destination.begin()); // translation is preserved verbatim
}
void GraphPostBlendNode::applyRotate(AnimationState& state,float weight,GeometryNodeTree& tree) {
    if(!(weight>.001f) || targets_.count==0)return;
    if(inlineIndex(state,inlineParameter_,0)==-1)return;
    const float angle=static_cast<float>((static_cast<Real>(state.getFloat(angleParameter_))*multiplier_+angleAddition_)/Real(targets_.count));
    const Real course=(static_cast<Real>(state.getFloat(courseParameter_))+courseAddition_)*pi/180.0;
    const auto turn=rotateAboutAxis(angle,course);
    for(int i=0;i<targets_.count;++i) {
        const int target=inlineIndex(state,inlineParameter_,static_cast<int>(i));
        tree.calculateThrough(target);
        // Native checks only index[0]. A mixed valid/missing target list later
        // dereferences node[-1]. at() reports that invalid access after the same
        // earlier mutations; silently discarding missing targets is incorrect.
        auto& destination=tree.node(target).world;
        const auto desired=multiply(turn,rotation(destination));
        auto result=desired;
        if(weight<.999f)result=multiply(quaternionMatrix(blendQuaternion(
            matrixQuaternion(multiply(rotation(destination),exchangeXZ),QuaternionInput::Current),matrixQuaternion(multiply(desired,exchangeXZ),QuaternionInput::Desired),weight,false),
            firstColumnLength(desired)),exchangeXZ);
        std::copy(result.begin(),result.end(),destination.begin());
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
