#include "GameProcessCitySceneConstruction.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "Shaders/MaterialElement.h"
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace dx=dagor_native::dx9;
namespace sh=dagor_native::shaders;
namespace {
void* canonicalConstructionOwner=nullptr;
NativeCitySceneLoadingProgress* canonicalDefaultProgress=nullptr;
resources::ResourceLoadingRuntime* canonicalLoadingRuntime=nullptr;

//Native0042e3b0 intentionally consumes the source/line and returns1. This is
//the original default, not an invented progress/renderer-success callback.
std::int32_t __fastcall DefaultSource(NativeCitySceneLoadingProgress*,void*,
    const char*,std::int32_t){return 1;}
void __fastcall DefaultWait(NativeCitySceneLoadingProgress* self,void*,std::int32_t ms){
    if(ms<=0)return; //00715f00..00715f02
    if(self!=canonicalDefaultProgress||!canonicalLoadingRuntime)
        throw std::logic_error("Canonical native scene default progress lifetime is unavailable");
    //00715f04 ->00793d6c uses positive SleepEx(ms,TRUE). A custom global wait
    //callback is NOT substituted for this default-progress virtual method.
    resources::SleepForResourceLoading(*canonicalLoadingRuntime,static_cast<std::uint32_t>(ms));
}
const NativeCitySceneLoadingProgressMethods defaultMethods{
    reinterpret_cast<decltype(NativeCitySceneLoadingProgressMethods::source)>(&DefaultSource),
    reinterpret_cast<decltype(NativeCitySceneLoadingProgressMethods::wait)>(&DefaultWait)};
const NativeCityShaderSceneMethods sceneMethods{
    reinterpret_cast<decltype(NativeCityShaderSceneMethods::lightmap)>(&GetNativeCitySceneLightmap)};

template<class T>bool SameTable(const ScoreNativeTable<T>& first,const ScoreNativeTable<T>& second){
    return first.capacity==second.capacity&&first.count==second.count&&
        first.entries==second.entries&&first.allocator==second.allocator;
}
}

//Original0065d02c with only934f54 relocated. Preserve original null-path
//EAX0/EDX/TEST flags around the captured-pointer lookup and member store.
__declspec(naked) void __fastcall SetNativeCitySceneProgress(NativeCityShaderSceneMemberData*,
    void*,NativeGameMaterialElementProgress*){
    __asm {
        mov eax,dword ptr [esp+4]
        test eax,eax
        jnz selected
        push edx
        mov edx,dword ptr [canonicalDefaultProgress]
        mov dword ptr [ecx+038h],edx
        pop edx
        ret 4
    selected:
        mov dword ptr [ecx+038h],eax
        ret 4
    }
}

__declspec(naked) dx::TextureResourceRecord* __fastcall GetNativeCitySceneLightmap(
    const NativeCityShaderSceneMemberData*,void*,std::int32_t){
    __asm {
        mov eax,dword ptr [esp+4]
        test eax,eax
        jl absent
        cmp eax,dword ptr [ecx+018h]
        jge absent
        mov edx,dword ptr [ecx+01ch]
        mov eax,dword ptr [edx+eax*4]
        ret 4
    absent:
        xor eax,eax
        ret 4
    }
}

struct GameProcessCitySceneConstruction::State {
    GameProcessFoundation& foundation;
    GameProcessShaderLibrary& library;
    GameProcessCityDecals& decals;
    const std::uint32_t& rendererFlags;
    resources::ResourceLoadingRuntime& loading;
    NativeCitySceneLoadingProgress defaultProgress{};
    std::int32_t transparencyName=-1; //native0092b780 PE_DATA
    NativeScoreAllocator* reservationAllocator=nullptr;
    NativeCityShaderSceneMemberData* native=nullptr;
    GameProcessCityShaderScene* memberOwner=nullptr;
    const NativeCityShaderSceneMemberData* borrowedSource=nullptr;
    bool progressInitialized=false,constructed=false,borrowedDecals=false;

