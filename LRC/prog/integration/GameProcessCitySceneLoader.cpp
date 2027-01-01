#include "GameProcessCitySceneLoader.h"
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
constexpr const char* binaryPath="../..\\prog/engine/Shaders\\scene_binload.cpp";
constexpr const char* scenePath="../..\\prog/engine/Shaders\\scene.cpp";
constexpr std::uint32_t rscnTag=0x4e435352u,ddsTag=0x53444400u,hdrTag=0x52444800u;
[[noreturn]] void Fail(const char* message){throw resources::ResourceError(std::string("Original binary city scene READ/member loader: ")+message);}
const NativeCitySceneObjectGetterMethods& GetterMethods(){
    static const NativeCitySceneObjectGetterMethods value{
        reinterpret_cast<decltype(NativeCitySceneObjectGetterMethods::material)>(&GetNativeCitySceneMaterial),
        reinterpret_cast<decltype(NativeCitySceneObjectGetterMethods::source)>(&GetNativeBinaryCitySceneSource)};
    return value;
}
const NativeCitySceneTextureResolverMethods& TextureMethods(){
    static const NativeCitySceneTextureResolverMethods value{
        reinterpret_cast<decltype(NativeCitySceneTextureResolverMethods::resolve)>(&ResolveNativeCitySceneTexture)};
    return value;
}
NativeCitySceneLoadCallbackMemberData& LoadCB(NativeCitySceneObjectGetter* value){
    if(!value||value->methods!=&GetterMethods())Fail("the genuine two-slot LoadCB material/source getter is absent");
    return *reinterpret_cast<NativeCitySceneLoadCallbackMemberData*>(value);
}
template<class T>T* Reserve(NativeScoreAllocator& allocator){
    auto* result=static_cast<T*>(allocator.methods->allocate(&allocator,sizeof(T)));
    if(!result)throw std::bad_alloc();std::memset(result,0,sizeof(T));return result;
}
template<class T>void ReserveRows(ScoreNativeTable<T>& table,std::size_t count){
    if(count>std::size_t(std::numeric_limits<std::int32_t>::max())/sizeof(T))Fail("native table size overflow");
    if(count<=std::size_t(table.capacity))return;
    auto* data=static_cast<T*>(table.allocator->methods->reallocate(table.allocator,table.entries,count*sizeof(T)));
    if(!data)throw std::bad_alloc();
    table.entries=data;table.capacity=table.allocator->methods->blockSize(table.allocator,data)/sizeof(T);
    if(table.capacity<static_cast<std::int32_t>(count))Fail("captured allocator returned a short native table");
}
template<class T>void ReleaseRef(T*& slot){auto* old=slot;slot=nullptr;if(old)ReleaseActorReference(&old->reference);}
template<class T>void AssignRef(T*& slot,T* value){
    //0064BF70: real local Ptr, assignment Ptr, old release, local release.
    if(value)AddActorReference(&value->reference);
    auto* old=slot;slot=value;if(value)AddActorReference(&value->reference);
    if(old)ReleaseActorReference(&old->reference);
    if(value)ReleaseActorReference(&value->reference);
}
void ResizeInputRows(ScoreNativeTable<NativeGameShaderMeshDataEntry>& table,std::int32_t count){
    if(count<0)Fail("negative serialized native mesh row count");
    ReserveRows(table,static_cast<std::size_t>(count));
    if(count>table.count){
        for(auto at=table.count;at<count;++at){
            auto& row=table.entries[at];std::memset(&row,0,sizeof(row));
            row.sourceIndex=row.firstVertex=row.firstFace=-1;
        }
    }else{
        for(auto at=count;at<table.count;++at){auto& row=table.entries[at];ReleaseRef(row.source);ReleaseRef(row.material);}
    }
    table.count=count;
}
void Read(NativeGameVertexDataInput* input,void* target,std::int32_t count){
    if(!input||!input->methods||!input->methods->read)Fail("the explicit native read+04 adapter is absent");
    input->methods->read(input,target,count);
}
struct NativeInputAdapter:NativeGameVertexDataInput {
    foundation::ByteInput& input;
    explicit NativeInputAdapter(foundation::ByteInput& value):input(value){methods=&Methods();}
    static void __fastcall ReadBytes(NativeGameVertexDataInput* self,void*,void* target,std::int32_t count){
        static_cast<NativeInputAdapter*>(self)->input.Read(target,count);
    }
    static const NativeGameVertexDataInputMethods& Methods(){
        static const NativeGameVertexDataInputMethods table{0,
            reinterpret_cast<decltype(NativeGameVertexDataInputMethods::read)>(&ReadBytes)};
        return table;
    }
};
class MaterialBytes final:public sh::MaterialInput {
    foundation::MemoryInput input;
public:
    explicit MaterialBytes(const std::vector<std::uint8_t>& bytes)
        :input(bytes.data(),static_cast<std::int32_t>(bytes.size())){}
    void Read(void* target,std::int32_t count)override{input.Read(target,count);}
    std::int32_t Position()override{return input.Tell();}
};
class NativeTextureResolver final:public sh::MaterialTextureResolver {
    NativeCitySceneTextureResolver& native;
public:
    explicit NativeTextureResolver(NativeCitySceneTextureResolver& value):native(value){}
    std::int32_t Resolve(std::int32_t value)override{return native.methods->resolve(&native,value);}
};
void ReleaseTexture(dx::TextureResourceRecord*& slot){auto* old=slot;slot=nullptr;if(old)old->methods->Release(old);}
template<class Method>Method MaterialMethod(NativeGameShaderMaterial& material,std::size_t offset){
    Method value=nullptr;
    if(!material.reference.methods)Fail("native material method table is absent");
    std::memcpy(&value,reinterpret_cast<const std::uint8_t*>(material.reference.methods)+offset,sizeof(value));
    if(!value)Fail("required original material query slot is absent");return value;
}
std::uint32_t BuiltFlags(NativeGameShaderMesh& mesh,std::uint32_t before,sh::ShaderNameRegistry& names){
    auto result=before&0xffffff90u;
    if(mesh.first.count)result|=4;if(mesh.second.count)result|=8;
    if(mesh.first.count){
        auto* material=mesh.first.entries[0].material;
        if(!material)Fail("built first geometry has no native material");
        using Has=std::uint8_t(__thiscall*)(NativeGameShaderMaterial*,std::int32_t);
        const auto has=MaterialMethod<Has>(*material,0x44);
        if(has(material,sh::FindMaterialShaderName(names,"reflectionTex"))||
           has(material,sh::FindMaterialShaderName(names,"refractionTex")))result|=0x20;
    }
    if(result&8)result|=0x40;
    else{
        using ReadInt=std::uint8_t(__thiscall*)(NativeGameShaderMaterial*,std::int32_t,std::int32_t*);
        const auto atest=sh::FindMaterialShaderName(names,"atest");
        for(std::int32_t at=0;at<mesh.first.count;++at){
            auto* material=mesh.first.entries[at].material;std::int32_t value=0;
            if(!material)Fail("built first geometry has no native material");
            if(MaterialMethod<ReadInt>(*material,0x50)(material,atest,&value)&&value){result|=0x40;break;}
        }
    }
    if(result&0xc)result|=1;return result;
}
void ValidateBuiltMesh(const NativeGameShaderMesh& mesh,const NativeGameShaderMeshData& input){
    const ScoreNativeTable<NativeGameShaderGeometry>* groups[]{&mesh.first,&mesh.second};
    const ScoreNativeTable<NativeGameShaderMeshDataEntry>* sources[]{&input.first,&input.second};
    for(unsigned group=0;group<2;++group){
        if(groups[group]->count!=sources[group]->count)Fail("GPU build omitted serialized native geometry rows");
        for(std::int32_t at=0;at<groups[group]->count;++at){
            const auto& row=groups[group]->entries[at];
            if(!row.material||!row.element||!row.vertexData||row.vertexData->declaration<0||
               (row.vertexCount>0&&!row.vertexData->vertices)||(row.faceCount>0&&!row.vertexData->indices))
                Fail("GPU row lacks its real material/element/GVD/declaration/buffers");
        }
    }
}
}

