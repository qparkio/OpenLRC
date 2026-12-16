#include "GameProcessEnvironmentSceneData.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessShaderMaterials.h"
#include "include/native_dx9_driver_dispatch.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <new>
#include <utility>

namespace lrc::game {
namespace {
namespace sh=dagor_native::shaders;
namespace dx=dagor_native::dx9;
constexpr std::uint32_t enviTag=0x49564E45u,rscnTag=0x4E435352u;
constexpr const char* binaryPath="../..\\prog/engine/Shaders\\scene_binload.cpp";
[[noreturn]]void Fail(const char* reason){
    throw resources::ResourceError(std::string("Original ENVI scene DATA: ")+reason);
}
class Cursor final:public foundation::ByteInput {
public:
    const std::vector<std::uint8_t>& bytes;std::size_t position=0;
    explicit Cursor(const std::vector<std::uint8_t>& b):bytes(b){}
    void Read(void* output,std::int32_t count)override{
        if(count<0||std::size_t(count)>bytes.size()-position)Fail("field exceeds its bounded ENVI payload");
        if(count)std::memcpy(output,bytes.data()+position,count);position+=count;
    }
    void Seek(std::size_t to){if(to>bytes.size())Fail("seek exceeds ENVI payload");position=to;}
};
class Reader {
public:
    foundation::ByteInput& input;std::vector<std::uint8_t>* capture=nullptr;
    explicit Reader(foundation::ByteInput& in):input(in){}
    void Read(void* out,std::size_t bytes){
        if(bytes>0x04000000u)Fail("field exceeds finite native byte bound");
        if(bytes)input.Read(out,static_cast<std::int32_t>(bytes));
        if(capture&&bytes){auto* p=static_cast<const std::uint8_t*>(out);capture->insert(capture->end(),p,p+bytes);}
    }
    template<class T>T Word(){T v;Read(&v,sizeof v);return v;}
    std::size_t Count(std::size_t maximum){auto n=Word<std::int32_t>();if(n<0||std::size_t(n)>maximum)Fail("invalid native array count");return n;}
    template<class T>void Array(std::vector<T>& out,std::size_t maximum=0x04000000u){
        out.resize(Count(maximum/sizeof(T)));Read(out.data(),out.size()*sizeof(T));
    }
    std::string Text(){std::string out(Word<std::uint8_t>(),'\0');Read(out.data(),out.size());auto nul=out.find('\0');if(nul!=std::string::npos)out.resize(nul);return out;}
};
struct Capture {
    Reader& reader;
    Capture(Reader& r,std::vector<std::uint8_t>& out):reader(r){if(r.capture)Fail("nested serialized capture");r.capture=&out;}
    ~Capture(){reader.capture=nullptr;}
};
CarModelMaterialData Material(Reader& reader){
    CarModelMaterialData out{};Capture capture(reader,out.serialized);out.shaderClass=reader.Text();
    reader.Read(out.parameterWords.data(),0x44);reader.Read(out.textureIndices.data(),0x20);reader.Read(out.textureOptions.data(),0x20);
    out.descriptorFlags=reader.Word<std::uint16_t>();reader.Read(out.options.data(),3);out.property90=reader.Word<std::uint32_t>();
    reader.Array(out.staticValues,0x100000u);return out;
}
CarModelVertexData Vertex(Reader& reader){
    CarModelVertexData out{};Capture capture(reader,out.serialized);reader.Array(out.vertices);reader.Array(out.indices16);
    out.vertexCount=reader.Word<std::int32_t>();out.property40=reader.Word<std::int32_t>();
    out.property58=reader.Word<std::int32_t>();out.property44=reader.Word<std::int32_t>();reader.Array(out.channels,0x1000u);
    if(out.indices16.empty()&&out.vertexCount>=0xFFFF)reader.Array(out.indices32);return out;
}
CarModelMeshData Mesh(Reader& reader){
    CarModelMeshData out;Capture capture(reader,out.serialized);
    for(auto* rows:{&out.opaque,&out.transparent}){rows->resize(reader.Count(0x10000u));reader.Read(rows->data(),rows->size()*sizeof(CarModelMeshRow));}
    return out;
}
class ZSource final:public foundation::ZlibInputSource {
    Cursor& cursor;
public:
    explicit ZSource(Cursor& c):cursor(c){}
    std::int32_t TryRead(void* out,std::int32_t count)override{
        if(count<0)Fail("negative compressed read");auto n=std::min<std::size_t>(count,cursor.bytes.size()-cursor.position);
        if(!n)Fail("truncated original compressed vertex stream");cursor.Read(out,static_cast<std::int32_t>(n));return static_cast<std::int32_t>(n);
    }
    void SeekRelative(std::int32_t delta)override{auto to=std::int64_t(cursor.position)+delta;if(to<0)Fail("zlib rollback exceeds its source");cursor.Seek(static_cast<std::size_t>(to));}
};
//Same unmodified native zlib1.2.3 heap boundary. On an abandoned stream its
//ordinary destructor omits codec release; this host scope reclaims outstanding
//CRT reservations only, without rewriting the decoder or duplicating workspace.
struct CodecHeap {
    std::vector<void*> allocations;
    ~CodecHeap(){for(auto* p:allocations)std::free(p);}
    static void* Allocate(void* context,std::uint32_t bytes){
        auto& heap=*static_cast<CodecHeap*>(context);auto* p=std::malloc(bytes);
        if(p)try{heap.allocations.push_back(p);}catch(...){std::free(p);return nullptr;}return p;
    }
    static void Release(void* context,void* p){
        auto& list=static_cast<CodecHeap*>(context)->allocations;auto it=std::find(list.begin(),list.end(),p);
        if(it!=list.end())list.erase(it);std::free(p);
    }
};
struct ZProgress final:foundation::ZlibProgress {
    foundation::ZlibInput* stream=nullptr;unsigned stalled=0;std::uint32_t lastIn=0,lastOut=0;
    void OnProgress(const char*,std::int32_t)override{
        if(!stream)return;auto s=stream->State();if(!s.initialized||!s.availableOut){stalled=0;return;}
        if(s.totalIn==lastIn&&s.totalOut==lastOut){if(++stalled>=3)Fail("compressed vertex reader stopped making progress");}else stalled=0;
        lastIn=s.totalIn;lastOut=s.totalOut;
    }
};
struct WorkspaceGuard {
    foundation::ZlibWorkspace& workspace;
    explicit WorkspaceGuard(foundation::ZlibWorkspace& w):workspace(w){if(w.busy)Fail("the SAME ZlibWorkspace is already borrowed by another read");}
    ~WorkspaceGuard(){workspace.busy=false;}
};
void Box(Reader& reader){std::array<float,6> box;reader.Read(box.data(),24);for(auto f:box)if(!std::isfinite(f))Fail("nonfinite retained shadow bounds");}
void ShadowTree(Reader& reader,std::uint32_t level,EnvironmentShadowDataSummary& summary,const CityShaderSceneData& data){
    if(++summary.internalNodes>0x100000)Fail("retained shadow tree exceeds finite node bound");Box(reader);
    for(unsigned child=0;child<4;++child){
        if(!reader.Word<std::uint32_t>())continue;
        if(level<summary.depth-1){ShadowTree(reader,level+1,summary,data);continue;}
        ++summary.leafNodes;Box(reader);const auto count=reader.Count(0x10000);
        for(std::size_t at=0;at<count;++at){
            ++summary.receiverRows;auto source=reader.Word<std::int32_t>();
            if(source<0||std::size_t(source)>=data.vertices.size())Fail("shadow DATA refers to an absent native vertex source");
            if(summary.version>=0x20060109u)(void)reader.Word<std::uint32_t>(); //serialized flags,+10
            const auto triangles=reader.Count(0x100000);summary.triangleIndices+=static_cast<std::uint32_t>(triangles);
            const auto& input=data.vertices[source];const auto total=input.indices16.empty()?input.indices32.size():input.indices16.size();
            for(std::size_t triangle=0;triangle<triangles;++triangle){
                //0066AED8..0066AEE8 reads DWORD then stores its low WORD.
                const auto index=static_cast<std::uint16_t>(reader.Word<std::uint32_t>());
                if(std::size_t(index)>=total/3)Fail("retained shadow triangle index exceeds its genuine source");
            }
        }
    }
}
CityShaderSceneData Decode(resources::ResourcePackInput& input,std::int32_t size,
    foundation::ZlibWorkspace& workspace,EnvironmentShadowDataSummary& shadow){
    if(size<0||size>0x4000000)Fail("invalid finite ENVI payload size");
    CityShaderSceneData out{};out.beginPosition=input.Tell();std::vector<std::uint8_t> bytes(size);if(size)input.Read(bytes.data(),size);out.endPosition=input.Tell();
    Cursor cursor(bytes);Reader reader(cursor);out.inputVersion=reader.Word<std::uint32_t>();out.version=reader.Word<std::uint32_t>();
    const auto lightmaps=reader.Count(0x10000);out.lightmapFormat=reader.Word<std::uint32_t>();
    if(out.version!=0x20051221u||out.lightmapFormat!=0x4C415544u||lightmaps)
        Fail("this ENVI DATA path requires original20051221/DUAL/zero-lightmap branch");
    //008980C2 doubles the DUAL offset count; zero remains zero. Neither its
    //offset array nor00660468's DUAL loop reads/creates any lightmap here.
    reader.Array(out.textureIndices,0x40000u);out.reservedWord=reader.Word<std::uint32_t>();
    const auto materialCount=reader.Count(0x10000);out.materials.reserve(materialCount);
    for(std::size_t at=0;at<materialCount;++at)out.materials.push_back(Material(reader));
    const auto vertices=reader.Count(0x10000);out.vertexCompressedOffset=static_cast<std::uint32_t>(cursor.position);
    if(vertices){
        WorkspaceGuard guard(workspace);CodecHeap heap;ZSource source(cursor);ZProgress progress;
        foundation::ZlibInput stream(source,workspace,&progress,{&heap,CodecHeap::Allocate,CodecHeap::Release});progress.stream=&stream;
        Reader compressed(stream);out.vertices.reserve(vertices);for(std::size_t at=0;at<vertices;++at)out.vertices.push_back(Vertex(compressed));
        if(!stream.State().finished)Fail("declared vertex records do not consume the complete native zlib stream");
    }
    out.vertexCompressedBytes=static_cast<std::uint32_t>(cursor.position-out.vertexCompressedOffset);
    out.objects.resize(reader.Count(0x10000));
    for(auto& object:out.objects){
        object.name=reader.Text();reader.Read(object.center.data(),12);object.radius=reader.Word<float>();reader.Read(object.bounds.data(),24);
        object.shadowRadius=reader.Word<float>();object.lod=reader.Word<std::uint8_t>();object.flags=reader.Word<std::uint8_t>();
        object.shadowFlag=reader.Word<std::uint32_t>();reader.Array(object.shadowVertices);reader.Array(object.shadowTriangles);object.mesh=Mesh(reader);
    }
    out.objectTailOffset=static_cast<std::uint32_t>(cursor.position);
    shadow.version=reader.Word<std::uint32_t>();shadow.depth=reader.Word<std::uint32_t>();
    if(shadow.version!=0x20051101u&&shadow.version!=0x20060109u)Fail("retained ENVI shadow DATA has an unsupported original version");
    if(shadow.depth>16)Fail("retained shadow depth exceeds finite DATA recursion boundary");
    if(shadow.depth)ShadowTree(reader,0,shadow,out);shadow.trailingWord=reader.Word<std::uint32_t>();
    shadow.consumedBytes=static_cast<std::uint32_t>(cursor.position-out.objectTailOffset);
    out.shadowSerialized.assign(bytes.begin()+out.objectTailOffset,bytes.begin()+cursor.position);
    out.trailer.assign(bytes.begin()+cursor.position,bytes.end());out.Validate();return out;
}
template<class T>T* Reserve(NativeScoreAllocator& a){auto* p=static_cast<T*>(a.methods->allocate(&a,sizeof(T)));if(!p)throw std::bad_alloc();std::memset(p,0,sizeof(T));return p;}
template<class T>void Rows(ScoreNativeTable<T>& t,std::size_t count){
    if(count>std::size_t(std::numeric_limits<std::int32_t>::max())/sizeof(T))Fail("native captured Tab exceeds its byte range");
    if(count<=std::size_t(t.capacity))return;auto* p=static_cast<T*>(t.allocator->methods->reallocate(t.allocator,t.entries,count*sizeof(T)));
    if(!p)throw std::bad_alloc();t.entries=p;t.capacity=t.allocator->methods->blockSize(t.allocator,p)/sizeof(T);
    if(t.capacity<static_cast<std::int32_t>(count))Fail("native allocator returned short ENVI Tab storage");
}
template<class T>void ReleaseRef(T*& slot){auto* p=slot;slot=nullptr;if(p)ReleaseActorReference(&p->reference);}
class MaterialBytes final:public sh::MaterialInput {
    foundation::MemoryInput input;
public:
    explicit MaterialBytes(const std::vector<std::uint8_t>& bytes):input(bytes.data(),static_cast<std::int32_t>(bytes.size())){}
    void Read(void* p,std::int32_t n)override{input.Read(p,n);}std::int32_t Position()override{return input.Tell();}
};
const NativeCitySceneObjectGetterMethods& Getters(){
    static const NativeCitySceneObjectGetterMethods methods{
        reinterpret_cast<decltype(NativeCitySceneObjectGetterMethods::material)>(&GetNativeEnvironmentSceneMaterial),
        reinterpret_cast<decltype(NativeCitySceneObjectGetterMethods::source)>(&GetNativeEnvironmentSceneSource)};return methods;
}
const NativeCitySceneTextureResolverMethods& TextureMethods(){
    static const NativeCitySceneTextureResolverMethods methods{
        reinterpret_cast<decltype(NativeCitySceneTextureResolverMethods::resolve)>(&ResolveNativeEnvironmentSceneTexture)};return methods;
}
NativeCitySceneLoadCallbackMemberData& Callback(NativeCitySceneObjectGetter* self){
    if(!self||self->methods!=&Getters())Fail("ENVI material/source getter is not this native LoadCB");return *reinterpret_cast<NativeCitySceneLoadCallbackMemberData*>(self);
}
class MaterialTextures final:public sh::MaterialTextureResolver {
    NativeCitySceneTextureResolver& native;
public:
    explicit MaterialTextures(NativeCitySceneTextureResolver& n):native(n){}
    std::int32_t Resolve(std::int32_t index)override{return native.methods->resolve(&native,index);}
};
template<class Method>Method MaterialMethod(NativeGameShaderMaterial& material,std::size_t offset){
    Method method=nullptr;if(!material.reference.methods)Fail("genuine material method table is absent");
    std::memcpy(&method,reinterpret_cast<const std::uint8_t*>(material.reference.methods)+offset,sizeof(method));
    if(!method)Fail("required original material query method is absent");return method;
}
std::uint32_t BuiltFlags(const NativeGameShaderMesh& mesh,std::uint32_t before,sh::ShaderNameRegistry& names){
    //008979B2..00897AFD, the existing native material+44/+50 queries.
    auto flags=before&0xffffff90u;if(mesh.first.count)flags|=4;if(mesh.second.count)flags|=8;
    if(mesh.first.count){
        auto* material=mesh.first.entries[0].material;if(!material)Fail("built ENVI row has no genuine material");
        using Has=std::uint8_t(__thiscall*)(NativeGameShaderMaterial*,std::int32_t);
        const auto has=MaterialMethod<Has>(*material,0x44);
        if(has(material,sh::FindMaterialShaderName(names,"reflectionTex"))||has(material,sh::FindMaterialShaderName(names,"refractionTex")))flags|=0x20;
    }
    if(flags&8)flags|=0x40;
    else{
        using ReadInt=std::uint8_t(__thiscall*)(NativeGameShaderMaterial*,std::int32_t,std::int32_t*);
        const auto atest=sh::FindMaterialShaderName(names,"atest");
        for(std::int32_t at=0;at<mesh.first.count;++at){
            auto* material=mesh.first.entries[at].material;std::int32_t value=0;
            if(!material)Fail("built ENVI row has no genuine material");
            if(MaterialMethod<ReadInt>(*material,0x50)(material,atest,&value)&&value){flags|=0x40;break;}
        }
    }
    if(flags&0xc)flags|=1;return flags;
}
void ValidateBuilt(const NativeGameShaderMesh& mesh,const NativeGameShaderMeshData& input){
    const ScoreNativeTable<NativeGameShaderGeometry>* groups[]{&mesh.first,&mesh.second};
    const ScoreNativeTable<NativeGameShaderMeshDataEntry>* sources[]{&input.first,&input.second};
    for(unsigned group=0;group<2;++group){
        if(groups[group]->count!=sources[group]->count)Fail("GPU build omitted genuine ENVI input rows");
        for(std::int32_t at=0;at<groups[group]->count;++at){const auto& row=groups[group]->entries[at];
            if(!row.material||!row.element||!row.vertexData||row.vertexData->declaration<0||
               (row.vertexCount>0&&!row.vertexData->vertices)||(row.faceCount>0&&!row.vertexData->indices))
                Fail("built ENVI row lacks its genuine material/element/GVD/declaration/buffers");
        }
    }
}
}

NativeGameShaderMaterial* __fastcall GetNativeEnvironmentSceneMaterial(NativeCitySceneObjectGetter* self,void*,std::int32_t index){
    const auto& table=Callback(self).vertex.materialReferences;return index>=0&&index<table.count?table.entries[index]:nullptr;
}
NativeGameGlobalVertexDataSource* __fastcall GetNativeEnvironmentSceneSource(NativeCitySceneObjectGetter* self,void*,std::int32_t index){
    const auto& table=Callback(self).vertex.sources;if(index<0||index>=table.count)Fail("binary ENVI source index is outside the genuine native table");return table.entries[index];
}
std::int32_t __fastcall ResolveNativeEnvironmentSceneTexture(NativeCitySceneTextureResolver* self,void*,std::int32_t index){
    if(!self||self->methods!=&TextureMethods())Fail("ENVI texture resolver is not this native LoadCB");
    const auto* cb=reinterpret_cast<const NativeCitySceneLoadCallbackMemberData*>(reinterpret_cast<const std::uint8_t*>(self)-4);
    const auto& ids=cb->vertex.scratch;if(index<0||index>=ids.count)return -1;std::int32_t id;std::memcpy(&id,ids.entries+std::size_t(index)*4,4);return id;
}

struct GameProcessEnvironmentSceneData::State {
    GameProcessFoundation& foundation;GameProcessShaderLibrary& library;GameProcessShaderMaterials& materials;
    GameProcessSceneMaterialCache& cache;GameNativeVertexDataServices& vertices;GameShaderMeshServices& meshes;
    resources::ResourceLoadingRuntime& loading;NativeGameMaterialElementProgress& progress;foundation::ZlibWorkspace& workspace;
    struct Graph {
        State& owner;NativeScoreAllocator* score;NativeCityShaderSceneMemberData* native=nullptr;
        NativeCitySceneLoadCallbackMemberData load{};CityShaderSceneData serialized;EnvironmentShadowDataSummary shadow;
        std::string name;std::vector<NativeGameShaderMeshData*> inputs;bool factoryInitialized=false,meshesBuilt=false;
        Graph(State& s,const char* filename):owner(s),score(s.foundation.Bridge().RequiredScoreAllocator()),name(filename){
            try{
                InitializeNativeCityVertexFactoryMembers(load.vertex,s.foundation.Bridge(),s.progress,NativeCityVertexFactoryKind::BinaryScene,name.c_str());factoryInitialized=true;
                load.objects.methods=&Getters();load.textures.methods=&TextureMethods();native=Reserve<NativeCityShaderSceneMemberData>(*score);
                auto* defaults=s.foundation.Bridge().RequiredDefaultAllocator();native->objects.initialize(score);native->lightmaps.initialize(score);native->decalObjects.initialize(score);
                native->byte34=1;native->progress=&s.progress;native->shadowGroups.initialize(defaults);native->shadowData50.initialize(score);native->shadowGeometry.initialize(score);
                native->decalIndices8C[0]=native->decalIndices8C[1]=-1;native->dataAC.initialize(score);native->objectIndicesFlags05.initialize(score);native->objectOpacity.initialize(score);
            }catch(...){Clear();throw;}
        }
        ~Graph(){Clear();}
        void ClearUploadCache(){for(std::int32_t at=0;at<load.vertex.vertexData.count;++at)ReleaseRef(load.vertex.vertexData.entries[at]);}
        void PreloadRetainedTextures(){ //00897BD4..00897C27, after empty loadTextures=0 release loop
            auto& textures=owner.materials.Materials().textures;const auto& ids=load.vertex.scratch;
            for(std::int32_t at=ids.count;at-->0;){
                std::int32_t id;std::memcpy(&id,ids.entries+std::size_t(at)*4,4);
                if(resources::ManagedTextureReferenceCount(textures,id)<=0)continue;
                auto* texture=reinterpret_cast<dx::TextureResourceRecord*>(resources::GetManagedTexture(textures,id,0));
                if(!texture)Fail("retained managed ENVI texture has no genuine native resource");
                const auto* methods=reinterpret_cast<const dx::TextureCommonMethods*>(texture->methods);
                if(!methods||!methods->PreLoad)Fail("retained ENVI texture has no native PreLoad method");
                methods->PreLoad(texture);owner.Step(0x1a6);
            }
        }
        void Clear(){
            if(native)for(std::int32_t at=0;at<native->objects.count;++at){
                auto& object=native->objects.entries[at];
                if(object.mesh){DestroyGameShaderMesh(object.mesh);owner.foundation.Bridge().ReleaseAnyMemory(object.mesh);object.mesh=nullptr;}
                if(object.name){score->methods->release(score,object.name);object.name=nullptr;}ReleaseRef(object.primaryMaterial);
            }
            for(auto* input:inputs){DestroyGameShaderMeshData(input);owner.foundation.Bridge().ReleaseAnyMemory(input);}inputs.clear();
            if(factoryInitialized){ClearNativeCityVertexFactoryMembers(load.vertex);factoryInitialized=false;}
            load.objects.methods=nullptr;load.textures.methods=nullptr;
            if(native){
                native->objectOpacity.release();native->objectIndicesFlags05.release();native->dataAC.release();native->shadowGeometry.release();native->shadowData50.release();
                native->shadowGroups.release();native->decalObjects.release();native->lightmaps.release();native->objects.release();score->methods->release(score,native);native=nullptr;
            }
            owner.cache.Collect(rscnTag,false); //preserve other scene-held native refs
        }
    };
    std::unique_ptr<Graph> graph;
    State(GameProcessFoundation& f,GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,
        GameProcessSceneMaterialCache& c,GameNativeVertexDataServices& v,GameShaderMeshServices& mesh,
        resources::ResourceLoadingRuntime& callback,NativeGameMaterialElementProgress& p,foundation::ZlibWorkspace& z)
        :foundation(f),library(l),materials(m),cache(c),vertices(v),meshes(mesh),loading(callback),progress(p),workspace(z){}
    void RequireOwners()const{
        if(&GameFoundationBridge::Required()!=&foundation.Bridge()||!library.Loaded()||&GameProcessSceneMaterialCache::Required()!=&cache||
           &GameNativeVertexDataServices::Required()!=&vertices||&GameShaderMeshServices::Required()!=&meshes||&GameShaderMaterialServices::Required()!=&materials.Materials()||
           &vertices.foundation!=&foundation.Bridge()||&meshes.foundation!=&foundation.Bridge()||&materials.Materials().foundation!=&foundation.Bridge()||
           &materials.Materials().driver!=&vertices.declarations.driver||&materials.Materials().driver!=&meshes.declarations.driver||!progress.methods||!progress.methods->step)
            Fail("the SAME live cache/material/Actor/vertex/mesh/progress/Foundation owners are required");
    }
    Graph& RequireGraph()const{RequireOwners();if(!graph)Fail("ENVI DATA has not been prepared");return *graph;}
    void RequireDriver()const{
        RequireOwners();auto* driver=materials.Materials().driver;
        if(!driver||!dx::Methods(*driver).GetDriverDevice||!dx::Methods(*driver).GetDriverDevice(driver))
            Fail("live canonical DX9 is required before GPU mutation");
    }
    void Step(std::int32_t line){progress.methods->step(&progress,binaryPath,line);}
    void Pump(){resources::WaitForResourceLoading(loading,0);}
    void Prepare(Graph& graph,sh::MaterialTextureResolver& dump){
        const auto& data=graph.serialized;auto& cb=graph.load;auto& ids=cb.vertex.scratch;
        const auto count=data.textureIndices.size();if(count>std::size_t(std::numeric_limits<std::int32_t>::max())/4)Fail("local texture mapping byte overflow");
        if(count){
            ids.entries=static_cast<std::uint8_t*>(ids.allocator->methods->allocate(ids.allocator,count*4));if(!ids.entries)throw std::bad_alloc();
            ids.capacity=ids.allocator->methods->blockSize(ids.allocator,ids.entries)/4;if(ids.capacity<static_cast<std::int32_t>(count))Fail("short captured texture mapping allocation");
            for(auto index:data.textureIndices){if(index>std::uint32_t(std::numeric_limits<std::int32_t>::max()))Fail("ENVI texture index exceeds the signed native table");
                const auto id=dump.Resolve(static_cast<std::int32_t>(index));std::memcpy(ids.entries+std::size_t(ids.count)*4,&id,4);++ids.count;}
        }
        MaterialTextures resolver(cb.textures);Rows(cb.vertex.materialReferences,data.materials.size());
        for(const auto& from:data.materials){
            MaterialBytes bytes(from.serialized);auto* material=cache.Load(bytes,resolver,rscnTag);if(!material)Fail("a real cached ENVI shader material could not be loaded");
            AddGameShaderMaterialReference(material);cb.vertex.materialReferences.entries[cb.vertex.materialReferences.count++]=material;
            if(bytes.Position()!=static_cast<std::int32_t>(from.serialized.size()))Fail("material reader did not consume its genuine serialized record");Step(0xE0);
        }
        Rows(cb.vertex.sources,data.vertices.size());Rows(cb.vertex.vertexData,data.vertices.size());
        for(const auto& from:data.vertices){
            auto* source=Reserve<NativeGameGlobalVertexDataSource>(*foundation.Bridge().RequiredDefaultAllocator());
            try{ConstructGameGlobalVertexDataSourceAt(source);}catch(...){foundation.Bridge().ReleaseAnyMemory(source);throw;}
            AddActorReference(&source->reference);cb.vertex.sources.entries[cb.vertex.sources.count++]=source;cb.vertex.vertexData.entries[cb.vertex.vertexData.count++]=nullptr;
            foundation::MemoryInput bytes(from.serialized.data(),static_cast<std::int32_t>(from.serialized.size()));LoadGameGlobalVertexDataSource(*source,bytes);
            if(bytes.Tell()!=static_cast<std::int32_t>(from.serialized.size()))Fail("vertex reader did not consume its genuine serialized record");
        }
        auto& native=*graph.native;Rows(native.objects,data.objects.size());Rows(native.objectOpacity,data.objects.size());Rows(native.objectIndicesFlags05,data.objects.size());graph.inputs.reserve(data.objects.size());
        for(const auto& from:data.objects){
            const auto index=native.objects.count;auto& object=native.objects.entries[native.objects.count++];std::memset(&object,0,sizeof(object));
            object.center=from.center;object.radius=from.radius;object.radiusSquared=from.radius*from.radius;object.bounds=from.bounds;object.shadowRadius=from.shadowRadius;object.lod=from.lod;object.flags=from.flags;
            object.name=static_cast<char*>(graph.score->methods->allocate(graph.score,from.name.size()+1));if(!object.name)throw std::bad_alloc();std::memcpy(object.name,from.name.c_str(),from.name.size()+1);
            if(object.flags&5)native.objectIndicesFlags05.entries[native.objectIndicesFlags05.count++]=index;native.objectOpacity.entries[native.objectOpacity.count++]=1.0f;
            auto* input=Reserve<NativeGameShaderMeshData>(*foundation.Bridge().RequiredDefaultAllocator());
            try{ConstructGameShaderMeshData(input);}catch(...){foundation.Bridge().ReleaseAnyMemory(input);throw;}graph.inputs.push_back(input);
            foundation::MemoryInput bytes(from.mesh.serialized.data(),static_cast<std::int32_t>(from.mesh.serialized.size()));ReadNativeCityShaderMeshInput(*input,bytes,cb.objects);
            if(bytes.Tell()!=static_cast<std::int32_t>(from.mesh.serialized.size()))Fail("mesh reader did not consume its genuine serialized rows");
            if(!std::strncmp(object.name,"efield",6)){const auto& rows=input->first.count?input->first:input->second;if(rows.count){object.primaryMaterial=rows.entries[0].material;if(object.primaryMaterial)AddGameShaderMaterialReference(object.primaryMaterial);}}
            Step(0x160);
        }
    }
};

GameProcessEnvironmentSceneData::GameProcessEnvironmentSceneData(GameProcessFoundation& f,GameProcessShaderLibrary& l,
    GameProcessShaderMaterials& m,GameProcessSceneMaterialCache& c,GameNativeVertexDataServices& v,GameShaderMeshServices& mesh,
    resources::ResourceLoadingRuntime& loading,NativeGameMaterialElementProgress& progress,foundation::ZlibWorkspace& workspace)
    :state_(std::make_unique<State>(f,l,m,c,v,mesh,loading,progress,workspace)){}
GameProcessEnvironmentSceneData::~GameProcessEnvironmentSceneData(){ClearData();}
void GameProcessEnvironmentSceneData::ReadEnviData(resources::ResourcePackInput& input,const NativeCityDbldBlock& block,
    sh::MaterialTextureResolver& textures,const char* name){
    auto& s=*state_;s.RequireOwners();if(!name)Fail("original diagnostic filename is absent");const auto begin=input.Tell();
    try{
        if(block.tag!=enviTag||block.payloadOffset<0||block.payloadBytes<16||std::int64_t(block.payloadOffset)+block.payloadBytes>std::numeric_limits<std::int32_t>::max())Fail("invalid absolute ENVI tag/range");
        input.SeekTo(block.payloadOffset);EnvironmentShadowDataSummary shadow;auto serialized=Decode(input,block.payloadBytes,s.workspace,shadow);
        auto next=std::make_unique<State::Graph>(s,name);next->serialized=std::move(serialized);next->shadow=shadow;s.Prepare(*next,textures);s.graph.swap(next);
    }catch(...){try{input.SeekTo(begin);}catch(...){}throw;}
}
void GameProcessEnvironmentSceneData::ClearData(){if(state_->graph){state_->RequireOwners();state_->graph.reset();}}
void GameProcessEnvironmentSceneData::BuildMeshes(){
    auto& s=*state_;auto& graph=s.RequireGraph();s.RequireDriver();if(graph.meshesBuilt)return;
    struct Pending {
        GameProcessFoundation& foundation;std::vector<NativeGameShaderMesh*> values;
        ~Pending(){for(auto* mesh:values)if(mesh){DestroyGameShaderMesh(mesh);foundation.Bridge().ReleaseAnyMemory(mesh);}}
    } pending{s.foundation,{}};
    pending.values.reserve(graph.inputs.size());std::vector<std::uint32_t> flags;flags.reserve(graph.inputs.size());bool reflections=false;
    try{
        for(std::size_t at=0;at<graph.inputs.size();++at){
            auto* mesh=Reserve<NativeGameShaderMesh>(*s.foundation.Bridge().RequiredScoreAllocator());
            mesh->first.initialize(s.foundation.Bridge().RequiredDefaultAllocator());mesh->second.initialize(s.foundation.Bridge().RequiredDefaultAllocator());pending.values.push_back(mesh);
            auto& object=graph.native->objects.entries[at];s.Step(0x183);
            BuildGameShaderMeshWithFactory(mesh,nullptr,graph.inputs[at],nullptr,object.name,&graph.load.vertex.factory,&s.progress);
            ValidateBuilt(*mesh,*graph.inputs[at]);const auto value=BuiltFlags(*mesh,object.renderFlags,s.library.Names());
            flags.push_back(value);reflections=reflections||bool(value&0x20);s.Step(0x194);if((at&15)==0)s.Pump();
        }
        //loadTextures=0 acquired no initial alias refs to release. Native
        //00897BD4 still PreLoads any aliases retained by real ShaderElements.
        graph.PreloadRetainedTextures();
    }catch(...){graph.ClearUploadCache();throw;} //discard cache-before-Upload partial GVDs
    for(std::size_t at=0;at<pending.values.size();++at){
        graph.native->objects.entries[at].mesh=pending.values[at];pending.values[at]=nullptr;graph.native->objects.entries[at].renderFlags=flags[at];
    }
    graph.native->hasReflectionOrRefraction=reflections?1:0;graph.meshesBuilt=true;
}
bool GameProcessEnvironmentSceneData::Prepared()const noexcept{return state_->graph!=nullptr;}
bool GameProcessEnvironmentSceneData::MeshesBuilt()const noexcept{return state_->graph&&state_->graph->meshesBuilt;}
std::size_t GameProcessEnvironmentSceneData::BuiltVertexData()const noexcept{
    if(!state_->graph)return 0;std::size_t count=0;const auto& cache=state_->graph->load.vertex.vertexData;
    for(std::int32_t at=0;at<cache.count;++at)if(cache.entries[at])++count;return count;
}
const CityShaderSceneData& GameProcessEnvironmentSceneData::SerializedData()const{return state_->RequireGraph().serialized;}
const EnvironmentShadowDataSummary& GameProcessEnvironmentSceneData::ShadowData()const{return state_->RequireGraph().shadow;}
const NativeCityShaderSceneMemberData& GameProcessEnvironmentSceneData::Members()const{return *state_->RequireGraph().native;}
const NativeCitySceneLoadCallbackMemberData& GameProcessEnvironmentSceneData::LoadCallbackMembers()const{return state_->RequireGraph().load;}
NativeGameShaderMeshData& GameProcessEnvironmentSceneData::MeshInput(std::size_t index)const{return *state_->RequireGraph().inputs.at(index);}
NativeGameMeshVertexFactory& GameProcessEnvironmentSceneData::VertexFactory(){return state_->RequireGraph().load.vertex.factory;}
}
