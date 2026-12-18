#include "GameProcessVehicleEffectParticles.h"
#include "GameProcessVehicleEffectRuntime.h"
#include "GameProcessFoundation.h"
#include "GameProcessVehicleEffectPrototypes.h"
#include "GameNativeInverseMath.h"
#include "game/ScoreNativeString.h"
#include "recovery/foundation_file_streams.h"
#include <array>
#include <cstring>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
using Entity=NativeVehicleEffectEntity;
using Block=NativeVehicleEffectPropertyBlockData;
using ParticleFamily=NativeVehicleEffectParticleFamily;
using Prefix=NativeVehicleEffectParticleEntityPrefix;
GameProcessVehicleEffectParticles* activeParticles=nullptr;
constexpr unsigned familyCount=static_cast<unsigned>(ParticleFamily::Count);
constexpr const char* names[familyCount]={"AdvancedJeepDustEntity","JeepDustEntity","EnviPSysEntity","JeepSplashEntity","FlyingTrashEntity"};
constexpr std::uint32_t sizes[familyCount]={0xc0,0x64,0x64,0x84,0x3c};
constexpr NativeVehicleEffectClassId ids[familyCount]={
    {0x9e422f8e,0x460733df},{0x9e422f8e,0x460733df},
    {0x9647238f,0x4e023fde},{0x5a2a2e16,0x5db77c15},{0x757218cf,0x020d237a}};
unsigned Index(ParticleFamily f){auto n=static_cast<unsigned>(f);if(n>=familyCount)throw std::out_of_range("Original particle family index");return n;}
template<unsigned Offset,class Result=void,class... Args> Result Prop(Block& b,Args... args){
    return reinterpret_cast<Result(__thiscall*)(Block*,Args...)>(b.methods->slots[Offset/4])(&b,args...);
}
void Assign(NativeScoreString& s,const char* text){
    lrc_score_host::assignString(&s,text);
    if(!s.characters||s.count!=static_cast<std::int32_t>(std::strlen(text)+1))throw std::bad_alloc();
}
void FreeString(NativeScoreString& s){
    if(s.characters)s.allocator->methods->release(s.allocator,s.characters);
    s.characters=nullptr;s.capacity=s.count=0;
}
const char* Text(const NativeScoreString& s){return s.characters&&s.count>0?s.characters:"";}
void __fastcall FxParticleReleaseAny(void* value,void*){
    GameFoundationBridge::Required().ReleaseAnyMemory(value); //007A792C, ECX pointer
}
void* __cdecl FxParticleCellAddress(std::uint32_t address){
    return GameProcessVehicleEffectParticles::Required().CanonicalCellAddress(address);
}
#include "GameVehicleEffectParticleMathNative.inc"

