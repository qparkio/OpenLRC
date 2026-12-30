#include "GameProcessCityScenePasses.h"
#include "GameSceneView.h"
#include "GameActorEngine.h"
#include "GameNativeVertexData.h"
#include "GameShaderMeshBridge.h"
#include "GameShaderMaterialBridge.h"
#include "include/native_dx9_buffer_dispatch.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessShaderMaterials.h"
#include "GameProcessCityLightmapBinding.h"
#include "GameProcessCitySceneResolverLease.h"
#include "game/GameCubemap.h"
#include "game/GameHdrWaterServices.h"
#include "include/native_shader_globals.h"
#include "include/native_dx9_driver_dispatch.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace sh=dagor_native::shaders;
namespace dx=dagor_native::dx9;
namespace {
GameProcessCitySceneRendering* activeRendering=nullptr;
const char citySceneSourceFile[]="../..\\prog/engine/Shaders\\scene.cpp";

GameProcessCitySceneRendering& Required(){
    if(!activeRendering)throw std::logic_error("Actual city visibility/warmup service is not active");
    return *activeRendering;
}
//Both are explicit original native prefixes. The canonical934e4c MUST own
//the actual0xd8 WaterRenderer, not an independently allocated0xc4 gate.
NativeGameWaterRenderer* WaterView(NativeGameOpaqueRenderGate* gate){
    static_assert(offsetof(NativeGameOpaqueRenderGate,suppressed)==0xc0);
    static_assert(offsetof(NativeGameWaterRenderer,suppressed)==0xc0);
    static_assert(offsetof(NativeGameWaterRenderer,surfaceHeight)==0xc8);
    return reinterpret_cast<NativeGameWaterRenderer*>(gate);
}
bool __fastcall cityShaderVector(std::int32_t name,const std::uint32_t* words){
    return sh::SetShaderGlobalVector(Required().Materials().Materials().globals,name,words);
}
bool __fastcall cityShaderReal(std::int32_t name,void*,float value){
    return sh::SetShaderGlobalReal(Required().Materials().Materials().globals,name,value);
}
void citySubmitted(){sh::CountRenderElementSubmitted(Required().Materials().Materials().renderCache);}

struct WarmupFrame {
    GameProcessCitySceneRendering& owner;
    GameProcessCitySceneLoader& loader;
    NativeCityShaderSceneMemberData& view;
    const NativeCityShaderSceneMemberData* source;
    const NativeCitySceneLoadCallbackMemberData* callback;
    ScopedNativeCityLightmaps lightmaps;
    bool sceneOpened=false;
    std::uint32_t previousMode;
    WarmupFrame(GameProcessCitySceneRendering& o,GameProcessCitySceneLoader& l,
        NativeCityShaderSceneMemberData& v)
        :owner(o),loader(l),view(v),source(&l.Members()),callback(&l.LoadCallbackMembers()),
          lightmaps(o.Materials(),l),previousMode(GameRenderCacheEnabled()){}
    void Validate()const{
        lightmaps.ValidateCandidate(loader);
        const auto& current=loader.Members();
        if(&current!=source||&loader.LoadCallbackMembers()!=callback||
            view.objects.entries!=current.objects.entries||view.objects.count!=current.objects.count||
            view.lightmaps.entries!=current.lightmaps.entries||view.lightmaps.count!=current.lightmaps.count)
            throw std::logic_error("Native city warmup's same-loader member view was replaced");
    }
    void Finish() noexcept {
        if(sceneOpened){
            try {auto* driver=owner.Materials().Materials().driver;
                if(driver)dx::Methods(*driver).EndScene(driver);
            }catch(...){}
            sceneOpened=false;
        }
        try{SetGameRenderCacheEnabled(static_cast<std::uint8_t>(previousMode));}catch(...){}
        //The existing actual lease restores only its own current resolver,
        //preserving an external replacement. Immediate warmup disables queueing.
        lightmaps.Restore();
    }
};
WarmupFrame* currentWarmup=nullptr;

//Host-only scope: the complete native resolver is borrowed from the ONE
//provider identity map. No duplicate scene/lightmap/allocator/global owner.
struct BorrowedWarmupFrame {
    GameProcessCitySceneRendering& owner;
    NativeCityShaderSceneMemberData& view;
    NativeCitySceneResolverLease& lease;
    bool sceneOpened=false;
    std::uint32_t previousMode;
    BorrowedWarmupFrame(GameProcessCitySceneRendering& o,NativeCityShaderSceneMemberData& v,
        NativeCitySceneResolverLease& l):owner(o),view(v),lease(l),previousMode(GameRenderCacheEnabled()){}
    void Validate()const{
        lease.Validate(view);
        if(owner.Materials().Materials().script.textureResolver!=&lease.Resolver())
            throw std::logic_error("Borrowed native warmup lost its SAME actual raw-lightmap resolver");
    }
    void Finish()noexcept{
        if(sceneOpened){
            try{auto* driver=owner.Materials().Materials().driver;if(driver)dx::Methods(*driver).EndScene(driver);}catch(...){}
            sceneOpened=false;
        }
        try{SetGameRenderCacheEnabled(static_cast<std::uint8_t>(previousMode));}catch(...){}
        //Its caller owns the resolver lease until all real queued borrows
        //have ended. This immediate native warmup does not restore it.
    }
};
BorrowedWarmupFrame* currentBorrowedWarmup=nullptr;

//Relocates the original STORE934fc4 using the EXISTING explicit one-slot
//resolver lease. Native ESI/EDX/EAX/flags survive the saved-register bridge.
void __fastcall cityPublishWarmupResolver(NativeCityShaderSceneMemberData* view){
    if(currentWarmup&&&currentWarmup->view==view){
        currentWarmup->Validate();
        if(Required().Materials().Materials().script.textureResolver!=&currentWarmup->lightmaps.NativeResolver())
            throw std::logic_error("Native warmup lost the canonical shader lightmap resolver");
        return;
    }
    if(currentBorrowedWarmup&&&currentBorrowedWarmup->view==view){currentBorrowedWarmup->Validate();return;}
    throw std::logic_error("Native warmup has no scoped SAME actual raw-lightmap view");
}
std::uint32_t __fastcall cityBeginScene(dx::InitializingDriver* driver){
    if((!currentWarmup&&!currentBorrowedWarmup)||driver!=Required().Materials().Materials().driver)
        throw std::logic_error("Native warmup BeginScene requires its SAME live driver");
    if(currentWarmup)currentWarmup->Validate();else currentBorrowedWarmup->Validate();
    const auto result=dx::Methods(*driver).BeginScene(driver);
    if(currentWarmup)currentWarmup->sceneOpened=result!=0;else currentBorrowedWarmup->sceneOpened=result!=0;
    return result;
}
std::uint32_t __fastcall cityEndScene(dx::InitializingDriver* driver){
    if((!currentWarmup&&!currentBorrowedWarmup)||driver!=Required().Materials().Materials().driver)
        throw std::logic_error("Native warmup EndScene requires its SAME live driver");
    if(currentWarmup)currentWarmup->Validate();else currentBorrowedWarmup->Validate();
    const auto result=dx::Methods(*driver).EndScene(driver);
    if(currentWarmup)currentWarmup->sceneOpened=false;else currentBorrowedWarmup->sceneOpened=false;
    return result;
}
}