NativeGameShaderMaterial* __fastcall GetNativeCitySceneMaterial(NativeCitySceneObjectGetter* self,void*,std::int32_t index){
    auto& table=LoadCB(self).vertex.materialReferences;
    return index>=0&&index<table.count?table.entries[index]:nullptr;
}
NativeGameGlobalVertexDataSource* __fastcall GetNativeBinaryCitySceneSource(NativeCitySceneObjectGetter* self,void*,std::int32_t index){
    auto& data=LoadCB(self).vertex;
    if(index<0||index>=data.sources.count){
        auto& diagnostics=GameFoundationBridge::Required().Diagnostics();diagnostics.SetContext(binaryPath,0x7a);
        diagnostics.FatalWithShutdown("Invalid global vertex data index (%d, vdata.count=%d) while loading '%s'",
            index,data.sources.count,data.diagnosticFilename);
        Fail("source getter index exceeds the genuine native table");
    }
    return data.sources.entries[index];
}
std::int32_t __fastcall ResolveNativeCitySceneTexture(NativeCitySceneTextureResolver* self,void*,std::int32_t index){
    if(!self||self->methods!=&TextureMethods())Fail("native texture-index resolver is absent");
    const auto* base=reinterpret_cast<const std::uint8_t*>(self)-4;
    const auto& data=reinterpret_cast<const NativeCitySceneLoadCallbackMemberData*>(base)->vertex.scratch;
    if(index<0||index>=data.count)return -1;
    std::int32_t result;std::memcpy(&result,data.entries+static_cast<std::size_t>(index)*4,4);return result;
}
void __fastcall ReadNativeCityShaderMeshRow(NativeGameShaderMeshDataEntry* row,void*,
    NativeGameVertexDataInput* input,NativeCitySceneObjectGetter* objects){
    if(!row||!objects||!objects->methods||!objects->methods->material||!objects->methods->source)Fail("native mesh row/getter is absent");
    std::int32_t materialIndex;Read(input,&materialIndex,4);
    AssignRef(row->material,objects->methods->material(objects,materialIndex));
    Read(input,&row->sourceIndex,4);AssignRef(row->source,objects->methods->source(objects,row->sourceIndex));
    Read(input,&row->sequence,4);Read(input,&row->firstVertex,4);Read(input,&row->vertexCount,4);
    Read(input,&row->firstFace,4);Read(input,&row->faceCount,4);
}
void __fastcall ReadNativeCityShaderMeshInput(NativeGameShaderMeshData* mesh,void*,
    NativeGameVertexDataInput* input,NativeCitySceneObjectGetter* objects){
    if(!mesh)Fail("native mesh input is absent");
    auto& scratch=GameNativeVertexDataServices::Required().state.serializedCount;
    for(auto* table:{&mesh->first,&mesh->second}){
        Read(input,&scratch,4);const auto count=scratch;ResizeInputRows(*table,count);
        for(std::int32_t at=0;at<count;++at)ReadNativeCityShaderMeshRow(&table->entries[at],nullptr,input,objects);
    }
}
void ReadNativeCityShaderMeshInput(NativeGameShaderMeshData& mesh,foundation::ByteInput& input,
    NativeCitySceneObjectGetter& objects){NativeInputAdapter reader(input);ReadNativeCityShaderMeshInput(&mesh,nullptr,&reader,&objects);}

