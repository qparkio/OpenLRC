#include "GameGarageTextureCapture.h"
#include "recovery/foundation_sort.h"
#include <cstring>

namespace lrc::game {
namespace {
const NativeGameRenderModuleLifecycleMethods& lifecycle(NativeGameRenderModule& module) {
    return *reinterpret_cast<const NativeGameRenderModuleLifecycleMethods*>(module.methods);
}
void passBoundary(NativeGameRenderModules& modules) {
    modules.drawMask=1;modules.field2c=0;modules.field30=0;
}
void drawPass(NativeGameRenderModules& modules,bool before) {
    auto& owner=GameGarageTextureCaptureServices::Required();
    const auto instrument=[&owner](std::uint32_t command) {
        if(owner.state.driverInstrumentation) dagor_native::dx9::Methods(*owner.driver).ExecuteDriverCommand(
            owner.driver,command,nullptr,nullptr,nullptr);
    };
    instrument(7);
    VisitGameRenderModules(modules, before);
    instrument(8);
}
}
void VisitGameRenderModules(NativeGameRenderModules& modules, bool before) {
    auto limit=modules.entries.count;
    for(std::int32_t i=0;i<limit;++i) {
        auto* module=modules.entries.entries[i];
        if(module&&(module->flags&2u)&&(modules.drawMask&module->mask)) {
            if(before) module->methods->beforeDraw(module);
            else module->methods->draw(module);
            limit=modules.entries.count;
        }
    }
}
void BeginGameRenderModuleTick(NativeGameRenderModules& modules) { //00696d9c
    auto limit=modules.entries.count;
    for(std::int32_t i=0;i<limit;++i) {
        auto* module=modules.entries.entries[i];
        if(module&&(module->flags&1u)) {
            lifecycle(*module).beginTick(module);
            limit=modules.entries.count;
        }
    }
}
void ActGameRenderModules(NativeGameRenderModules& modules) { //00696de0
    auto limit=modules.entries.count;
    for(std::int32_t i=0;i<limit;++i) {
        auto* module=modules.entries.entries[i];
        if(module&&(module->flags&1u)) {
            lifecycle(*module).act(module);
            limit=modules.entries.count;
        }
    }
}
void PrepareGameRenderModules(NativeGameRenderModules& modules,std::int32_t milliseconds) { //00696b84
    auto& entries=modules.entries;
    if(modules.removalPending) {
        if(auto compare=modules.registration.compare) {
            struct Comparison {decltype(compare) function;};
            Comparison comparison{compare};
            foundation::SortRecords(entries.entries,entries.count,4,
                [](void* p,const void* a,const void* b) {return static_cast<Comparison*>(p)->function(
                    static_cast<NativeGameRenderModule* const*>(a),static_cast<NativeGameRenderModule* const*>(b));},&comparison);
        }
        auto retained=entries.count;
        while(retained>0&&!entries.entries[retained-1]) --retained;
        //Native RemoveRecords' suffix path reduces count without reallocating.
        entries.count=retained;
    }
    auto limit=entries.count;
    for(std::int32_t i=0;i<limit;++i) {
        auto* module=entries.entries[i];
        if(module&&(module->flags&3u)) {
            lifecycle(*module).beforeFrame(module,milliseconds);
            limit=entries.count;
        }
    }
    passBoundary(modules);
    limit=entries.count;
    for(std::int32_t i=0;i<limit;++i) {
        auto* module=entries.entries[i];
        if(module&&(module->flags&2u)&&(modules.drawMask&module->mask)) {
            lifecycle(*module).beginFrame(module,milliseconds);
            limit=entries.count;
        }
    }
    passBoundary(modules);
}
void DrawGameRenderModules(NativeGameRenderModules& modules) { //00696e24
    if(auto* pipeline=modules.pipeline) {pipeline->methods->draw(pipeline,&modules);return;}
    BeforeDrawGameRenderModules(modules);
    DrawGameRenderModulePass(modules);
}
void BeforeDrawGameRenderModules(NativeGameRenderModules& modules) {drawPass(modules,true);}
void DrawGameRenderModulePass(NativeGameRenderModules& modules) {drawPass(modules,false);}
}
