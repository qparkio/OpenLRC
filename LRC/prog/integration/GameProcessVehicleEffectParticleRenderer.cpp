#include "GameProcessVehicleEffectParticleRenderer.h"
#include "GameProcessVehicleEffectParticles.h"
#include "GameProcessVehicleEffectRuntime.h"
#include "GameProcessVehicleEffectClasses.h"
#include "GameProcessVehicleEffectPrototypes.h"
#include "GameProcessFoundation.h"
#include "GameProcessVideo.h"
#include "game/GameGarageRasterizer.h"
#include "game/ScoreNativeString.h"
#include "recovery/foundation_file_streams.h"
#include <cstdarg>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
using Renderer=NativeVehicleEffectParticleRenderer;
using Block=NativeVehicleEffectPropertyBlockData;
GameProcessVehicleEffectParticleRenderer* activeRenderer=nullptr;
constexpr NativeVehicleEffectClassId ownClass{0x259a28a2,0x3a53190e};
template<unsigned Offset,class Result=void,class... Args> Result Prop(Block& b,Args... args){
    return reinterpret_cast<Result(__thiscall*)(Block*,Args...)>(b.methods->slots[Offset/4])(&b,args...);
}
void Assign(NativeScoreString& out,const char* text){lrc_score_host::assignString(&out,text);if(!out.characters||out.count!=static_cast<std::int32_t>(std::strlen(text)+1))throw std::bad_alloc();}
void* __cdecl FxParticleRenderCellAddress(std::uint32_t address){return GameProcessVehicleEffectParticleRenderer::Required().CanonicalCellAddress(address);}
//006e4eb0: ECX=Bitarray, stack=count, RET04. EDX is not the count.
bool __fastcall FxParticleRenderResizeBits(NativeGarageBitMask* value,void*,std::int32_t bits){return ResizeNativeGarageBitMask(value,bits);}
void* __cdecl FxParticleRenderMemset(void* p,std::int32_t value,std::uint32_t bytes){return std::memset(p,value,bytes);}
std::int32_t __fastcall FxParticleRenderInsertArray(void** entries,std::int32_t* capacity,
    std::int32_t* count,NativeScoreAllocator* allocator,std::int32_t at,std::int32_t added,
    std::int32_t bytes,const void* items,std::int32_t growth){return lrc_score_host::insertArray(entries,capacity,count,allocator,at,added,bytes,items,growth);}
void __fastcall FxParticleRenderContext(const char* source,std::int32_t line){
    GameProcessVehicleEffectParticleRenderer::Required().Foundation().Diagnostics().SetContext(source,line);
}
void __cdecl FxParticleRenderFatal(const char* format,...){
    va_list args;va_start(args,format);
    GameProcessVehicleEffectParticleRenderer::Required().Foundation().Diagnostics().VFatal(1,format,reinterpret_cast<const unsigned char*>(args));
    va_end(args);
}
#include "GameVehicleEffectParticleRendererNative.inc"
void __fastcall Destroy(Renderer* r,void*,std::uint32_t flags){GameProcessVehicleEffectParticleRenderer::Required().Destroy(r,flags);}
Renderer* __fastcall Clone(Renderer* r,void*){return GameProcessVehicleEffectParticleRenderer::Required().Create(r);}
void __fastcall Release(Renderer* r,void*){GameProcessVehicleEffectParticleRenderer::Required().Destroy(r,1);}
NativeVehicleEffectClassId* __fastcall ClassId(void*,void*,NativeVehicleEffectClassId* out){*out=ownClass;return out;}
std::uint32_t __fastcall IsClass(void*,void*,std::uint32_t first,std::uint32_t second){
    return (first==ownClass.first&&second==ownClass.second)||(first==0x33f10325&&second==0x08ae48d5)||(first==0&&(second==1||second==2));
}
NativeScoreString* __fastcall Name(void*,void*,NativeScoreString* out){Assign(*out,"SimpleParticleRenderer");return out;}
std::uint32_t __fastcall Zero8(void*,void*,std::uint32_t,std::uint32_t){return 0;} //0049627C
void __fastcall Nothing8(void*,void*,std::uint32_t,void*){} //0070310C
void __fastcall EnsureEditor(Renderer* r,void*){GameProcessVehicleEffectParticleRenderer::Required().EnsureEditor(*r);}
std::int32_t __fastcall Write(Renderer* r,void*,NativeScoreFile* f){return GameProcessVehicleEffectParticleRenderer::Required().Write(*r,*reinterpret_cast<foundation::FileHandle*>(f));}
std::int32_t __fastcall Read(Renderer* r,void*,NativeScoreFile* f){return GameProcessVehicleEffectParticleRenderer::Required().Read(*r,*reinterpret_cast<foundation::FileHandle*>(f));}
void __fastcall BindData(Renderer* r,void*,void* data,std::int32_t count,std::int32_t stride,std::uint32_t mask){
    GameProcessVehicleEffectParticleRenderer::Required().Validate(*r);
    r->data=data;r->count=count;r->stride=stride;r->mask=mask; //0073A4B8, data is borrowed
}
void __fastcall SetLife(Renderer* r,void*,float first,float last){GameProcessVehicleEffectParticleRenderer::Required().Validate(*r);r->lifeEnd=last;r->lifeStart=first;} //0073A4DC
void __fastcall ResetLife(Renderer* r,void*){GameProcessVehicleEffectParticleRenderer::Required().Validate(*r);r->lifeEnd=r->defaultLifeEnd;r->lifeStart=r->defaultLifeStart;} //0073A4F0
void __fastcall Changed(void* secondary,void*,Block* b){
    auto* r=reinterpret_cast<Renderer*>(static_cast<unsigned char*>(secondary)-4);
    if(r->parameters==b)Prop<0x1c,std::int32_t>(*b,0u,&r->defaultSize); //0073A008 intentionally reads only defsize
}
const NativeVehicleEffectParticleObserverMethods observerMethods{
    reinterpret_cast<decltype(observerMethods.changed)>(&Changed),reinterpret_cast<decltype(observerMethods.command)>(&Nothing8)};