namespace {
using vehicle_math::Vector;

bool beyondCityRange(const NativeCitySceneObjectData& object, const NativeCitySceneRenderState& view,
                     Vector center) {
    if (!(object.shadowRadius > 0)) return false;
    const double radius = object.radius;
    const double distance2 = (center - view.camera.position).squared();
    const double range = object.shadowRadius < view.visibleRange ? object.shadowRadius : view.visibleRange;
    const double farLimit = range * view.visibleScale + radius;
    if (distance2 > farLimit * farLimit) return true;
    const double depth = view.currentViewDistance;
    if (depth != 0 && depth * depth < distance2 - radius * radius) return true;

    const bool transparent = (object.renderFlags & 0x40) != 0;
    float big = transparent ? view.transparentBigRadius : view.opaqueBigRadius;
    float small = transparent ? view.transparentSmallRadius : view.opaqueSmallRadius;
    float bigRange = transparent ? view.transparentBigVisibility : view.opaqueBigVisibility;
    float smallRange = transparent ? view.transparentSmallVisibility : view.opaqueSmallVisibility;
    std::uint8_t linear = 1;
    if (view.renderGate && view.renderGate->suppressed) {
        auto* water = WaterView(view.renderGate);
        // Objects straddling the water plane bypass the small-object cutoff.
        if (water->surfaceHeight >= object.bounds[1] && water->surfaceHeight <= object.bounds[4])
            return false;
        ReadGameWaterSpheres(water, nullptr, &big, &bigRange, &small, &smallRange, &linear);
    }
    if (radius >= big) return false;
    double visibility = smallRange;
    if (radius >= small) {
        const double blend = linear ? (radius - small) / (double(big) - small) : 1;
        visibility = linear ? smallRange + blend * (double(bigRange) - smallRange) : bigRange;
    }
    if (!(visibility > 0.01f)) return true;
    const double limit = (visibility + radius) * view.visibilityCoefficient;
    return distance2 > limit * limit;
}

bool insideCityBox(const NativeCitySceneObjectData& object, const foundation::PerspectiveFrustum& frustum) {
    const auto& b = object.bounds;
    const foundation::Box3 box{{b[0], b[1], b[2]}, {b[3], b[4], b[5]}};
    foundation::BoxAxes axes;
    static_assert(sizeof(axes) == 9 * sizeof(float));
    std::memcpy(&axes, Required().Foundation().MathTables().IdentityAffine().data(), sizeof axes);
    return foundation::FrustumIntersectsBox(box, axes, frustum);
}

float surfaceHeight(const NativeGameShaderMesh& mesh) {
    if (!mesh.first.count) return 0;
    auto* buffer = mesh.first.entries[0].vertexData->vertices;
    const auto& methods = *static_cast<const dx::VertexBufferMethods*>(buffer->vtableIdentity);
    void* data = nullptr;
    if (!methods.Lock(buffer, 0, sizeof(NativeScoreVector), &data, 2))
        throw std::runtime_error("Cannot read city water surface vertex");
    NativeScoreVector point;
    std::memcpy(&point, data, sizeof point);
    methods.Unlock(buffer);
    return point.y;
}
} // namespace