    State(GameProcessFoundation& f,GameProcessShaderLibrary& l,GameProcessCityDecals& d,
        const std::uint32_t& flags,resources::ResourceLoadingRuntime& callbacks)
        :foundation(f),library(l),decals(d),rendererFlags(flags),loading(callbacks){}
    void RequireOwner() const {
        if(canonicalConstructionOwner!=this||&GameFoundationBridge::Required()!=&foundation.Bridge())
            throw std::logic_error("Canonical native scene construction/Foundation owner required");
    }
    void InitializeProgress(){
        RequireOwner();if(progressInitialized)return;
        defaultProgress.methods=&defaultMethods; //actual00663df9 CRT prefix
        canonicalDefaultProgress=&defaultProgress;canonicalLoadingRuntime=&loading;
        progressInitialized=true;
    }
    NativeGameMaterialElementProgress* MaterialProgress(){
        InitializeProgress();
        //Both are actual native one-pointer prefixes; the existing material
        //reader consumes only virtual+00 and ignores EAX1 from0042e3b0.
        static_assert(sizeof(NativeGameMaterialElementProgress)==sizeof(defaultProgress));
        return reinterpret_cast<NativeGameMaterialElementProgress*>(&defaultProgress);
    }
    void InitializeTables(NativeCityShaderSceneMemberData& data,NativeScoreAllocator* score,
        NativeScoreAllocator* defaults){
        data.objects.initialize(score);data.lightmaps.initialize(score);data.decalObjects.initialize(score);
        data.shadowGroups.initialize(defaults);data.shadowData50.initialize(score);data.shadowGeometry.initialize(score);
        data.dataAC.initialize(score);data.objectIndicesFlags05.initialize(score);data.objectOpacity.initialize(score);
    }
    void Prepare(){
        RequireOwner();InitializeProgress();if(native)return;
        auto* score=foundation.Bridge().RequiredScoreAllocator();
        auto* defaults=foundation.Bridge().RequiredDefaultAllocator(); //capture BEFORE reservation
        auto* pending=static_cast<NativeCityShaderSceneMemberData*>(score->methods->allocate(score,0xdc));
        if(!pending)throw std::bad_alloc();
        //Own host reservation starts defined. The original prefix's untouched
        //padding/A4/A8 is not claimed initialized until its decal branch runs.
        std::memset(pending,0,0xdc);InitializeTables(*pending,score,defaults);
        pending->decalIndices8C[0]=pending->decalIndices8C[1]=-1;
        pending->progress=MaterialProgress();
        //0065ca57/0065ca5c FIND, no registration or fallback name/value.
        transparencyName=sh::FindMaterialShaderName(library.Names(),"global_transp_r");
        native=pending;reservationAllocator=score;
    }
    void Construct(){
        RequireOwner();Prepare();if(constructed){Validate();return;}
        //A failed GPU attempt may leave the named CPU reservation. Preserve
        //0065ca5c's real name lookup when retrying after shader-cache loading.
        transparencyName=sh::FindMaterialShaderName(library.Names(),"global_transp_r");
        //The borrowed actual renderer flag is READ; it is never cleared to
        //bypass the original mandatory bit1 branch or unavailable GPU owner.
        if(rendererFlags&1u){
            if(!decals.Initialized())decals.Initialize(); //actual00663f68
            const auto& from=decals.Data();
            if(!from.material||!from.element||from.declaration<0||from.stride<0||from.textureId<0)
                throw std::logic_error("Native scene decal constructor has no genuine completed members");
            native->decalMaterial=from.material;native->decalElement=from.element;
            std::memcpy(native->decalWords84,from.words84,sizeof(from.words84));
            native->decalIndices8C[0]=from.declaration;native->decalIndices8C[1]=from.stride;
            std::memcpy(native->decalWords94,from.words94,sizeof(from.words94));
            native->unavailableDecalA4[0]=static_cast<std::uint32_t>(from.textureId);
            native->unavailableDecalA4[1]=static_cast<std::uint32_t>(from.textureNameId);
            const auto& objects=decals.Objects();
            native->decalObjects={objects.capacity,objects.count,
                reinterpret_cast<void**>(objects.entries),objects.allocator};
            borrowedDecals=true;
        }
        native->unavailableMethods=&sceneMethods; //complete actual ONE slot
        constructed=true;
    }
    void Validate() const {
        RequireOwner();
        if(!native)throw std::logic_error("Native scene constructor member data has not been prepared");
        if(borrowedDecals){
            const auto& from=decals.Data();const auto& objects=decals.Objects();
            if(!decals.Initialized()||native->decalMaterial!=from.material||native->decalElement!=from.element||
                native->decalIndices8C[0]!=from.declaration||native->decalIndices8C[1]!=from.stride||
                native->unavailableDecalA4[0]!=static_cast<std::uint32_t>(from.textureId)||
                native->unavailableDecalA4[1]!=static_cast<std::uint32_t>(from.textureNameId)||
                native->decalObjects.capacity!=objects.capacity||native->decalObjects.count!=objects.count||
                native->decalObjects.entries!=reinterpret_cast<void* const*>(objects.entries)||native->decalObjects.allocator!=objects.allocator)
                throw std::logic_error("Detach native cold scene before its borrowed decal members are cleared or changed");
        }
        if(memberOwner){
            if(!memberOwner->Prepared())
                throw std::logic_error("Detach native cold scene before clearing its borrowed CityMembers graph");
            const auto& source=memberOwner->Data();
            if(&source!=borrowedSource||!SameTable(native->objects,source.objects)||!SameTable(native->lightmaps,source.lightmaps)||
                !SameTable(native->dataAC,source.dataAC)||!SameTable(native->objectIndicesFlags05,source.objectIndicesFlags05)||
                !SameTable(native->objectOpacity,source.objectOpacity))
                throw std::logic_error("Native cold scene's borrowed CityMembers graph was replaced or resized before Detach");
        }
    }
    void Attach(GameProcessCityShaderScene& owner){
        RequireOwner();if(!constructed)throw std::logic_error("Construct the genuine native cold scene before attaching member views");
        Validate();if(memberOwner)throw std::logic_error("Detach existing native member views before replacement");
        const auto& source=owner.Data();
        //This read-only stage never silently omits another live owner. Actual
        //shadows/collision caches/assigned renderers require their full native
        //lifetime endpoint and remain the named subsequent loader boundary.
        if(source.unavailableMethods||source.decalMaterial||source.decalElement||source.decalObjects.count||
            source.shadowRenderer||source.shadowTree||source.shadowGroups.count||source.shadowData50.count||source.shadowGeometry.count)
            throw std::logic_error("Native cold member views require the frozen DATA graph without separate full scene/decal/shadow owners");
        for(std::int32_t i=0;i<source.objects.count;++i)
            if(source.objects.entries[i].collisionShadowMesh||source.objects.entries[i].renderer)
                throw std::logic_error("Actual collision-shadow/scene-renderer lifetime must be composed before attaching those owners");
        native->objects=source.objects;native->lightmaps=source.lightmaps;
        native->dataAC=source.dataAC;native->objectIndicesFlags05=source.objectIndicesFlags05;native->objectOpacity=source.objectOpacity;
        native->hasReflectionOrRefraction=source.hasReflectionOrRefraction;
        borrowedSource=&source;memberOwner=&owner;
    }
    void Detach() noexcept {
        if(!native||!memberOwner)return;
        //Reset only borrowed headers. Never dereference stale source entries
        //during failure cleanup; their actual owner alone releases them.
        native->objects.initialize(reservationAllocator);native->lightmaps.initialize(reservationAllocator);
        native->dataAC.initialize(reservationAllocator);native->objectIndicesFlags05.initialize(reservationAllocator);
        native->objectOpacity.initialize(reservationAllocator);native->hasReflectionOrRefraction=0;
        memberOwner=nullptr;borrowedSource=nullptr;
    }
    void Clear() noexcept {
        if(!native)return;Detach();
        //Borrowed decal objects/material/element/texture are NOT independently
        //released: sole Decals owns those actual refs/registration. This is
        //explicit ClearColdMembers, not full0065cc0c/globalRSCN/shadow teardown.
        native->decalObjects.initialize(reservationAllocator);native->decalMaterial=nullptr;native->decalElement=nullptr;
        native->progress=nullptr;native->unavailableMethods=nullptr;
        native->objectOpacity.release();native->objectIndicesFlags05.release();native->dataAC.release();
        native->shadowGeometry.release();native->shadowData50.release();native->shadowGroups.release();
        native->decalObjects.release();native->lightmaps.release();native->objects.release();
        reservationAllocator->methods->release(reservationAllocator,native);
        native=nullptr;reservationAllocator=nullptr;constructed=borrowedDecals=false;
        //Default-progress/global shader-name storage has process lifetime;
        //neither original0065cc0c nor ClearColdMembers resets0092b780.
    }
};

