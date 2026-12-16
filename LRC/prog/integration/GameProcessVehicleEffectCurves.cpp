#include "GameProcessVehicleEffectCurves.h"
#include "GameProcessFoundation.h"
#include "game/ScoreNativeString.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathArctangent.h"
#include "memory/MathTangent.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
GameProcessVehicleEffectCurves* activeCurves=nullptr;
template<unsigned Offset,class Result=void,class... Args>
Result Call(NativeVehicleEffectCurve& curve,Args... args) {
    using Method=Result(__thiscall*)(NativeVehicleEffectCurve*,Args...);
    return reinterpret_cast<Method>(curve.methods->slots[Offset/4])(&curve,args...);
}
NativeScoreAllocator* CurrentStrings() {
    return lrc_score_host::stringAllocator?lrc_score_host::stringAllocator:
        lrc_score_host::requiredStringAllocator();
}
template<class T> void CheckTab(const ScoreNativeTable<T>& tab) {
    if(!tab.allocator||tab.count<0||tab.capacity<tab.count||
        (!tab.entries&&(tab.count||tab.capacity))||
        (tab.entries&&tab.capacity!=static_cast<std::int32_t>(
            tab.allocator->methods->blockSize(tab.allocator,tab.entries)/sizeof(T))))
        throw std::logic_error("Invalid captured native FunctionTemplate Tab");
}
std::int32_t __fastcall curveInsertArray(void** pointer,std::int32_t* capacity,std::int32_t* count,
    NativeScoreAllocator* allocator,std::int32_t at,std::int32_t added,std::int32_t stride,
    const void* data,std::int32_t granularity) {
    const auto result=lrc_score_host::insertArray(pointer,capacity,count,allocator,at,added,stride,data,granularity);
    if(result<0)
        throw std::bad_alloc();
    return result;
}
void* __cdecl curveCopyBytes(void* destination,const void* source,std::size_t bytes) {
    //007BDE60's forward copy is used here for overlapping deletion to lower
    //addresses. memmove preserves that result without CRT memcpy's UB.
    return std::memmove(destination,source,bytes);
}
void* __fastcall curveSplineReallocate(NativeScoreAllocator* allocator,void*,void* data,
    std::uint32_t bytes) {
    auto* replacement=allocator->methods->reallocate(allocator,data,bytes);
    if(!replacement)throw std::bad_alloc(); //original0077E8B3 null tail would dereference0
    return replacement;
}
void __cdecl curveAssertion(const char*,const char*,std::int32_t) {
    throw std::logic_error("Original FunctionTemplate assertion: num_intervals > 0");
}
float NativeMath(float input,bool tangent) {
    auto& classification=GameProcessVehicleEffectCurves::Required().Foundation().MathCpuClassification();
    if(lrc::math::SelectMathBackend(classification)==lrc::math::MathBackend::Initialize)
        lrc::math::InitializeMathCpu(classification);
    std::uint32_t words;std::memcpy(&words,&input,4);
    const auto simd=lrc::math::SelectMathBackend(classification)==lrc::math::MathBackend::Simd;
    words=tangent?(simd?lrc::math::TanFloatSimd(words):lrc::math::TanFloatBaseline(words)):
        (simd?lrc::math::AtanFloatSimd(words):lrc::math::AtanFloatBaseline(words));
    std::memcpy(&input,&words,4);return input;
}
float __cdecl curveAtan(float input){return NativeMath(input,false);}
float __cdecl curveTan(float input){return NativeMath(input,true);}
#include "GameVehicleEffectCurveNative.inc"