const NativeVehicleEffectParticleRendererMethods rendererMethods{{
    (std::uintptr_t)&Destroy,(std::uintptr_t)&Clone,(std::uintptr_t)&Release,
    (std::uintptr_t)&ClassId,(std::uintptr_t)&IsClass,(std::uintptr_t)&Name,
    (std::uintptr_t)&Write,(std::uintptr_t)&Read,(std::uintptr_t)&Zero8,(std::uintptr_t)&EnsureEditor,
    (std::uintptr_t)&BindData,(std::uintptr_t)&FxParticleRenderNative0073a500,(std::uintptr_t)&SetLife,(std::uintptr_t)&ResetLife}};
void __fastcall PrototypeDestroy(NativeVehicleEffectPrototype* p,void*,std::uint32_t flags){
    p->methods=reinterpret_cast<const NativeVehicleEffectPrototypeMethods*>(0x009ddfc8);if(flags&1u)GameFoundationBridge::Required().ReleaseAnyMemory(p);
}
NativeVehicleEffectEntity* __fastcall PrototypeCreate(NativeVehicleEffectPrototype*,void*){return reinterpret_cast<NativeVehicleEffectEntity*>(GameProcessVehicleEffectParticleRenderer::Required().Create());}
const NativeVehicleEffectPrototypeMethods prototypeMethods{
    (std::uintptr_t)&PrototypeDestroy,reinterpret_cast<decltype(prototypeMethods.name)>(&Name),(std::uintptr_t)&ClassId,
    reinterpret_cast<decltype(prototypeMethods.isClass)>(&IsClass),reinterpret_cast<decltype(prototypeMethods.create)>(&PrototypeCreate)};
