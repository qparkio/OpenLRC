#include "GameProcessVehicleEffectPBlocks.h"
#include "GameProcessFoundation.h"
#include "GameProcessVehicleEffectCurves.h"
#include "GameProcessVehicleEffectPrototypes.h"
#include "game/ScoreNativeString.h"
#include "recovery/foundation_file_streams.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
using Block=NativeVehicleEffectPropertyBlockData;
using Property=NativeVehicleEffectProperty;
GameProcessVehicleEffectPBlocks* activePBlocks=nullptr;
const char* Text(const NativeScoreString& s){return s.characters&&s.count>0?s.characters:"";}
template<unsigned Offset,class Result=void,class... Args>
Result CurveCall(NativeVehicleEffectCurve& c,Args... args){
    return reinterpret_cast<Result(__thiscall*)(NativeVehicleEffectCurve*,Args...)>(
        c.methods->slots[Offset/4])(&c,args...);
}
void RequireGameController(const Block& b){
    //Literal007760E4 does nothing for the original game null-controller path.
    //A DATA controller is not a live method table or a deferred GUI owner.
    if(b.controller)throw std::logic_error(
        "PBlock has an editor controller without genuine00775414/007767F8/deferred GUI composition");
}
Property* Find(Block& b,std::uint32_t id){
    GameProcessVehicleEffectPBlocks::Required().Validate(b);
    for(std::int32_t n=0;n<b.parameters.count;++n)if(b.parameters.entries[n].id==id)return b.parameters.entries+n;
    return nullptr;
}
Property* FindType(Block& b,std::uint32_t id,std::uint8_t type){
    auto* p=Find(b,id);return p&&p->type==type?p:nullptr;
}
template<std::uint8_t Type,unsigned Bytes>
std::int32_t GetValue(Block& b,std::uint32_t id,void* out){
    auto* p=FindType(b,id,Type);if(!p)return 0;std::memcpy(out,p->value,Bytes);return 1;
}
template<std::uint8_t Type,unsigned Bytes>
std::int32_t SetValue(Block& b,std::uint32_t id,const void* value){
    auto* p=FindType(b,id,Type);if(!p)return 0;
    RequireGameController(b);std::memcpy(p->value,value,Bytes);return 1;
}
char* DuplicateCurrentString(const char* text){
    auto* memory=lrc_score_host::stringAllocator;
    if(!memory)throw std::logic_error("Current native string allocator009B6A34 is absent");
    const auto size=std::strlen(text)+1;
    if(size>static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))throw std::length_error("PBlock String length overflow");
    auto* result=static_cast<char*>(memory->methods->allocate(memory,static_cast<std::uint32_t>(size)));
    if(!result)throw std::bad_alloc();std::memcpy(result,text,size);return result;
}
void ReleaseValueString(Property& p){
    if(p.value[0]){
        auto* memory=lrc_score_host::stringAllocator;
        if(!memory)throw std::logic_error("Current native string allocator009B6A34 is absent");
        memory->methods->release(memory,reinterpret_cast<void*>(p.value[0]));p.value[0]=0;
    }
}
Block* __fastcall Destroy(Block* b,void*,std::uint32_t flags){return GameProcessVehicleEffectPBlocks::Required().Destroy(b,flags);}
void __fastcall Release(Block* b,void*){if(b)GameProcessVehicleEffectPBlocks::Required().Destroy(b,1);}
void __fastcall CopyName(Block* b,void*,NativeScoreString* out){
    GameProcessVehicleEffectPBlocks::Required().Validate(*b);
    GameProcessVehicleEffectProperties::Required().CopyName(*b,*out);
}
void __fastcall Define(Block* b,void*,std::uint32_t id,std::int32_t type,const NativeScoreString* name,float factor){
    GameProcessVehicleEffectPBlocks::Required().Validate(*b);
    GameProcessVehicleEffectProperties::Required().DefineParameter(*b,id,type,*name,factor);
}
std::int32_t __fastcall BindEntity(Block* b,void*,std::uint32_t id,NativeVehicleEffectEntity** external){
    GameProcessVehicleEffectPBlocks::Required().Validate(*b);
    return GameProcessVehicleEffectProperties::Required().BindEntity(*b,id,external)?1:0;
}
std::int32_t __fastcall GetBool(Block* b,void*,std::uint32_t id,std::uint8_t* out){
    auto* p=FindType(*b,id,8);if(!p)return 0;*out=p->value[0]!=0?1:0;return 1;
}
std::int32_t __fastcall GetInteger(Block* b,void*,std::uint32_t id,std::int32_t* out){return GetValue<0,4>(*b,id,out);}
std::int32_t __fastcall GetReal(Block* b,void*,std::uint32_t id,float* out){return GetValue<1,4>(*b,id,out);}
std::int32_t __fastcall GetPoint2(Block* b,void*,std::uint32_t id,void* out){return GetValue<2,8>(*b,id,out);}
std::int32_t __fastcall GetPoint3(Block* b,void*,std::uint32_t id,void* out){return GetValue<3,12>(*b,id,out);}
std::int32_t __fastcall GetPoint4(Block* b,void*,std::uint32_t id,void* out){return GetValue<4,16>(*b,id,out);}
NativeVehicleEffectEntity* __fastcall GetEntity(Block* b,void*,std::uint32_t id){
    auto* p=FindType(*b,id,5);return p?reinterpret_cast<NativeVehicleEffectEntity*>(p->value[0]):nullptr;
}
std::int32_t __fastcall GetString(Block* b,void*,std::uint32_t id,NativeScoreString* out){
    auto* p=FindType(*b,id,6);if(!p)return 0;
    lrc_score_host::assignString(out,p->value[0]?reinterpret_cast<const char*>(p->value[0]):"");return 1;
}
std::int32_t __fastcall GetColor(Block* b,void*,std::uint32_t id,std::uint32_t* out){return GetValue<9,4>(*b,id,out);}
NativeVehicleEffectCurve* __fastcall GetCurve(Block* b,void*,std::uint32_t id){
    auto* p=FindType(*b,id,10);return p?reinterpret_cast<NativeVehicleEffectCurve*>(p->value[0]):nullptr;
}
std::int32_t __fastcall EvaluateCurve(Block* b,void*,std::uint32_t id,float input,float* out){
    auto* c=GetCurve(b,nullptr,id);if(!c)return 0;*out=CurveCall<0x00,float>(*c,input);return 1;
}
std::int32_t __fastcall SetBool(Block* b,void*,std::uint32_t id,std::int32_t value){
    const std::uint32_t bits=static_cast<std::uint8_t>(value);return SetValue<8,4>(*b,id,&bits);
}
std::int32_t __fastcall SetInteger(Block* b,void*,std::uint32_t id,std::int32_t value){return SetValue<0,4>(*b,id,&value);}
std::int32_t __fastcall SetReal(Block* b,void*,std::uint32_t id,float value){return SetValue<1,4>(*b,id,&value);}
std::int32_t __fastcall SetPoint2(Block* b,void*,std::uint32_t id,const void* value){return SetValue<2,8>(*b,id,value);}
std::int32_t __fastcall SetPoint3(Block* b,void*,std::uint32_t id,const void* value){return SetValue<3,12>(*b,id,value);}
std::int32_t __fastcall SetPoint4(Block* b,void*,std::uint32_t id,const void* value){return SetValue<4,16>(*b,id,value);}
std::int32_t __fastcall SetEntity(Block* b,void*,std::uint32_t id,NativeVehicleEffectEntity* value){
    //0077631C transfers the pointer literally: no AddRef, old release or external write.
    return SetValue<5,4>(*b,id,&value);
}
std::int32_t __fastcall SetString(Block* b,void*,std::uint32_t id,const NativeScoreString* value){
    auto* p=FindType(*b,id,6);if(!p)return 0;RequireGameController(*b);
    const char* source=Text(*value);ReleaseValueString(*p);
    p->value[0]=reinterpret_cast<std::uint32_t>(DuplicateCurrentString(source));return 1;
}
std::int32_t __fastcall SetColor(Block* b,void*,std::uint32_t id,std::uint32_t value){return SetValue<9,4>(*b,id,&value);}
std::int32_t __fastcall SetCurve(Block* b,void*,std::uint32_t id,NativeVehicleEffectCurve* source){
    auto* target=GetCurve(b,nullptr,id);if(!target)return 0;if(target==source)return 1;
    RequireGameController(*b);
    if(!source)throw std::logic_error("Native PBlock SetCurve requires a genuine curve value");
    ScoreLocalString encoded;CurveCall<0x5c,NativeScoreString*>(*source,&encoded.value);
    //Native00776488 deliberately ignores parser's result after real serialization.
    CurveCall<0x58,std::int32_t>(*target,&encoded.value);return 1;
}
void __fastcall BindObserver(Block* b,void*,void* observer){
    GameProcessVehicleEffectPBlocks::Required().Validate(*b);
    GameProcessVehicleEffectProperties::Required().BindObserver(*b,observer);
}
std::int32_t __fastcall ParameterCount(Block* b,void*){GameProcessVehicleEffectPBlocks::Required().Validate(*b);return b->parameters.count;}
std::int32_t __fastcall Describe(Block* b,void*,std::int32_t index,std::uint32_t* id,std::int32_t* type,NativeScoreString* name){
    GameProcessVehicleEffectPBlocks::Required().Validate(*b);
    if(index<0||index>=b->parameters.count)return 0;const auto& p=b->parameters.entries[index];
    *id=p.id;*type=p.type;lrc_score_host::assignString(name,Text(p.name));return 1;
}
void __fastcall Notify(Block* b,void*){GameProcessVehicleEffectPBlocks::Required().Notify(*b);}
const NativeVehicleEffectPropertyMethods pblockMethods{{
    reinterpret_cast<std::uintptr_t>(&Destroy),reinterpret_cast<std::uintptr_t>(&Release),
    reinterpret_cast<std::uintptr_t>(&CopyName),reinterpret_cast<std::uintptr_t>(&Define),
    reinterpret_cast<std::uintptr_t>(&BindEntity),reinterpret_cast<std::uintptr_t>(&GetBool),
    reinterpret_cast<std::uintptr_t>(&GetInteger),reinterpret_cast<std::uintptr_t>(&GetReal),
    reinterpret_cast<std::uintptr_t>(&GetPoint2),reinterpret_cast<std::uintptr_t>(&GetPoint3),
    reinterpret_cast<std::uintptr_t>(&GetPoint4),reinterpret_cast<std::uintptr_t>(&GetEntity),
    reinterpret_cast<std::uintptr_t>(&GetString),reinterpret_cast<std::uintptr_t>(&GetColor),
    reinterpret_cast<std::uintptr_t>(&GetCurve),reinterpret_cast<std::uintptr_t>(&EvaluateCurve),
    reinterpret_cast<std::uintptr_t>(&SetBool),reinterpret_cast<std::uintptr_t>(&SetInteger),
    reinterpret_cast<std::uintptr_t>(&SetReal),reinterpret_cast<std::uintptr_t>(&SetPoint2),
    reinterpret_cast<std::uintptr_t>(&SetPoint3),reinterpret_cast<std::uintptr_t>(&SetPoint4),
    reinterpret_cast<std::uintptr_t>(&SetEntity),reinterpret_cast<std::uintptr_t>(&SetString),
    reinterpret_cast<std::uintptr_t>(&SetColor),reinterpret_cast<std::uintptr_t>(&SetCurve),
    reinterpret_cast<std::uintptr_t>(&BindObserver),reinterpret_cast<std::uintptr_t>(&ParameterCount),
    reinterpret_cast<std::uintptr_t>(&Describe),reinterpret_cast<std::uintptr_t>(&Notify)
}};
std::int32_t FixedSize(std::uint8_t type){
    switch(type){case 0:case 1:case 8:case 9:return 4;case 2:return 8;case 3:return 12;case 4:return 16;default:return 0;}
}
bool WriteBytes(foundation::FileHandle& f,const void* p,std::int32_t n){return foundation::WriteFile(f,p,n)==n;}
bool ReadBytes(foundation::FileHandle& f,void* p,std::int32_t n){return foundation::ReadFile(f,p,n)==n;}
void ValidateLength(std::int32_t n){if(n<0||n==std::numeric_limits<std::int32_t>::max())throw std::length_error("Invalid native PBlock length");}
}

