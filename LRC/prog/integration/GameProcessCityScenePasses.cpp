#include "GameProcessCityScenePasses.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderMaterials.h"
#include "game/GameCubemap.h"
#include "game/GameHdrWaterServices.h"
#include "recovery/foundation_sort.h"
#include "include/native_shader_globals.h"
#include "include/native_dx9_driver_dispatch.h"
#include "GameSceneView.h"
#include "GameShaderMeshBridge.h"
#include "GameShaderMaterialBridge.h"
#include "GameShaderStorage.h"
#include "GameActorEngine.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace sh=dagor_native::shaders;
namespace dx=dagor_native::dx9;
namespace {
GameProcessCityScenePasses* activePasses=nullptr;
GameProcessCityScenePasses& Required(){
    if(!activePasses)throw std::logic_error("Actual city scene Render/Additional/Clip owner is not active");
    return *activePasses;
}
struct PassFrame {
    NativeCityShaderSceneMemberData& scene;
    NativeCitySceneResolverLease& lease;
    void Validate()const{
        lease.Validate(scene);
        auto& resolver=lease.Resolver();
        if(Required().Rendering().Materials().Materials().script.textureResolver!=&resolver)
            throw std::logic_error("Native city pass lost its canonical scoped raw-lightmap resolver");
    }
};
PassFrame* currentPass=nullptr;
void __fastcall passPublishResolver(NativeCityShaderSceneMemberData* scene){
    if(!currentPass||scene!=&currentPass->scene)
        throw std::logic_error("Native city Render/Additional has no actual scene resolver lease");
    currentPass->Validate();
}
std::uint32_t __fastcall passShaderReal(std::int32_t name,void*,float value){
    return sh::SetShaderGlobalReal(Required().Rendering().Materials().Materials().globals,name,value);
}
std::uint32_t __fastcall passShaderVector(std::int32_t name,const std::uint32_t* words){
    return sh::SetShaderGlobalVector(Required().Rendering().Materials().Materials().globals,name,words);
}
void passAdvanceOrder(){sh::AdvanceRenderElementOrder(Required().Rendering().Materials().Materials().renderCache);}
std::uint32_t passClock(){return foundation::ReadEngineMilliseconds(Required().Rendering().Foundation().Clock());}
using SceneCompare=std::int32_t (__fastcall*)(const void*,const void*);
int compareScene(void* context,const void* left,const void* right){
    return reinterpret_cast<SceneCompare>(context)(left,right);
}
void __fastcall passSort(void* records,std::int32_t count,std::uint32_t stride,SceneCompare compare){
    foundation::SortRecords(records,count,stride,compareScene,reinterpret_cast<void*>(compare));
}
}

namespace {
using vehicle_math::Vector;

Vector clipAxis(const NativeScoreTransform& camera, int i, double radius) {
    auto axis = vehicle_math::axis(camera, i).unit();
    // The camera path retains Y through normalization, and stores X and Z.
    return {float(float(axis.x) * radius), axis.y * radius, float(float(axis.z) * radius)};
}

void makeClipPlanes(const NativeGameCamera& camera, const streaming::SceneClip& clip, float* planes) {
    const Vector eye = camera.position;
    const Vector center{clip.center.x, clip.center.y, clip.center.z};
    const Vector right = clipAxis(camera.inverse, 0, clip.minimum);
    const Vector up = clipAxis(camera.inverse, 1, clip.minimum);
    const auto delta = center - eye;
    const float distance = float(delta.length());
    const Vector target = distance ? center - delta / distance * clip.minimum : center;

    // Project the four edges of the camera-facing square through the eye.
    // Reuse the rounded corner coordinates for adjacent planes and the cap.
    const Vector left = target - right;
    const Vector farRight = Vector{target.x, float(target.y), float(target.z)} + right;
    const Vector a = (left - up).store();
    const Vector b = (farRight - up).store();
    const Vector c = (farRight + up).store();
    const Vector d = (Vector{left.x, float(left.y), float(left.z)} + up).store();
    auto put = [&](int i, Vector origin, Vector p, Vector q) {
        const auto n = (p - origin).cross(q - origin);
        planes[4*i] = float(n.x);
        planes[4*i+1] = float(n.y);
        planes[4*i+2] = float(n.z);
        planes[4*i+3] = float(-n.dot(origin));
    };
    put(0, eye, a, {b.x, b.y, farRight.z - up.z});
    put(1, eye, b, c);
    put(2, eye, c, d);
    put(3, eye, d, a);
    put(4, a, d, b);
}

bool occludesTarget(const float* planes, const std::array<float, 6>& bounds) {
    bool allPositive = true, allNegative = true;
    for (int i = 0; i < 5; ++i) {
        const auto* p = planes + 4*i;
        double distance = p[3];
        for (int j = 0; j < 3; ++j)
            distance += double(p[j]) * bounds[p[j] < 0 ? j : j+3];
        if (distance >= 0.01f) allNegative = false;
        if (distance <= -0.01f) allPositive = false;
    }
    return allPositive || allNegative;
}
} // namespace

