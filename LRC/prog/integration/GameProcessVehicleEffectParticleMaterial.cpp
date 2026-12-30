#include "GameProcessVehicleEffectParticleMaterial.h"
#include "GameProcessFoundation.h"
#include "GameProcessVehicleEffectPrototypes.h"
#include "game/ScoreNativeString.h"
#include "recovery/foundation_file_streams.h"
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
using Material=NativeVehicleEffectParticleMaterial;
using Block=NativeVehicleEffectPropertyBlockData;
namespace dx9=dagor_native::dx9;
GameProcessVehicleEffectParticleMaterial* activeMaterial=nullptr;
constexpr NativeVehicleEffectClassId ownClass{0xf8bb8e5b,0x506b9472};
constexpr const char* prototypeName="TextureBlendNotPremodulateParticleMaterial";
template<unsigned Offset,class Result=void,class... Args> Result Prop(Block& b,Args... args){
    return reinterpret_cast<Result(__thiscall*)(Block*,Args...)>(b.methods->slots[Offset/4])(&b,args...);
}
const char* Text(const NativeScoreString& s){return s.characters&&s.count>0?s.characters:"";}
void Assign(NativeScoreString& s,const char* text){
    lrc_score_host::assignString(&s,text);
    if(!s.characters||s.count!=static_cast<std::int32_t>(std::strlen(text)+1))throw std::bad_alloc();
}
void FreeString(NativeScoreString& s){
    if(s.characters)s.allocator->methods->release(s.allocator,s.characters);
    s.characters=nullptr;s.capacity=s.count=0;
}
// Unordered operands took the equal branch in the material comparison.
bool sameBias(float a, float b) {
    return !(a < b || a > b);
}
std::int32_t __fastcall Zero(void*,void*){return 0;} //007EF7E8
std::int32_t __fastcall Zero8(void*,void*,std::uint32_t,std::uint32_t){return 0;} //0049627C
void __fastcall StaticMaterialTick(Material*, void*, float) {}
void __fastcall Nothing8(void*,void*,std::uint32_t,std::uint32_t){} //0070310C
NativeVehicleEffectClassId* __fastcall ClassId(void*,void*,NativeVehicleEffectClassId* out){*out=ownClass;return out;}
std::int32_t __fastcall IsClass(void*,void*,std::uint32_t first,std::uint32_t second){
    return (first==ownClass.first&&second==ownClass.second)
        ||(first==0xf0b6b777&&second==0x68969d1a)
        ||(first==0x70efddbb&&second==0x0fd49744)
        ||(first==0&&(second==1||second==2)); //0057479C all original parents
}
NativeScoreString* __fastcall Name(void*,void*,NativeScoreString* out){Assign(*out,prototypeName);return out;}
Material* __fastcall Destroy(Material* m,void*,std::uint32_t flags){return GameProcessVehicleEffectParticleMaterial::Required().Destroy(m,flags);}
void __fastcall Release(Material* m,void*){GameProcessVehicleEffectParticleMaterial::Required().Destroy(m,1);}
std::int32_t __fastcall Write(Material* m,void*,NativeScoreFile* f){return GameProcessVehicleEffectParticleMaterial::Required().Write(*m,*reinterpret_cast<foundation::FileHandle*>(f));}
std::int32_t __fastcall Read(Material* m,void*,NativeScoreFile* f){return GameProcessVehicleEffectParticleMaterial::Required().Read(*m,*reinterpret_cast<foundation::FileHandle*>(f));}
void __fastcall Editor(Material* m,void*){GameProcessVehicleEffectParticleMaterial::Required().EnsureEditor(*m);}
void __fastcall Begin(Material* m,void*){GameProcessVehicleEffectParticleMaterial::Required().Begin(*m);}
void __fastcall End(Material* m,void*){GameProcessVehicleEffectParticleMaterial::Required().End(*m);}
std::int32_t __fastcall Frames(Material* m,void*,std::int32_t* width,std::int32_t* height){
    GameProcessVehicleEffectParticleMaterial::Required().Validate(*m);*width=m->framesWidth;*height=m->framesHeight;return 1;
}
std::uint32_t __fastcall Sorted(Material* m,void*){GameProcessVehicleEffectParticleMaterial::Required().Validate(*m);return m->sorted;}
std::int32_t __fastcall Equivalent(Material* m,void*,Material* other){
    GameProcessVehicleEffectParticleMaterial::Required().Validate(*m);
    if(!other)return 0;
    NativeVehicleEffectClassId id{};
    reinterpret_cast<NativeVehicleEffectClassId*(__thiscall*)(Material*,NativeVehicleEffectClassId*)>(other->methods->entity[3])(other,&id);
    if(id.first!=ownClass.first||id.second!=ownClass.second)return 0;
    return m->textureId==other->textureId&&sameBias(m->depthBias,other->depthBias)
        &&m->depthWrite==other->depthWrite&&m->depthEnabled==other->depthEnabled
        &&m->blendMode==other->blendMode&&m->modulate2x==other->modulate2x; //005730D8 ignores frame/sort fields
}
void __fastcall Define(Material* m,void*,Block* b){GameProcessVehicleEffectParticleMaterial::Required().Validate(*m);if(b)GameProcessVehicleEffectParticleMaterial::Required().Define(*b);}
void __fastcall ReadProps(Material* m,void*,Block* b){GameProcessVehicleEffectParticleMaterial::Required().Validate(*m);if(b)GameProcessVehicleEffectParticleMaterial::Required().ReadProperties(*m,*b);}
void __fastcall Apply(Material* m,void*,Block* b){GameProcessVehicleEffectParticleMaterial::Required().ApplyProperties(*m,b);}
void __fastcall Changed(Material* m,void*,Block* b){
    GameProcessVehicleEffectParticleMaterial::Required().Validate(*m);
    if(m->properties==b)GameProcessVehicleEffectParticleMaterial::Required().ApplyProperties(*m,b); //00572EF4
}
void __fastcall Initialize(Material* m,void*){
    GameProcessVehicleEffectParticleMaterial::Required().InitializeProperties(*m);
}
void __fastcall ObserverChanged(void* view,void*,Block* b){
    auto* observer=static_cast<NativeVehicleEffectParticleMaterialObserver*>(view);
    Changed(observer->owner,nullptr,b); //00574D78 uses the secondary+08 owner backpointer
}
const NativeVehicleEffectPropertyObserverMethods observerMethods{
    reinterpret_cast<decltype(observerMethods.changed)>(&ObserverChanged)};
