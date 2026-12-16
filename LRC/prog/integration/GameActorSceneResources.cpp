#include "GameActorSceneResources.h"
#include "GameActorEngine.h"
#include "GameProcessCarModelVisual.h"
#include "GameProcessTextureResources.h"
#include "recovery/managed_textures.h"
#include "recovery/resource_paths.h"
#include "LrcLog.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
constexpr std::uint32_t lodClass=0xc03e9cc2u;

class ResourceInput final:public resources::ResourcePackInput {
public:
    explicit ResourceInput(foundation::FileInput& source):source_(source){}
    void Read(void* to,std::int32_t size)override{source_.Read(to,size);}
    std::int32_t Tell()const override{return source_.Tell();}
    void SeekTo(std::int32_t at)override{source_.SeekTo(at);}
    void SeekRelative(std::int32_t delta)override{source_.SeekRelative(delta);}
    std::int32_t BeginBlock()override{return source_.BeginBlock();}
    void EndBlock()override{source_.EndBlock();}
private:
    foundation::FileInput& source_;
};

class TextureIds final:public dagor_native::shaders::MaterialTextureResolver {
public:
    TextureIds(const CarModelSceneData& data,resources::ManagedTextureManager& textures,
        resources::ManagedTextureFactory& placeholder):data_(data),textures_(textures),placeholder_(placeholder){}
    std::int32_t Resolve(std::int32_t index)override{
        if(index==-1)return -1;
        if(index<0||std::size_t(index)>=data_.textureNames.size())
            throw resources::ResourceError("File LOD material texture index is outside its original names");
        const auto& name=data_.textureNames[index];
        if(!name.empty()&&name[0]=='#')return textures_.RegisterName(name.c_str(),&placeholder_);
        //008933CC resolves './' relative to the current model's directory.
        //The original .dat files use './../tex/...'; '&' is not that marker.
        if(name.size()>=2&&name[0]=='.'&&name[1]=='/'){
            const auto& directory=GameActorEngineServices::Required().state.resourceDirectory;
            const auto path=foundation::paths::Join(directory.characters?directory.characters:"",name.c_str());
            return textures_.RegisterName(path.c_str());
        }
        return textures_.RegisterName(name.c_str());
    }
private:
    const CarModelSceneData& data_;
    resources::ManagedTextureManager& textures_;
    resources::ManagedTextureFactory& placeholder_;
};

//00703DB0: serialized offsets are relative to the allocation, including
//the first-child word even when childCount is zero. Parent -1 means null.
void ReadTree(NativeActorGeometryTree& tree,foundation::FileInput& input){
    std::int32_t bytes,count;
    input.Read(&bytes,4);input.Read(&count,4);
    if(bytes<0||count<0||std::uint64_t(count)*sizeof(NativeActorGeometryNode)>std::uint32_t(bytes))
        throw resources::ResourceError("Geometry tree node count exceeds its original allocation");
    DestroyActorGeometryTree(tree);
    tree.byteSize=bytes;tree.count=count;tree.invalidated=-1;
    tree.allocation=bytes?lrc_score_host::scoreAllocator->methods->allocate(lrc_score_host::scoreAllocator,bytes):nullptr;
    if(bytes&&!tree.allocation)throw std::bad_alloc();
    tree.nodes=static_cast<NativeActorGeometryNode*>(tree.allocation);
    input.Read(tree.allocation,bytes);
    const auto base=reinterpret_cast<std::uintptr_t>(tree.allocation);
    for(std::int32_t at=0;at<count;++at){
        auto& node=tree.nodes[at];
        const auto child=reinterpret_cast<std::uintptr_t>(node.childData);
        const auto parent=reinterpret_cast<std::uintptr_t>(node.parent);
        const auto name=reinterpret_cast<std::uintptr_t>(node.name);
        const auto nodeBytes=std::uint32_t(count)*sizeof(NativeActorGeometryNode);
        if(node.childCount<0||(node.childCount&&(child>=nodeBytes||child%sizeof(NativeActorGeometryNode)))||
           (parent!=0xffffffffu&&(parent>=nodeBytes||parent%sizeof(NativeActorGeometryNode)))||
           name>=std::uint32_t(bytes)||!std::memchr(reinterpret_cast<const void*>(base+name),0,bytes-name))
            throw resources::ResourceError("Geometry tree contains an invalid serialized node or name offset");
        node.childData=reinterpret_cast<void*>(base+child);
        node.parent=parent==0xffffffffu?nullptr:reinterpret_cast<NativeActorGeometryNode*>(base+parent);
        node.name=reinterpret_cast<const char*>(base+name);
    }
    LrcLog("[ACTOR_RESOURCE] Geometry tree loaded: nodes=%d bytes=%d\n",count,bytes);
}
}