struct GameProcessVehicleEffectPBlocks::State {
    struct Entry{Block* block;bool live;};
    GameProcessFoundation& foundation;
    GameProcessVehicleEffectProperties& properties;
    GameProcessVehicleEffectCurves& curves;
    GameProcessVehicleEffectPrototypes& prototypes;
    std::vector<Entry> blocks;
    bool active=false,attached=false;
    State(GameProcessFoundation& f,GameProcessVehicleEffectProperties& p,GameProcessVehicleEffectCurves& c,
        GameProcessVehicleEffectPrototypes& groups):foundation(f),properties(p),curves(c),prototypes(groups){}
    void Require()const{
        if(!active||!activePBlocks||&GameFoundationBridge::Required()!=&foundation.Bridge()
            ||&GameProcessVehicleEffectProperties::Required()!=&properties
            ||&GameProcessVehicleEffectCurves::Required()!=&curves
            ||&GameProcessVehicleEffectPrototypes::Required()!=&prototypes)
            throw std::logic_error("Native gaming PBlock process composition is absent or replaced");
    }
};
GameProcessVehicleEffectPBlocks::GameProcessVehicleEffectPBlocks(GameProcessFoundation& f,
    GameProcessVehicleEffectProperties& p,GameProcessVehicleEffectCurves& c,GameProcessVehicleEffectPrototypes& groups)
    :state_(std::make_unique<State>(f,p,c,groups)){}