const NativeVehicleEffectParticleMaterialMethods materialMethods{{
    reinterpret_cast<std::uintptr_t>(&Destroy),reinterpret_cast<std::uintptr_t>(&Zero),
    reinterpret_cast<std::uintptr_t>(&Release),reinterpret_cast<std::uintptr_t>(&ClassId),
    reinterpret_cast<std::uintptr_t>(&IsClass),reinterpret_cast<std::uintptr_t>(&Name),
    reinterpret_cast<std::uintptr_t>(&Write),reinterpret_cast<std::uintptr_t>(&Read),
    reinterpret_cast<std::uintptr_t>(&Zero8),reinterpret_cast<std::uintptr_t>(&Editor),
    },
    reinterpret_cast<decltype(materialMethods.begin)>(&Begin),
    reinterpret_cast<decltype(materialMethods.end)>(&End),
    reinterpret_cast<decltype(materialMethods.frames)>(&Frames),
    reinterpret_cast<decltype(materialMethods.sorted)>(&Sorted),
    reinterpret_cast<decltype(materialMethods.equivalent)>(&Equivalent),
    reinterpret_cast<decltype(materialMethods.advance)>(&StaticMaterialTick), {
    reinterpret_cast<std::uintptr_t>(&Define),reinterpret_cast<std::uintptr_t>(&ReadProps),
    reinterpret_cast<std::uintptr_t>(&Apply),reinterpret_cast<std::uintptr_t>(&Changed),
    reinterpret_cast<std::uintptr_t>(&Nothing8),reinterpret_cast<std::uintptr_t>(&Initialize)}};