void __fastcall Destroy(Entity* e,void*,std::uint32_t flags){GameProcessVehicleEffectParticles::Required().Destroy(e,flags);}
void __fastcall Release(Entity* e,void*){GameProcessVehicleEffectParticles::Required().Destroy(e,1);}
template<unsigned N> Entity* __fastcall Clone(Entity*,void*){
    //Literal005753D4/578B4C/57AED0/57D3BC/580844 creates a DEFAULT
    //fresh instance. It deliberately never copies fields from ECX's source.
    return GameProcessVehicleEffectParticles::Required().Create(static_cast<ParticleFamily>(N));
}
template<unsigned N> NativeVehicleEffectClassId* __fastcall ClassId(void*,void*,NativeVehicleEffectClassId* out){*out=ids[N];return out;}
template<unsigned N> std::uint32_t __fastcall IsClass(void*,void*,std::uint32_t first,std::uint32_t second){
    return (first==ids[N].first&&second==ids[N].second)
        ||(first==0x16ff0b04&&second==0x27d6696e)
        ||(first==0&&(second==1||second==2));
}
template<unsigned N> NativeScoreString* __fastcall Name(void*,void*,NativeScoreString* out){Assign(*out,names[N]);return out;}
std::uint32_t __fastcall Zero8(void*,void*,std::uint32_t,std::uint32_t){return 0;} //0049627C
std::uint8_t __fastcall DeclineTransform(void*,void*,const NativeScoreTransform*) { return 0; }
void __fastcall Nothing(void*,void*){} //00453994
void __fastcall Nothing8(void*,void*,std::uint32_t,void*){} //0070310C
std::uint8_t __fastcall DeclineTranslation(void*,void*,float,float,float) { return 0; }
NativeVehicleEffectManager* __fastcall Manager(Entity* e,void*){return reinterpret_cast<Prefix*>(e)->manager;}
void __fastcall SetManager(Entity* e,void*,NativeVehicleEffectManager* next){
    GameProcessVehicleEffectParticles::Required().Validate(*e);
    auto& old=reinterpret_cast<Prefix*>(e)->manager;if(old==next)return;
    //00575018 dereferences the new manager unconditionally. Reject a null
    //transition before removing an old registration, rather than corrupt it.
    if(!next||!next->methods||!next->methods->add)throw std::logic_error("Original particle SetManager requires a genuine nonnull manager");
    if(old)reinterpret_cast<void(__thiscall*)(NativeVehicleEffectManager*,Entity*)>(
        reinterpret_cast<const std::uintptr_t*>(old->methods)[0x28/4])(old,e);
    old=next;next->methods->add(next,e);
}
std::int32_t __fastcall Read(Entity* e,void*,NativeScoreFile* f){return GameProcessVehicleEffectParticles::Required().Read(*e,*reinterpret_cast<foundation::FileHandle*>(f));}
std::int32_t __fastcall Write(Entity* e,void*,NativeScoreFile* f){return GameProcessVehicleEffectParticles::Required().Write(*e,*reinterpret_cast<foundation::FileHandle*>(f));}
void __fastcall EnsureEditor(Entity* e,void*){GameProcessVehicleEffectParticles::Required().EnsureEditor(*e);}
NativeScoreString* __fastcall CopyTexture(Entity* e,void*,NativeScoreString* out){
    auto& s=GameProcessVehicleEffectParticles::Required().Texture(*e);Assign(*out,Text(s));return out;
}
void __fastcall SetTexture(Entity* e,void*,const NativeScoreString* source){
    auto& s=GameProcessVehicleEffectParticles::Required().Texture(*e);Assign(s,Text(*source)); //only the native String, no material mutation
}
template<unsigned N> std::uint32_t __fastcall ChannelCount(Entity*,void*){return N==0?4u:N==3?3u:2u;}
Block* __fastcall ParameterBlock(Entity* e,void*,std::uint32_t channel){
    auto& owner=GameProcessVehicleEffectParticles::Required();owner.Validate(*e);
    switch(owner.Family(*e)){
    case ParticleFamily::AdvancedDust:{auto& v=*reinterpret_cast<NativeVehicleEffectAdvancedDust*>(e);return channel==0?v.emitter:channel==1?v.system:channel==2?v.small.properties:v.large.properties;}
    case ParticleFamily::Dust:case ParticleFamily::Environment:{auto& v=*reinterpret_cast<NativeVehicleEffectDust*>(e);return channel==0?v.emitter:v.system;}
    case ParticleFamily::Splash:{auto& v=*reinterpret_cast<NativeVehicleEffectSplash*>(e);return channel==0?v.emitter:channel==1?v.system:v.small.properties;}
    case ParticleFamily::Trash:{auto& v=*reinterpret_cast<NativeVehicleEffectTrash*>(e);return channel==0?v.emitter:v.system;}
    default:throw std::logic_error("Original particle family is absent");
    }
}
void __fastcall OuterChanged(void* observer,void*,Block* b){
    auto* e=static_cast<Entity*>(static_cast<NativeVehicleEffectParticleObserver*>(observer)->owner);
    e->methods->parametersChanged(e,b); //005751C8
}
void __fastcall OuterCommand(void* observer,void*,std::uint32_t tag,void* payload){
    auto* e=static_cast<Entity*>(static_cast<NativeVehicleEffectParticleObserver*>(observer)->owner);
    e->methods->command(e,tag,payload); //0057D1E4
}
template<bool Splash> void __fastcall EmbeddedChanged(void* observer,void*,Block* b){
    auto* start=static_cast<unsigned char*>(static_cast<NativeVehicleEffectParticleObserver*>(observer)->owner);
    const unsigned blockOffset=Splash?0x38:0x34,curveOffset=Splash?0x3c:0x38;
    if(*reinterpret_cast<Block**>(start+blockOffset)!=b)return;
    *reinterpret_cast<void**>(start+curveOffset)=Prop<0x38,void*>(*b,7u);
    *reinterpret_cast<void**>(start+curveOffset+4)=Prop<0x38,void*>(*b,1u);
    const unsigned ids0[]={0,8,6,4,9,10,11};
    const unsigned offsets[]={0x0c,Splash?0x28u:0x24u,0x1c,0x10,0x14,Splash?0x2cu:0x28u,0x18};
    for(unsigned i=0;i<7;++i)Prop<0x1c,std::int32_t>(*b,ids0[i],reinterpret_cast<float*>(start+offsets[i]));
    Prop<0x18,std::int32_t>(*b,13u,reinterpret_cast<std::int32_t*>(start+(Splash?0x34:0x30)));
    Prop<0x1c,std::int32_t>(*b,12u,reinterpret_cast<float*>(start+(Splash?0x24:0x20)));
}
const NativeVehicleEffectParticleObserverMethods outerObserver{
    reinterpret_cast<decltype(outerObserver.changed)>(&OuterChanged),reinterpret_cast<decltype(outerObserver.command)>(&OuterCommand)};