struct GameActorSceneResources::State {
    struct Factory:NativeActorResourceFactory{State* owner;std::uint32_t id;};
    struct WrapperMethods {
        NativeActorReferenceMethods reference;
        std::uint8_t(__thiscall* query18)(NativeActorSceneWithTree*,std::uint32_t);
        void(__thiscall* load)(NativeActorSceneWithTree*,foundation::FileInput*,std::uint32_t);
    };
    GameProcessCarModelVisual& graph;
    GameProcessTextureResources& textureResources;
    Factory lod{},tree{};
    bool registered=false;
    State(GameProcessCarModelVisual& g,GameProcessTextureResources& t):graph(g),textureResources(t){
        lod.methods=&FactoryMethods();lod.owner=this;lod.id=lodClass;
        tree.methods=&FactoryMethods();tree.owner=this;
        tree.id=GameActorEngineServices::Required().state.sceneClass;
    }
    static State*& Active(){static State* owner=nullptr;return owner;}
    static void __fastcall ResourceId(NativeActorResourceFactory* self,void*,std::uint32_t* out){
        *out=static_cast<Factory*>(self)->id;
    }
    static std::uint8_t __fastcall Supports(NativeActorResourceFactory* self,void*,const std::uint32_t* id){
        return *id==static_cast<Factory*>(self)->id;
    }
    static const char* __fastcall FactoryName(NativeActorResourceFactory* self,void*){
        return static_cast<Factory*>(self)->id==lodClass?"LodShaderMeshResourceFactory":"DynScene";
    }
    static NativeActorReferenceObject* __fastcall Load(NativeActorResourceFactory* self,void*,
        foundation::FileInput* input,std::uint32_t flags){
        auto& factory=*static_cast<Factory*>(self);
        return factory.id==lodClass?factory.owner->LoadLod(*input,flags):factory.owner->LoadTree(*input,flags);
    }
    static const NativeActorResourceFactoryMethods& FactoryMethods(){
        static const NativeActorResourceFactoryMethods methods{
            reinterpret_cast<decltype(NativeActorResourceFactoryMethods::resourceId)>(&ResourceId),
            {reinterpret_cast<std::uintptr_t>(&Supports),reinterpret_cast<std::uintptr_t>(&FactoryName)},
            reinterpret_cast<decltype(NativeActorResourceFactoryMethods::load)>(&Load)};
        return methods;
    }
    static void __fastcall Destroy(NativeActorReferenceObject* reference,void*,std::uint32_t flags){
        auto* value=reinterpret_cast<NativeActorSceneWithTree*>(reference);
        DestroyActorGeometryTree(value->tree);
        if(value->scene){auto* scene=value->scene;value->scene=nullptr;ReleaseActorReference(&scene->reference);}
        DestroyActorReference(*reference);
        if(flags&1)lrc_score_host::releaseAnyMemory(value);
    }
    static std::uint8_t __fastcall IsClass(NativeActorReferenceObject*,void*,std::uint32_t id){
        const auto& state=GameActorEngineServices::Required().state;
        return id==state.sceneClass||id==state.objectClass;
    }
    static const char* __fastcall ClassName(NativeActorReferenceObject*,void*){return "DynamicSceneWithTreeResource";}
    static std::uint8_t __fastcall Query18(NativeActorSceneWithTree*,void*,std::uint32_t){return 0;} //0048FDA8
    static void __fastcall LoadInto(NativeActorSceneWithTree* value,void*,foundation::FileInput* input,std::uint32_t flags){
        if(!Active())throw std::logic_error("Geometry scene resource owner is not bound");
        Active()->LoadTreeFields(*value,*input,flags);
    }
    static const WrapperMethods& TreeMethods(){
        static const WrapperMethods methods{
            {reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&Destroy),
             {ActorReferenceMethods().unknown04[0],ActorReferenceMethods().unknown04[1],ActorReferenceMethods().unknown04[2]},
             reinterpret_cast<decltype(NativeActorReferenceMethods::isClass)>(&IsClass),
             reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&ClassName)},
            reinterpret_cast<decltype(WrapperMethods::query18)>(&Query18),
            reinterpret_cast<decltype(WrapperMethods::load)>(&LoadInto)};
        return methods;
    }
    NativeActorReferenceObject* LoadLod(foundation::FileInput& input,std::uint32_t flags){
        //ReadResourceStream consumed the class word; the shared decoder
        //checks it itself, then consumes the genuine Lod0/drs/MESH stream.
        input.SeekRelative(-4);ResourceInput source(input);
        const auto data=ReadNativeLodSceneData(source,lodClass);
        TextureIds ids(data,GameActorEngineServices::Required().textures,textureResources.PlaceholderFactory());
        auto* value=graph.PrepareNativeLodData(data,flags,ids);
        try{if(!(flags&1u))graph.BuildLodMeshes(*value);}
        catch(...){value->reference.methods->destroy(&value->reference,1);throw;}
        LrcLog("[ACTOR_RESOURCE] File LOD loaded: lods=%d nodes=%u end=%d\n",
            value->lods.count,static_cast<unsigned>(data.NodeCount()),input.Tell());
        return &value->reference;
    }
    void LoadTreeFields(NativeActorSceneWithTree& value,foundation::FileInput& input,std::uint32_t flags){
        ReadTree(value.tree,input);
        auto& engine=GameActorEngineServices::Required();
        auto* scene=engine.ReadResourceStream(input,"<embedded geometry-tree LOD>",lodClass,flags,0);
        if(!scene)throw resources::ResourceError("Geometry tree resource has no original embedded LOD");
        AddActorReference(scene);
        auto* previous=value.scene;
        value.scene=reinterpret_cast<NativeActorSceneResource*>(scene);
        if(previous)ReleaseActorReference(&previous->reference);
    }
    NativeActorReferenceObject* LoadTree(foundation::FileInput& input,std::uint32_t flags){
        auto* value=static_cast<NativeActorSceneWithTree*>(lrc_score_host::scoreAllocator->methods->allocate(
            lrc_score_host::scoreAllocator,sizeof(NativeActorSceneWithTree)));
        if(!value)throw std::bad_alloc();
        try{ConstructActorReference(value->reference);}catch(...){lrc_score_host::releaseAnyMemory(value);throw;}
        value->reference.methods=&TreeMethods().reference;value->scene=nullptr;InitializeActorGeometryTree(value->tree);
        try{LoadTreeFields(*value,input,flags);}catch(...){Destroy(&value->reference,nullptr,1);throw;}
        return &value->reference;
    }
    void Register(){
        if(registered)return;
        if(Active()&&Active()!=this)throw std::logic_error("Another geometry scene resource owner is active");
        auto& table=GameActorEngineServices::Required().state.resourceFactories;
        for(auto* factory:{&lod,&tree}){
            for(int at=0;at<table.count;++at){std::uint32_t id;table.entries[at]->methods->resourceId(table.entries[at],&id);
                if(id==factory->id)throw resources::ResourceError("Duplicate original actor scene resource factory");}
        }
        const auto oldCount=table.count;
        try{for(auto* factory:{&lod,&tree}){
            NativeActorResourceFactory* pointer=factory;
            const auto at=lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),&table.capacity,
                &table.count,table.allocator,table.count,1,sizeof(pointer),&pointer,8);
            if(at<0)throw std::bad_alloc();
        }}catch(...){table.count=oldCount;throw;}
        Active()=this;registered=true;
        LrcLog("[ACTOR_RESOURCE] Registered original LOD and geometry-tree file factories\n");
    }
};
GameActorSceneResources::GameActorSceneResources(GameProcessCarModelVisual& graph,GameProcessTextureResources& textures)
    :state_(std::make_unique<State>(graph,textures)){}
GameActorSceneResources::~GameActorSceneResources(){if(State::Active()==state_.get())State::Active()=nullptr;}
void GameActorSceneResources::Register(){state_->Register();}
}