std::int32_t __fastcall ParseCurve(NativeVehicleEffectCurve* self,void*,const NativeScoreString* input) {
    return GameProcessVehicleEffectCurves::Required().Parse(*self,*input)?1:0;
}
std::int32_t __fastcall PresetCurve(NativeVehicleEffectCurve* self,void*,std::int32_t preset) {
    return GameProcessVehicleEffectCurves::Required().SetPreset(*self,preset)?1:0;
}
NativeScoreString* __fastcall SerializeCurve(NativeVehicleEffectCurve* self,void*,NativeScoreString* output) {
    return GameProcessVehicleEffectCurves::Required().Serialize(*self,*output);
}
void __fastcall DestroyCurve(NativeVehicleEffectCurve* self,void*,std::uint32_t flags) {
    GameProcessVehicleEffectCurves::Required().Destroy(self,flags);
}
const NativeVehicleEffectCurveMethods methods{{
    reinterpret_cast<std::uintptr_t>(&curveNative0077c364),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c8d0),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c9d4),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c9fc),
    reinterpret_cast<std::uintptr_t>(&curveNative0077ca40),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c28c),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c2a0),
    reinterpret_cast<std::uintptr_t>(&curveNative0077ca58),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c2b4),
    reinterpret_cast<std::uintptr_t>(&curveNative0077caa4),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c2bc),
    reinterpret_cast<std::uintptr_t>(&curveNative0077cb28),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c2c0),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c2c4),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c2c8),
    reinterpret_cast<std::uintptr_t>(&curveNative0077cb48),
    reinterpret_cast<std::uintptr_t>(&curveNative0077cc34),
    reinterpret_cast<std::uintptr_t>(&curveNative0077cc14),
    reinterpret_cast<std::uintptr_t>(&curveNative0077ce10),
    reinterpret_cast<std::uintptr_t>(&curveNative0077ce24),
    reinterpret_cast<std::uintptr_t>(&curveNative0077ce94),
    reinterpret_cast<std::uintptr_t>(&PresetCurve),reinterpret_cast<std::uintptr_t>(&ParseCurve),
    reinterpret_cast<std::uintptr_t>(&SerializeCurve),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c2e4),
    reinterpret_cast<std::uintptr_t>(&curveNative0077c2fc),
    reinterpret_cast<std::uintptr_t>(&curveNative0077e508),
    reinterpret_cast<std::uintptr_t>(&curveNative0077e56c),
    reinterpret_cast<std::uintptr_t>(&curveNative0077e588),
    reinterpret_cast<std::uintptr_t>(&DestroyCurve)}};
struct TemporaryPoints {
    ScoreNativeTable<NativeVehicleEffectCurvePoint> points;
    TemporaryPoints(){points.initialize(lrc_score_host::defaultAllocator);
        if(!points.allocator)throw std::logic_error("Native parser default allocator009B6A28 missing");}
    ~TemporaryPoints(){points.release();}
};
struct DuplicatedText {
    NativeScoreAllocator* allocator;char* text;
    explicit DuplicatedText(const char* value):allocator(CurrentStrings()),text(nullptr) {
        const auto bytes=std::strlen(value)+1;
        text=static_cast<char*>(allocator->methods->allocate(allocator,static_cast<std::uint32_t>(bytes)));
        if(!text)throw std::bad_alloc();
        std::memcpy(text,value,bytes);
    }
    void Release(){if(text){allocator->methods->release(allocator,text);text=nullptr;}}
    ~DuplicatedText(){Release();}
};
bool Is(const char* left,const char* right){return _stricmp(left,right)==0;} //007CE5CD
void Format(NativeScoreString& destination,const char* format,const std::vector<double>& values,
    bool append) {
    std::vector<std::int32_t> arguments(values.size()*2);
    if(!values.empty())std::memcpy(arguments.data(),values.data(),values.size()*sizeof(double));
    if(!append)lrc_score_host::formatString(&destination,0x100,format,arguments.data());
    else {
        ScoreLocalString part(destination.allocator);part.format(0x100,format,arguments.data());
        lrc_score_host::appendString(&destination,part.text());
    }
}
}
struct GameProcessVehicleEffectCurves::State {
    GameProcessFoundation& foundation;
    struct Reservation{NativeVehicleEffectCurve* curve;bool live;};
    std::vector<Reservation> curves;
    bool active=false;
    explicit State(GameProcessFoundation& value):foundation(value){}
    void Require()const {
        if(!active||!activeCurves||&GameFoundationBridge::Required()!=&foundation.Bridge())
            throw std::logic_error("Canonical effect curve owner is not active");
    }
    auto Find(NativeVehicleEffectCurve* curve) {
        return std::find_if(curves.begin(),curves.end(),[curve](const auto& item){return item.curve==curve;});
    }
    void RequireLive(const NativeVehicleEffectCurve& curve) {
        Require();auto at=Find(const_cast<NativeVehicleEffectCurve*>(&curve));
        if(at==curves.end()||!at->live||curve.methods!=&methods)
            throw std::logic_error("Curve is not a live canonical FunctionTemplate value");
        CheckTab(curve.points);CheckTab(curve.cubicCoefficients);
    }
};
GameProcessVehicleEffectCurves::GameProcessVehicleEffectCurves(GameProcessFoundation& foundation)
    :state_(std::make_unique<State>(foundation)){}