const NativeVehicleEffectParticleObserverMethods dustObserver{
    reinterpret_cast<decltype(dustObserver.changed)>(&EmbeddedChanged<false>),reinterpret_cast<decltype(dustObserver.command)>(&Nothing8)};
const NativeVehicleEffectParticleObserverMethods splashObserver{
    reinterpret_cast<decltype(splashObserver.changed)>(&EmbeddedChanged<true>),reinterpret_cast<decltype(splashObserver.command)>(&Nothing8)};

template<unsigned N> NativeVehicleEffectEntityMethods MakeMethods(
    std::uintptr_t advance,std::uintptr_t prepare,std::uintptr_t render,std::uintptr_t changed){
    const std::uintptr_t slots[]={reinterpret_cast<std::uintptr_t>(&Destroy),reinterpret_cast<std::uintptr_t>(&Clone<N>),
        reinterpret_cast<std::uintptr_t>(&Release),reinterpret_cast<std::uintptr_t>(&ClassId<N>),
        reinterpret_cast<std::uintptr_t>(&IsClass<N>),reinterpret_cast<std::uintptr_t>(&Name<N>),
        reinterpret_cast<std::uintptr_t>(&Write),reinterpret_cast<std::uintptr_t>(&Read),
        reinterpret_cast<std::uintptr_t>(&Zero8),reinterpret_cast<std::uintptr_t>(&EnsureEditor),
        reinterpret_cast<std::uintptr_t>(&Manager),reinterpret_cast<std::uintptr_t>(&SetManager),advance,prepare,
        reinterpret_cast<std::uintptr_t>(&Nothing),render,reinterpret_cast<std::uintptr_t>(&CopyTexture),
        reinterpret_cast<std::uintptr_t>(&SetTexture),reinterpret_cast<std::uintptr_t>(&Zero8),
        reinterpret_cast<std::uintptr_t>(&ChannelCount<N>),reinterpret_cast<std::uintptr_t>(&ParameterBlock),changed,
        reinterpret_cast<std::uintptr_t>(&Nothing8),reinterpret_cast<std::uintptr_t>(&DeclineTransform),reinterpret_cast<std::uintptr_t>(&DeclineTranslation)};
    NativeVehicleEffectEntityMethods result;std::memcpy(&result,slots,sizeof result);return result;
}
const NativeVehicleEffectEntityMethods entityMethods[familyCount]={
    MakeMethods<0>((std::uintptr_t)&FxParticleNative00577434,(std::uintptr_t)&FxParticleNative00577658,(std::uintptr_t)&FxParticleNative0057768c,(std::uintptr_t)&FxParticleNative005778a0),
    MakeMethods<1>((std::uintptr_t)&FxParticleNative0057a0f8,(std::uintptr_t)&FxParticleNative0057a2e8,(std::uintptr_t)&FxParticleNative0057a310,(std::uintptr_t)&FxParticleNative0057a50c),
    MakeMethods<2>((std::uintptr_t)&FxParticleNative0057c498,(std::uintptr_t)&FxParticleNative0057a2e8,(std::uintptr_t)&FxParticleNative0057c688,(std::uintptr_t)&FxParticleNative0057c884),
    MakeMethods<3>((std::uintptr_t)&FxParticleNative0057f23c,(std::uintptr_t)&FxParticleNative0057f464,(std::uintptr_t)&FxParticleNative0057f48c,(std::uintptr_t)&FxParticleNative0057f68c),
    MakeMethods<4>((std::uintptr_t)&FxParticleNative00581c3c,(std::uintptr_t)&FxParticleNative00581ecc,(std::uintptr_t)&FxParticleNative00581ef4,(std::uintptr_t)&FxParticleNative00581f20)};