void __fastcall ProtoDestroy(NativeVehicleEffectPrototype* p,void*,std::uint32_t flags){
    //0073DC34 restores the base identity, then flags&1 calls007A792C, RET4.
    //Static prototype CRT uses flags0; an allocated prototype uses flags1.
    p->methods=reinterpret_cast<const NativeVehicleEffectPrototypeMethods*>(0x009ddfc8);
    if(flags&1u)GameFoundationBridge::Required().ReleaseAnyMemory(p);
}
NativeVehicleEffectEntity* __fastcall ProtoCreate(NativeVehicleEffectPrototype*,void*){
    return reinterpret_cast<NativeVehicleEffectEntity*>(GameProcessVehicleEffectParticleMaterial::Required().Create());
}
const NativeVehicleEffectPrototypeMethods prototypeMethods{
    reinterpret_cast<std::uintptr_t>(&ProtoDestroy),
    reinterpret_cast<decltype(prototypeMethods.name)>(&Name),reinterpret_cast<std::uintptr_t>(&ClassId),
    reinterpret_cast<decltype(prototypeMethods.isClass)>(&IsClass),reinterpret_cast<decltype(prototypeMethods.create)>(&ProtoCreate)};
}

struct GameProcessVehicleEffectParticleMaterial::State {
    struct ExitTicket{State* owner=nullptr;};
    struct Entry{Material* value;bool live;};
    GameProcessFoundation& foundation;
    GameProcessVehicleEffectPBlocks& blocks;
    GameProcessVehicleEffectPrototypes& prototypes;
    GameLegacyMaterialTextureServices& textures;
    std::uint32_t& fogColor;
    NativeVehicleEffectPrototype prototype{&prototypeMethods}; //sole00932AB8, not a second registry
    NativeVehicleEffectEditorAccess* editor=nullptr;
    std::vector<Entry> entries;
    bool active=false,exitInstalled=false;
    ExitTicket* ticket=nullptr;
    State(GameProcessFoundation& f,GameProcessVehicleEffectPBlocks& b,
        GameProcessVehicleEffectPrototypes& p,GameLegacyMaterialTextureServices& t,std::uint32_t& color)
        :foundation(f),blocks(b),prototypes(p),textures(t),fogColor(color){}
    void Require()const{
        if(!active||activeMaterial==nullptr||&GameFoundationBridge::Required()!=&foundation.Bridge()
            ||&GameProcessVehicleEffectPBlocks::Required()!=&blocks
            ||&GameProcessVehicleEffectPrototypes::Required()!=&prototypes
            ||&GameLegacyMaterialTextureServices::Required()!=&textures
            ||&textures.foundation!=&foundation.Bridge())
            throw std::logic_error("Original particle material process owners are absent or replaced");
    }
    dx9::InitializingDriver* Driver()const{
        Require();auto* d=textures.state.driver;
        if(!d||!d->methods)throw std::logic_error("Particle material requires genuine canonical Driver3d009B560C");
        return d;
    }
    void DetachTexture(Material& m){
        if(m.texture)ReleaseLegacyMaterialTexture(m.textureId,0); //cache interface009A14F0+14
        m.texture=nullptr;m.textureId=0xffff;
    }
    ~State(){if(ticket)ticket->owner=nullptr;}
    static void Exit(void* context){
        std::unique_ptr<ExitTicket> completed(static_cast<ExitTicket*>(context));
        if(completed->owner){completed->owner->ticket=nullptr;ProtoDestroy(&completed->owner->prototype,nullptr,0);}
    }
};
GameProcessVehicleEffectParticleMaterial::GameProcessVehicleEffectParticleMaterial(GameProcessFoundation& f,
    GameProcessVehicleEffectPBlocks& b,GameProcessVehicleEffectPrototypes& p,
    GameLegacyMaterialTextureServices& t,std::uint32_t& color):state_(new State(f,b,p,t,color)){}