GameProcessVehicleEffectPBlocks::~GameProcessVehicleEffectPBlocks(){Shutdown();}
void GameProcessVehicleEffectPBlocks::Activate(){
    auto& s=*state_;if(activePBlocks&&activePBlocks!=this)throw std::logic_error("Another genuine PBlock owner is active");
    if(&s.properties.Foundation()!=&s.foundation||&s.curves.Foundation()!=&s.foundation
        ||!s.properties.Active()||!s.curves.Active()||!s.prototypes.Active())
        throw std::logic_error("Gaming PBlocks require the canonical active Properties/Curves/Prototypes");
    s.properties.BindCurves(s.curves);s.active=true;activePBlocks=this;s.Require();
}
bool GameProcessVehicleEffectPBlocks::Active()const noexcept{return state_->active;}
GameProcessVehicleEffectPBlocks& GameProcessVehicleEffectPBlocks::Required(){
    if(!activePBlocks)throw std::logic_error("Genuine gaming PBlock owner is not active");return *activePBlocks;
}
const NativeVehicleEffectPropertyMethods& GameProcessVehicleEffectPBlocks::Methods()const noexcept{return pblockMethods;}
void GameProcessVehicleEffectPBlocks::Validate(const Block& b)const{
    state_->Require();state_->properties.ValidateOwned(b);
    if(b.methods!=&pblockMethods)throw std::logic_error("PBlock does not have the genuine process30-slot table");
}
Block* GameProcessVehicleEffectPBlocks::Create(const NativeScoreString& name){
    auto& s=*state_;s.Require();auto* b=s.properties.CreateData(name);if(!b)return nullptr;
    try{s.properties.AttachCallableMethods(*b,pblockMethods);s.attached=true;s.blocks.push_back({b,true});return b;}
    catch(...){s.properties.DestroyData(b);throw;}
}
Block* GameProcessVehicleEffectPBlocks::Destroy(Block* b,std::uint32_t flags){
    if(!b)return nullptr;auto& s=*state_;s.Require();
    auto it=std::find_if(s.blocks.begin(),s.blocks.end(),[b](const State::Entry& e){return e.block==b;});
    if(it==s.blocks.end())throw std::logic_error("Gaming PBlock reservation belongs to another owner");
    if(it->live){Validate(*b);RequireGameController(*b);}
    s.properties.DestroyData(b,flags);it->live=false;
    if(flags&1)s.blocks.erase(it);return b;
}
std::uint32_t GameProcessVehicleEffectPBlocks::LiveBlocks()const noexcept{
    std::uint32_t count=0;for(const auto& e:state_->blocks)count+=e.live?1:0;return count;
}
void GameProcessVehicleEffectPBlocks::Notify(Block& b){
    Validate(b);RequireGameController(b);
    if(b.observer){auto* o=static_cast<NativeVehicleEffectPropertyObserver*>(b.observer);o->methods->changed(o,&b);}
}
void GameProcessVehicleEffectPBlocks::Shutdown(){
    if(!state_||!state_->active)return;auto& s=*state_;
    while(!s.blocks.empty())Destroy(s.blocks.back().block,1);
    if(s.attached)s.properties.DetachCallableMethods(pblockMethods);
    s.attached=false;s.active=false;if(activePBlocks==this)activePBlocks=nullptr;
}

