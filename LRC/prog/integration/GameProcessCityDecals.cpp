#include "GameProcessCityDecals.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessShaderMaterials.h"
#include "include/native_dx9_driver_dispatch.h"
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace sh=dagor_native::shaders;
namespace dx=dagor_native::dx9;
namespace {
constexpr sh::ShaderVertexChannel nativeChannels[3]={
    {{0x20000,0,0}},{{0x20000,1,0}},{{0x10000,3,0}}
}; //00664072..00664099,exact three12-byte channels,stride32
constexpr const char* harmonicNames[9]={
    "light_sphharm_00","light_sphharm_1m1","light_sphharm_10",
    "light_sphharm_1p1","light_sphharm_2m2","light_sphharm_2m1",
    "light_sphharm_20","light_sphharm_2p1","light_sphharm_2p2"
}; //original string-pointer array0092b78c
constexpr const char* sourcePath="../..\\prog/engine/Shaders\\scene.cpp";
void* canonicalDecalOwner=nullptr;

struct PendingSource {
    NativeScoreAllocator* allocator;
    NativeGameMaterialSource* reservation=nullptr;
    NativeGameMaterialSource* constructed=nullptr;
    ~PendingSource(){
        if(constructed)ReleaseGameMaterialSource(constructed);
        else if(reservation)allocator->methods->release(allocator,reservation);
    }
};
struct ElementLease {
    NativeGameShaderElement* value=nullptr;
    ~ElementLease(){if(value)ReleaseGameShaderElement(value);}
};
struct NameLease {
    resources::ManagedTextureManager& manager;
    std::int32_t value=-1;
    ~NameLease(){if(value!=-1)resources::UnregisterManagedTexture(manager,value);}
};
}

void __fastcall DestroyNativeCityDecalObject(NativeCityDecalObject* object,void*,std::uint32_t flags){
    if(!object)return;
    if(object->buffer)object->buffer->methods->destroy(object->buffer,1); //0065c583..87
    object->buffer=nullptr;
    if(object->vertices)object->allocator->methods->release(object->allocator,object->vertices); //0065c59a..a7
    if(flags&1u)GameFoundationBridge::Required().ReleaseAnyMemory(object); //007a792c
}

struct GameProcessCityDecals::State {
    GameProcessFoundation& foundation;
    GameProcessShaderLibrary& library;
    GameProcessShaderMaterials& materials;
    GameNativeShaderBufferServices& buffers;
    NativeCityDecalData data{};
    NativeCityDecalShaderNames names{};
    ScoreNativeTable<NativeCityDecalObject*> objects{};
    NativeScoreAllocator* channelAllocator=nullptr;
    sh::ShaderVertexChannel* channels=nullptr;
    bool prepared=false,initialized=false;

