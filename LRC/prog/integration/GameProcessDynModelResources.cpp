#include "GameProcessDynModelResources.h"
#include "GameProcessFoundation.h"
#include "GameProcessTextureResources.h"
#include "recovery/managed_textures.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

namespace lrc::game {
namespace {
constexpr std::uint32_t dynModelClass=0xb4b7d9c4u; //006D521C
constexpr std::uint32_t nativeLodClass=0xc03e9cc2u; //006D5E8D ->009A1AF0
NativeActorReferenceObject* Ref(NativeCarModelLodResource* value){return &value->reference;}
struct RetainedLod {
    NativeCarModelLodResource* value;
    explicit RetainedLod(NativeCarModelLodResource* p):value(p){if(value)AddActorReference(Ref(value));}
    ~RetainedLod(){if(value)ReleaseActorReference(Ref(value));}
};
void DropRow(NativeDynModelEntry& row) {
    auto* previous=row.visual;row.visual=nullptr;
    if(previous)ReleaseActorReference(Ref(previous));
}
void AppendRow(ScoreNativeTable<NativeDynModelEntry>& rows,std::int32_t id,
    NativeCarModelLodResource* visual) {
    const NativeDynModelEntry row{id,visual};
    const auto at=lrc_score_host::insertArray(reinterpret_cast<void**>(&rows.entries),
        &rows.capacity,&rows.count,rows.allocator,rows.count,1,sizeof(row),&row,50); //006D57/5D, PUSH32
    if(at<0)throw std::bad_alloc();
    if(visual)AddActorReference(Ref(visual));
}
class TextureIds final:public dagor_native::shaders::MaterialTextureResolver {
public:
    TextureIds(const CarModelSceneData& s,resources::ManagedTextureManager& t,
        resources::ManagedTextureFactory& p):scene(s),textures(t),placeholder(p){}
    std::int32_t Resolve(std::int32_t index)override {
        if(index==-1)return -1;
        if(index<0||std::size_t(index)>=scene.textureNames.size())
            throw resources::ResourceError("Original DynModel material has an invalid serialized texture index");
        return resources::RegisterManagedTextureName(textures,scene.textureNames[index].c_str(),&placeholder);
    }
    const CarModelSceneData& scene;
    resources::ManagedTextureManager& textures;
    resources::ManagedTextureFactory& placeholder;
};
}
struct GameProcessDynModelResources::State final:resources::GameResourceFactory {
    resources::GameResources& resources;
    GameProcessCarModelVisual& graph;
    GameProcessTextureResources& textureResources;
    resources::ManagedTextureManager& textures;
    ScoreNativeTable<NativeDynModelEntry> canonical{},instances{};
    bool registered=false;
    State(GameProcessFoundation& f,resources::GameResources& r,GameProcessCarModelVisual& g,
        GameProcessTextureResources& t,resources::ManagedTextureManager& m)
        :resources(r),graph(g),textureResources(t),textures(m) {
        canonical.initialize(f.Bridge().RequiredScoreAllocator());
        instances.initialize(f.Bridge().RequiredScoreAllocator()); //006D522C captured007A7E44
    }
    std::uint32_t ClassId()override{return dynModelClass;}
    const char* ClassName()override{return "DynModel";} //006D5224,009FF604
    NativeCarModelLodResource* Find(const ScoreNativeTable<NativeDynModelEntry>& rows,std::int32_t id)const {
        for(std::int32_t at=0;at<rows.count;++at)if(rows.entries[at].resourceId==id)return rows.entries[at].visual;
        return nullptr;
    }
    NativeCarModelLodResource* FindHandle(resources::ResourceHandle handle)const {
        for(std::int32_t at=0;at<instances.count;++at)
            if(reinterpret_cast<resources::ResourceHandle>(instances.entries[at].visual)==handle)
                return instances.entries[at].visual;
        return nullptr;
    }
    void RequireGraphics()const {
        if(!graph.RendererBound())throw resources::ResourceError("DynModelB4B7D9C4 requires genuine native scene submission0068A290/0068A7E8");
        if(!graph.NativeDriverBound())throw resources::ResourceError("DynModelB4B7D9C4 requires a live native GPU driver for original loadFlags2");
        const auto& factories=resources.Factories();
        if(std::find(factories.begin(),factories.end(),&textureResources.Factory())==factories.end())
            throw resources::ResourceError("DynModelB4B7D9C4 requires its genuine registered Texture factory");
    }
    std::unique_ptr<DynModelPreparedData> Cpu(std::int32_t canonicalId,resources::ResourcePackInput& input) {
        auto data=std::make_unique<DynModelPreparedData>();
        data->canonicalId=canonicalId;data->canonicalName=resources.ResourceName(canonicalId);
        data->scene=ReadNativeLodSceneData(input,nativeLodClass);
        data->endPosition=input.Tell();
        //006D56DC does not consume a CarModel/BLK/class footer. The generic
        //006F948C resource stream begins with the native scene class itself.
        return data;
    }
    NativeCarModelLodResource* NativeData(const DynModelPreparedData& data) {
        TextureIds ids(data.scene,textures,textureResources.PlaceholderFactory());
        return graph.PrepareNativeLodData(data.scene,data.loadFlags,ids);
    }
    resources::ResourceHandle Acquire(std::int32_t id)override {
        RequireGraphics();
        if(!Find(instances,id))resources.EnsureLoaded(id);
        auto* value=Find(instances,id);if(!value)return 0;
        AddActorReference(Ref(value)); //006D53F4, actual DObject not separate factory refs
        return reinterpret_cast<resources::ResourceHandle>(value);
    }
    void AddReference(resources::ResourceHandle handle)override {
        if(auto* value=FindHandle(handle))AddActorReference(Ref(value)); //006D5404
    }
    void Release(resources::ResourceHandle handle)override {
        if(auto* value=FindHandle(handle))ReleaseActorReference(Ref(value)); //006D547C
    }
    void ReleaseId(std::int32_t id)override {
        if(auto* value=Find(instances,id))ReleaseActorReference(Ref(value)); //006D5440
    }
    void FreeUnused()override {
        for(auto* rows:{&instances,&canonical})for(std::int32_t at=rows->count-1;at>=0;--at) {
            auto* value=rows->entries[at].visual;
            if(value&&value->reference.references>1)continue;
            DropRow(rows->entries[at]);rows->erase(at); //006D54B8, original reverse order
        }
    }
    void ReadResourceData(std::int32_t id,resources::ResourcePackInput& input)override {
        RequireGraphics();if(Find(canonical,id))return;
        auto data=Cpu(id,input);RetainedLod value(NativeData(*data));
        graph.BuildLodMeshes(*value.value); //native Read flags2 must finish its real GPU build
        AppendRow(canonical,id,value.value);
    }
    void CreateResource(std::int32_t id,std::int32_t canonicalId,
        const std::int32_t* references,std::int32_t count)override {
        RequireGraphics();if(Find(instances,id))return;
        if(count<0||(count&&!references))throw resources::ResourceError("Original DynModel reference array is invalid");
        auto* source=Find(canonical,canonicalId);
        if(!source)throw resources::ResourceError("Original DynModel canonical native LOD resource is not loaded");
        RetainedLod value(graph.CloneNativeLodData(*source)); //006D5B4C native virtual+2c
        for(std::int32_t at=0;at<count;++at) {
            char name[32];std::snprintf(name,sizeof name,"#%d",at); //actual009DC7E8
            const auto oldId=resources::RegisterManagedTextureName(textures,name,&textureResources.PlaceholderFactory());
            const auto newId=references[at]==-1?-1:textureResources.AcquireId(references[at]);
            graph.ReplaceLodTexture(*value.value,oldId,newId); //006D5CD0 ->0068C62C
            //The original loop has no Resource.ReleaseId for these Texture IDs.
        }
        AppendRow(instances,id,value.value); //one native cache Ptr remains
    }
    NativeActorSceneResource& View(resources::ResourceHandle handle)const {
        auto* value=FindHandle(handle);
        if(!value)throw resources::ResourceError("DynModel handle is not an acquired native instance of this owner");
        return graph.LodSceneResource(*value);
    }
    static NativeActorSceneResource& RequireVisual(void* context,resources::ResourceHandle handle) {
        return static_cast<State*>(context)->View(handle);
    }
    void Shutdown() {
        for(auto* rows:{&instances,&canonical}) {
            for(std::int32_t at=0;at<rows->count;++at)DropRow(rows->entries[at]);
            rows->release();
        }
    }
};
GameProcessDynModelResources::GameProcessDynModelResources(GameProcessFoundation& f,resources::GameResources& r,
    GameProcessCarModelVisual& g,GameProcessTextureResources& t,resources::ManagedTextureManager& m)
    :state_(std::make_unique<State>(f,r,g,t,m)){}
GameProcessDynModelResources::~GameProcessDynModelResources(){try{Shutdown();}catch(...){(void)state_.release();}}
void GameProcessDynModelResources::Register(){state_->RequireGraphics();if(!state_->registered){state_->resources.RegisterFactory(state_.get());state_->registered=true;}}
resources::GameResourceFactory& GameProcessDynModelResources::Factory()noexcept{return *state_;}
NativeActorSceneResource& GameProcessDynModelResources::View(resources::ResourceHandle handle)const{return state_->View(handle);}
GameSimplePhysicalVisualBindings GameProcessDynModelResources::VisualBindings(){
    state_->RequireGraphics();
    if(!state_->registered)throw resources::ResourceError("SimplePhys visual binding requires genuine DynModel factory publication");
    return {state_.get(),&State::RequireVisual};
}
std::unique_ptr<DynModelPreparedData> GameProcessDynModelResources::PrepareCpuData(std::int32_t id,resources::ResourcePackInput& input){return state_->Cpu(id,input);}
NativeCarModelLodResource* GameProcessDynModelResources::PrepareNativeData(const DynModelPreparedData& data){return state_->NativeData(data);}
NativeCarModelLodResource* GameProcessDynModelResources::ClonePreparedData(const NativeCarModelLodResource& resource){return state_->graph.CloneNativeLodData(resource);}
NativeActorSceneInstance* GameProcessDynModelResources::CreatePreparedInstance(NativeCarModelLodResource& resource){return CreateActorSceneInstance(&state_->graph.LodSceneResource(resource));}
NativeActorSceneInstance* GameProcessDynModelResources::CreateInstance(resources::ResourceHandle handle){return CreateActorSceneInstance(&state_->View(handle));}
const ScoreNativeTable<NativeDynModelEntry>& GameProcessDynModelResources::CanonicalRows()const noexcept{return state_->canonical;}
const ScoreNativeTable<NativeDynModelEntry>& GameProcessDynModelResources::InstanceRows()const noexcept{return state_->instances;}
void GameProcessDynModelResources::FreeUnused(){state_->FreeUnused();}
void GameProcessDynModelResources::Shutdown(){state_->Shutdown();}
}