std::int32_t GameProcessVehicleEffectPBlocks::Write(const Block& b,foundation::FileHandle& f){
    Validate(b);const std::uint8_t version=0;
    if(!WriteBytes(f,&version,1)||!WriteBytes(f,&b.editorState24,4)||!WriteBytes(f,&b.editorState28,4)
        ||!WriteBytes(f,&b.parameters.count,4))return 0;
    for(std::int32_t n=0;n<b.parameters.count;++n){const auto& p=b.parameters.entries[n];
        if(!WriteBytes(f,&p.id,4)||!WriteBytes(f,&p.type,1))return 0;
        const auto fixed=FixedSize(p.type);
        if(fixed){if(!WriteBytes(f,p.value,fixed))return 0;continue;}
        if(p.type==6||p.type==10){
            ScoreLocalString encoded;const char* text;
            if(p.type==10){auto* curve=reinterpret_cast<NativeVehicleEffectCurve*>(p.value[0]);
                if(!curve)throw std::logic_error("PBlock serialization requires its owned genuine curve");
                CurveCall<0x5c,NativeScoreString*>(*curve,&encoded.value);text=Text(encoded.value);
            }else text=p.value[0]?reinterpret_cast<const char*>(p.value[0]):"";
            const auto length=static_cast<std::int32_t>(std::strlen(text));
            if(!WriteBytes(f,&length,4)||(length&&!WriteBytes(f,text,length)))return 0;
        }else if(p.type==5){
            auto* entity=reinterpret_cast<NativeVehicleEffectEntity*>(p.value[0]);NativeVehicleEffectClassId id{};
            if(entity)entity->methods->classId(entity,&id);
            if(!WriteBytes(f,&id,8))return 0;
            if(!entity)continue;std::int32_t length=0;
            if(!WriteBytes(f,&length,4))return 0;const auto start=foundation::TellFile(f);if(start==-1)return 0;
            using Save=std::uint8_t(__thiscall*)(NativeVehicleEffectEntity*,NativeScoreFile*);
            const auto save=reinterpret_cast<Save>(entity->methods->unknown14[1]); //actual+18
            if(!save(entity,reinterpret_cast<NativeScoreFile*>(&f)))return 0;
            const auto end=foundation::TellFile(f);if(end==-1)return 0;length=end-start;
            if(foundation::SeekFile(f,start-4,0)==-1||!WriteBytes(f,&length,4)||foundation::SeekFile(f,end,0)==-1)return 0;
        } //native type7/unknown writes no payload; no invented representation
    }
    return 1;
}