struct RawTab{std::int32_t capacity,count;void* entries;NativeScoreAllocator* allocator;};
static_assert(sizeof(RawTab)==0x10);
}
struct GameProcessVehicleEffectParticleRenderer::State {
    struct Entry{Renderer* value;bool live;};
    struct ExitTicket{State* owner=nullptr;};
    GameProcessFoundation& foundation;GameProcessVehicleEffectPBlocks& blocks;
    GameProcessVehicleEffectClasses& classes;GameProcessVehicleEffectPrototypes& prototypes;
    GameProcessVideo& video;std::uint32_t& appliedFog;
    NativeVehicleEffectRuntimeInterface* interfaceValue=nullptr;
    RawTab scratch[5]; //009B26A8/B8/C8/D8/E8, native counts/capacities preserved by assembly
    NativeGarageBitMask bits; //009B26F8
    ScoreNativeTable<NativeVehicleEffectParticleBufferGroup> groups; //009B2708
    std::uint32_t savedRangeFog=0,appliedRangeFog=0; //009B2718/1C
    dagor_native::dx9::IndexBufferRecord* indices=nullptr;std::int32_t indexCapacity=0; //009B2720/24
    NativeVehicleEffectPrototype prototype{&prototypeMethods}; //009B2758
    NativeVehicleEffectEntity* currentMaterial=nullptr; //009B275C, borrowed
    std::uint32_t vertexFlags=0,currentGroup=0,batchCount=0; //009B2760/64/68
    float* sortDepth=nullptr; //009B276C borrowed from scratch
    std::uint8_t useDynamicBuffers=1; //0092D528 pinned PE byte1
    std::vector<Entry> entries;bool active=false,exitInstalled=false,retired=false;
    ExitTicket* ticket=nullptr;
    State(GameProcessFoundation& f,GameProcessVehicleEffectPBlocks& b,GameProcessVehicleEffectClasses& c,
        GameProcessVehicleEffectPrototypes& p,GameProcessVideo& v,std::uint32_t& fog):foundation(f),blocks(b),classes(c),prototypes(p),video(v),appliedFog(fog){}
    ~State(){if(ticket)ticket->owner=nullptr;}
    void Require()const{
        if(!active||!activeRenderer||&GameFoundationBridge::Required()!=&foundation.Bridge()
            ||&GameProcessVideo::Required()!=&video||&GameProcessVehicleEffectPBlocks::Required()!=&blocks
            ||&GameProcessVehicleEffectClasses::Required()!=&classes||&GameProcessVehicleEffectPrototypes::Required()!=&prototypes)
            throw std::logic_error("Original particle renderer owners are absent or replaced");
    }
    void Driver()const{Require();auto* d=video.Driver().current;if(!d||!d->methods)throw std::logic_error("Original particle renderer requires genuine Driver3d009B560C");}
    void FreeTab(RawTab& tab){if(tab.entries)tab.allocator->methods->release(tab.allocator,tab.entries);tab.entries=nullptr;tab.count=tab.capacity=0;}
    void ReleaseBuffers(){
        //0073E89C +0073E8B8 before the five array/Bitarray CRT destructors.
        //The original Driver-null guard intentionally skips virtual releases.
        if(video.Driver().current&&indices)dagor_native::dx9::ReleaseBufferResource(indices);
        indices=nullptr;indexCapacity=0;
        for(std::int32_t n=0;n<groups.count;++n){auto& g=groups.entries[n];if(video.Driver().current&&g.vertices)dagor_native::dx9::ReleaseBufferResource(g.vertices);g.vertices=nullptr;g.vertexCapacity=0;}
        groups.release();
        FreeTab(scratch[4]);FreeTab(scratch[2]);
        if(bits.words)bits.allocator->methods->release(bits.allocator,bits.words);bits.words=nullptr;bits.wordCapacity=bits.bitCount=0;
        FreeTab(scratch[3]);FreeTab(scratch[1]);FreeTab(scratch[0]);
        currentMaterial=nullptr;sortDepth=nullptr;
    }
    static void Exit(void* context){std::unique_ptr<ExitTicket> done(static_cast<ExitTicket*>(context));if(done->owner){auto& s=*done->owner;s.ticket=nullptr;if(!s.retired)s.ReleaseBuffers();PrototypeDestroy(&s.prototype,nullptr,0);}}
};
GameProcessVehicleEffectParticleRenderer::GameProcessVehicleEffectParticleRenderer(GameProcessFoundation& f,
    GameProcessVehicleEffectPBlocks& b,GameProcessVehicleEffectClasses& c,GameProcessVehicleEffectPrototypes& p,
    GameProcessVideo& v,std::uint32_t& fog):state_(new State(f,b,c,p,v,fog)){}
