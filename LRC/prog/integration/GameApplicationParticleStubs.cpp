#include "GameApplicationModules.h"
#include "GameProcessVehicleEffectComposition.h"
#include "GameProcessVehicleEffectClasses.h"
#include "GameProcessVehicleEffectPrototypes.h"
#include "GameProcessVehicleEffectParticles.h"
#include "GameProcessVehicleEffectParticleRenderer.h"
#include "GameProcessVehicleEffectParticleMaterial.h"
#include "GameProcessFoundation.h"
#include "GameProcessVideo.h"
#include "GameState.h"
#include "game/GameCubemap.h"
#include "game/GameVehicleEffectServices.h"
#include "GamePortalVisibility.h"
#include "GameApplicationScene.h"
#include "LrcLog.h"
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <new>

namespace lrc::game {
namespace {
GameProcessVehicleEffectComposition* activeComposition;
void** particleSettingsDriverCell;
std::uint32_t* particleSettingsFogPipeline;
std::uint32_t* particleSettingsFogColor;
ScoreNativeTable<NativeVehicleEffectWorldRecord>* particleWorld;
NativeVehicleEffectManager** particleManagerCell;
float* particleTimeScale;
NativeGameHdrTextureOwner** particleHdrCell;
NativeScoreAllocator* particleTagAllocator;
NativeScoreAllocator** particleTagAllocatorCell=&particleTagAllocator;
dagor_native::dx9::MatrixTransform* particleWorldIdentity;
const NativeGamePortalVisibilityTagMethods* particlePortalMethods;
const float particleMilliseconds=1000.0f,particleHalf=0.5f,particleZero=0.0f;
void __cdecl particleBegin(){GameProcessVehicleEffectParticleRenderer::Required().Begin();}
void __cdecl particleFlush(){GameProcessVehicleEffectParticleRenderer::Required().Flush();}
void __cdecl particleEnd(){GameProcessVehicleEffectParticleRenderer::Required().End();}
__declspec(naked) void __fastcall particleWorldAdvance(NativeGameRenderModule*,void*,std::int32_t) {
    __asm {
#include "GameParticleWorld006C6FE8.inc"
    }
}
__declspec(naked) void __fastcall particleWorldOpaque(NativeGameRenderModule*,void*) {
    __asm {
#include "GameParticleWorld006C71D8.inc"
    }
}
__declspec(naked) void __fastcall particleWorldTransparent(NativeGameRenderModule*,void*) {
    __asm {
#include "GameParticleWorld006C70B8.inc"
    }
}
void __fastcall particleWorldUnusedWord(NativeGameRenderModule*,void*,std::int32_t) {} //004010c4 RET4
void __fastcall particleWorldUnused(NativeGameRenderModule*,void*) {} //00453994 RET0
const char* __fastcall particleWorldName(NativeGameRenderModule*,void*) {return "smpparticles";} //006c6fe0
const NativeGameRenderModuleLifecycleMethods particleWorldMethods={
    reinterpret_cast<decltype(particleWorldMethods.beforeFrame)>(&particleWorldAdvance),
    reinterpret_cast<decltype(particleWorldMethods.beginFrame)>(&particleWorldUnusedWord),
    reinterpret_cast<decltype(particleWorldMethods.beforeDraw)>(&particleWorldOpaque),
    reinterpret_cast<decltype(particleWorldMethods.draw)>(&particleWorldTransparent),
    reinterpret_cast<decltype(particleWorldMethods.beginTick)>(&particleWorldUnused),
    reinterpret_cast<decltype(particleWorldMethods.act)>(&particleWorldUnused),
    reinterpret_cast<decltype(particleWorldMethods.name)>(&particleWorldName)};
struct ParticleSettings {const std::uintptr_t* methods;};
extern const std::uintptr_t particleSettingsMethods[14];
void __fastcall settingsDestroy(ParticleSettings* s,void*,std::uint32_t flags) { //007781f8
    s->methods=particleSettingsMethods;
    if(flags&1u)GameFoundationBridge::Required().ReleaseAnyMemory(s);
}
NativeScoreVector* __fastcall settingsPosition(ParticleSettings*,void*,NativeScoreVector* out) { //00778238
    std::memcpy(out,&raceCamera.get<NativeGameCamera>().position,12);return out;
}
void __fastcall settingsUnused(ParticleSettings*,void*,std::uint32_t) {} //004010c4 RET4
NativeScoreTransform* __fastcall settingsCamera(ParticleSettings*,void*,NativeScoreTransform* out) { //00402c88
    std::memcpy(out,&raceCamera.get<NativeGameCamera>().inverse,48);return out;
}
void __fastcall settingsDriverView(ParticleSettings*,void*,NativeScoreTransform* out) { //0077825c
    auto* driver=*particleSettingsDriverCell;
    const auto* methods=*static_cast<const std::uintptr_t* const*>(driver);
    reinterpret_cast<void(__thiscall*)(void*,NativeScoreTransform*)>(methods[0x110/4])(driver,out);
}
__declspec(naked) void __fastcall settingsDriverInverse(ParticleSettings*,void*,NativeScoreTransform*) {
    __asm {
#include "GameParticleSettings00778274.inc"
    }
}
std::uint32_t __fastcall settingsGetWord(ParticleSettings*,void*) {return raceCamera.get<std::uint32_t, 0x84>();} //00778488
void __fastcall settingsSetWord(ParticleSettings*,void*,std::uint32_t v) {raceCamera.get<std::uint32_t, 0x84>()=v;} //00778490
std::uint32_t __fastcall settingsGetFogPipeline(ParticleSettings*,void*) {return *particleSettingsFogPipeline;} //0077849c
void __fastcall settingsSetFogPipeline(ParticleSettings*,void*,std::uint32_t v) {*particleSettingsFogPipeline=v;} //007784a4
std::uint32_t __fastcall settingsGetFogColor(ParticleSettings*,void*) {return *particleSettingsFogColor;} //007784b0
void __fastcall settingsSetFogColor(ParticleSettings*,void*,std::uint32_t v) {*particleSettingsFogColor=v;} //007784b8
float __fastcall settingsQuality(ParticleSettings*,void*) {return raceParticleQuality;} //007784c4
void __fastcall settingsSetQuality(ParticleSettings*,void*,float value) { //007784cc,exact x87 comparison/clamp order
    const float zero=0.0f,one=1.0f;
    auto* destination=&raceParticleQuality;
    __asm {
        fld value
        fcom zero
        fnstsw ax
        sahf
        jae particleQualityNonnegative
        fstp st(0)
        mov ecx,destination
        mov dword ptr [ecx],0
        jmp particleQualityDone
    particleQualityNonnegative:
        fld one
        fcom st(1)
        fnstsw ax
        sahf
        fxch st(1)
        jb particleQualityStore
        fst st(1)
    particleQualityStore:
        fstp st(0)
        mov ecx,destination
        fstp dword ptr [ecx]
    particleQualityDone:
    }
}
const std::uintptr_t particleSettingsMethods[14]={
    (std::uintptr_t)&settingsDestroy,(std::uintptr_t)&settingsPosition,(std::uintptr_t)&settingsUnused,
    (std::uintptr_t)&settingsCamera,(std::uintptr_t)&settingsDriverView,(std::uintptr_t)&settingsDriverInverse,
    (std::uintptr_t)&settingsGetWord,(std::uintptr_t)&settingsSetWord,
    (std::uintptr_t)&settingsGetFogPipeline,(std::uintptr_t)&settingsSetFogPipeline,
    (std::uintptr_t)&settingsGetFogColor,(std::uintptr_t)&settingsSetFogColor,
    (std::uintptr_t)&settingsQuality,(std::uintptr_t)&settingsSetQuality};
}
struct GameProcessVehicleEffectComposition::State {
    GameProcessFoundation& foundation;GameProcessVideo& video;
    GameProcessVehicleEffectClasses& classes;GameProcessVehicleEffectPrototypes& prototypes;
    GameProcessVehicleEffectParticles& particles;GameProcessVehicleEffectParticleRenderer& renderer;
    GameProcessVehicleEffectParticleMaterial& material;
    unsigned& fogPipeline;unsigned& fogColor;
    const std::uintptr_t* previousSettings=nullptr;
    bool active=false,registered=false,worldActive=false;
    NativeGameRenderModules* renderModules=nullptr;
    NativeGameRenderModule* ownedModule=nullptr;
    State(GameProcessFoundation& f,GameProcessVideo& v,GameProcessVehicleEffectClasses& c,
        GameProcessVehicleEffectPrototypes& p,GameProcessVehicleEffectParticles& a,
        GameProcessVehicleEffectParticleRenderer& r,GameProcessVehicleEffectParticleMaterial& m,
        unsigned& fog,unsigned& color):foundation(f),video(v),classes(c),prototypes(p),particles(a),renderer(r),material(m),fogPipeline(fog),fogColor(color){}
    void Require() {
        if(!active||!activeComposition||&GameFoundationBridge::Required()!=&foundation.Bridge()
            ||&GameProcessVideo::Required()!=&video||!classes.Active()||!prototypes.Active()
            ||!particles.Active()||!renderer.Active()||!material.Active())
            throw std::logic_error("Particle composition requires canonical real process owners");
    }
};
GameProcessVehicleEffectComposition::GameProcessVehicleEffectComposition(GameProcessFoundation& f,
    GameProcessVideo& v,GameProcessVehicleEffectClasses& c,GameProcessVehicleEffectPrototypes& p,
    GameProcessVehicleEffectParticles& a,GameProcessVehicleEffectParticleRenderer& r,
    GameProcessVehicleEffectParticleMaterial& m,unsigned& fog,unsigned& color)
    :state_(new State(f,v,c,p,a,r,m,fog,color)){}
GameProcessVehicleEffectComposition::~GameProcessVehicleEffectComposition(){Shutdown();}
void GameProcessVehicleEffectComposition::Activate() {
    auto& s=*state_;
    if(s.active)return;
    if(activeComposition&&activeComposition!=this)throw std::logic_error("Particle process composition already exists");
    activeComposition=this;s.active=true;
    try{s.Require();
        auto& settings=raceEditor.get<ParticleSettings, 0xb5c>();
        s.previousSettings=settings.methods;settings.methods=particleSettingsMethods;
        particleSettingsDriverCell=reinterpret_cast<void**>(&s.video.Driver().current);
        particleSettingsFogPipeline=&s.fogPipeline;particleSettingsFogColor=&s.fogColor;
    }catch(...){s.active=false;activeComposition=nullptr;throw;}
}
void GameProcessVehicleEffectComposition::RegisterTypes() {
    auto& s=*state_;s.Require();if(s.registered)return;
    if(!s.video.Driver().current)throw std::logic_error("Particle registrar requires the initialized canonical Driver3d");
    //006D class initialization registers each real borrowed renderer prototype.
    //The generic editor/resource factory is a distinct owner; its initialized byte is not published here.
    const auto& classes=s.classes.Classes();
    for(std::int32_t n=0;n<classes.count;++n)s.prototypes.RegisterBorrowed(classes.entries[n]);
    //Original00435F68's exact six registrar order.
    s.material.Register();
    auto* settings=&raceEditor.get<ParticleSettings, 0xb5c>();
    using F=NativeVehicleEffectParticleFamily;
    const F order[]={F::AdvancedDust,F::Dust,F::Environment,F::Splash,F::Trash};
    for(auto f:order)s.particles.RegisterWithSettings(f,settings);
    //Original particle quality setter, before any emitted game particle.
    foundation::IniReader config;
    config.LoadFileAndSelect("settings.ini","graphics",s.foundation.IniFiles());
    settingsSetQuality(settings,nullptr,static_cast<float>(ScoreIniReal(config,"particles_quality",0.9f)));
    s.registered=true;
    LrcLog("[FX_CLASSES] original six game registrars and renderer registered\n");
}
void GameProcessVehicleEffectComposition::InitializeWorld() {
    auto& s=*state_;s.Require();if(s.worldActive)return;
    if(!s.registered)throw std::logic_error("Particle World requires the genuine registered particle classes");
    auto& effects=GameVehicleEffectServices::Required();
    auto& cubemap=GameCubemapServices::Required();
    auto& registry=GameApplicationSceneServices::Required().state.renderModules;
    if(&effects.state.world!=&raceVehicleEffects.get<ScoreNativeTable<NativeVehicleEffectWorldRecord>>())
        throw std::logic_error("Particle World must use the canonical native World table");
    particleWorld=&effects.state.world;particleManagerCell=&effects.state.manager;
    particleTimeScale=&registry.timeScale;particleHdrCell=&cubemap.state.hdr;
    particleTagAllocator=s.foundation.Bridge().ScoreAllocator();
    particleWorldIdentity=&cubemap.state.worldMatrix;
    particlePortalMethods=&GamePortalVisibilityTagMethods();
    effects.Manager(); //original006c91b8 ensures the exact8-byte manager before frame dispatch
    auto& module=raceVehicleEffects.get<NativeGameRenderModule*, 0x18>();
    if(!s.ownedModule) {
        if(module)throw std::logic_error("Particle World module already has an unbound owner");
        auto* allocator=s.foundation.Bridge().Manager2Allocator();
        s.ownedModule=static_cast<NativeGameRenderModule*>(allocator->methods->allocate(allocator,0x14));
        if(!s.ownedModule)throw std::bad_alloc();
        //006c947c..006c948e writes only these fields, leaving+08 untouched.
        *reinterpret_cast<std::uint32_t*>(s.ownedModule->unknown04)=302;
        s.ownedModule->mask=3;
        *reinterpret_cast<std::uint32_t*>(&s.ownedModule->flags)=3;
        s.ownedModule->methods=reinterpret_cast<const NativeGameRenderModuleMethods*>(&particleWorldMethods);
        module=s.ownedModule;
    }
    s.renderModules=&registry;
    RegisterGameRenderModule(registry,module);s.worldActive=true;
    //009a189c additionally promises the separate generic resource factory and
    //console processor. This game World owner does not publish that promise.
    LrcLog("[FX_WORLD] genuine native World frame module registered; entries=%d\n",particleWorld->count);
}
void GameProcessVehicleEffectComposition::ReleaseWorld() {
    if(!state_||!state_->worldActive)return;auto& s=*state_;
    auto& world=*particleWorld;
    //006c79f8's reverse iteration and exact entity/tag ownership rules.
    for(std::int32_t i=world.count-1;i>=0;--i) {
        auto* entity=world.entries[i].entity;
        if(entity) {
            world.entries[i].entity=nullptr;
            if(world.entries[i].field10b)entity->methods->release(entity);
        }
        auto* tag=reinterpret_cast<NativeGamePortalVisibilityTag*>(world.entries[i].field00);
        if(tag) {
            UnregisterGamePortalVisibilityTag(tag);tag->visibilityCount=0;
            tag->methods->destroy(tag,1);world.entries[i].field00=0;
        }
        world.erase(i);
    }
    world.release();
    RemoveGameRenderModule(*s.renderModules,s.ownedModule);s.worldActive=false;
}
void GameProcessVehicleEffectComposition::Shutdown() {
    if(!state_||!state_->active)return;auto& s=*state_;
    ReleaseWorld();
    if(s.ownedModule) {
        auto& module=raceVehicleEffects.get<NativeGameRenderModule*, 0x18>();
        if(module==s.ownedModule)module=nullptr;
        s.foundation.Bridge().ReleaseAnyMemory(s.ownedModule);s.ownedModule=nullptr;
    }
    particleWorld=nullptr;particleManagerCell=nullptr;particleTimeScale=nullptr;particleHdrCell=nullptr;
    particleTagAllocator=nullptr;particleWorldIdentity=nullptr;particlePortalMethods=nullptr;
    if(raceEditor.get<ParticleSettings, 0xb5c>().methods==particleSettingsMethods)
        raceEditor.get<ParticleSettings, 0xb5c>().methods=s.previousSettings;
    particleSettingsDriverCell=nullptr;particleSettingsFogPipeline=particleSettingsFogColor=nullptr;
    s.active=false;if(activeComposition==this)activeComposition=nullptr;
}
GameProcessVehicleEffectComposition& GameProcessVehicleEffectComposition::Required() {
    if(!activeComposition)throw std::logic_error("Particle composition has not been bound");return *activeComposition;
}
//These existing game-module endpoints own the real World frame lifecycle.
//The separate generic Engine resource factory and particle console are not advertised.
void InitializeEngineParticles() {GameProcessVehicleEffectComposition::Required().InitializeWorld();}
void ReleaseEngineParticles() {GameProcessVehicleEffectComposition::Required().ReleaseWorld();}
}