std::int32_t GameProcessVehicleEffectPBlocks::Read(Block& b,foundation::FileHandle& f){
    Validate(b);RequireGameController(b);std::uint8_t version=0;std::int32_t count=0;
    if(!ReadBytes(f,&version,1)||version>0||!ReadBytes(f,&b.editorState24,4)
        ||!ReadBytes(f,&b.editorState28,4)||!ReadBytes(f,&count,4))return 0;
    for(;count>0;--count){std::uint32_t id=0;std::uint8_t type=0;
        if(!ReadBytes(f,&id,4)||!ReadBytes(f,&type,1))return 0;
        auto* p=Find(b,id);const bool matching=p&&p->type==type;
        if(!matching){
            auto skip=FixedSize(type);
            if(type==5){ //literal00774C47: always skip8 then read a size, even zero-class records
                if(foundation::SeekFile(f,8,1)==-1||!ReadBytes(f,&skip,4))return 0;
            }else if(type==6||type==10){if(!ReadBytes(f,&skip,4))return 0;}
            else if(!skip)return 0;
            if(skip&&foundation::SeekFile(f,skip,1)==-1)return 0;continue;
        }
        const auto fixed=FixedSize(type);
        if(fixed){if(!ReadBytes(f,p->value,fixed))return 0;continue;}
        if(type==6||type==10){
            std::int32_t length=0;if(!ReadBytes(f,&length,4))return 0;ValidateLength(length);
            if(type==6){
                ReleaseValueString(*p);
                if(!length)continue;
                auto* memory=lrc_score_host::stringAllocator;
                if(!memory)throw std::logic_error("Native PBlock value String allocator is absent");
                auto* text=static_cast<char*>(memory->methods->allocate(memory,length+1));
                if(!text)throw std::bad_alloc();p->value[0]=reinterpret_cast<std::uint32_t>(text);
                std::memset(text,0,length+1);if(!ReadBytes(f,text,length))return 0;
            }else{
                ScoreLocalString text;
                if(length){auto* memory=text.value.allocator;
                    auto* data=static_cast<char*>(memory->methods->reallocate(memory,nullptr,length+1));
                    const auto bytes=memory->methods->blockSize(memory,data);
                    if(!data)throw std::bad_alloc();text.value={static_cast<std::int32_t>(bytes),length+1,data,memory};
                    data[length]=0;if(!ReadBytes(f,data,length))return 0;
                }
                auto* curve=reinterpret_cast<NativeVehicleEffectCurve*>(p->value[0]);
                if(!curve)throw std::logic_error("Native PBlock reader requires its genuine owned curve");
                CurveCall<0x58,std::int32_t>(*curve,&text.value); //literal reader ignores parse return
            }
        }else if(type==5){
            NativeVehicleEffectClassId classId{};if(!ReadBytes(f,&classId,8))return 0;
            if(auto* old=reinterpret_cast<NativeVehicleEffectEntity*>(p->value[0])){old->methods->release(old);p->value[0]=0;}
            if(!classId.first&&!classId.second)continue;
            auto* prototype=state_->prototypes.FindClass(classId);
            if(prototype){auto* created=prototype->methods->create(prototype);p->value[0]=reinterpret_cast<std::uint32_t>(created);}
            std::int32_t length=0;if(!ReadBytes(f,&length,4))return 0;
            const auto start=foundation::TellFile(f);if(start==-1)return 0;
            auto* entity=reinterpret_cast<NativeVehicleEffectEntity*>(p->value[0]);
            if(entity&&!entity->methods->load(entity,reinterpret_cast<NativeScoreFile*>(&f)))return 0;
            const auto target=static_cast<std::int64_t>(start)+length;
            if(target<std::numeric_limits<std::int32_t>::min()||target>std::numeric_limits<std::int32_t>::max())
                throw std::length_error("Native nested effect payload position overflow");
            if(foundation::SeekFile(f,static_cast<std::int32_t>(target),0)==-1)return 0;
        } //known type7/unknown has no payload in the literal native switch
    }
    Notify(b);return 1;
}
}