void __fastcall PrototypeDestroy(NativeVehicleEffectPrototype* p,void*,std::uint32_t flags){
    p->methods=reinterpret_cast<const NativeVehicleEffectPrototypeMethods*>(0x009ddfc8);
    if(flags&1u)GameFoundationBridge::Required().ReleaseAnyMemory(p); //0073DC34
}
template<unsigned N> Entity* __fastcall PrototypeCreate(NativeVehicleEffectPrototype*,void*){return GameProcessVehicleEffectParticles::Required().Create(static_cast<ParticleFamily>(N));}
template<unsigned N> NativeVehicleEffectPrototypeMethods MakePrototypeMethods(){
    NativeVehicleEffectPrototypeMethods v;
    v.unknown00=(std::uintptr_t)&PrototypeDestroy;
    v.name=reinterpret_cast<decltype(v.name)>(&Name<N>);v.unknown08=(std::uintptr_t)&ClassId<N>;
    v.isClass=reinterpret_cast<decltype(v.isClass)>(&IsClass<N>);v.create=reinterpret_cast<decltype(v.create)>(&PrototypeCreate<N>);return v;
}
const NativeVehicleEffectPrototypeMethods prototypeMethods[familyCount]={MakePrototypeMethods<0>(),MakePrototypeMethods<1>(),MakePrototypeMethods<2>(),MakePrototypeMethods<3>(),MakePrototypeMethods<4>()};
struct Definition{std::uint32_t id;std::int32_t type;const char* name;float factor;};
void Define(Block& b,const Definition& d){ScoreLocalString name;name.assign(d.name);Prop<0x0c>(b,d.id,d.type,&name.value,d.factor);}
const Definition motionSchema[]={{0,1,"max life",.1f},{1,10,"sizes",.1f},{7,10,"alpha",1},
    {8,1,"n.velocity",.01f},{6,1,"rand_speed",.01f},{4,1,"gravity",.01f},
    {9,1,"viscosity",.01f},{10,1,"rotspeed",.01f},{11,1,"rot viscosity",.01f}};
void DefineMotion(Block& b){for(const auto& d:motionSchema)Define(b,d);}
}