GameProcessCitySceneConstruction::GameProcessCitySceneConstruction(GameProcessFoundation& f,
    GameProcessShaderLibrary& l,GameProcessCityDecals& d,const std::uint32_t& flags,
    resources::ResourceLoadingRuntime& loading){
    if(canonicalConstructionOwner)
        throw std::logic_error("Canonical native scene global-name/default-progress owner is already composed");
    state_=std::make_unique<State>(f,l,d,flags,loading);canonicalConstructionOwner=state_.get();
}
GameProcessCitySceneConstruction::~GameProcessCitySceneConstruction(){
    ClearColdMembers();
    if(canonicalConstructionOwner==state_.get()){
        canonicalConstructionOwner=nullptr;canonicalDefaultProgress=nullptr;canonicalLoadingRuntime=nullptr;
    }
}
void GameProcessCitySceneConstruction::InitializeProgressStorage(){state_->InitializeProgress();}
void GameProcessCitySceneConstruction::PrepareConstructorMemberData(){state_->Prepare();}
void GameProcessCitySceneConstruction::ConstructColdScene(){state_->Construct();}
bool GameProcessCitySceneConstruction::MembersPrepared()const noexcept{return state_->native!=nullptr;}
bool GameProcessCitySceneConstruction::ColdConstructed()const noexcept{return state_->constructed;}
const NativeCityShaderSceneMemberData& GameProcessCitySceneConstruction::ConstructorMembers()const{state_->Validate();return *state_->native;}
const NativeCityShaderSceneMemberData& GameProcessCitySceneConstruction::ColdScene()const{
    if(!ColdConstructed())throw std::logic_error("Native cold scene constructor0065c884 is not complete");
    return ConstructorMembers();
}
void GameProcessCitySceneConstruction::SetProgress(NativeGameMaterialElementProgress* value){
    state_->Validate();state_->InitializeProgress();SetNativeCitySceneProgress(state_->native,nullptr,value);
}
NativeCitySceneLoadingProgress& GameProcessCitySceneConstruction::DefaultProgress(){state_->InitializeProgress();return state_->defaultProgress;}
NativeGameMaterialElementProgress* GameProcessCitySceneConstruction::MaterialDefaultProgress(){return state_->MaterialProgress();}
std::int32_t& GameProcessCitySceneConstruction::GlobalTransparencyName()noexcept{return state_->transparencyName;}
const NativeCityShaderSceneMethods& GameProcessCitySceneConstruction::Methods()const noexcept{return sceneMethods;}
void GameProcessCitySceneConstruction::AttachPreparedMemberViews(GameProcessCityShaderScene& owner){state_->Attach(owner);}
void GameProcessCitySceneConstruction::ValidateBorrowedLifetimes()const{state_->Validate();}
void GameProcessCitySceneConstruction::DetachMemberViews()noexcept{state_->Detach();}
bool GameProcessCitySceneConstruction::MemberViewsAttached()const noexcept{return state_->memberOwner!=nullptr;}
dx::TextureResourceRecord* GameProcessCitySceneConstruction::Lightmap(std::int32_t index)const{
    const auto& scene=ColdScene();return sceneMethods.lightmap(&scene,index);
}
void GameProcessCitySceneConstruction::ClearColdMembers()noexcept{state_->Clear();}
}
