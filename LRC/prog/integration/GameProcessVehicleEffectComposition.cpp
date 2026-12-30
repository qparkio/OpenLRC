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
#include "game/GamePhysicalVector.h"
#include "game/ScoreAffineTransform.h"
#include "include/native_dx9_driver_dispatch.h"
#include <algorithm>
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
dagor_native::dx9::InitializingDriver** particleSettingsDriverCell;
std::uint32_t* particleSettingsFogPipeline;
std::uint32_t* particleSettingsFogColor;
ScoreNativeTable<NativeVehicleEffectWorldRecord>* particleWorld;
NativeVehicleEffectManager** particleManagerCell;
float* particleTimeScale;
NativeGameHdrTextureOwner** particleHdrCell;
NativeScoreAllocator* particleTagAllocator;
dagor_native::dx9::MatrixTransform* particleWorldIdentity;
const NativeGamePortalVisibilityTagMethods* particlePortalMethods;
namespace dx9 = dagor_native::dx9;
using vehicle_math::Vector;
using vehicle_math::axis;

void __fastcall particleWorldAdvance(NativeGameRenderModule*, void*, std::int32_t milliseconds) {
    (*particleManagerCell)->timeScale = *particleTimeScale;
    const auto seconds = float(double(milliseconds) / 1000);
    // Advancing a system can create new systems and relocate the table.
    // Finish simulation for every system before preparing any geometry.
    for (int i = 0; i < particleWorld->count; ++i) {
        const auto& entry = particleWorld->entries[i];
        if (entry.entity && entry.enabled)
            entry.entity->methods->advance(entry.entity, seconds);
    }
    for (int i = 0; i < particleWorld->count; ++i) {
        const auto& entry = particleWorld->entries[i];
        if (entry.entity && entry.enabled)
            entry.entity->methods->prepare(entry.entity);
    }
}

Vector particleCenter(const NativeScoreTransform& pose, Vector center) {
    const auto position = vehicle_math::rotate(pose, center) + axis(pose, 3);
    return {position.x, float(position.y), float(position.z)};
}

void attachParticleTag(int index) {
    auto* memory = particleTagAllocator->methods->allocate(particleTagAllocator, sizeof(NativeGamePortalVisibilityTag));
    if (!memory) throw std::bad_alloc();
    auto* tag = new (memory) NativeGamePortalVisibilityTag{particlePortalMethods, 0};
    particleWorld->entries[index].tag = tag;
    auto* entity = particleWorld->entries[index].entity;
    NativeScoreVector center;
    float radius;
    if (!entity->methods->bounds(entity, &center, &radius)) {
        tag->visibilityCount = 1;
        return;
    }
    const auto& entry = particleWorld->entries[index];
    Vector point = center;
    double size = radius;
    if (entry.applyWorldTransform) {
        const auto& pose = entry.transform;
        point = particleCenter(pose, center);
        center = point.store();
        const auto scale = (std::max)({axis(pose, 0).length(), axis(pose, 1).length(), axis(pose, 2).length()});
        size *= scale;
    }
    const Vector extent{size, size, size};
    const NativeScoreBoundingBox box{(point - extent).store(), (point + extent).store()};
    BindGamePortalVisibilityTag(tag, &center, float(size), &box);
}

void resetParticleTransform() {
    auto* driver = *particleSettingsDriverCell;
    dx9::Methods(*driver).SetMatrixTransform(driver, 0x100, particleWorldIdentity);
}

void setParticleTransform(const NativeScoreTransform& pose) {
    auto* driver = *particleSettingsDriverCell;
    dx9::AffineTransform world;
    static_assert(sizeof(world) == sizeof(pose));
    std::memcpy(&world, &pose, sizeof(world));
    dx9::Methods(*driver).SetAffineTransform(driver, 0x100, &world);
}

struct ParticlePass {
    GameProcessVehicleEffectParticleRenderer& renderer = GameProcessVehicleEffectParticleRenderer::Required();
    dx9::MatrixTransform projection;
    float scale[4];

    ParticlePass() {
        resetParticleTransform();
        auto* driver = *particleSettingsDriverCell;
        dx9::Methods(*driver).GetWorldViewProjection(driver, &projection, scale);
        renderer.Begin();
    }
    bool open = true;
    void finish() {
        open = false;
        renderer.End();
    }
    ~ParticlePass() {
        // If a draw failed, preserve that exception even if final submission also fails.
        if (open) {
            try { renderer.End(); } catch (...) {}
        }
    }