GameProcessVehicleEffectParticleMaterial::~GameProcessVehicleEffectParticleMaterial(){Shutdown();}
void GameProcessVehicleEffectParticleMaterial::Activate(){
    if(activeMaterial&&activeMaterial!=this)throw std::logic_error("Particle material prototype is already active");
    auto& s=*state_;if(s.active)return;
    s.prototype.methods=&prototypeMethods;s.active=true;activeMaterial=this;
    try{s.Require();if(!s.exitInstalled){auto exits=s.foundation.Exits();
        if(!exits.add)throw std::logic_error("Particle material native CRT exit bridge is absent");
        auto ticket=std::make_unique<State::ExitTicket>();ticket->owner=&s;
        exits.add(exits.context,&State::Exit,ticket.get());s.ticket=ticket.release();s.exitInstalled=true;}}
    catch(...){s.active=false;activeMaterial=nullptr;throw;}
}
void GameProcessVehicleEffectParticleMaterial::Register(){state_->Require();state_->Driver();state_->prototypes.RegisterBorrowed(&state_->prototype);}
void GameProcessVehicleEffectParticleMaterial::Shutdown(){
    auto& s=*state_;if(!s.active)return;
    while(!s.entries.empty())Destroy(s.entries.back().value,1);
    s.active=false;if(activeMaterial==this)activeMaterial=nullptr;
}
bool GameProcessVehicleEffectParticleMaterial::Active()const noexcept{return state_->active;}
GameProcessVehicleEffectParticleMaterial& GameProcessVehicleEffectParticleMaterial::Required(){
    if(!activeMaterial)throw std::logic_error("Particle material process owner is not active");return *activeMaterial;
}
NativeVehicleEffectPrototype& GameProcessVehicleEffectParticleMaterial::Prototype()noexcept{return state_->prototype;}
const NativeVehicleEffectParticleMaterialMethods& GameProcessVehicleEffectParticleMaterial::Methods()const noexcept{return materialMethods;}
void GameProcessVehicleEffectParticleMaterial::Validate(const Material& m)const{
    state_->Require();for(const auto& e:state_->entries)if(e.value==&m&&e.live&&m.methods==&materialMethods)return;
    throw std::logic_error("Particle material is not a live allocation of this canonical owner");
}
std::uint32_t GameProcessVehicleEffectParticleMaterial::LiveMaterials()const noexcept{
    std::uint32_t n=0;for(const auto& e:state_->entries)n+=e.live?1u:0u;return n;
}
Material* GameProcessVehicleEffectParticleMaterial::Create(){
    auto& s=*state_;auto* driver=s.Driver();const auto& methods=dx9::Methods(*driver);
    if(!methods.GetDriverCapabilities)throw std::logic_error("Particle material native driver capability method+20 is absent");
    auto* memory=lrc_score_host::scoreAllocator;if(!memory)throw std::logic_error("Current Score allocator009B6A30 is absent");
    auto* m=static_cast<Material*>(memory->methods->allocate(memory,0x58));
    if(!m)throw std::bad_alloc(); //native NULL branch later dereferences it; host exception containment
    m->methods=&materialMethods;m->properties=nullptr;m->observer={&observerMethods,m};
    m->textureName={0,0,nullptr,lrc_score_host::stringAllocator};
    m->textureId=0xffff;m->texture=nullptr;m->sorted=0;
    m->framesWidth=m->framesHeight=1;m->depthBias=0;m->depthWrite=0;m->depthEnabled=1;
    m->blendMode=1;m->modulate2x=0;
    bool recorded=false;
    try{
        if(!m->textureName.allocator)m->textureName.allocator=s.foundation.Bridge().RequiredStringAllocator();
        Assign(m->textureName,"");s.entries.push_back({m,true});recorded=true;
        Initialize(m,nullptr); //actual complete22-slot table+54
        return m;
    }catch(...){
        if(recorded)Destroy(m,1);
        else{FreeString(m->textureName);s.foundation.Bridge().ReleaseAnyMemory(m);}
        throw;
    }
}
void GameProcessVehicleEffectParticleMaterial::InitializeProperties(Material& m){
    Validate(m);
    //This source ctor is a one-shot method. Reject a second invocation before
    //it would overwrite the still-owned original block, rather than leak it.
    if(m.properties)throw std::logic_error("Particle material properties are already constructed");
    ScoreLocalString name;Assign(name.value,"NotPreModulateMaterial");
    m.properties=state_->blocks.Create(name.value);
    if(!m.properties)throw std::bad_alloc(); //native allocation-null branch is followed by an undefined dereference
    Prop<0x68>(*m.properties,static_cast<void*>(&m.observer));
    Define(*m.properties);ReadProperties(m,*m.properties);
    auto* d=state_->Driver();const auto& f=dx9::Methods(*d);
    if(!f.GetDriverCapabilities)throw std::logic_error("Particle material native driver capability method+20 is absent");
    const auto* caps=f.GetDriverCapabilities(d);
    if(!caps)throw std::logic_error("Particle material native driver capabilities are absent");
    if(caps->maxSimultaneousTextures>=3)m.field3d=0;
}
Material* GameProcessVehicleEffectParticleMaterial::Destroy(Material* m,std::uint32_t flags){
    auto& s=*state_;s.Require();if(!m)return nullptr;
    for(auto i=s.entries.begin();i!=s.entries.end();++i)if(i->value==m){
        if(i->live){
            s.DetachTexture(*m);
            if(m->properties){Prop<0x04>(*m->properties);m->properties=nullptr;}
            FreeString(m->textureName);i->live=false;
            //Native00574C90 finally writes base identity009C6B9C.
            m->methods=reinterpret_cast<const NativeVehicleEffectParticleMaterialMethods*>(0x009c6b9c);
        }
        if(flags&1){s.foundation.Bridge().ReleaseAnyMemory(m);s.entries.erase(i);}return m;
    }
    throw std::logic_error("Particle material destruction requires its actual owned reservation");
}
std::int32_t GameProcessVehicleEffectParticleMaterial::Read(Material& m,foundation::FileHandle& f){Validate(m);return state_->blocks.Read(*m.properties,f);}
std::int32_t GameProcessVehicleEffectParticleMaterial::Write(const Material& m,foundation::FileHandle& f){Validate(m);return state_->blocks.Write(*m.properties,f);}
void GameProcessVehicleEffectParticleMaterial::Define(Block& b){
    state_->Require();state_->blocks.Validate(b);
    struct Definition{std::uint32_t id;std::int32_t type;const char* name;float factor;};
    const Definition definitions[]={{0,2,"frames WxH",1},{1,6,"texname",0},{2,8,"Sort",0},
        {3,1,"Zbias",.1f},{5,8,"Zwrite",1},{4,8,"Zenable",1},
        {10,8,"Additive",0},{11,8,"Addsmooth",0},{12,8,"Blend",0},{13,8,"Modulate 2X",0}};
    for(const auto& d:definitions){ScoreLocalString name;Assign(name.value,d.name);Prop<0x0c>(b,d.id,d.type,&name.value,d.factor);}
}
void GameProcessVehicleEffectParticleMaterial::ReadProperties(const Material& m,Block& b){
    Validate(m);state_->blocks.Validate(b);
    Prop<0x40>(b,10u,m.blendMode==0?1:0);Prop<0x40>(b,11u,m.blendMode==1?1:0);Prop<0x40>(b,12u,m.blendMode==2?1:0);
    Prop<0x40>(b,13u,static_cast<std::int32_t>(m.modulate2x));
    const float dimensions[]{static_cast<float>(m.framesWidth),static_cast<float>(m.framesHeight)};
    Prop<0x4c>(b,0u,static_cast<const void*>(dimensions));Prop<0x5c>(b,1u,&m.textureName);
    Prop<0x40>(b,2u,static_cast<std::int32_t>(m.sorted));Prop<0x48>(b,3u,m.depthBias);
    Prop<0x40>(b,5u,static_cast<std::int32_t>(m.depthWrite));Prop<0x40>(b,4u,static_cast<std::int32_t>(m.depthEnabled));
}
void GameProcessVehicleEffectParticleMaterial::ApplyProperties(Material& m,Block* b){
    Validate(m);if(!b)return;state_->blocks.Validate(*b);
    if(b->controller)throw std::logic_error(
        "Particle material property mutation needs the genuine editor/deferred controller owner");
    //00573C68 toggles the three mutually exclusive flags before all remaining
    //fields. Missing flags retain the preceding local byte exactly.
    Prop<0x14,std::int32_t>(*b,13u,&m.modulate2x);
    std::uint8_t flag=0;std::int32_t mode=-1;
    Prop<0x14,std::int32_t>(*b,10u,&flag);if(flag&&m.blendMode!=0)mode=0;
    Prop<0x14,std::int32_t>(*b,11u,&flag);if(flag&&m.blendMode!=1)mode=1;
    Prop<0x14,std::int32_t>(*b,12u,&flag);if(flag&&m.blendMode!=2)mode=2;
    if(mode==-1)mode=m.blendMode;m.blendMode=mode;
    Prop<0x40>(*b,10u,mode==0?1:0);Prop<0x40>(*b,11u,mode==1?1:0);Prop<0x40>(*b,12u,mode==2?1:0);
    Prop<0x40>(*b,13u,static_cast<std::int32_t>(m.modulate2x));Prop<0x14,std::int32_t>(*b,2u,&m.sorted);
    float dimensions[]{static_cast<float>(m.framesWidth),static_cast<float>(m.framesHeight)};
    Prop<0x20,std::int32_t>(*b,0u,static_cast<void*>(dimensions));
    m.framesWidth=static_cast<std::int32_t>(dimensions[0]);m.framesHeight=static_cast<std::int32_t>(dimensions[1]);
    ScoreLocalString texture;Prop<0x30,std::int32_t>(*b,1u,&texture.value);
    if(std::strcmp(texture.text(),Text(m.textureName))){
        state_->DetachTexture(m);Assign(m.textureName,texture.text());
        m.textureId=LegacyMaterialTextureId(Text(m.textureName));
        m.texture=AcquireLegacyMaterialTexture2D(m.textureId,0,0); //actual cache+0C required0
        if(!m.texture){
            //009B3160+0C is native004010C4 RET4. Preserve creation of its
            //message rather than inventing a fatal/error-success fallback.
            ScoreLocalString warning;const auto text=std::string("Missing tex ")+Text(m.textureName)+"\n";
            Assign(warning.value,text.c_str());
        }
    }
    Prop<0x1c,std::int32_t>(*b,3u,&m.depthBias);m.depthBias/=100.0f; //actual008FCC20=100
    Prop<0x14,std::int32_t>(*b,5u,&m.depthWrite);Prop<0x14,std::int32_t>(*b,4u,&m.depthEnabled);
}
void GameProcessVehicleEffectParticleMaterial::Begin(const Material& m){
    Validate(m);auto* d=state_->Driver();const auto& f=dx9::Methods(*d);
    if(m.depthEnabled){if(!m.depthWrite)f.EnableDepthWrite(d,0);}else f.EnableDepth(d,0);
    f.SetCullMode(d,1);f.BindTexture(d,0,m.texture);f.SetTextureColorOperation(d,0,m.modulate2x?5:4);
    f.SetTextureColorArgument1(d,0,0);f.SetTextureColorArgument2(d,0,2);
    f.SetTextureAlphaOperation(d,0,4);f.SetTextureAlphaArgument1(d,0,0);f.SetTextureAlphaArgument2(d,0,2);
    f.SetTextureColorOperation(d,1,1);f.SetTextureCoordinateIndex(d,0,0);f.SetTextureTransformFlags(d,0,0);
    f.SetAlphaTest(d,5,0);
    if(m.blendMode==0||m.blendMode==1)f.SetFogColor(d,0);
    if(m.blendMode==0)f.SetAlphaBlend(d,5,2);
    else if(m.blendMode==1)f.SetAlphaBlend(d,2,4);
    else if(m.blendMode==2)f.SetAlphaBlend(d,5,6);
    if(!sameBias(m.depthBias,0))f.SetDepthBias(d,m.depthBias);
}
void GameProcessVehicleEffectParticleMaterial::End(const Material& m){
    Validate(m);auto* d=state_->Driver();const auto& f=dx9::Methods(*d);
    if(m.blendMode==0||m.blendMode==1)f.SetFogColor(d,state_->fogColor); //007784B0 canonical00979A2C
    if(m.depthEnabled){if(!m.depthWrite)f.EnableDepthWrite(d,1);}else f.EnableDepth(d,1);
    f.SetCullMode(d,3);if(!sameBias(m.depthBias,0))f.SetDepthBias(d,0);
}
void GameProcessVehicleEffectParticleMaterial::BindEditorAccess(NativeVehicleEffectEditorAccess* borrowed)noexcept{state_->editor=borrowed;}
void GameProcessVehicleEffectParticleMaterial::EnsureEditor(Material& m){
    Validate(m);if(!m.properties)return;
    auto* access=state_->editor;
    if(!access||!access->methods||!access->methods->ensure)throw std::logic_error(
        "Particle material optional editor00775414 requires genuine effect interface0092D940+04 and deferred GUI owner");
    access->methods->ensure(access,m.properties);
}
}