std::uint8_t __fastcall CheckNativeCitySceneObjectVisibility(NativeCitySceneObjectData* object, void*,
        const dx::MatrixTransform* projection, const float* extents,
        const foundation::PerspectiveFrustum* frustum) {
    auto& flags = object->renderFlags;
    if (!(flags & 1)) return 0;
    const auto& c = object->center;
    const Vector center{c[0], c[1], c[2]};
    const auto* tag = static_cast<const NativeGamePortalVisibilityTag*>(object->collisionShadowMesh);
    if (beyondCityRange(*object, Required().Cells(), center) ||
        !scene_view::sphereVisible(center, object->radius, projection->value, extents) ||
        (tag && !tag->visibilityCount) || (frustum && !insideCityBox(*object, *frustum))) {
        flags &= ~2u;
        return 0;
    }

    flags |= 2;
    auto* renderer = object->renderer;
    const NativeActorSceneBounds sphere{center.store(), object->radius};
    const auto bounds = reinterpret_cast<std::uint32_t>(object->bounds.data());
    if (renderer && (renderer->methods->dispatch00(renderer, &sphere, bounds) & 0xff))
        flags |= 0x10;
    else
        flags &= ~0x10u;
    return (flags & 4) != 0;
}

void ResetNativeCitySceneLightConstants() {
    const auto& names = Required().LightNames();
    constexpr std::uint32_t sky[] = {0, 0xc1200000u, 0, 0x3f800000u}; // (0, -10, 0, 1)
    constexpr std::uint32_t dark[4]{};
    cityShaderVector(names.sky, sky);
    cityShaderVector(names.luminosity, dark);
}