    State(GameProcessFoundation& f,GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,
        GameNativeShaderBufferServices& b):foundation(f),library(l),materials(m),buffers(b){
        objects.initialize(foundation.Bridge().RequiredScoreAllocator()); //scene+24 nativeTab
    }
    void RequireOwners(){
        auto& native=materials.Materials();auto& backend=buffers.backend;
        if(canonicalDecalOwner!=this||&GameFoundationBridge::Required()!=&foundation.Bridge()||!library.Loaded()||
            &GameMaterialSourceServices::Required()!=&materials.Sources()||
            &GameShaderMaterialServices::Required()!=&native||
            &GameNativeShaderBufferServices::Required()!=&buffers||
            &native.foundation!=&foundation.Bridge()||&native.names!=&library.Names()||
            &native.globals!=&library.Globals()||&backend.driver!=&native.driver||
            &backend.declarations.driver!=&native.driver||!backend.wrappers||
            !backend.deleteWrapper||!backend.driverFailure||!backend.capacityFailure)
            throw std::logic_error("Native scene decals require the canonical Foundation/library/material/buffer/declaration/driver owners");
    }
    void RequireDriver(){
        RequireOwners();auto* driver=materials.Materials().driver;
        if(!driver||!dx::Methods(*driver).GetDriverDevice(driver))
            throw std::logic_error("Native scene decal00663f68 requires the actual initialized DX9 declaration/element backend");
    }
    void Prepare(){
        RequireOwners();if(prepared)return;
        //Original00663f99 allocates source from score009b6a30; channels use
        //temporary009b6a38 at0066405b. Capture both before external callbacks.
        auto* score=foundation.Bridge().RequiredScoreAllocator();
        PendingSource source{score};
        source.reservation=static_cast<NativeGameMaterialSource*>(score->methods->allocate(score,0x8c));
        if(!source.reservation)throw std::bad_alloc();
        source.constructed=ConstructGameMaterialSource(source.reservation); //refs1,not a DObject
        SetGameMaterialShaderClass(source.constructed,nullptr,"decal");
        auto* material=CreateGameShaderMaterial(source.constructed,0); //00650dd4,exact option0
        if(!material)throw std::logic_error("Original scene decal shader produced no native material");
        AddGameShaderMaterialReference(material); //net member7c ownership+1
        NativeScoreAllocator* allocator=nullptr;
        sh::ShaderVertexChannel* pending=nullptr;
        try {
            auto* finishedSource=source.constructed;
            source.constructed=source.reservation=nullptr;
            ReleaseGameMaterialSource(finishedSource); //00664053,BEFORE loading009b6a38
            allocator=foundation.Bridge().TemporaryAllocator();
            if(!allocator)throw std::logic_error("Native decal temporary allocator009b6a38 is unavailable");
            pending=static_cast<sh::ShaderVertexChannel*>(allocator->methods->allocate(allocator,0x24));
            if(!pending)throw std::bad_alloc();
            std::memcpy(pending,nativeChannels,sizeof(nativeChannels));
            if(!(MatchGameShaderMaterialChannels(material,nullptr,nullptr,pending,3)&0xffu)){
                foundation.Diagnostics().SetContext(sourcePath,0x510);
                foundation.Diagnostics().FatalWithShutdown("invalid channels for decal!");
                throw std::logic_error("Native decal channel diagnostic returned without matching channels");
            }
            //The recorded ctor has no release of its36-byte temporary. Keep
            //it in this finite owner until Clear rather than leak unowned data.
            data.material=material;channels=pending;channelAllocator=allocator;prepared=true;
        }catch(...){
            if(pending)allocator->methods->release(allocator,pending);
            ReleaseGameShaderMaterial(material);throw;
        }
    }
    void Initialize(){
        RequireDriver();
        if(initialized)throw std::logic_error("Clear native scene decals before a second ctor");
        Prepare();
        ElementLease element;
        NameLease texture{materials.Materials().textures};
        try {
            element.value=AcquireGameShaderMaterialElement(data.material,nullptr,nullptr,nullptr,nullptr);
            if(!element.value)throw std::logic_error("Native decal material produced no genuine element");
            AddGameShaderElementReference(element.value); //net member80+1,cache retains its own ref
            auto& declarations=buffers.backend.declarations;
            const auto stride=sh::ShaderMeshChannelStride(channels,3); //0066578c
            const auto index=sh::FindOrCreateShaderMeshDeclaration(declarations,channels,3,stride); //00665188
            if(index<0||index>=declarations.declarations.storage.count)
                throw std::logic_error("Native decal declaration table contains no original handle");
            const auto handle=declarations.declarations[index].driverHandle; //006650b0 returns+08 HANDLE
            if(handle<0)throw std::logic_error("Native decal declaration has no genuine driver handle");
            texture.value=resources::RegisterManagedTextureName(texture.manager,"fx/decals.tga"); //0068df9c,source line517
            if(texture.value<0)throw std::logic_error("Native decal texture-name registration failed");
            auto& registry=library.Names();
            const auto textureName=sh::FindMaterialShaderName(registry,"tex"); //9bd62c,00646b18 FIND
            NativeCityDecalShaderNames selected;
            for(std::int32_t i=0;i<9;++i)selected.harmonics[i]=sh::FindMaterialShaderName(registry,harmonicNames[i]);
            selected.sky=sh::FindMaterialShaderName(registry,"light_sky");
            selected.luminosity=sh::FindMaterialShaderName(registry,"lights_luminosity");
            selected.lightPositions[0]=sh::FindMaterialShaderName(registry,"light_pos_0");
            selected.lightPositions[1]=sh::FindMaterialShaderName(registry,"light_pos_1");
            selected.lightPositions[2]=sh::FindMaterialShaderName(registry,"light_pos_2");
            data.element=element.value;element.value=nullptr;
            data.declaration=handle;data.stride=stride;
            data.textureId=texture.value;texture.value=-1;
            data.textureNameId=textureName;names=selected;initialized=true;
        }catch(...){throw;} //leases unwind genuine refs/registration;CPU prefix stays owned
    }
    void Clear(){
        //00663e98 destroys each original decal0x28 first, then clears the
        //element smart pointer and unregisters+A4. Full0065cc0c later clears
        //the material smart member. This process-owned shared material keeps
        //its cached element alive beyond +80's Release; retire its actual
        //texture borrower BEFORE that original alias-removal sequence.
        for(std::int32_t i=0;i<objects.count;++i){
            if(objects.entries[i])DestroyNativeCityDecalObject(objects.entries[i],nullptr,1);
            objects.entries[i]=nullptr;
        }
        objects.release();
        const auto texture=data.textureId;
        if(texture!=-1){
            //00661C43 sets material virtual+40 even when there are no decal
            //objects. Its cached element therefore retains the alias. Actual
            //00652364 ->00667108 releases oldID and acquires newID=-1 (null),
            //without constructing another texture or changing manager counts
            //by hand. Host retirement is separate from native00663E98.
            if(!data.material||data.textureNameId==-1||
                !SetGameShaderMaterialTexture(data.material,nullptr,data.textureNameId,-1))
                throw std::logic_error("Native shared decal material cannot retire its registered texture borrower");
            const auto* record=materials.Materials().textures.Record(texture);
            if(record&&(record->variants[0].references||record->variants[1].references))
                throw std::logic_error("Native shared decal alias still has external texture borrowers before unregister");
        }
        auto* element=data.element;data.element=nullptr;
        if(element)ReleaseGameShaderElement(element);
        if(texture!=-1)resources::UnregisterManagedTexture(materials.Materials().textures,texture);
        data.textureId=-1;
        auto* material=data.material;data.material=nullptr;
        if(material)ReleaseGameShaderMaterial(material);
        if(channels)channelAllocator->methods->release(channelAllocator,channels);
        channels=nullptr;channelAllocator=nullptr;data=NativeCityDecalData{};
        prepared=initialized=false;
        //Native global shader IDs remain cached across scene destruction.
    }
};