struct GameProcessVehicleEffectParticles::State {
    struct Entry{Entity* value;ParticleFamily family;bool live;};
    struct ExitTicket{State* owner=nullptr;};
    struct ClassBindings{Entity* renderer=nullptr;Entity* material=nullptr;void* settings=nullptr;};
    GameProcessFoundation& foundation;GameProcessVehicleEffectPBlocks& blocks;GameProcessVehicleEffectPrototypes& prototypes;
    NativeVehicleEffectRuntimeInterface* interfaceValue=nullptr;
    NativeVehicleEffectPrototype prototype[familyCount];
    ClassBindings bindings[familyCount]; //sole original per-class external binding cells
    std::vector<Entry> entries;
    bool active=false,exitInstalled=false;ExitTicket* ticket=nullptr;
    State(GameProcessFoundation& f,GameProcessVehicleEffectPBlocks& b,GameProcessVehicleEffectPrototypes& p):foundation(f),blocks(b),prototypes(p){
        for(unsigned n=0;n<familyCount;++n)prototype[n].methods=prototypeMethods+n;
    }
    ~State(){if(ticket)ticket->owner=nullptr;}
    void Require()const{
        if(!active||!activeParticles||&GameFoundationBridge::Required()!=&foundation.Bridge()
            ||&GameProcessVehicleEffectPBlocks::Required()!=&blocks||&GameProcessVehicleEffectPrototypes::Required()!=&prototypes)
            throw std::logic_error("Original particle entity owners are absent or replaced");
    }
    static void Exit(void* context){
        std::unique_ptr<ExitTicket> done(static_cast<ExitTicket*>(context));
        if(done->owner){done->owner->ticket=nullptr;for(auto& p:done->owner->prototype)PrototypeDestroy(&p,nullptr,0);}
    }
    Block* NewBlock(const char* name,void* observer){
        ScoreLocalString text;text.assign(name);auto* p=blocks.Create(text.value);if(!p)throw std::bad_alloc();
        try{Prop<0x68>(*p,observer);}catch(...){blocks.Destroy(p,1);throw;}return p;
    }
    template<class System> void InitializeEmbedded(System& v,const char* name){
        constexpr bool splash=sizeof(System)==0x48;
        v.observer={splash?&splashObserver:&dustObserver,&v};v.particles=nullptr;
        v.maximumLife=.5f;v.gravity=1;v.viscosity=v.rotationViscosity=0;
        v.randomSpeed=.1f;v.spawnDistance=.5f;v.normalVelocity=1;v.rotationSpeed=.1f;
        v.count=v.frame=0;v.properties=nullptr;v.alphaCurve=v.sizeCurve=nullptr;
        v.properties=NewBlock(name,&v.observer);
        DefineMotion(*v.properties);Define(*v.properties,{13,0,"frame",1});Define(*v.properties,{12,1,"spawn ddist",.1f});
        Prop<0x48>(*v.properties,0u,v.maximumLife);Prop<0x48>(*v.properties,8u,v.normalVelocity);
        Prop<0x48>(*v.properties,6u,v.randomSpeed);Prop<0x48>(*v.properties,4u,v.gravity);
        Prop<0x48>(*v.properties,9u,v.viscosity);Prop<0x48>(*v.properties,10u,v.rotationSpeed);
        Prop<0x48>(*v.properties,11u,v.rotationViscosity);Prop<0x44>(*v.properties,13u,v.frame);
        Prop<0x48>(*v.properties,12u,v.spawnDistance);
        v.alphaCurve=Prop<0x38,void*>(*v.properties,7u);v.sizeCurve=Prop<0x38,void*>(*v.properties,1u);
    }
    void Initialize(Entity& e,ParticleFamily family){
        auto* prefix=reinterpret_cast<Prefix*>(&e);prefix->methods=entityMethods+Index(family);prefix->manager=nullptr;prefix->observer={&outerObserver,&e};
        NativeScoreString* texture=nullptr;Block** emitter=nullptr;Block** system=nullptr;
        switch(family){
        case ParticleFamily::AdvancedDust:{auto& v=*reinterpret_cast<NativeVehicleEffectAdvancedDust*>(&e);
            //Only initialise owned fields before the first fallible stage. The
            //original embedded helper precedes the outer String/schema calls.
            v.small.properties=v.large.properties=nullptr;v.small.particles=v.large.particles=nullptr;
            v.small.observer={&dustObserver,&v.small};v.large.observer={&dustObserver,&v.large};
            v.material=nullptr;v.particles=nullptr;v.count=v.activeCount=v.channels=0;v.emitter=v.system=nullptr;v.renderer=nullptr;
            texture=&v.texture;emitter=&v.emitter;system=&v.system;break;}
        case ParticleFamily::Dust:case ParticleFamily::Environment:{auto& v=*reinterpret_cast<NativeVehicleEffectDust*>(&e);
            v.maximumLife=.5f;v.gravity=1;v.viscosity=v.rotationViscosity=v.field24=0;
            v.randomSpeed=v.rotationSpeed=.1f;v.normalVelocity=1;v.particles=nullptr;v.count=v.activeCount=0;
            v.alphaCurve=v.sizeCurve=nullptr;v.material=v.renderer=nullptr;v.emitter=v.system=nullptr;
            texture=&v.texture;emitter=&v.emitter;system=&v.system;break;}
        case ParticleFamily::Splash:{auto& v=*reinterpret_cast<NativeVehicleEffectSplash*>(&e);
            v.small.properties=nullptr;v.small.particles=nullptr;v.small.field20=.5f;v.small.field44=0;
            v.particles=nullptr;v.count=v.activeCount=v.channels=0;v.emitter=v.system=nullptr;v.renderer=nullptr;
            texture=&v.texture;emitter=&v.emitter;system=&v.system;break;}
        case ParticleFamily::Trash:{auto& v=*reinterpret_cast<NativeVehicleEffectTrash*>(&e);
            v.particles=nullptr;v.count=v.activeCount=0;v.material=v.renderer=nullptr;v.emitter=v.system=nullptr;
            texture=&v.texture;emitter=&v.emitter;system=&v.system;break;}
        default:throw std::logic_error("Original particle constructor family is absent");
        }
        *texture={0,0,nullptr,lrc_score_host::scoreAllocator};
        if(!texture->allocator)texture->allocator=lrc_score_host::requiredStringAllocator();
        const bool channels=family==ParticleFamily::AdvancedDust||family==ParticleFamily::Splash;
        const char* emitterName=family==ParticleFamily::Environment?"EnviEmitter":family==ParticleFamily::Splash?"SplashEmitter":family==ParticleFamily::Trash?"TrashEmitter":"DustEmitter";
        *emitter=NewBlock(emitterName,&prefix->observer);
        if(channels){
            Define(**emitter,{0x64696863,0,"channel",1});Define(**emitter,{0x20736f70,3,"spawnpt",.1f});
            Define(**emitter,{0x206d726e,3,"spawnnorm",.1f});Define(**emitter,{0x206c6f63,9,"spawncol",1});
            Define(**emitter,{0x20776f70,1,"power",.1f});Define(**emitter,{0x74736464,1,"delta_dist",.1f});
            if(family==ParticleFamily::Splash)Define(**emitter,{0x206c6576,3,"velocity",.1f});
            Prop<0x44>(**emitter,0x64696863u,-1);Prop<0x48>(**emitter,0x20776f70u,1.f);Prop<0x48>(**emitter,0x74736464u,0.f);
        }else if(family==ParticleFamily::Trash){
            const Definition d[]={{0x6e777073,0,"spawn",1},{0x20736f70,3,"pos",.1f},{0x20746f72,4,"rotation",.1f},
                {0x206c6576,3,"velocity",.1f},{0x6c657677,3,"wvel",.1f},{0x206c6f63,9,"color",1},
                {0x657a6973,1,"size",.1f},{0x6566696c,1,"life",.1f},{0x76617267,1,"gravity",.1f},
                {0x63736976,1,"viscosity",.1f},{0x73697677,1,"w.viscosity",.1f},{0x206d7266,0,"frame",1}};
            for(const auto& x:d)Define(**emitter,x);Prop<0x44>(**emitter,0x6e777073u,0);
        }else{
            Define(**emitter,{0x6e777073,0,"spawn",1});
            Define(**emitter,{0x20736f70,3,family==ParticleFamily::Environment?"pos":"spawnpt",.1f});
            Define(**emitter,{family==ParticleFamily::Environment?0x20726964u:0x206d726eu,3,family==ParticleFamily::Environment?"dir":"spawnnorm",.1f});
            Define(**emitter,{0x206c6f63,9,family==ParticleFamily::Environment?"color":"spawncol",1});Prop<0x44>(**emitter,0x6e777073u,0);
        }
        *system=NewBlock(family==ParticleFamily::Environment?"EnviParticleSystem":family==ParticleFamily::Splash?"SplashParticleSystem":family==ParticleFamily::Trash?"FlyingTrashParticleSystem":"DustParticleSystem",&prefix->observer);
        auto& external=bindings[Index(family)];
        if(channels){
            Define(**system,{2,0,"count",1});Define(**system,{5,5,"renderer",0});Define(**system,{3,5,"material",0});Define(**system,{14,0,"channels",0});
            Prop<0x10,std::int32_t>(**system,5u,&external.renderer);Prop<0x10,std::int32_t>(**system,3u,&external.material);
            Prop<0x44>(**system,2u,0);Prop<0x44>(**system,14u,0);
            if(family==ParticleFamily::AdvancedDust){auto& v=*reinterpret_cast<NativeVehicleEffectAdvancedDust*>(&e);InitializeEmbedded(v.small,"SmallParticles");InitializeEmbedded(v.large,"BigParticles");}
            else InitializeEmbedded(reinterpret_cast<NativeVehicleEffectSplash*>(&e)->small,"SmallParticles");
        }else if(family==ParticleFamily::Trash){
            Define(**system,{0,0,"count",1});Define(**system,{1,5,"material",0});Define(**system,{2,5,"renderer",0});
            Prop<0x10,std::int32_t>(**system,2u,&external.renderer);Prop<0x10,std::int32_t>(**system,1u,&external.material);Prop<0x44>(**system,0u,0);
        }else{
            for(unsigned d=0;d<sizeof(motionSchema)/sizeof(motionSchema[0]);++d){
                Define(**system,motionSchema[d]);if(d==4)Define(**system,{2,0,"count",1});
            }Define(**system,{3,5,"material",0});Define(**system,{5,5,"renderer",0});
            auto& v=*reinterpret_cast<NativeVehicleEffectDust*>(&e);
            Prop<0x10,std::int32_t>(**system,5u,&external.renderer);Prop<0x10,std::int32_t>(**system,3u,&external.material);
            Prop<0x48>(**system,0u,v.maximumLife);Prop<0x48>(**system,8u,v.normalVelocity);
            Prop<0x48>(**system,6u,v.randomSpeed);Prop<0x48>(**system,4u,v.gravity);
            Prop<0x48>(**system,9u,v.viscosity);Prop<0x48>(**system,10u,v.rotationSpeed);Prop<0x48>(**system,11u,v.rotationViscosity);Prop<0x44>(**system,2u,v.count);
            v.alphaCurve=Prop<0x38,void*>(**system,7u);v.sizeCurve=Prop<0x38,void*>(**system,1u);
        }
    }
};
GameProcessVehicleEffectParticles::GameProcessVehicleEffectParticles(GameProcessFoundation& f,GameProcessVehicleEffectPBlocks& b,GameProcessVehicleEffectPrototypes& p):state_(new State(f,b,p)){}
GameProcessVehicleEffectParticles::~GameProcessVehicleEffectParticles(){Shutdown();}
void GameProcessVehicleEffectParticles::Activate(){
    auto& s=*state_;if(activeParticles&&activeParticles!=this)throw std::logic_error("Canonical five particle prototype owners already exist");
    if(s.active)return;s.active=true;activeParticles=this;
    try{s.Require();for(unsigned n=0;n<familyCount;++n)s.prototype[n].methods=prototypeMethods+n;
        if(!s.exitInstalled){auto exits=s.foundation.Exits();if(!exits.add)throw std::logic_error("Particle prototype CRT exits are absent");
            auto ticket=std::make_unique<State::ExitTicket>();ticket->owner=&s;exits.add(exits.context,&State::Exit,ticket.get());s.ticket=ticket.release();s.exitInstalled=true;}}
    catch(...){s.active=false;activeParticles=nullptr;throw;}
}
void GameProcessVehicleEffectParticles::Shutdown(){auto& s=*state_;if(!s.active)return;while(!s.entries.empty())Destroy(s.entries.back().value,1);s.interfaceValue=nullptr;s.active=false;if(activeParticles==this)activeParticles=nullptr;}
bool GameProcessVehicleEffectParticles::Active()const noexcept{return state_->active;}
GameProcessVehicleEffectParticles& GameProcessVehicleEffectParticles::Required(){if(!activeParticles)throw std::logic_error("Original particle entities are not composed");return *activeParticles;}
void GameProcessVehicleEffectParticles::BindRuntimeInterface(NativeVehicleEffectRuntimeInterface* v){
    state_->Require();if(v&&(!v->methods||!v->methods->settings||!v->methods->registerPrototype))throw std::logic_error("Particle registrar requires genuine eight-slot interface");
    state_->interfaceValue=v;
}
void GameProcessVehicleEffectParticles::Register(ParticleFamily f){
    auto& s=*state_;s.Require();auto n=Index(f);auto* i=s.interfaceValue;
    if(!i||!i->methods)throw std::logic_error("Original particle registrar singleton0092D940 is absent");
    s.bindings[n].settings=i->methods->settings(i);i->methods->registerPrototype(i,s.prototype+n);
}
void GameProcessVehicleEffectParticles::RegisterWithSettings(ParticleFamily f,void* settings){
    auto& s=*state_;s.Require();const auto n=Index(f);
    if(!settings||!(*static_cast<const std::uintptr_t* const*>(settings))[0x14/4])
        throw std::invalid_argument("Native particle registration requires genuine camera/settings+14");
    s.bindings[n].settings=settings;
    s.prototypes.RegisterBorrowed(s.prototype+n); //actual original006D09C8 owner
}
NativeVehicleEffectPrototype& GameProcessVehicleEffectParticles::Prototype(ParticleFamily f){state_->Require();return state_->prototype[Index(f)];}
const NativeVehicleEffectEntityMethods& GameProcessVehicleEffectParticles::Methods(ParticleFamily f)const{return entityMethods[Index(f)];}
void GameProcessVehicleEffectParticles::Validate(const Entity& e)const{state_->Require();for(const auto& v:state_->entries)if(v.value==&e&&v.live&&e.methods==entityMethods+Index(v.family))return;throw std::logic_error("Particle entity is not live canonical storage");}
ParticleFamily GameProcessVehicleEffectParticles::Family(const Entity& e)const{Validate(e);for(const auto& v:state_->entries)if(v.value==&e)return v.family;throw std::logic_error("Particle allocation family is absent");}
std::uint32_t GameProcessVehicleEffectParticles::LiveEntities()const noexcept{std::uint32_t n=0;for(const auto& v:state_->entries)n+=v.live?1u:0u;return n;}
Entity* GameProcessVehicleEffectParticles::Create(ParticleFamily family){
    auto& s=*state_;s.Require();auto n=Index(family);auto* a=lrc_score_host::scoreAllocator;
    if(!a)throw std::logic_error("Original current Score allocator009B6A30 is absent");
    s.entries.reserve(s.entries.size()+1);auto* e=static_cast<Entity*>(a->methods->allocate(a,sizes[n]));if(!e)throw std::bad_alloc();
    //Host EH containment alone initialises ownership words before native
    //construction. Normal scalar/math/schema order remains original.
    s.entries.push_back({e,family,true});
    try{s.Initialize(*e,family);return e;}catch(...){Destroy(e,1);throw;}
}
void GameProcessVehicleEffectParticles::Destroy(Entity* e,std::uint32_t flags){
    auto& s=*state_;s.Require();if(!e)return;
    for(auto i=s.entries.begin();i!=s.entries.end();++i)if(i->value==e){
        if(i->live){
            auto releaseRaw=[&](void*& p){if(p){s.foundation.Bridge().ReleaseAnyMemory(p);p=nullptr;}};
            auto releaseBlock=[&](Block*& p){if(p){s.blocks.Destroy(p,1);p=nullptr;}};
            switch(i->family){
            case ParticleFamily::AdvancedDust:{auto& v=*reinterpret_cast<NativeVehicleEffectAdvancedDust*>(e);releaseRaw(v.particles);releaseBlock(v.emitter);releaseBlock(v.system);FreeString(v.texture);releaseBlock(v.large.properties);releaseRaw(v.large.particles);releaseBlock(v.small.properties);releaseRaw(v.small.particles);break;}
            case ParticleFamily::Dust:case ParticleFamily::Environment:{auto& v=*reinterpret_cast<NativeVehicleEffectDust*>(e);releaseRaw(v.particles);releaseBlock(v.emitter);releaseBlock(v.system);FreeString(v.texture);break;}
            case ParticleFamily::Splash:{auto& v=*reinterpret_cast<NativeVehicleEffectSplash*>(e);releaseRaw(v.particles);releaseBlock(v.emitter);releaseBlock(v.system);FreeString(v.texture);releaseBlock(v.small.properties);releaseRaw(v.small.particles);break;}
            case ParticleFamily::Trash:{auto& v=*reinterpret_cast<NativeVehicleEffectTrash*>(e);releaseRaw(v.particles);releaseBlock(v.emitter);releaseBlock(v.system);FreeString(v.texture);break;}
            default:throw std::logic_error("Particle destruction family is absent");
            }
            auto* prefix=reinterpret_cast<Prefix*>(e);
            if(prefix->manager)reinterpret_cast<void(__thiscall*)(NativeVehicleEffectManager*,Entity*)>(reinterpret_cast<const std::uintptr_t*>(prefix->manager->methods)[0x28/4])(prefix->manager,e);
            e->methods=reinterpret_cast<const NativeVehicleEffectEntityMethods*>(0x009c6b9c);i->live=false;
        }
        if(flags&1u){s.foundation.Bridge().ReleaseAnyMemory(e);s.entries.erase(i);}return;
    }
    throw std::logic_error("Particle destroy requires its real owned reservation");
}
NativeScoreString& GameProcessVehicleEffectParticles::Texture(Entity& e){
    switch(Family(e)){
    case ParticleFamily::AdvancedDust:return reinterpret_cast<NativeVehicleEffectAdvancedDust*>(&e)->texture;
    case ParticleFamily::Dust:case ParticleFamily::Environment:return reinterpret_cast<NativeVehicleEffectDust*>(&e)->texture;
    case ParticleFamily::Splash:return reinterpret_cast<NativeVehicleEffectSplash*>(&e)->texture;
    case ParticleFamily::Trash:return reinterpret_cast<NativeVehicleEffectTrash*>(&e)->texture;
    default:throw std::logic_error("Particle texture String is absent");}
}
std::int32_t GameProcessVehicleEffectParticles::Read(Entity& e,foundation::FileHandle& f){
    Validate(e);auto read=[&](Block* b){return static_cast<std::uint8_t>(state_->blocks.Read(*b,f))!=0;};
    switch(Family(e)){
    case ParticleFamily::AdvancedDust:{auto& v=*reinterpret_cast<NativeVehicleEffectAdvancedDust*>(&e);return read(v.system)&&read(v.small.properties)&&read(v.large.properties);}
    case ParticleFamily::Splash:{auto& v=*reinterpret_cast<NativeVehicleEffectSplash*>(&e);return read(v.system)&&read(v.small.properties);}
    default:return read(ParameterBlock(&e,nullptr,1));}
}
std::int32_t GameProcessVehicleEffectParticles::Write(const Entity& e,foundation::FileHandle& f){
    Validate(e);auto write=[&](Block* b){return static_cast<std::uint8_t>(state_->blocks.Write(*b,f))!=0;};
    switch(Family(e)){
    case ParticleFamily::AdvancedDust:{auto& v=*reinterpret_cast<const NativeVehicleEffectAdvancedDust*>(&e);return write(v.system)&&write(v.small.properties)&&write(v.large.properties);}
    case ParticleFamily::Splash:{auto& v=*reinterpret_cast<const NativeVehicleEffectSplash*>(&e);return write(v.system)&&write(v.small.properties);}
    default:return write(ParameterBlock(const_cast<Entity*>(&e),nullptr,1));}
}
void GameProcessVehicleEffectParticles::EnsureEditor(Entity& e){
    Validate(e);auto* i=state_->interfaceValue;if(!i||!i->methods||!i->methods->ensureEditor)throw std::logic_error("Original optional effect editor interface0092D940+04 is not composed");
    auto count=e.methods->initialize(&e);for(std::uint32_t n=0;n<count;++n)i->methods->ensureEditor(i,e.methods->parameterBlock(&e,n));
}
void* GameProcessVehicleEffectParticles::CanonicalCellAddress(std::uint32_t address){
    auto& s=*state_;s.Require();
    switch(address){
    case 0x0092d8f4:return &s.foundation.AnimationRandom();
    case 0x009b6a30:return &lrc_score_host::scoreAllocator;
    case 0x009b6a38:return &lrc_score_host::temporaryAllocator;
    case 0x00932ad4:return &s.bindings[0].settings;
    case 0x00932b0c:return &s.bindings[1].settings;
    case 0x00932b44:return &s.bindings[2].settings;
    case 0x00932b7c:return &s.bindings[3].settings;
    default:throw std::logic_error("Particle mutable cell is not a verified original owner operand");
    }
}
}
#include "GameProcessVehicleEffectParticles.lifted_thunks.inc"