void __fastcall ClipNativeCityScene(NativeCityShaderSceneMemberData* scene, void*,
                                   const streaming::SceneClip* clip) {
    const auto& indices = scene->objectIndicesFlags05;
    if (!indices.count || clip->minimum < 0) return;
    const auto& state = Required().Cells();
    if (state.clipClock < 0) state.clipClock = passClock();
    const auto elapsed = std::int32_t(passClock() - state.clipClock);
    const float step = float(double(elapsed) * 0.001f * 1.42857146f); // 0.7 seconds for a full fade
    state.clipClock = passClock();
    if (step <= 0) return;

    makeClipPlanes(Required().Rendering().Cells().camera, *clip, state.clipPlanes);
    for (int i = 0; i < indices.count; ++i) {
        const auto index = indices.entries[i];
        const auto& object = scene->objects.entries[index];
        auto& opacity = scene->objectOpacity.entries[index];
        if (occludesTarget(state.clipPlanes, object.bounds)) {
            const float floor = (object.flags & 4) ? 0.f : 0.33f;
            opacity = float(std::max(double(floor), double(opacity) - step));
        } else {
            opacity = float(std::min(1.0, double(opacity) + step));
        }
    }
}

std::int32_t __fastcall CompareNativeCitySceneObjects(const void* left, const void* right) {
    const auto* objects = Required().Cells().sortObjects->entries;
    const auto& a = objects[*static_cast<const std::int32_t*>(left)];
    const auto& b = objects[*static_cast<const std::int32_t*>(right)];
    if (a.lod != b.lod) return int(b.lod) - int(a.lod);
    const Vector eye = Required().Rendering().Cells().camera.position;
    const auto distance = [&](const NativeCitySceneObjectData& object) {
        const auto& c = object.center;
        return (eye - Vector{c[0], c[1], c[2]}).squared();
    };
    const auto da = distance(a), db = distance(b);
    return (da < db) - (da > db);
}