// Warmup, reflection, opaque and fading passes share the same first mesh draw.
void __fastcall SubmitNativeCityReflectionObject(NativeCitySceneObjectData* object, void*,
        const dx::MatrixTransform* projection, const float* extents,
        const foundation::PerspectiveFrustum* frustum) {
    if (!CheckNativeCitySceneObjectVisibility(object, nullptr, projection, extents, frustum)) return;
    auto*& gate = Required().Cells().renderGate;
    if ((object->renderFlags & 0x20) && gate) {
        if (gate->suppressed) return;
        auto& mesh = *object->mesh;
        BeginGameWater(WaterView(gate), nullptr, reinterpret_cast<std::uint32_t>(object), surfaceHeight(mesh));
        for (int i = 0; i < mesh.first.count; ++i)
            BindGameWaterMaterial(WaterView(gate), nullptr, mesh.first.entries[i].material);
    }
    if (object->renderFlags & 0x10) object->renderer->methods->flag04(object->renderer, 0);
    ResetNativeCitySceneLightConstants();
    citySubmitted();
    SubmitFirstGameShaderMesh(object->mesh);
    if ((object->renderFlags & 0x20) && gate) PrepareGameWater(WaterView(gate));
    if (object->renderFlags & 0x10) object->renderer->methods->flag08(object->renderer, 0);
}

void __fastcall WarmupNativeCitySceneMeshes(NativeCityShaderSceneMemberData* scene) {
    const auto& view = Required().Cells();
    if (!view.gameActive) return;
    view.currentViewDistance = view.warmupViewDistance;
    cityPublishWarmupResolver(scene);
    const auto previous = GameRenderCacheEnabled();
    SetGameRenderCacheEnabled(0);
    auto*& driver = Required().Materials().Materials().driver;
    auto& methods = dx::Methods(*driver);
    dx::MatrixTransform identity;
    static_assert(sizeof identity == sizeof(foundation::Matrix4x4));
    std::memcpy(&identity, &Required().Foundation().MathTables().Identity4(), sizeof identity);
    methods.SetMatrixTransform(driver, 256, &identity);
    methods.GetWorldViewProjection(driver, &view.worldViewProjection, view.projectionAxisExtents);
    const auto camera = scene_view::currentFrustum(*driver);
    for (int i = 0; i < scene->objects.count; ++i) {
        SetGameRenderCacheEnabled(0);
        cityBeginScene(driver);
        SubmitNativeCityReflectionObject(&scene->objects.entries[i], nullptr, &view.worldViewProjection,
                                         view.projectionAxisExtents, camera ? &*camera : nullptr);
        cityEndScene(driver);
        SetGameRenderCacheEnabled(previous);
        if (scene->progress) scene->progress->methods->step(scene->progress, citySceneSourceFile, 0x142);
    }
    SetGameRenderCacheEnabled(previous);
    cityShaderReal(view.transparencyName, nullptr, 1);
}