GameProcessCityDecals::GameProcessCityDecals(GameProcessFoundation& f,GameProcessShaderLibrary& l,
    GameProcessShaderMaterials& m,GameNativeShaderBufferServices& b){
    if(canonicalDecalOwner)throw std::logic_error("Canonical native scene decal shader-name owner is already composed");
    state_=std::make_unique<State>(f,l,m,b);canonicalDecalOwner=state_.get();
}
GameProcessCityDecals::~GameProcessCityDecals(){Clear();if(canonicalDecalOwner==state_.get())canonicalDecalOwner=nullptr;}
void GameProcessCityDecals::PrepareMaterialData(){state_->Prepare();}
void GameProcessCityDecals::Initialize(){state_->Initialize();}
void GameProcessCityDecals::Clear(){state_->Clear();}
bool GameProcessCityDecals::MaterialPrepared() const noexcept{return state_->prepared;}
bool GameProcessCityDecals::Initialized() const noexcept{return state_->initialized;}
const NativeCityDecalData& GameProcessCityDecals::Data() const noexcept{return state_->data;}
NativeCityDecalShaderNames& GameProcessCityDecals::Names() noexcept{return state_->names;}
const sh::ShaderVertexChannel* GameProcessCityDecals::Channels() const noexcept{return state_->channels;}
ScoreNativeTable<NativeCityDecalObject*>& GameProcessCityDecals::Objects() noexcept{return state_->objects;}
}