namespace {
// A drawable decal extends the destructor-owned prefix with one spare
// vector and nine RGB spherical harmonics at byte 0x34.
struct CityDecalGeometry {
    NativeScoreVector center;
    float radius;
    std::uint32_t reserved[2];
    std::int32_t vertexCount;
    void* vertices;
    NativeScoreAllocator* allocator;
    dx::VertexBufferRecord* buffer;
    NativeScoreVector offset;
    std::uint32_t harmonics[9][3];
};
static_assert(offsetof(CityDecalGeometry, buffer) == offsetof(NativeCityDecalObject, buffer));
static_assert(offsetof(CityDecalGeometry, harmonics) == 0x34);

dx::MatrixTransform cityIdentity() {
    dx::MatrixTransform matrix;
    static_assert(sizeof matrix == sizeof(foundation::Matrix4x4));
    std::memcpy(&matrix, &Required().Rendering().Foundation().MathTables().Identity4(), sizeof matrix);
    return matrix;
}

std::optional<foundation::PerspectiveFrustum> prepareCityPass(NativeCityShaderSceneMemberData& scene) {
    passPublishResolver(&scene);
    auto& batch = Required().Batch();
    const auto& view = Required().Rendering().Cells();
    auto*& driver = batch.state.driver;
    if (GameRenderCacheEnabled()) {
        // Identity is also a cache key. Its address must belong to this runtime.
        SetGameShaderWorldTransform(&batch.matrices.identity);
        const auto* cached = sh::GetCachedShaderWorldViewProjection(batch.matrices);
        std::memcpy(view.worldViewProjection.value, cached->value, sizeof cached->value);
        sh::GetCachedShaderProjectionAxisExtents(batch.matrices);
        view.projectionAxisExtents = batch.matrices.projectionAxisExtents;
    } else {
        const auto identity = cityIdentity();
        dx::Methods(*driver).SetMatrixTransform(driver, 256, &identity);
        dx::Methods(*driver).GetWorldViewProjection(driver, &view.worldViewProjection, view.projectionAxisExtents);
    }
    return scene_view::currentFrustum(*driver);
}

bool canClip(const NativeCitySceneRenderState& view) {
    return !view.renderGate || !view.renderGate->suppressed;
}

void setCityClipDistance(const NativeCityShaderSceneMemberData& scene) {
    const auto& view = Required().Rendering().Cells();
    const auto start = Required().Cells().opaqueViewDistance;
    view.currentViewDistance = 0;
    if (scene.byte34 || (start == 0 && view.warmupViewDistance == 0)) return;
    const auto blend = (double(view.visibilityCoefficient) - 0.1f) / 1.9f;
    view.currentViewDistance = float(start + (double(view.warmupViewDistance) - start) * blend);
    if (!canClip(view)) return;

    auto& batch = Required().Batch().state;
    auto*& driver = batch.driver;
    dx::MatrixTransform projection;
    dx::Methods(*driver).GetMatrixTransform(driver, 3, &projection);
    foundation::Matrix4x4 matrix;
    std::memcpy(&matrix, &projection, sizeof matrix);
    const auto inverse = foundation::Inverse4x4(matrix);
    const auto component = [&](int i) {
        // Transform the full (0, 0, -1, distance) plane, including signed zeros.
        const auto* row = inverse.m[i];
        return float(0.0 + 0.0 * row[0] + 0.0 * row[1] - row[2] + double(view.currentViewDistance) * row[3]);
    };
    const dx::ClipPlane9 plane{component(0), component(1), component(2), component(3)};
    dx::Methods(*driver).SetClipPlane(driver, 0, &plane);
    dx::Methods(*driver).SetClipPlaneMask(driver, 1);
    batch.clipMask = 0;
}

void submitSecondMesh(NativeCitySceneObjectData& object) {
    if ((object.renderFlags & 0x0b) != 0x0b) return;
    if (object.renderFlags & 0x10) object.renderer->methods->flag04(object.renderer, 1);
    ResetNativeCitySceneLightConstants();
    SubmitSecondGameShaderMesh(object.mesh);
    if (object.renderFlags & 0x10) object.renderer->methods->flag08(object.renderer, 1);
}
} // namespace

void __fastcall SubmitNativeCitySceneDecals(NativeCityShaderSceneMemberData* scene, void*,
                                           const dx::MatrixTransform* projection, const float* extents) {
    SetGameShaderMaterialTexture(scene->decalMaterial, nullptr, scene->unavailableDecalA4[1],
                                 scene->unavailableDecalA4[0]);
    const auto& names = Required().Rendering().LightNames().harmonics;
    for (int i = 0; i < scene->decalObjects.count; ++i) {
        const auto& decal = *static_cast<const CityDecalGeometry*>(scene->decalObjects.entries[i]);
        if (!scene_view::sphereVisible(decal.center, decal.radius, projection->value, extents)) continue;
        for (int k = 0; k < 9; ++k) {
            const auto* rgb = decal.harmonics[k];
            const std::uint32_t value[] = {rgb[0], rgb[1], rgb[2], 0x3f800000u};
            passShaderVector(names[k], value);
        }
        NativeGameDrawCall draw{scene->decalElement, nullptr, decal.buffer,
            scene->decalIndices8C[0], scene->decalIndices8C[1], 0, decal.vertexCount, -1, decal.vertexCount / 3};
        scene->decalWords84[0] = 0;
        scene->decalWords84[1] = reinterpret_cast<std::uint32_t>(decal.buffer);
        scene->decalWords94[0] = 0;
        scene->decalWords94[1] = draw.vertexCount;
        scene->decalWords94[2] = draw.firstFace;
        scene->decalWords94[3] = draw.faceCount;
        RenderGameDrawCall(&draw, nullptr, 0);
        scene->decalWords84[1] = 0;
    }
}