struct GameProcessCitySceneRendering::State {
    GameProcessCitySceneRendering& host;
    GameProcessFoundation& foundation;
    GameProcessShaderLibrary& library;
    GameProcessShaderMaterials& materials;
    GameProcessCityDecals& decals;
    GameRenderCacheServices& cache;
    GamePortalVisibilityServices& portals;
    NativeCitySceneRenderState cells;
    State(GameProcessCitySceneRendering& h,GameProcessFoundation& f,GameProcessShaderLibrary& l,
        GameProcessShaderMaterials& m,GameProcessCityDecals& d,GameRenderCacheServices& c,
        GamePortalVisibilityServices& p,NativeCitySceneRenderState values)
        :host(h),foundation(f),library(l),materials(m),decals(d),cache(c),portals(p),cells(values){}
    void Validate() const {
        if(activeRendering!=&host||&GameFoundationBridge::Required()!=&foundation.Bridge()||
            &GameShaderMaterialServices::Required()!=&materials.Materials()||
            &GameRenderCacheServices::Required()!=&cache||&GamePortalVisibilityServices::Required()!=&portals||
            &cache.foundation!=&foundation.Bridge()||&portals.process!=&foundation||
            &cache.state.scalar!=&materials.Materials().renderCache||
            &cache.script!=&materials.Materials().script||
            &cache.declarations.driver!=&materials.Materials().driver||
            &portals.state.driver!=&materials.Materials().driver||&portals.state.camera!=&cells.camera)
            throw std::logic_error("Actual city visibility/warmup requires SAME canonical native owners");
        if(cells.renderGate){
            if(&GameHdrWaterServices::Required().process!=&foundation)
                throw std::logic_error("Non-null934e4c requires its true canonical0xd8 WaterRenderer owner");
        }
    }
    void RequireDriver() const {
        Validate();auto* driver=materials.Materials().driver;
        if(!library.Loaded()||!driver||!dx::Methods(*driver).GetDriverDevice||
            !dx::Methods(*driver).GetDriverDevice(driver))
            throw std::logic_error("Nonzero gameActive warmup requires actual canonical shader cache and DX9");
        const auto& methods=dx::Methods(*driver);
        if(!methods.SetMatrixTransform||!methods.GetWorldViewProjection||!methods.GetMatrixTransform||
            !methods.GetPerspective||!methods.BeginScene||!methods.EndScene||!cells.projectionAxisExtents)
            throw std::logic_error("Native city warmup requires real driver transform/scene slots and four extents");
    }
};
GameProcessCitySceneRendering::GameProcessCitySceneRendering(GameProcessFoundation& f,
    GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,GameProcessCityDecals& d,
    GameRenderCacheServices& c,GamePortalVisibilityServices& p,NativeCitySceneRenderState cells)
    :state_(std::make_unique<State>(*this,f,l,m,d,c,p,cells)){}