GameProcessVehicleEffectParticleRenderer::~GameProcessVehicleEffectParticleRenderer(){Shutdown();}
void GameProcessVehicleEffectParticleRenderer::Activate(){
    auto& s=*state_;if(s.retired)throw std::logic_error("Original particle renderer CRT storage was retired");
    if(activeRenderer&&activeRenderer!=this)throw std::logic_error("Canonical particle renderer already exists");if(s.active)return;
    s.active=true;activeRenderer=this;
    try{s.Require();auto* m2=s.foundation.Bridge().RequiredManager2Allocator();
        s.groups.initialize(s.foundation.Bridge().RequiredScoreAllocator());
        for(auto& t:s.scratch)t={0,0,nullptr,m2};ConstructNativeGarageBitMask(&s.bits,m2);
        s.prototype.methods=&prototypeMethods;
        if(!s.exitInstalled){auto exits=s.foundation.Exits();if(!exits.add)throw std::logic_error("Particle renderer CRT exit bridge is absent");
            auto ticket=std::make_unique<State::ExitTicket>();ticket->owner=&s;exits.add(exits.context,&State::Exit,ticket.get());s.ticket=ticket.release();s.exitInstalled=true;}
        s.classes.RegisterBorrowed(&s.prototype,1); //0073E885 sole009A1A10, not direct prototype registration
    }catch(...){s.active=false;activeRenderer=nullptr;throw;}
}
void GameProcessVehicleEffectParticleRenderer::Shutdown(){auto& s=*state_;if(!s.active)return;while(!s.entries.empty())Destroy(s.entries.back().value,1);s.ReleaseBuffers();s.interfaceValue=nullptr;s.retired=true;s.active=false;if(activeRenderer==this)activeRenderer=nullptr;}
bool GameProcessVehicleEffectParticleRenderer::Active()const noexcept{return state_->active&&!state_->retired;}
GameProcessVehicleEffectParticleRenderer& GameProcessVehicleEffectParticleRenderer::Required(){if(!activeRenderer)throw std::logic_error("Original particle renderer is not composed");return *activeRenderer;}
void GameProcessVehicleEffectParticleRenderer::BindRuntimeInterface(NativeVehicleEffectRuntimeInterface* v){state_->Require();state_->interfaceValue=v;}
NativeVehicleEffectPrototype& GameProcessVehicleEffectParticleRenderer::Prototype()noexcept{return state_->prototype;}
const NativeVehicleEffectParticleRendererMethods& GameProcessVehicleEffectParticleRenderer::Methods()const noexcept{return rendererMethods;}
void GameProcessVehicleEffectParticleRenderer::Validate(const Renderer& r)const{state_->Require();for(const auto& e:state_->entries)if(e.value==&r&&e.live&&r.methods==&rendererMethods)return;throw std::logic_error("Particle renderer is not live canonical storage");}
std::uint32_t GameProcessVehicleEffectParticleRenderer::LiveRenderers()const noexcept{std::uint32_t n=0;for(const auto& e:state_->entries)n+=e.live?1u:0u;return n;}
Renderer* GameProcessVehicleEffectParticleRenderer::Create(const Renderer* source){
    auto& s=*state_;s.Require();if(source)Validate(*source);s.entries.reserve(s.entries.size()+1);
    auto* a=lrc_score_host::scoreAllocator;if(!a)throw std::logic_error("Original particle renderer current Score allocator is absent");
    auto* r=static_cast<Renderer*>(a->methods->allocate(a,0x30));if(!r)return nullptr; //0073D810/73A044 native allocation-null return
    r->methods=&rendererMethods;r->observerMethods=&observerMethods;r->parameters=nullptr;r->data=nullptr;r->count=0;
    r->defaultSize=source?source->defaultSize:1.f;r->defaultLifeStart=source?source->defaultLifeStart:0.f;
    r->defaultLifeEnd=source?source->defaultLifeEnd:std::numeric_limits<float>::max();r->lifeStart=r->defaultLifeStart;r->lifeEnd=r->defaultLifeEnd;
    //Native stride/mask remain untouched until +28 BindData.
    s.entries.push_back({r,true});
    try{ScoreLocalString name;name.assign("SimpleRenderer");r->parameters=s.blocks.Create(name.value);
        if(!r->parameters)throw std::bad_alloc();Prop<0x68>(*r->parameters,static_cast<void*>(&r->observerMethods));
        name.assign("defsize");Prop<0x0c>(*r->parameters,0u,1,&name.value,0.f);Prop<0x48>(*r->parameters,0u,r->defaultSize);
        name.assign("life_int");Prop<0x0c>(*r->parameters,1u,2,&name.value,0.f);
        const float life[]={r->defaultLifeStart,r->defaultLifeEnd};Prop<0x4c>(*r->parameters,1u,life);return r;
    }catch(...){Destroy(r,1);throw;}
}
void GameProcessVehicleEffectParticleRenderer::Destroy(Renderer* r,std::uint32_t flags){
    auto& s=*state_;s.Require();if(!r)return;for(auto i=s.entries.begin();i!=s.entries.end();++i)if(i->value==r){
        if(i->live){r->methods=&rendererMethods;r->observerMethods=&observerMethods;r->data=nullptr;
            if(r->parameters){s.blocks.Destroy(r->parameters,1);r->parameters=nullptr;}r->methods=reinterpret_cast<const NativeVehicleEffectParticleRendererMethods*>(0x009c6b9c);i->live=false;}
        if(flags&1u){s.foundation.Bridge().ReleaseAnyMemory(r);s.entries.erase(i);}return;}
    throw std::logic_error("Particle renderer destroy requires its owned reservation");
}
std::int32_t GameProcessVehicleEffectParticleRenderer::Read(Renderer& r,foundation::FileHandle& f){Validate(r);return state_->blocks.Read(*r.parameters,f);}
std::int32_t GameProcessVehicleEffectParticleRenderer::Write(const Renderer& r,foundation::FileHandle& f){Validate(r);return state_->blocks.Write(*r.parameters,f);}
void GameProcessVehicleEffectParticleRenderer::EnsureEditor(Renderer& r){Validate(r);auto* i=state_->interfaceValue;if(!i||!i->methods||!i->methods->ensureEditor)throw std::logic_error("Original particle renderer editor singleton is absent");i->methods->ensureEditor(i,r.parameters);}
void GameProcessVehicleEffectParticleRenderer::Begin(){state_->Driver();FxParticleRenderNative0073dc4c();}
void GameProcessVehicleEffectParticleRenderer::Flush(){state_->Driver();FxParticleRenderNative0073dd30();}
void GameProcessVehicleEffectParticleRenderer::End(){state_->Driver();FxParticleRenderNative0073dc9c();}
void GameProcessVehicleEffectParticleRenderer::Draw(Renderer& r,std::uint32_t flags,NativeVehicleEffectEntity* material,
    std::uint32_t sorted,std::int32_t width,std::int32_t height){Validate(r);state_->Driver();
    reinterpret_cast<void(__thiscall*)(Renderer*,std::uint32_t,NativeVehicleEffectEntity*,std::uint32_t,std::int32_t,std::int32_t)>(&FxParticleRenderNative0073a500)(&r,flags,material,sorted,width,height);
}
GameProcessFoundation& GameProcessVehicleEffectParticleRenderer::Foundation()noexcept{return state_->foundation;}
void* GameProcessVehicleEffectParticleRenderer::CanonicalCellAddress(std::uint32_t address){
    auto& s=*state_;s.Require();
    if(address>=0x009b26a8&&address<=0x009b26f4){auto offset=address-0x009b26a8;return reinterpret_cast<unsigned char*>(s.scratch)+offset;}
    if(address>=0x009b26f8&&address<=0x009b2704)return reinterpret_cast<unsigned char*>(&s.bits)+(address-0x009b26f8);
    if(address>=0x009b2708&&address<=0x009b2714)return reinterpret_cast<unsigned char*>(&s.groups)+(address-0x009b2708);
    switch(address){
    case 0x0092d528:return &s.useDynamicBuffers;
    case 0x00979a30:return &s.appliedFog;
    case 0x009a1218:return &s.video.VideoModule().globals.capability02000000;
    case 0x009b2718:return &s.savedRangeFog;case 0x009b271c:return &s.appliedRangeFog;
    case 0x009b2720:return &s.indices;case 0x009b2724:return &s.indexCapacity;
    case 0x009b275c:return &s.currentMaterial;case 0x009b2760:return &s.vertexFlags;
    case 0x009b2764:return &s.currentGroup;case 0x009b2768:return &s.batchCount;
    case 0x009b276c:return &s.sortDepth;
    case 0x009b560c:return &s.video.Driver().current;
    case 0x009b5610:return &s.video.VideoModule().globals.capabilityFlags2Bit3;
    default:throw std::logic_error("Particle renderer operand has no verified canonical owner cell");}
}
}
#include "GameProcessVehicleEffectParticleRenderer.lifted_thunks.inc"