void __fastcall RenderNativeCityScene(NativeCityShaderSceneMemberData* scene) {
    setCityClipDistance(*scene);
    const auto frustum = prepareCityPass(*scene);
    const auto& view = Required().Rendering().Cells();
    passShaderReal(view.transparencyName, nullptr, 1);
    for (int i = 0; i < scene->objects.count; ++i) {
        if (scene->objectOpacity.entries[i] != 1) continue;
        SubmitNativeCityReflectionObject(&scene->objects.entries[i], nullptr, &view.worldViewProjection,
                                         view.projectionAxisExtents, frustum ? &*frustum : nullptr);
    }
    passShaderReal(view.transparencyName, nullptr, 1);
    if (Required().Cells().rendererFlags & 1)
        SubmitNativeCitySceneDecals(scene, nullptr, &view.worldViewProjection, view.projectionAxisExtents);
    FlushGameRenderCache();
    if (!scene->byte34 && canClip(view)) {
        auto& batch = Required().Batch().state;
        dx::Methods(*batch.driver).SetClipPlaneMask(batch.driver, 0);
        batch.clipMask = 0;
    }
}

void __fastcall RenderAdditionalNativeCityScene(NativeCityShaderSceneMemberData* scene) {
    const auto frustum = prepareCityPass(*scene);
    const auto& view = Required().Rendering().Cells();
    const auto& state = Required().Cells();
    if (!(state.extraMatrixValid & 1)) {
        state.extraMatrixValid |= 1;
        state.extraMatrix = cityIdentity();
    }
    float opacity = 1;
    passShaderReal(view.transparencyName, nullptr, opacity);
    const bool ordered = state.orderedSecondPolicy != 0;
    auto& order = scene->dataAC;
    if (ordered) {
        ResizeGameShaderTable(order, scene->objects.count);
        for (int i = 0; i < order.count; ++i) order.entries[i] = i;
        state.sortObjects = &scene->objects;
        passSort(order.entries, order.count, sizeof(std::int32_t), CompareNativeCitySceneObjects);
        state.sortObjects = nullptr;
    }
    for (int i = 0; i < scene->objects.count; ++i) {
        if (ordered) passAdvanceOrder();
        const int index = ordered ? order.entries[i] : i;
        const float next = scene->objectOpacity.entries[index];
        if (opacity != next) {
            opacity = next;
            passShaderReal(view.transparencyName, nullptr, opacity);
        }
        if (opacity < 1)
            SubmitNativeCityReflectionObject(&scene->objects.entries[index], nullptr, &view.worldViewProjection,
                                             view.projectionAxisExtents, frustum ? &*frustum : nullptr);
        submitSecondMesh(scene->objects.entries[index]);
    }
    passShaderReal(view.transparencyName, nullptr, 1);
}