struct GameProcessCitySceneLoader::State {
    GameProcessFoundation& foundation;GameProcessShaderLibrary& library;GameProcessShaderMaterials& materials;
    GameProcessSceneMaterialCache& cache;GameNativeVertexDataServices& vertices;GameShaderMeshServices& meshes;
    resources::ResourceLoadingRuntime& loading;NativeGameMaterialElementProgress& progress;foundation::ZlibWorkspace& workspace;
    struct Graph {
        State& owner;NativeScoreAllocator* score;NativeCityShaderSceneMemberData* native=nullptr;
        NativeCitySceneLoadCallbackMemberData load{};CityShaderSceneData serialized;std::string diagnosticName;
        std::vector<NativeGameShaderMeshData*> inputs;std::vector<std::int32_t> preloadReferences;
        bool texturesPreloaded=false,meshesBuilt=false,lightmapsLoaded=false;
        Graph(State& s,const char* name):owner(s),score(s.foundation.Bridge().RequiredScoreAllocator()),diagnosticName(name){
            InitializeNativeCityVertexFactoryMembers(load.vertex,s.foundation.Bridge(),s.progress,
                NativeCityVertexFactoryKind::BinaryScene,diagnosticName.c_str());
            load.objects.methods=&GetterMethods();load.textures.methods=&TextureMethods();
            native=Reserve<NativeCityShaderSceneMemberData>(*score);
            auto* defaults=s.foundation.Bridge().RequiredDefaultAllocator();
            native->objects.initialize(score);native->lightmaps.initialize(score);native->decalObjects.initialize(score);
            native->progress=&s.progress;native->shadowGroups.initialize(defaults);native->shadowData50.initialize(score);
            native->shadowGeometry.initialize(score);native->decalIndices8C[0]=native->decalIndices8C[1]=-1;
            native->dataAC.initialize(score);native->objectIndicesFlags05.initialize(score);native->objectOpacity.initialize(score);
        }
        void ClearUploadCache(){for(std::int32_t at=0;at<load.vertex.vertexData.count;++at)ReleaseRef(load.vertex.vertexData.entries[at]);}
        void ReleasePreloadReferences(bool progress=false){
            while(!preloadReferences.empty()){
                const auto id=preloadReferences.back();preloadReferences.pop_back();
                resources::ReleaseManagedTexture(owner.materials.Materials().textures,id,0);
                if(progress)owner.Step(binaryPath,0x19e);
            }
        }
        void PreloadRetainedTextures(){ //00897BEC..00897C1D,after reverse release
            auto& textures=owner.materials.Materials().textures;const auto& ids=load.vertex.scratch;
            for(std::int32_t at=ids.count;at-->0;){
                std::int32_t id;std::memcpy(&id,ids.entries+static_cast<std::size_t>(at)*4,4);
                if(resources::ManagedTextureReferenceCount(textures,id)>0){
                    auto* texture=reinterpret_cast<dx::TextureResourceRecord*>(resources::GetManagedTexture(textures,id,0));
                    if(!texture)Fail("retained managed texture has no genuine native resource for PreLoad");
                    const auto* methods=reinterpret_cast<const dx::TextureCommonMethods*>(texture->methods);
                    if(!methods||!methods->PreLoad)Fail("retained managed resource has no native PreLoad slot");
                    methods->PreLoad(texture);owner.Step(binaryPath,0x1a6);
                }
            }
        }
        ~Graph(){
            load.objects.methods=nullptr;load.textures.methods=nullptr;load.vertex.factory.methods=nullptr;
            if(native){
                for(std::int32_t at=0;at<native->lightmaps.count;++at)ReleaseTexture(native->lightmaps.entries[at]);
                for(std::int32_t at=0;at<native->objects.count;++at){
                    auto& object=native->objects.entries[at];
                    if(object.mesh){DestroyGameShaderMesh(object.mesh);owner.foundation.Bridge().ReleaseAnyMemory(object.mesh);object.mesh=nullptr;}
                    if(object.name){score->methods->release(score,object.name);object.name=nullptr;}ReleaseRef(object.primaryMaterial);
                }
            }
            for(auto* input:inputs){DestroyGameShaderMeshData(input);owner.foundation.Bridge().ReleaseAnyMemory(input);}inputs.clear();
            ReleasePreloadReferences();
            ClearNativeCityVertexFactoryMembers(load.vertex);
            if(native){
                native->objectOpacity.release();native->objectIndicesFlags05.release();native->dataAC.release();native->shadowGeometry.release();
                native->shadowData50.release();native->shadowGroups.release();native->decalObjects.release();native->lightmaps.release();native->objects.release();
                score->methods->release(score,native);native=nullptr;
            }
            owner.cache.Collect(rscnTag,false); //only cache-exclusive refs; preserves OTHER scene instances
        }
    };
    std::unique_ptr<Graph> graph;
    State(GameProcessFoundation& f,GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,GameProcessSceneMaterialCache& c,
        GameNativeVertexDataServices& v,GameShaderMeshServices& mesh,resources::ResourceLoadingRuntime& callback,
        NativeGameMaterialElementProgress& p,foundation::ZlibWorkspace& z)
        :foundation(f),library(l),materials(m),cache(c),vertices(v),meshes(mesh),loading(callback),progress(p),workspace(z){}
    void RequireOwners(){
        if(!library.Loaded()||&GameProcessSceneMaterialCache::Required()!=&cache||
           &GameNativeVertexDataServices::Required()!=&vertices||&GameShaderMeshServices::Required()!=&meshes||
           &GameShaderMaterialServices::Required()!=&materials.Materials()||&vertices.foundation!=&foundation.Bridge()||
           &meshes.foundation!=&foundation.Bridge()||&materials.Materials().foundation!=&foundation.Bridge()||
           &materials.Materials().driver!=&vertices.declarations.driver||&materials.Materials().driver!=&meshes.declarations.driver||
           !progress.methods||!progress.methods->step)
            Fail("the SAME live canonical cache/shader/material/Actor/vertex/mesh/driver/progress owners are required");
    }
    dx::InitializingDriver& RequireDriver(){
        RequireOwners();auto* driver=materials.Materials().driver;
        if(!driver||!dx::Methods(*driver).GetDriverDevice||!dx::Methods(*driver).GetDriverDevice(driver))Fail("live canonical DX9 is required before GPU mutation");
        return *driver;
    }
    Graph& RequiredGraph(){if(!graph)Fail("no independently prepared scene member data");return *graph;}
    void Step(const char* file,std::int32_t line){progress.methods->step(&progress,file,line);}
    void Pump(){resources::WaitForResourceLoading(loading,0);}
    void Prepare(Graph& result,resources::ResourcePackInput& input,std::int32_t bytes,sh::MaterialTextureResolver* textures){
        Step(binaryPath,0xad);
        result.serialized=ReadNativeCityShaderSceneData(input,bytes,workspace, textures == nullptr);
        const auto& data=result.serialized;auto& cb=result.load;
        // Original full+50 Tab<int> resolves local material index through sTXP
        // BEFORE006750B8. The suffix's frozen raw byte pointer has the SAME
        // native POD header; count/capacity below are explicitly DWORD counts.
        auto& ids=cb.vertex.scratch;const auto count=data.textureIndices.size();
        if(count>std::size_t(std::numeric_limits<std::int32_t>::max())/4)Fail("texture mapping size overflow");
        if(count){
            ids.entries=static_cast<std::uint8_t*>(ids.allocator->methods->allocate(ids.allocator,count*4));
            if(!ids.entries)throw std::bad_alloc();ids.capacity=ids.allocator->methods->blockSize(ids.allocator,ids.entries)/4;
            if(ids.capacity<static_cast<std::int32_t>(count))Fail("short captured texture-index mapping allocation");
            for(const auto packIndex:data.textureIndices){
                std::int32_t id = -1;
                if (textures) id = textures->Resolve(static_cast<int>(packIndex));
                else {
                    const auto& name = data.textureNames.at(packIndex);
                    if (!name.empty()) id = resources::RegisterManagedTextureName(materials.Materials().textures, name.c_str());
                }
                std::memcpy(ids.entries+static_cast<std::size_t>(ids.count)*4,&id,4);++ids.count;
            }
        }
        NativeTextureResolver resolver(cb.textures);ReserveRows(cb.vertex.materialReferences,data.materials.size());
        for(const auto& source:data.materials){
            MaterialBytes bytes(source.serialized);auto* material=cache.Load(bytes,resolver,rscnTag);
            if(!material)Fail("real RSCN material cache could not read a required shader description");
            cb.vertex.materialReferences.entries[cb.vertex.materialReferences.count++]=material;AddGameShaderMaterialReference(material);
            if(bytes.Position()!=static_cast<std::int32_t>(source.serialized.size()))Fail("native material reader did not consume its exact serialized record");
            Step(binaryPath,0xe0);
        }
        ReserveRows(cb.vertex.sources,data.vertices.size());ReserveRows(cb.vertex.vertexData,data.vertices.size());
        for(const auto& source:data.vertices){
            auto* nativeSource=Reserve<NativeGameGlobalVertexDataSource>(*foundation.Bridge().RequiredDefaultAllocator());
            try{ConstructGameGlobalVertexDataSourceAt(nativeSource);}catch(...){foundation.Bridge().ReleaseAnyMemory(nativeSource);throw;}
            AddActorReference(&nativeSource->reference);cb.vertex.sources.entries[cb.vertex.sources.count++]=nativeSource;
            cb.vertex.vertexData.entries[cb.vertex.vertexData.count++]=nullptr;
            foundation::MemoryInput bytes(source.serialized.data(),static_cast<std::int32_t>(source.serialized.size()));
            LoadGameGlobalVertexDataSource(*nativeSource,bytes);
            if(bytes.Tell()!=static_cast<std::int32_t>(source.serialized.size()))Fail("native source reader did not consume its exact serialized record");
        }
        auto& native=*result.native;ReserveRows(native.objects,data.objects.size());ReserveRows(native.objectOpacity,data.objects.size());
        ReserveRows(native.objectIndicesFlags05,data.objects.size());ReserveRows(native.lightmaps,data.lightmaps.size());
        for(std::size_t at=0;at<data.lightmaps.size();++at)native.lightmaps.entries[native.lightmaps.count++]=nullptr;
        result.inputs.reserve(data.objects.size());
        for(std::size_t at=0;at<data.objects.size();++at){
            const auto& from=data.objects[at];auto& object=native.objects.entries[native.objects.count++];std::memset(&object,0,sizeof(object));
            object.center=from.center;object.radius=from.radius;object.radiusSquared=from.radius*from.radius;
            object.bounds=from.bounds;object.shadowRadius=from.shadowRadius;object.lod=from.lod;object.flags=from.flags;
            object.name=static_cast<char*>(result.score->methods->allocate(result.score,from.name.size()+1));
            if(!object.name)throw std::bad_alloc();std::memcpy(object.name,from.name.c_str(),from.name.size()+1);
            if(object.flags&5)native.objectIndicesFlags05.entries[native.objectIndicesFlags05.count++]=static_cast<std::int32_t>(at);
            native.objectOpacity.entries[native.objectOpacity.count++]=1.0f;
            auto* mesh=Reserve<NativeGameShaderMeshData>(*foundation.Bridge().RequiredDefaultAllocator());
            try{ConstructGameShaderMeshData(mesh);}catch(...){foundation.Bridge().ReleaseAnyMemory(mesh);throw;}
            result.inputs.push_back(mesh);
            foundation::MemoryInput stream(from.mesh.serialized.data(),static_cast<std::int32_t>(from.mesh.serialized.size()));
            ReadNativeCityShaderMeshInput(*mesh,stream,cb.objects);
            if(stream.Tell()!=static_cast<std::int32_t>(from.mesh.serialized.size()))Fail("native mesh reader did not consume its exact serialized record");
            if(!std::strncmp(object.name,"efield",6)){
                const auto& rows=mesh->first.count?mesh->first:mesh->second;
                if(rows.count){object.primaryMaterial=rows.entries[0].material;if(object.primaryMaterial)AddGameShaderMaterialReference(object.primaryMaterial);}
            }
            Step(binaryPath,0x160);
        }
    }
};