    bool visible(Vector center, double radius) const {
        const auto project = [&](int row) {
            const auto* m = projection.value + row;
            return m[0] * center.x + m[4] * center.y + m[8] * center.z + m[12];
        };
        const double z = project(2), dz = radius * scale[2];
        if (!(z + dz > 0)) return false;
        const double w = project(3), dw = radius * scale[3];
        if (!(w - dw >= z - dz)) return false;
        const double limit = double(float(w)) + float(dw);
        const double x = project(0), dx = radius * scale[0];
        if (!(x + dx > -limit) || double(float(x)) - float(dx) > limit) return false;
        const double y = project(1), dy = radius * scale[1];
        return y + dy > -float(limit) && !(y - dy > float(limit));
    }
};

void __fastcall particleWorldOpaque(NativeGameRenderModule*, void*) {
    if (!particleWorld->count) return;
    ParticlePass pass;
    bool resetPending = false;
    for (int i = 0; i < particleWorld->count; ++i) {
        if (!particleWorld->entries[i].entity) continue;
        if (!particleWorld->entries[i].tag) attachParticleTag(i);
        auto& current = particleWorld->entries[i];
        if (!current.tag->visibilityCount) {
            current.enabled = 0;
            continue;
        }
        if (!current.enabled) current.entity->methods->prepare(current.entity);
        auto* entity = particleWorld->entries[i].entity;
        NativeScoreVector center;
        float radius;
        const bool bounded = entity->methods->bounds(entity, &center, &radius) != 0;
        auto& entry = particleWorld->entries[i];
        if (bounded && entry.applyWorldTransform) resetPending = true;
        // Portal binding uses the scaled sphere. The per-frame test only moves its center.
        entry.enabled = !bounded || pass.visible(entry.applyWorldTransform
            ? particleCenter(entry.transform, center) : Vector(center), radius);
        if (!entry.enabled) continue;
        const bool flush = entry.applyWorldTransform || resetPending;
        if (entry.applyWorldTransform) {
            setParticleTransform(entry.transform);
        } else if (resetPending) {
            resetParticleTransform();
            resetPending = false;
        }
        entity = particleWorld->entries[i].entity;
        entity->methods->renderOpaque(entity);
        if (flush) pass.renderer.Flush();
    }
    pass.finish();
}

void __fastcall particleWorldTransparent(NativeGameRenderModule*, void*) {
    if ((*particleHdrCell && (*particleHdrCell)->fieldc5) || !particleWorld->count) return;
    ParticlePass pass;
    for (int i = 0; i < particleWorld->count; ++i) {
        const auto& entry = particleWorld->entries[i];
        if (!entry.entity || !entry.enabled) continue;
        const bool local = entry.applyWorldTransform != 0;
        if (local) setParticleTransform(entry.transform);
        auto* entity = particleWorld->entries[i].entity;
        entity->methods->renderTransparent(entity);
        if (local) pass.renderer.Flush();
    }
    pass.finish();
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
void __fastcall settingsDriverView(ParticleSettings*, void*, NativeScoreTransform* out) {
    auto* driver = *particleSettingsDriverCell;
    dx9::AffineTransform view;
    dx9::Methods(*driver).GetWorldView(driver, &view);
    std::memcpy(out, &view, sizeof(view));
}
void __fastcall settingsDriverInverse(ParticleSettings* settings, void*, NativeScoreTransform* out) {
    settingsDriverView(settings, nullptr, out);
    *out = InverseCameraTransform(*out);
}
std::uint32_t __fastcall settingsGetWord(ParticleSettings*,void*) {return raceCamera.get<std::uint32_t, 0x84>();} //00778488
void __fastcall settingsSetWord(ParticleSettings*,void*,std::uint32_t v) {raceCamera.get<std::uint32_t, 0x84>()=v;} //00778490
std::uint32_t __fastcall settingsGetFogPipeline(ParticleSettings*,void*) {return *particleSettingsFogPipeline;} //0077849c
void __fastcall settingsSetFogPipeline(ParticleSettings*,void*,std::uint32_t v) {*particleSettingsFogPipeline=v;} //007784a4
std::uint32_t __fastcall settingsGetFogColor(ParticleSettings*,void*) {return *particleSettingsFogColor;} //007784b0
void __fastcall settingsSetFogColor(ParticleSettings*,void*,std::uint32_t v) {*particleSettingsFogColor=v;} //007784b8
float __fastcall settingsQuality(ParticleSettings*,void*) {return raceParticleQuality;} //007784c4
void __fastcall settingsSetQuality(ParticleSettings*, void*, float value) {
    raceParticleQuality = value >= 0 ? (std::min)(value, 1.0f) : 0.0f;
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
        particleSettingsDriverCell=&s.video.Driver().current;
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
            if(world.entries[i].ownsEntity)entity->methods->release(entity);
        }
        auto* tag=world.entries[i].tag;
        if(tag) {
            UnregisterGamePortalVisibilityTag(tag);tag->visibilityCount=0;
            tag->methods->destroy(tag,1);world.entries[i].tag=nullptr;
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