namespace {
class LoaderLease final:public NativeCitySceneResolverLease {
    GameProcessCitySceneLoader& source;
    ScopedNativeCityLightmaps& scope;
public:
    LoaderLease(GameProcessCitySceneLoader& l,ScopedNativeCityLightmaps& s):source(l),scope(s){}
    void Validate(const NativeCityShaderSceneMemberData& view)const override{
        scope.ValidateCandidate(source);
        const auto& data=source.Members();
        if(view.objects.entries!=data.objects.entries||view.objects.count!=data.objects.count||
           view.lightmaps.entries!=data.lightmaps.entries||view.lightmaps.count!=data.lightmaps.count)
            throw std::logic_error("Actual city pass requires its SAME retained Loader mesh/raw-lightmap headers");
    }
    sh::ShaderTextureResolver& Resolver()const override{return scope.NativeResolver();}
};
template<class T> void ValidateTab(const ScoreNativeTable<T>& tab){
    if(!tab.allocator||tab.count<0||tab.capacity<tab.count||(tab.count&&!tab.entries))
        throw std::logic_error("Native scene pass requires genuine captured Tab headers");
}
}
struct GameProcessCityScenePasses::State {
    GameProcessCityScenePasses& host;
    GameProcessCitySceneRendering& rendering;
    GameRenderBatchServices& batch;
    GameProcessCityDecals& decals;
    NativeCityScenePassState cells;
    State(GameProcessCityScenePasses& h,GameProcessCitySceneRendering& r,
        GameRenderBatchServices& b,GameProcessCityDecals& d,NativeCityScenePassState c)
        :host(h),rendering(r),batch(b),decals(d),cells(c){}
    void Validate()const{
        rendering.ValidateBorrowedOwners();
        auto& material=rendering.Materials().Materials();
        if(activePasses!=&host||&GameRenderBatchServices::Required()!=&batch||
           &batch.script!=&material.script||&batch.matrices!=&material.matrices||
           &batch.cache!=&material.renderCache||&batch.state.driver!=&material.driver||
           &rendering.RenderCache().matrices!=&batch.matrices)
            throw std::logic_error("Native city passes require the SAME sole Batch/matrix/material/cache owners");
    }
    void ValidateScene(const NativeCityShaderSceneMemberData& scene)const{
        Validate();
        if(!scene.unavailableMethods||
            static_cast<const NativeCityShaderSceneMethods*>(scene.unavailableMethods)->lightmap!=
                reinterpret_cast<decltype(NativeCityShaderSceneMethods::lightmap)>(&GetNativeCitySceneLightmap))
            throw std::logic_error("City passes require the genuine COMPLETE ONE lightmap getter interface");
        ValidateTab(scene.objects);ValidateTab(scene.objectIndicesFlags05);ValidateTab(scene.objectOpacity);
        ValidateTab(scene.dataAC);ValidateTab(scene.lightmaps);ValidateTab(scene.decalObjects);
        if(scene.objectOpacity.count!=scene.objects.count)
            throw std::logic_error("Native city object opacity must match the actual object count");
        for(std::int32_t i=0;i<scene.objectIndicesFlags05.count;++i)
            if(scene.objectIndicesFlags05.entries[i]<0||scene.objectIndicesFlags05.entries[i]>=scene.objects.count)
                throw std::out_of_range("Native scene clip index lies outside actual objects");
    }
    void RequireDriver(const NativeCityShaderSceneMemberData& scene)const{
        ValidateScene(scene);auto* driver=batch.state.driver;
        if(!driver||!dx::Methods(*driver).GetDriverDevice||!dx::Methods(*driver).GetDriverDevice(driver))
            throw std::logic_error("Native city scene passes require the genuine canonical DX9 device");
        const auto& m=dx::Methods(*driver);
        if(!m.SetMatrixTransform||!m.GetMatrixTransform||!m.GetWorldViewProjection||
           !m.GetPerspective||!m.SetClipPlane||!m.SetClipPlaneMask||!rendering.Cells().projectionAxisExtents)
            throw std::logic_error("Native city scene passes require true driver transform/clip slots");
        if((cells.rendererFlags&1u)&&(!decals.Initialized()||
           scene.decalMaterial!=decals.Data().material||scene.decalElement!=decals.Data().element||
           scene.decalIndices8C[0]!=decals.Data().declaration))
            throw std::logic_error("Native bit1 scene render requires the actual shared mandatory Decals owner");
        for(std::int32_t i=0;i<scene.objects.count;++i){
            const auto& object=scene.objects.entries[i];
            if(!object.mesh||!object.mesh->first.allocator||!object.mesh->second.allocator)
                throw std::logic_error("Native city pass has no genuinely prepared native mesh");
            if((object.renderFlags&0x10u)&&!object.renderer)
                throw std::logic_error("Native renderer-marked scene object requires its true attached owner");
        }
    }
    void Run(NativeCityShaderSceneMemberData& scene,NativeCitySceneResolverLease& lease,bool additional){
        RequireDriver(scene);
        if(currentPass)throw std::logic_error("Native city scene passes are not reentrant on the sole shader thread");
        PassFrame frame{scene,lease};frame.Validate();
        auto* previousSort=cells.sortObjects;currentPass=&frame;
        try{
            if(additional)RenderAdditionalNativeCityScene(&scene);else RenderNativeCityScene(&scene);
            frame.Validate();
        }catch(...){cells.sortObjects=previousSort;currentPass=nullptr;throw;}
        cells.sortObjects=previousSort;currentPass=nullptr;
        //Do not restore the caller's resolver or free a scene: queued native
        //cache rows borrow both until the real enclosing Batch Flush/End.
    }
};
GameProcessCityScenePasses::GameProcessCityScenePasses(GameProcessCitySceneRendering& r,
    GameRenderBatchServices& b,GameProcessCityDecals& d,NativeCityScenePassState c)
    :state_(std::make_unique<State>(*this,r,b,d,c)){}