GameProcessCitySceneRendering::~GameProcessCitySceneRendering(){Deactivate();}
void GameProcessCitySceneRendering::Activate(){
    if(activeRendering&&activeRendering!=this)throw std::logic_error("A different canonical city rendering owner is active");
    auto* before=activeRendering;activeRendering=this;
    try{state_->Validate();}catch(...){activeRendering=before;throw;}
}
void GameProcessCitySceneRendering::Deactivate() noexcept {
    if(activeRendering==this){
        //Owners must not be shut down during a native Begin/End call. A
        //borrowed warmup scope ends before normal process/module teardown.
        if(currentWarmup||currentBorrowedWarmup)return;
        activeRendering=nullptr;
    }
}
void GameProcessCitySceneRendering::ValidateBorrowedOwners()const{state_->Validate();}
std::uint8_t GameProcessCitySceneRendering::CheckVisibility(NativeCitySceneObjectData& object,
    const dx::MatrixTransform& matrix,const float* extents,const foundation::PerspectiveFrustum* frustum){
    state_->Validate();if(!extents)throw std::invalid_argument("Actual city visibility requires four projection extents");
    return CheckNativeCitySceneObjectVisibility(&object,nullptr,&matrix,extents,frustum);
}
void GameProcessCitySceneRendering::ResetLightConstants(){state_->Validate();ResetNativeCitySceneLightConstants();}
void GameProcessCitySceneRendering::Warmup(GameProcessCitySceneLoader& loader,
    NativeCityShaderSceneMemberData& view){
    auto& s=*state_;s.Validate();
    if(currentWarmup||currentBorrowedWarmup)throw std::logic_error("Native city warmup is not reentrant on the sole render thread");
    if(!loader.MeshesBuilt()||!loader.LightmapsLoaded()||
        !view.unavailableMethods||
        static_cast<const NativeCityShaderSceneMethods*>(view.unavailableMethods)->lightmap!=
            reinterpret_cast<decltype(NativeCityShaderSceneMethods::lightmap)>(&GetNativeCitySceneLightmap))
        throw std::logic_error("Native city warmup requires real prepared mesh/raw-lightmap/ONE-getter members");
    if(!s.cells.gameActive){
        //Run the original early return, without installing a resolver, changing
        //cache mode, pretending to draw or assigning the gate to zero.
        WarmupNativeCitySceneMeshes(&view);return;
    }
    s.RequireDriver();
    WarmupFrame frame(*this,loader,view);frame.Validate();currentWarmup=&frame;
    try{WarmupNativeCitySceneMeshes(&view);frame.Validate();}
    catch(...){frame.Finish();currentWarmup=nullptr;throw;}
    frame.Finish();currentWarmup=nullptr;
}
void GameProcessCitySceneRendering::Warmup(NativeCityShaderSceneMemberData& view,
    NativeCitySceneResolverLease& lease){
    auto& s=*state_;s.Validate();
    if(currentWarmup||currentBorrowedWarmup)throw std::logic_error("Native city warmup is not reentrant on the sole render thread");
    if(!view.unavailableMethods||
        static_cast<const NativeCityShaderSceneMethods*>(view.unavailableMethods)->lightmap!=
            reinterpret_cast<decltype(NativeCityShaderSceneMethods::lightmap)>(&GetNativeCitySceneLightmap))
        throw std::logic_error("Borrowed native warmup requires the actual complete ONE-getter interface");
    lease.Validate(view);
    if(s.materials.Materials().script.textureResolver!=&lease.Resolver())
        throw std::logic_error("Borrowed native warmup resolver is not currently canonical");
    if(view.objects.count<0||view.lightmaps.count<0||
        (view.objects.count&&!view.objects.entries)||(view.lightmaps.count&&!view.lightmaps.entries))
        throw std::logic_error("Borrowed native warmup has invalid genuine member ranges");
    for(std::int32_t i=0;i<view.objects.count;++i){
        const auto& object=view.objects.entries[i];
        if(!object.mesh||!object.mesh->first.allocator||!object.mesh->second.allocator||
            ((object.renderFlags&0x10u)&&!object.renderer))
            throw std::logic_error("Borrowed native warmup requires truly built mesh and attached renderer owners");
    }
    if(!s.cells.gameActive){WarmupNativeCitySceneMeshes(&view);return;}
    s.RequireDriver();BorrowedWarmupFrame frame(*this,view,lease);frame.Validate();currentBorrowedWarmup=&frame;
    try{WarmupNativeCitySceneMeshes(&view);frame.Validate();}
    catch(...){frame.Finish();currentBorrowedWarmup=nullptr;throw;}
    frame.Finish();currentBorrowedWarmup=nullptr;
}
const NativeCityDecalShaderNames& GameProcessCitySceneRendering::LightNames() const noexcept {
    return state_->decals.Names();
}
const NativeCitySceneRenderState& GameProcessCitySceneRendering::Cells()const noexcept{return state_->cells;}
GameProcessFoundation& GameProcessCitySceneRendering::Foundation()const noexcept{return state_->foundation;}
GameProcessShaderMaterials& GameProcessCitySceneRendering::Materials()const noexcept{return state_->materials;}
GameRenderCacheServices& GameProcessCitySceneRendering::RenderCache()const noexcept{return state_->cache;}
GamePortalVisibilityServices& GameProcessCitySceneRendering::Portals()const noexcept{return state_->portals;}
}
