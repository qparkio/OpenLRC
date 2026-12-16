#include "GameProcessCityShaderScene.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessShaderMaterials.h"
#include "include/native_dx9_driver_dispatch.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <utility>

namespace lrc::game {
namespace {
namespace dx=dagor_native::dx9;
namespace sh=dagor_native::shaders;
constexpr const char* scenePath="../..\\prog/engine/Shaders\\scene.cpp";
constexpr const char* binaryPath="../..\\prog/engine/Shaders\\scene_binload.cpp";
constexpr std::uint32_t ddsFormat=0x53444400u,hdrFormat=0x52444800u;
[[noreturn]] void Fail(const char* reason) {
    throw resources::ResourceError(std::string("Original city ShaderScene MEMBER DATA: ")+reason);
}
template<class T>T* Reserve(NativeScoreAllocator& allocator) {
    auto* result=static_cast<T*>(allocator.methods->allocate(&allocator,sizeof(T)));
    if(!result)throw std::bad_alloc();
    std::memset(result,0,sizeof(T));return result;
}
template<class T>void ReserveRows(ScoreNativeTable<T>& table,std::size_t count) {
    if(count>std::size_t(std::numeric_limits<std::int32_t>::max())/sizeof(T))Fail("native table size overflow");
    if(count<=std::size_t(table.capacity))return;
    auto* replacement=static_cast<T*>(table.allocator->methods->reallocate(table.allocator,table.entries,count*sizeof(T)));
    if(!replacement)throw std::bad_alloc();
    table.entries=replacement;
    table.capacity=table.allocator->methods->blockSize(table.allocator,replacement)/sizeof(T);
    if(table.capacity<static_cast<std::int32_t>(count))Fail("captured allocator returned a short native table");
}
template<class T>struct HeldRef {
    T* object=nullptr;
    explicit HeldRef(T* value=nullptr):object(value){if(object)AddActorReference(&object->reference);}
    ~HeldRef(){if(object)ReleaseActorReference(&object->reference);}
    HeldRef(const HeldRef&)=delete;
    HeldRef& operator=(const HeldRef&)=delete;
    HeldRef(HeldRef&& from)noexcept:object(from.object){from.object=nullptr;}
    HeldRef& operator=(HeldRef&& from)noexcept {
        if(this!=&from){if(object)ReleaseActorReference(&object->reference);object=from.object;from.object=nullptr;}return *this;
    }
};
//Only actual native methods are read. No semantic Engine DObject is cast here.
template<class Method>Method MaterialMethod(NativeGameShaderMaterial& material,std::size_t offset) {
    Method result=nullptr;
    if(!material.reference.methods)Fail("native material has no original method table");
    std::memcpy(&result,reinterpret_cast<const std::uint8_t*>(material.reference.methods)+offset,sizeof(result));
    if(!result)Fail("native material query slot is absent");return result;
}
std::uint32_t MeshFlags(NativeGameShaderMesh& mesh,std::uint32_t before,sh::ShaderNameRegistry& names) {
    auto flags=before&0xffffff90u;
    if(mesh.first.count)flags|=4u;
    if(mesh.second.count)flags|=8u;
    if(mesh.first.count) {
        auto* material=mesh.first.entries[0].material;
        if(!material)Fail("built first geometry has no genuine material");
        using HasValue=std::uint8_t(__thiscall*)(NativeGameShaderMaterial*,std::int32_t);
        const auto has=MaterialMethod<HasValue>(*material,0x44);
        const auto reflection=sh::FindMaterialShaderName(names,"reflectionTex");
        const auto refraction=sh::FindMaterialShaderName(names,"refractionTex");
        if(has(material,reflection)||has(material,refraction))flags|=0x20u;
    }
    if(flags&8u)flags|=0x40u;
    else {
        const auto atest=sh::FindMaterialShaderName(names,"atest");
        using ReadInt=std::uint8_t(__thiscall*)(NativeGameShaderMaterial*,std::int32_t,std::int32_t*);
        for(std::int32_t at=0;at<mesh.first.count;++at) {
            auto* material=mesh.first.entries[at].material;
            if(!material)Fail("built first geometry has no genuine material");
            std::int32_t value=0;
            if(MaterialMethod<ReadInt>(*material,0x50)(material,atest,&value)&&value){flags|=0x40u;break;}
        }
    }
    if(flags&0xcu)flags|=1u;return flags;
}
void ValidateBuiltMesh(const NativeGameShaderMesh& mesh,const NativeGameShaderMeshData& input) {
    const ScoreNativeTable<NativeGameShaderGeometry>* geometry[2]{&mesh.first,&mesh.second};
    const ScoreNativeTable<NativeGameShaderMeshDataEntry>* source[2]{&input.first,&input.second};
    for(std::size_t group=0;group<2;++group) {
        if(geometry[group]->count!=source[group]->count)Fail("native city GPU build did not provide every serialized geometry row");
        for(std::int32_t at=0;at<geometry[group]->count;++at) {
            const auto& row=geometry[group]->entries[at];
            if(!row.material||!row.element||!row.vertexData||row.vertexData->declaration<0||
               (row.vertexCount>0&&!row.vertexData->vertices)||(row.faceCount>0&&!row.vertexData->indices))
                Fail("native city GPU row lacks its genuine material/element/vertex/index/declaration prerequisite");
        }
    }
}
void ReleaseTexture(dx::TextureResourceRecord*& texture) {
    auto* old=texture;texture=nullptr;
    if(old)old->methods->Release(old); //0065cc0c raw lightmap virtual+04
}
struct TextureLease {
    dx::TextureResourceRecord* texture=nullptr;
    ~TextureLease(){ReleaseTexture(texture);}
};
}

NativeCityDbldEnvelope ReadNativeCityDbldEnvelope(resources::ResourcePackInput& input,std::int32_t entryBytes) {
    const auto begin=input.Tell();
    if(begin<0||entryBytes<12||std::int64_t(begin)+entryBytes>std::numeric_limits<std::int32_t>::max())
        Fail("invalid DBLD1113 entry range");
    NativeCityDbldEnvelope result{};result.beginPosition=begin;result.endPosition=begin+entryBytes;
    try {
        char signature[8];input.Read(signature,8);
        if(std::memcmp(signature,"DBLD1113",8))Fail("entry is not original DBLD1113");
        input.Read(&result.resourceReferences,4);bool textureBlock=false;
        while(input.Tell()<result.endPosition) {
            const auto position=input.Tell();
            if(result.endPosition-position<8)Fail("truncated DBLD tagged block header");
            std::uint32_t bytes=0,tag=0;input.Read(&bytes,4);input.Read(&tag,4);
            if(bytes<4||bytes>std::uint32_t(result.endPosition-position-4))Fail("DBLD tagged block exceeds its entry");
            NativeCityDbldBlock block{tag,position+8,static_cast<std::int32_t>(bytes-4)};
            result.blocks.push_back(block);
            if(tag==0x50585473u) {
                if(textureBlock||block.payloadBytes<4)Fail("duplicate or truncated DBLD sTXP block");
                textureBlock=true;std::uint32_t count=0;input.Read(&count,4);
                if(count>std::uint32_t(block.payloadBytes-4)/4)Fail("DBLD sTXP count exceeds its block");
                result.textureIndices.resize(count);if(count)input.Read(result.textureIndices.data(),static_cast<std::int32_t>(count*4));
            }
            input.SeekTo(position+4+static_cast<std::int32_t>(bytes));
        }
        return result;
    }catch(...){try{input.SeekTo(begin);}catch(...){}throw;}
}

struct GameProcessCityShaderScene::State {
    struct Graph {
        GameProcessFoundation& foundation;
        NativeScoreAllocator* score;
        NativeCityShaderSceneMemberData* native=nullptr;
        std::vector<HeldRef<NativeGameGlobalVertexDataSource>> sources;
        std::vector<HeldRef<NativeGameGlobalVertexData>> gpuSources;
        std::vector<NativeGameShaderMeshData*> inputs;
        std::vector<CitySceneLightmapData> lightmapData;
        std::vector<std::uint8_t> shadowSerialized;
        std::uint32_t version=0,lightmapFormat=0;
        bool meshesBuilt=false,lightmapsLoaded=false;
        Graph(GameProcessFoundation& f,NativeGameMaterialElementProgress* progress)
            :foundation(f),score(f.Bridge().RequiredScoreAllocator()) {
            auto* defaults=f.Bridge().RequiredDefaultAllocator();
            native=Reserve<NativeCityShaderSceneMemberData>(*score);
            native->objects.initialize(score);native->lightmaps.initialize(score);
            native->decalObjects.initialize(score);native->progress=progress;
            native->shadowGroups.initialize(defaults);native->shadowData50.initialize(score);
            native->shadowGeometry.initialize(score);native->decalIndices8C[0]=native->decalIndices8C[1]=-1;
            native->dataAC.initialize(score);native->objectIndicesFlags05.initialize(score);
            native->objectOpacity.initialize(score);
            //No vtable, decal00663f68, canonical global name assignment or
            //native feature-flag change: this is explicitly member DATA.
        }
        ~Graph() {
            if(!native)return;
            for(std::int32_t at=0;at<native->lightmaps.count;++at)ReleaseTexture(native->lightmaps.entries[at]);
            for(std::int32_t at=0;at<native->objects.count;++at) {
                auto& object=native->objects.entries[at];
                if(object.mesh){DestroyGameShaderMesh(object.mesh);foundation.Bridge().ReleaseAnyMemory(object.mesh);object.mesh=nullptr;}
                if(object.name){score->methods->release(score,object.name);object.name=nullptr;}
                if(object.primaryMaterial){ReleaseGameShaderMaterial(object.primaryMaterial);object.primaryMaterial=nullptr;}
            }
            for(auto* input:inputs){DestroyGameShaderMeshData(input);foundation.Bridge().ReleaseAnyMemory(input);}
            inputs.clear();gpuSources.clear();sources.clear();
            native->objectOpacity.release();native->objectIndicesFlags05.release();native->dataAC.release();
            native->shadowGeometry.release();native->shadowData50.release();native->shadowGroups.release();
            native->decalObjects.release();native->lightmaps.release();native->objects.release();
            score->methods->release(score,native);native=nullptr;
            //Full0065cc0c's decal, collision/shadow and RSCN cleanup are not
            //claimed here: this graph never constructs those missing owners.
        }
    };
    GameProcessFoundation& foundation;GameProcessShaderLibrary& library;
    GameProcessShaderMaterials& materials;GameProcessCitySceneData& source;
    GameNativeVertexDataServices& vertices;GameShaderMeshServices& meshes;
    resources::ResourceLoadingRuntime& loading;NativeGameMaterialElementProgress* progress;
    std::unique_ptr<Graph> graph;
    State(GameProcessFoundation& f,GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,
        GameProcessCitySceneData& data,GameNativeVertexDataServices& v,GameShaderMeshServices& mesh,
        resources::ResourceLoadingRuntime& callback,NativeGameMaterialElementProgress* p)
        :foundation(f),library(l),materials(m),source(data),vertices(v),meshes(mesh),loading(callback),progress(p){}
    void RequireOwners() {
        if(!library.Loaded()||&GameNativeVertexDataServices::Required()!=&vertices||&GameShaderMeshServices::Required()!=&meshes||
           &GameShaderMaterialServices::Required()!=&materials.Materials()||&vertices.foundation!=&foundation.Bridge()||
           &meshes.foundation!=&foundation.Bridge()||&materials.Materials().foundation!=&foundation.Bridge()||
           &materials.Materials().driver!=&vertices.declarations.driver||&materials.Materials().driver!=&meshes.declarations.driver)
            Fail("the canonical live foundation/shader/material/vertex/mesh owners and SAME driver cell are required");
    }
    dx::InitializingDriver& RequireDriver() {
        RequireOwners();auto* driver=materials.Materials().driver;
        if(!driver||!dx::Methods(*driver).GetDriverDevice||!dx::Methods(*driver).GetDriverDevice(driver))
            Fail("the live process native DX9 device is required before GPU mutation");
        return *driver;
    }
    Graph& RequiredGraph(){if(!graph)Fail("no prepared native member DATA");return *graph;}
    void Step(const char* path,std::int32_t line) {
        if(progress){if(!progress->methods||!progress->methods->step)Fail("borrowed native loading progress slot is absent");progress->methods->step(progress,path,line);}
        else resources::SetResourceLoadingSource(loading,path,line);
    }
    void Pump(){resources::WaitForResourceLoading(loading,0);}
    struct VertexFactory:NativeGameMeshVertexFactory {
        State& owner;Graph& graph;std::vector<HeldRef<NativeGameGlobalVertexData>> built;
        VertexFactory(State& s,Graph& g):owner(s),graph(g),built(g.sources.size()){methods=&Methods();}
        static NativeGameGlobalVertexData* __fastcall Acquire(NativeGameMeshVertexFactory* base,void*,
            NativeGameGlobalVertexDataSource* source,std::int32_t sourceIndex) {
            auto& self=*static_cast<VertexFactory*>(base);
            if(sourceIndex<0||std::size_t(sourceIndex)>=self.graph.sources.size()||self.graph.sources[sourceIndex].object!=source)
                Fail("native0065c3e8 vertex factory received an invalid source/index pair");
            auto& slot=self.built[sourceIndex];if(slot.object)return slot.object;
            auto* data=Reserve<NativeGameGlobalVertexData>(*self.owner.foundation.Bridge().RequiredScoreAllocator());
            try{ConstructGameGlobalVertexData(data);}catch(...){self.owner.foundation.Bridge().ReleaseAnyMemory(data);throw;}
            HeldRef<NativeGameGlobalVertexData> held(data);
            UploadGameGlobalVertexData(data,nullptr,source,self.owner.progress);
            slot=std::move(held);return slot.object; //0064c4c4 retains the borrowed genuine reference
        }
        static const NativeGameMeshVertexFactoryMethods& Methods() {
            static const NativeGameMeshVertexFactoryMethods table{
                reinterpret_cast<decltype(NativeGameMeshVertexFactoryMethods::acquire)>(&Acquire)};
            return table;
        }
    };
};

GameProcessCityShaderScene::GameProcessCityShaderScene(GameProcessFoundation& f,GameProcessShaderLibrary& l,
    GameProcessShaderMaterials& m,GameProcessCitySceneData& data,GameNativeVertexDataServices& v,
    GameShaderMeshServices& mesh,resources::ResourceLoadingRuntime& callback,NativeGameMaterialElementProgress* progress)
    :state_(std::make_unique<State>(f,l,m,data,v,mesh,callback,progress)){}
GameProcessCityShaderScene::~GameProcessCityShaderScene(){Clear();}
void GameProcessCityShaderScene::PrepareNativeGraphData() {
    auto& s=*state_;s.RequireOwners();const auto& data=s.source.Data();data.Validate();
    auto graph=std::make_unique<State::Graph>(s.foundation,s.progress);
    graph->version=data.version;graph->lightmapFormat=data.lightmapFormat;
    graph->lightmapData=data.lightmaps;graph->shadowSerialized=data.shadowSerialized;
    auto& native=*graph->native;
    ReserveRows(native.objects,data.objects.size());ReserveRows(native.objectOpacity,data.objects.size());
    ReserveRows(native.objectIndicesFlags05,data.objects.size());ReserveRows(native.lightmaps,data.lightmaps.size());
    for(std::size_t at=0;at<data.lightmaps.size();++at)native.lightmaps.entries[native.lightmaps.count++]=nullptr;
    graph->sources.reserve(data.vertices.size());graph->inputs.reserve(data.objects.size());
    for(std::size_t at=0;at<data.vertices.size();++at)graph->sources.emplace_back(&s.source.VertexSource(at));
    for(std::size_t at=0;at<data.objects.size();++at) {
        const auto& from=data.objects[at];
        auto& object=native.objects.entries[native.objects.count++];std::memset(&object,0,sizeof(object));
        object.center=from.center;object.radius=from.radius;object.radiusSquared=from.radius*from.radius;
        object.bounds=from.bounds;object.shadowRadius=from.shadowRadius;object.lod=from.lod;object.flags=from.flags;
        if(from.name.size()>std::size_t(std::numeric_limits<std::int32_t>::max())-1)Fail("native object name is too long");
        object.name=static_cast<char*>(graph->score->methods->allocate(graph->score,from.name.size()+1));
        if(!object.name)throw std::bad_alloc();std::memcpy(object.name,from.name.c_str(),from.name.size()+1);
        if(object.flags&5u)native.objectIndicesFlags05.entries[native.objectIndicesFlags05.count++]=static_cast<std::int32_t>(at);
        native.objectOpacity.entries[native.objectOpacity.count++]=1.0f;
        const auto& old=s.source.MeshInput(at);
        auto* input=Reserve<NativeGameShaderMeshData>(*s.foundation.Bridge().RequiredDefaultAllocator());
        try{ConstructGameShaderMeshData(input);}catch(...){s.foundation.Bridge().ReleaseAnyMemory(input);throw;}
        try {
            auto copy=[](ScoreNativeTable<NativeGameShaderMeshDataEntry>& to,const ScoreNativeTable<NativeGameShaderMeshDataEntry>& source) {
                ReserveRows(to,source.count);
                for(std::int32_t row=0;row<source.count;++row) {
                    auto& entry=to.entries[to.count];entry=source.entries[row];
                    if(!entry.material||!entry.source)Fail("native city input row lacks its required material/source");
                    AddActorReference(&entry.material->reference);AddActorReference(&entry.source->reference);++to.count;
                }
            };
            copy(input->first,old.first);copy(input->second,old.second);graph->inputs.push_back(input);
        }catch(...){DestroyGameShaderMeshData(input);s.foundation.Bridge().ReleaseAnyMemory(input);throw;}
        //00897621..008976a0 does this ONLY when strncmp(name,"efield",6)==0.
        if(!std::strncmp(object.name,"efield",6)) {
            const auto& rows=input->first.count?input->first:input->second;
            if(rows.count){object.primaryMaterial=rows.entries[0].material;AddGameShaderMaterialReference(object.primaryMaterial);}
        }
        s.Step(binaryPath,0x160);
    }
    s.graph=std::move(graph);
}
void GameProcessCityShaderScene::BuildMeshes() {
    auto& s=*state_;auto& graph=s.RequiredGraph();s.RequireDriver();
    if(graph.meshesBuilt)return;
    struct Meshes {
        GameProcessFoundation& foundation;std::vector<NativeGameShaderMesh*> values;
        explicit Meshes(GameProcessFoundation& f):foundation(f){}
        ~Meshes(){for(auto* mesh:values)if(mesh){DestroyGameShaderMesh(mesh);foundation.Bridge().ReleaseAnyMemory(mesh);}}
    } result(s.foundation);
    result.values.reserve(graph.inputs.size());std::vector<std::uint32_t> flags;flags.reserve(graph.inputs.size());
    State::VertexFactory factory(s,graph);bool reflections=false;
    for(std::size_t at=0;at<graph.inputs.size();++at) {
        auto* mesh=Reserve<NativeGameShaderMesh>(*s.foundation.Bridge().RequiredScoreAllocator());
        mesh->first.initialize(s.foundation.Bridge().RequiredDefaultAllocator());
        mesh->second.initialize(s.foundation.Bridge().RequiredDefaultAllocator());result.values.push_back(mesh);
        auto& object=graph.native->objects.entries[at];s.Step(binaryPath,0x183);
        BuildGameShaderMeshWithFactory(mesh,nullptr,graph.inputs[at],nullptr,object.name,&factory,s.progress);
        ValidateBuiltMesh(*mesh,*graph.inputs[at]);
        const auto value=MeshFlags(*mesh,object.renderFlags,s.library.Names());flags.push_back(value);
        reflections=reflections||bool(value&0x20u);s.Step(binaryPath,0x194);
        if((at&15u)==0)s.Pump();
    }
    for(std::size_t at=0;at<result.values.size();++at) {
        graph.native->objects.entries[at].mesh=result.values[at];result.values[at]=nullptr;
        graph.native->objects.entries[at].renderFlags=flags[at];
    }
    graph.gpuSources=std::move(factory.built);graph.native->hasReflectionOrRefraction=reflections?1:0;
    graph.meshesBuilt=true;
}
void GameProcessCityShaderScene::LoadEmbeddedLightmaps() {
    auto& s=*state_;auto& graph=s.RequiredGraph();auto& driver=s.RequireDriver();
    if(graph.lightmapsLoaded)return;
    if((graph.version!=0x20051221u&&!(graph.version==0&&graph.lightmapData.empty()))||(graph.lightmapFormat!=ddsFormat&&graph.lightmapFormat!=hdrFormat))
        Fail("embedded lightmap leaf requires the real DDS/HDR20051221 branch");
    if(!dx::Methods(driver).CreateTextureDds)Fail("original driver DDS slot+4c is absent");
    struct Textures {
        std::vector<dx::TextureResourceRecord*> values;
        ~Textures(){for(auto*& texture:values)ReleaseTexture(texture);}
    } result;result.values.reserve(graph.lightmapData.size());
    s.Pump();s.Step(scenePath,0x3c8);
    for(const auto& data:graph.lightmapData) {
        if(data.dds.size()!=data.decodedBytes||data.dds.size()<128||data.dds.size()>std::numeric_limits<std::uint32_t>::max()||
           std::memcmp(data.dds.data(),"DDS ",4))Fail("embedded DDS DATA does not match the exact decoded payload");
        TextureLease lease;s.Pump();
        s.Step(scenePath,graph.lightmapFormat==hdrFormat?0x472:0x42f);
        lease.texture=dx::Methods(driver).CreateTextureDds(&driver,data.dds.data(),static_cast<std::uint32_t>(data.dds.size()),0x4f0u,1,0);
        s.Step(scenePath,graph.lightmapFormat==hdrFormat?0x476:0x432);
        if(!lease.texture)Fail("original driver returned null for an embedded lightmap DDS");
        const auto* methods=reinterpret_cast<const dx::TextureCommonMethods*>(lease.texture->methods);
        if(!methods||!methods->Release||!methods->ResourceType||!methods->PreLoad||(graph.lightmapFormat==hdrFormat&&!methods->SetFilter))
            Fail("native embedded texture lacks required+04/+08/+0c/+28 slots");
        if(graph.lightmapFormat==hdrFormat){s.Pump();s.Step(scenePath,0x47f);}
        methods->PreLoad(lease.texture);
        if(graph.lightmapFormat==hdrFormat)methods->SetFilter(lease.texture,2);
        if(methods->ResourceType(lease.texture)!=static_cast<std::uint32_t>(dx::TextureResourceKind::Texture2D))
            Fail("embedded DDS produced a non-2D resource; raw ShaderScene+14 requires type0");
        result.values.push_back(lease.texture);lease.texture=nullptr;
        s.Pump();s.Step(scenePath,graph.lightmapFormat==hdrFormat?0x48f:0x438);
    }
    for(std::size_t at=0;at<result.values.size();++at) {
        graph.native->lightmaps.entries[at]=result.values[at];result.values[at]=nullptr;
    }
    graph.lightmapsLoaded=true;
}
void GameProcessCityShaderScene::Clear(){state_->graph.reset();}
bool GameProcessCityShaderScene::Prepared()const noexcept{return state_->graph!=nullptr;}
bool GameProcessCityShaderScene::MeshesBuilt()const noexcept{return state_->graph&&state_->graph->meshesBuilt;}
bool GameProcessCityShaderScene::LightmapsLoaded()const noexcept{return state_->graph&&state_->graph->lightmapsLoaded;}
const NativeCityShaderSceneMemberData& GameProcessCityShaderScene::Data()const {if(!Prepared())Fail("no prepared native member DATA");return *state_->graph->native;}
const NativeCitySceneObjectData& GameProcessCityShaderScene::Object(std::size_t at)const {
    const auto& data=Data();if(at>=std::size_t(data.objects.count))throw std::out_of_range("native city object");return data.objects.entries[at];
}
NativeGameShaderMeshData& GameProcessCityShaderScene::MeshInput(std::size_t at)const {Data();return *state_->graph->inputs.at(at);}
dx::TextureResourceRecord* GameProcessCityShaderScene::Lightmap(std::size_t at)const {
    const auto& data=Data();if(at>=std::size_t(data.lightmaps.count))throw std::out_of_range("native city lightmap");return data.lightmaps.entries[at];
}
const std::vector<std::uint8_t>& GameProcessCityShaderScene::ShadowSerialized()const {Data();return state_->graph->shadowSerialized;}
std::size_t GameProcessCityShaderScene::RetainedVertexSources()const noexcept{return state_->graph?state_->graph->sources.size():0;}
std::size_t GameProcessCityShaderScene::BuiltVertexData()const noexcept {
    if(!state_->graph)return 0;std::size_t count=0;for(const auto& source:state_->graph->gpuSources)if(source.object)++count;return count;
}
}