GameProcessVehicleEffectCurves::~GameProcessVehicleEffectCurves(){Shutdown();}
void GameProcessVehicleEffectCurves::Activate(){
    if(activeCurves&&activeCurves!=this)throw std::logic_error("Another curve owner is active");
    if(&GameFoundationBridge::Required()!=&state_->foundation.Bridge())
        throw std::logic_error("Curve owner must borrow the same Foundation");
    activeCurves=this;state_->active=true;
}
bool GameProcessVehicleEffectCurves::Active()const noexcept{return state_->active;}
GameProcessVehicleEffectCurves& GameProcessVehicleEffectCurves::Required(){
    if(!activeCurves)throw std::logic_error("Native effect curves are not active");return *activeCurves;
}
GameProcessFoundation& GameProcessVehicleEffectCurves::Foundation()noexcept{return state_->foundation;}
const NativeVehicleEffectCurveMethods& GameProcessVehicleEffectCurves::Methods()const noexcept{return methods;}
std::uint32_t GameProcessVehicleEffectCurves::LiveCurves()const noexcept{
    return static_cast<std::uint32_t>(std::count_if(state_->curves.begin(),state_->curves.end(),
        [](const auto& item){return item.live;}));
}
NativeVehicleEffectCurve* GameProcessVehicleEffectCurves::Create(){
    state_->Require();auto* allocator=lrc_score_host::scoreAllocator;
    if(!allocator)throw std::logic_error("Native curve raw score allocator009B6A30 missing");
    auto* curve=static_cast<NativeVehicleEffectCurve*>(allocator->methods->allocate(allocator,0x6c));
    if(!curve)return nullptr;
    curve->methods=&methods;
    curve->minimumX=curve->minimumY=curve->translateX=curve->translateY=0;
    curve->maximumX=curve->maximumY=curve->scaleX=curve->scaleY=1;
    curve->xMethod=curve->yOffset=0;
    curve->points.initialize(lrc_score_host::scoreAllocator);
    curve->cubicCoefficients.initialize(lrc_score_host::scoreAllocator);
    curve->cubic=0;curve->flags=0;curve->periodYOffset=0;
    curve->viewScale=1;curve->viewX=curve->viewY=0;
    //Native ctor does not touch4D..4F or58..5F.
    try{state_->curves.push_back({curve,true});return curve;}
    catch(...){state_->foundation.Bridge().ReleaseAnyMemory(curve);throw;}
}
void GameProcessVehicleEffectCurves::Destroy(NativeVehicleEffectCurve* curve,std::uint32_t flags){
    if(!curve)return;state_->Require();auto at=state_->Find(curve);
    if(at==state_->curves.end())throw std::logic_error("Curve reservation belongs to another owner");
    if(at->live){state_->RequireLive(*curve);
        if(curve->cubicCoefficients.entries)curve->cubicCoefficients.allocator->methods->release(
            curve->cubicCoefficients.allocator,curve->cubicCoefficients.entries);
        if(curve->points.entries)curve->points.allocator->methods->release(curve->points.allocator,curve->points.entries);
        //This is the destroyed base identity, not a live callable interface.
        curve->methods=reinterpret_cast<const NativeVehicleEffectCurveMethods*>(0x00a0be80);
        at->live=false;
    }
    if(flags&1){state_->foundation.Bridge().ReleaseAnyMemory(curve);state_->curves.erase(at);}
}
void GameProcessVehicleEffectCurves::Shutdown(){
    if(!state_||!state_->active)return;
    while(!state_->curves.empty())Destroy(state_->curves.back().curve);
    state_->active=false;if(activeCurves==this)activeCurves=nullptr;
}
NativeVehicleEffectCurve* GameProcessVehicleEffectCurves::CreateType10Default(){
    auto* curve=Create();if(!curve)return nullptr;
    try{if(!SetPreset(*curve,'S'))throw std::logic_error("Original default curve parser failed");
        Call<0x1c>(*curve,std::int32_t{1});return curve;}
    catch(...){Destroy(curve);throw;}
}
bool GameProcessVehicleEffectCurves::SetPreset(NativeVehicleEffectCurve& curve,std::int32_t value){
    state_->RequireLive(curve);const char* literal=nullptr;
    switch(value){
    case 'W':literal="{ n 0 1 n .25 0 n .5 1 n .75 0 n 1 1 }";break;
    case 'A':literal="{ n 0 0 n .5 1 n 1 0 }";break;
    case 'Z':literal="{ n .33 1 n .67 0 }";break;
    case 'S':literal="{ n 0 0 n 1 1 }";break;
    case 'V':literal="{ n 0 1 n .5 0 n 1 1 }";break;
    case 'N':literal="{ n 0 0 n .33 1 n .67 0 n 1 1 }";break;
    case 'M':literal="{ n 0 0 n .25 1 n .5 0 n .75 1 n 1 0 }";break;
    default:return false;
    }
    ScoreLocalString text;text.assign(literal);return Parse(curve,text.value);
}
bool GameProcessVehicleEffectCurves::Parse(NativeVehicleEffectCurve& curve,const NativeScoreString& input){
    state_->RequireLive(curve);
    if(!input.characters||input.count<=0)return false; //empty duplicate has no outer closing token
    DuplicatedText text(input.characters);TemporaryPoints temporary;
    constexpr auto delimiters=" ;\n\r\t";
    char* token=std::strtok(text.text,delimiters);
    if(!token||!Is(token,"{")){text.Release();return false;}
    double minimumX=0,minimumY=0,maximumX=1,maximumY=1,scaleX=1,scaleY=1,view=1;
    NativeVehicleEffectCurvePoint translation{0,0},viewPosition{0,0};
    std::int32_t xMethod=0,yOffset=0;std::uint32_t locks=0;bool cubic=false,complete=false;
    auto Number=[&](double& out){auto* word=std::strtok(nullptr,delimiters);
        if(!word)return false;out=std::atof(word);return true;};
    while((token=std::strtok(nullptr,delimiters))!=nullptr){
        if(Is(token,"}")){complete=true;break;}
        if(Is(token,"cubic")){cubic=true;continue;}
        if(Is(token,"clump")){xMethod=0;continue;}
        if(Is(token,"xpole")){xMethod=1;continue;}
        if(Is(token,"periodic")){xMethod=2;continue;}
        if(Is(token,"mirror")){xMethod=3;continue;}
        if(Is(token,"yoffset")){yOffset=1;continue;}
        if(Is(token,"min")){if(!Number(minimumX)||!Number(minimumY))break;continue;}
        if(Is(token,"max")){if(!Number(maximumX)||!Number(maximumY))break;continue;}
        if(Is(token,"scale")){if(!Number(scaleX)||!Number(scaleY))break;continue;}
        if(Is(token,"translate")){double a,b;if(!Number(a)||!Number(b))break;
            translation={static_cast<float>(a),static_cast<float>(b)};continue;}
        if(Is(token,"viewparam")){double a,b;if(!Number(view)||!Number(a)||!Number(b))break;
            viewPosition={static_cast<float>(a),static_cast<float>(b)};continue;}
        if(Is(token,"n")){double a,b;if(!Number(a)||!Number(b))break;
            if(temporary.points.append({static_cast<float>(a),static_cast<float>(b)})<0)throw std::bad_alloc();
            continue;}
        if(!Is(token,"lock"))break;
        token=std::strtok(nullptr,delimiters);if(!token||!Is(token,"{"))break;
        bool valid=true;
        while((token=std::strtok(nullptr,delimiters))!=nullptr&&!Is(token,"}")){
            if(Is(token,"boundx"))locks|=1;else if(Is(token,"boundy"))locks|=2;
            else if(Is(token,"bound"))locks|=3;else if(Is(token,"scale"))locks|=8;
            else if(Is(token,"translate"))locks|=0x10;else if(Is(token,"xvalmethod"))locks|=0x20;
            else if(Is(token,"nodes"))locks|=0x40;else if(Is(token,"cubic"))locks|=0x80;
            else if(Is(token,"all"))locks|=0xffff;else{valid=false;break;}
        }
        if(!valid||!token)break;
    }
    text.Release(); //native current String release precedes curve mutation
    if(!complete)return false;
    //Keep native normal mutation/allocator order. Private backup contains only
    //old values, so a failed native reserve does not leave a partially changed
    //curve. No alternate allocator/native cell or successful null table is used.
    const auto snapshot=curve;
    std::vector<NativeVehicleEffectCurvePoint> oldPoints;
    if(curve.points.count)oldPoints.assign(curve.points.entries,curve.points.entries+curve.points.count);
    void* pending=nullptr;
    try{
        Call<0x60>(curve,std::uint32_t{0});Call<0x1c>(curve,std::int32_t{0});
        Call<0x14>(curve,translation.x,translation.y);
        Call<0x0c>(curve,static_cast<float>(scaleX),static_cast<float>(scaleY));
        Call<0x24>(curve,xMethod);Call<0x2c>(curve,yOffset);
        Call<0x04>(curve,static_cast<float>(minimumX),static_cast<float>(maximumX),
            static_cast<float>(minimumY),static_cast<float>(maximumY));
        auto& points=curve.points;const auto count=temporary.points.count;
        if(points.capacity<count){
            const auto bytes=static_cast<std::uint32_t>(count)*8;
            if(!points.allocator->methods->hasCapacity(points.allocator,points.entries,bytes)){
                pending=points.allocator->methods->allocate(points.allocator,bytes);
                const auto size=points.allocator->methods->blockSize(points.allocator,pending);
                if(!pending)throw std::bad_alloc(); //native silently leaves old nodes; no false success
                points.allocator->methods->release(points.allocator,points.entries);
                points.entries=static_cast<NativeVehicleEffectCurvePoint*>(pending);pending=nullptr;
                points.capacity=static_cast<std::int32_t>(size/8);
            }else points.capacity=static_cast<std::int32_t>(points.allocator->methods->blockSize(
                points.allocator,points.entries)/8);
        }
        points.count=count;
        if(count)std::memcpy(points.entries,temporary.points.entries,static_cast<std::size_t>(count)*8);
        Call<0x1c>(curve,static_cast<std::int32_t>(cubic));Call<0x60>(curve,locks);
        curve.flags|=0x20000;Call<0x68>(curve,static_cast<float>(view),&viewPosition);
        return true;
    }catch(...){
        if(pending)snapshot.points.allocator->methods->release(snapshot.points.allocator,pending);
        //All throwing work precedes publication/release of a replacement.
        curve=snapshot;
        if(!oldPoints.empty())std::memcpy(curve.points.entries,oldPoints.data(),oldPoints.size()*8);
        throw;
    }
}
float GameProcessVehicleEffectCurves::Evaluate(NativeVehicleEffectCurve& curve,float position){
    state_->RequireLive(curve);return Call<0x00,float>(curve,position);
}
NativeScoreString* GameProcessVehicleEffectCurves::Serialize(const NativeVehicleEffectCurve& input,
    NativeScoreString& output){
    state_->RequireLive(input);
    //0077D85C..D878 constructs String in fresh, possibly uninitialized output
    //storage. Never inspect its previous bytes: native PBlock00774638/00776488
    //passes an unconstructed stack reservation. Caller must not pass a live
    //owned String; original construction does not release such prior storage.
    output={0,0,nullptr,CurrentStrings()};
    try{
        Format(output,"{ min %g %g max %g %g scale %g %g translate %g %g",
            {input.minimumX,input.minimumY,input.maximumX,input.maximumY,input.scaleX,input.scaleY,
                input.translateX,input.translateY},false);
        const auto Append=[&](const char* text){lrc_score_host::appendString(&output,text);};
        switch(input.xMethod){case 1:Append(" Xpole");break;case 2:Append(" Periodic");break;
            case 3:Append(" Mirror");break;default:break;}
        //Literal00A0D530 has no leading space, even after Periodic/Mirror.
        if((input.xMethod==2||input.xMethod==3)&&input.yOffset==1)Append("YOffset");
        for(std::int32_t at=0;at<input.points.count;++at){const auto point=input.points.entries[at];
            if(input.xMethod==1||(point.x>=input.minimumX&&point.x<=input.maximumX))
                Format(output," n %g %g",{point.x,point.y},true);
        }
        if(input.cubic)Append(" cubic");
        const auto locks=input.flags&0xffff;
        if(locks){Append(" lock {");
            if(locks==0xffff)Append(" all");else{
                if((locks&3)==3)Append(" bound");else{
                    if(locks&1)Append(" boundX");if(locks&2)Append(" boundY");}
                if(locks&8)Append(" scale");if(locks&0x10)Append(" translate");
                if(locks&0x20)Append(" XvalMethod");if(locks&0x40)Append(" nodes");
                if(locks&0x80)Append(" cubic");
            }Append(" }");
        }
        if(input.viewScale!=1||input.viewX!=0||input.viewY!=0)
            Format(output," viewparam %g %g %g",{input.viewScale,input.viewX,input.viewY},true);
        Append(" }");return &output;
    }catch(...){if(output.characters)output.allocator->methods->release(output.allocator,output.characters);
        output.characters=nullptr;output.capacity=output.count=0;throw;}
}
}
#include "GameProcessVehicleEffectCurves.lifted_thunks.inc"