GameProcessCityScenePasses::~GameProcessCityScenePasses(){Deactivate();}
void GameProcessCityScenePasses::Activate(){
    if(activePasses&&activePasses!=this)throw std::logic_error("A different canonical city Pass owner is active");
    auto* previous=activePasses;activePasses=this;
    try{state_->Validate();}catch(...){activePasses=previous;throw;}
}
void GameProcessCityScenePasses::Deactivate()noexcept{
    if(activePasses==this&&!currentPass){activePasses=nullptr;}
}
void GameProcessCityScenePasses::ValidateBorrowedOwners()const{state_->Validate();}
void GameProcessCityScenePasses::Render(NativeCityShaderSceneMemberData& s,NativeCitySceneResolverLease& l){state_->Run(s,l,false);}
void GameProcessCityScenePasses::Additional(NativeCityShaderSceneMemberData& s,NativeCitySceneResolverLease& l){state_->Run(s,l,true);}
void GameProcessCityScenePasses::Render(NativeCityShaderSceneMemberData& s,GameProcessCitySceneLoader& l,ScopedNativeCityLightmaps& scope){
    LoaderLease lease(l,scope);state_->Run(s,lease,false);
}
void GameProcessCityScenePasses::Additional(NativeCityShaderSceneMemberData& s,GameProcessCitySceneLoader& l,ScopedNativeCityLightmaps& scope){
    LoaderLease lease(l,scope);state_->Run(s,lease,true);
}
void GameProcessCityScenePasses::Clip(NativeCityShaderSceneMemberData& scene,const streaming::SceneClip& clip){
    state_->ValidateScene(scene);ClipNativeCityScene(&scene,nullptr,&clip);
}
void GameProcessCityScenePasses::SortObjects(ScoreNativeTable<NativeCitySceneObjectData>& objects,
    std::int32_t* indices,std::int32_t count){
    auto& s=*state_;s.Validate();ValidateTab(objects);
    if(count<0||(count&&!indices))throw std::invalid_argument("Native scene sort requires actual index records");
    for(std::int32_t i=0;i<count;++i)if(indices[i]<0||indices[i]>=objects.count)
        throw std::out_of_range("Native scene sort index exceeds its actual objects");
    auto* previous=s.cells.sortObjects;s.cells.sortObjects=&objects;
    try{passSort(indices,count,4,CompareNativeCitySceneObjects);}catch(...){s.cells.sortObjects=previous;throw;}
    s.cells.sortObjects=previous;
}
const NativeCityScenePassState& GameProcessCityScenePasses::Cells()const noexcept{return state_->cells;}
GameProcessCitySceneRendering& GameProcessCityScenePasses::Rendering()const noexcept{return state_->rendering;}
GameRenderBatchServices& GameProcessCityScenePasses::Batch()const noexcept{return state_->batch;}
}