GameProcessCitySceneLoader::GameProcessCitySceneLoader(GameProcessFoundation& f,GameProcessShaderLibrary& l,
    GameProcessShaderMaterials& m,GameProcessSceneMaterialCache& c,GameNativeVertexDataServices& v,GameShaderMeshServices& mesh,
    resources::ResourceLoadingRuntime& loading,NativeGameMaterialElementProgress& progress,foundation::ZlibWorkspace& workspace)
    :state_(std::make_unique<State>(f,l,m,c,v,mesh,loading,progress,workspace)){}
GameProcessCitySceneLoader::~GameProcessCitySceneLoader(){ClearMembers();}
void GameProcessCitySceneLoader::ReadAndPrepareNativeMembers(resources::ResourcePackInput& input,std::int32_t bytes,
    sh::MaterialTextureResolver& resolver,const char* name){
    auto& s=*state_;s.RequireOwners();if(!name)Fail("diagnostic filename is absent");
    const auto begin=input.Tell();
    try{auto next=std::make_unique<State::Graph>(s,name);s.Prepare(*next,input,bytes,&resolver);s.graph=std::move(next);}
    catch(...){input.SeekTo(begin);throw;}
}
void GameProcessCitySceneLoader::ReadStandalone(resources::ResourcePackInput& input, std::int32_t bytes, const char* name) {
    auto& s = *state_;
    s.RequireOwners();
    const auto begin = input.Tell();
    try {
        auto next = std::make_unique<State::Graph>(s, name);
        s.Prepare(*next, input, bytes, nullptr);
        s.graph = std::move(next);
    } catch (...) {
        input.SeekTo(begin);
        throw;
    }
}
void GameProcessCitySceneLoader::ReadDbldPayload(resources::ResourcePackInput& input,const NativeCityDbldBlock& block,
    sh::MaterialTextureResolver& resolver,const char* name){
    if(block.tag!=0x4e435300u&&block.tag!=0x484e4353u)Fail("DBLD backend requires its actual0SCN/SCNH tag");
    if(block.payloadOffset<0||block.payloadBytes<0||std::int64_t(block.payloadOffset)+block.payloadBytes>std::numeric_limits<std::int32_t>::max())Fail("DBLD payload bounds overflow");
    const auto begin=input.Tell();
    try{input.SeekTo(block.payloadOffset);ReadAndPrepareNativeMembers(input,block.payloadBytes,resolver,name);}
    catch(...){input.SeekTo(begin);throw;}
}
void GameProcessCitySceneLoader::BuildMeshes(){
    auto& s=*state_;auto& graph=s.RequiredGraph();s.RequireDriver();if(graph.meshesBuilt)return;
    struct Pending {
        GameProcessFoundation& foundation;std::vector<NativeGameShaderMesh*> values;
        ~Pending(){for(auto* mesh:values)if(mesh){DestroyGameShaderMesh(mesh);foundation.Bridge().ReleaseAnyMemory(mesh);}}
    } pending{s.foundation,{}};
    pending.values.reserve(graph.inputs.size());std::vector<std::uint32_t> flags;flags.reserve(graph.inputs.size());bool reflections=false;
    try{
        for(std::size_t at=0;at<graph.inputs.size();++at){
            auto* mesh=Reserve<NativeGameShaderMesh>(*s.foundation.Bridge().RequiredScoreAllocator());
            mesh->first.initialize(s.foundation.Bridge().RequiredDefaultAllocator());mesh->second.initialize(s.foundation.Bridge().RequiredDefaultAllocator());pending.values.push_back(mesh);
            auto& object=graph.native->objects.entries[at];s.Step(binaryPath,0x183);
            BuildGameShaderMeshWithFactory(mesh,nullptr,graph.inputs[at],nullptr,object.name,&graph.load.vertex.factory,&s.progress);
            ValidateBuiltMesh(*mesh,*graph.inputs[at]);const auto value=BuiltFlags(*mesh,object.renderFlags,s.library.Names());
            flags.push_back(value);reflections=reflections||bool(value&0x20);s.Step(binaryPath,0x194);if((at&15)==0)s.Pump();
        }
        graph.ReleasePreloadReferences(true);graph.PreloadRetainedTextures();
    }catch(...){graph.ReleasePreloadReferences();graph.ClearUploadCache();throw;} //never retain cache-before-Upload's partial GVD for retry
    for(std::size_t at=0;at<pending.values.size();++at){graph.native->objects.entries[at].mesh=pending.values[at];pending.values[at]=nullptr;graph.native->objects.entries[at].renderFlags=flags[at];}
    graph.native->hasReflectionOrRefraction=reflections?1:0;graph.meshesBuilt=true;
}
void GameProcessCitySceneLoader::PreloadLocalTextures(){
    auto& s=*state_;auto& graph=s.RequiredGraph();s.RequireDriver();if(graph.texturesPreloaded)return;
    const auto& ids=graph.load.vertex.scratch;
    graph.preloadReferences.reserve(ids.count);
    try{for(std::int32_t at=0;at<ids.count;++at){
            std::int32_t id;std::memcpy(&id,ids.entries+static_cast<std::size_t>(at)*4,4);
            if (id < 0) continue;
            s.Step(binaryPath,0xd0);
            if (!resources::AcquireManagedTexture(s.materials.Materials().textures,id,0)) continue;
            graph.preloadReferences.push_back(id);s.Step(binaryPath,0xd3);
        }
    }catch(...){graph.ReleasePreloadReferences();throw;}
    graph.texturesPreloaded=true;
}
void GameProcessCitySceneLoader::LoadEmbeddedLightmaps(){
    auto& s=*state_;auto& graph=s.RequiredGraph();auto& driver=s.RequireDriver();if(graph.lightmapsLoaded)return;
    const auto& data=graph.serialized;
    if (data.lightmaps.empty()) { graph.lightmapsLoaded = true; return; }
    if (!dx::Methods(driver).CreateTextureDds) Fail("the driver has no DDS texture loader");
    struct Pending {std::vector<dx::TextureResourceRecord*> values;~Pending(){for(auto*& item:values)ReleaseTexture(item);}} pending;
    pending.values.reserve(data.lightmaps.size());s.Pump();s.Step(scenePath,0x3c8);
    for(const auto& from:data.lightmaps){
        if(from.dds.size()!=from.decodedBytes||from.dds.size()<128||from.dds.size()>std::numeric_limits<std::uint32_t>::max()||std::memcmp(from.dds.data(),"DDS ",4))Fail("embedded lightmap DDS size/signature differs from actual bytes");
        s.Pump();s.Step(scenePath,data.lightmapFormat==hdrTag?0x472:0x42f);
        auto* texture=dx::Methods(driver).CreateTextureDds(&driver,from.dds.data(),static_cast<std::uint32_t>(from.dds.size()),0x4f0u,1,0);
        if(!texture)Fail("native driver returned null embedded DDS");pending.values.push_back(texture);
        s.Step(scenePath,data.lightmapFormat==hdrTag?0x476:0x432);
        const auto* methods=reinterpret_cast<const dx::TextureCommonMethods*>(texture->methods);
        if(!methods||!methods->Release||!methods->ResourceType||!methods->PreLoad||(data.lightmapFormat==hdrTag&&!methods->SetFilter))Fail("embedded DDS lacks required real native slots");
        if(data.lightmapFormat==hdrTag){s.Pump();s.Step(scenePath,0x47f);}methods->PreLoad(texture);
        if(data.lightmapFormat==hdrTag)methods->SetFilter(texture,2);
        if(methods->ResourceType(texture)!=static_cast<std::uint32_t>(dx::TextureResourceKind::Texture2D))Fail("embedded DDS is not a raw type0 texture");
        s.Pump();s.Step(scenePath,data.lightmapFormat==hdrTag?0x48f:0x438);
    }
    for(std::size_t at=0;at<pending.values.size();++at){graph.native->lightmaps.entries[at]=pending.values[at];pending.values[at]=nullptr;}
    graph.lightmapsLoaded=true;
}
void GameProcessCitySceneLoader::ClearMembers(){state_->graph.reset();}
bool GameProcessCitySceneLoader::MembersPrepared()const noexcept{return state_->graph!=nullptr;}
bool GameProcessCitySceneLoader::LocalTexturesPreloaded()const noexcept{return state_->graph&&state_->graph->texturesPreloaded;}
bool GameProcessCitySceneLoader::MeshesBuilt()const noexcept{return state_->graph&&state_->graph->meshesBuilt;}
bool GameProcessCitySceneLoader::LightmapsLoaded()const noexcept{return state_->graph&&state_->graph->lightmapsLoaded;}
const CityShaderSceneData& GameProcessCitySceneLoader::SerializedData()const{return state_->RequiredGraph().serialized;}
const NativeCityShaderSceneMemberData& GameProcessCitySceneLoader::Members()const{return *state_->RequiredGraph().native;}
const NativeCitySceneLoadCallbackMemberData& GameProcessCitySceneLoader::LoadCallbackMembers()const{return state_->RequiredGraph().load;}
NativeGameShaderMeshData& GameProcessCitySceneLoader::MeshInput(std::size_t at)const{return *state_->RequiredGraph().inputs.at(at);}
dx::TextureResourceRecord* GameProcessCitySceneLoader::Lightmap(std::size_t at)const{
    const auto& data=Members();if(at>=static_cast<std::size_t>(data.lightmaps.count))throw std::out_of_range("native city lightmap");return data.lightmaps.entries[at];
}
std::size_t GameProcessCitySceneLoader::BuiltVertexData()const noexcept{
    if(!state_->graph)return 0;std::size_t count=0;const auto& cache=state_->graph->load.vertex.vertexData;
    for(std::int32_t at=0;at<cache.count;++at)if(cache.entries[at])++count;return count;
}
}
