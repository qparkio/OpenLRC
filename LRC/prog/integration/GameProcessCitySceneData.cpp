#include "GameProcessCitySceneData.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessShaderMaterials.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <utility>

namespace lrc::game {
namespace {
namespace sh=dagor_native::shaders;
constexpr std::uint32_t sceneVersion=0x20051221u;
constexpr std::uint32_t ddsFormat=0x53444400u,hdrFormat=0x52444800u;
[[noreturn]] void Fail(const char* reason) {
    throw resources::ResourceError(std::string("Original city00896628 DATA: ")+reason);
}
class Cursor final:public foundation::ByteInput {
public:
    explicit Cursor(const std::vector<std::uint8_t>& bytes):bytes(bytes) {}
    void Read(void* output,std::int32_t count) override {
        if(count<0||std::size_t(count)>bytes.size()-position)Fail("read exceeds its binary scene payload");
        if(count)std::memcpy(output,bytes.data()+position,count);
        position+=count;
    }
    void Seek(std::size_t to) {if(to>bytes.size())Fail("seek exceeds its binary scene payload");position=to;}
    const std::vector<std::uint8_t>& bytes;
    std::size_t position=0;
};
class Decoder {
public:
    explicit Decoder(foundation::ByteInput& input) :input(input) {}
    void Read(void* output,std::size_t count) {
        if(count>0x04000000u)Fail("serialized field exceeds the bounded native read size");
        if(count) {
            input.Read(output,static_cast<std::int32_t>(count));
        }
        if(capture&&count) {
            const auto* bytes=static_cast<const std::uint8_t*>(output);
            capture->insert(capture->end(),bytes,bytes+count);
        }
    }
    template<class T>T Word(){T value;Read(&value,sizeof value);return value;}
    std::size_t Count(std::size_t maximum) {
        auto count=Word<std::int32_t>();
        if(count<0||std::uint32_t(count)>maximum)Fail("invalid native array count");
        return static_cast<std::size_t>(count);
    }
    template<class T>void Array(std::vector<T>& result,std::size_t maximum=0x04000000u) {
        result.resize(Count(maximum/sizeof(T)));Read(result.data(),result.size()*sizeof(T));
    }
    std::string Text() {
        auto count=Word<std::uint8_t>();std::string result(count,'\0');Read(result.data(),count);
        auto end=result.find('\0');if(end!=std::string::npos)result.resize(end);return result;
    }
    foundation::ByteInput& input;
    std::vector<std::uint8_t>* capture=nullptr;
};
struct Capture {
    Decoder& decoder;
    Capture(Decoder& reader,std::vector<std::uint8_t>& bytes):decoder(reader) {
        if(reader.capture)Fail("nested serialized capture");reader.capture=&bytes;
    }
    ~Capture(){decoder.capture=nullptr;}
};
CarModelMaterialData ReadMaterial(Decoder& reader) {
    CarModelMaterialData result{};Capture capture(reader,result.serialized);
    result.shaderClass=reader.Text();reader.Read(result.parameterWords.data(),0x44);
    reader.Read(result.textureIndices.data(),0x20);reader.Read(result.textureOptions.data(),0x20);
    result.descriptorFlags=reader.Word<std::uint16_t>();reader.Read(result.options.data(),3);
    result.property90=reader.Word<std::uint32_t>();reader.Array(result.staticValues,0x00100000u);
    return result;
}
CarModelVertexData ReadVertex(Decoder& reader) {
    CarModelVertexData result{};Capture capture(reader,result.serialized);
    reader.Array(result.vertices);reader.Array(result.indices16);
    result.vertexCount=reader.Word<std::int32_t>();result.property40=reader.Word<std::int32_t>();
    result.property58=reader.Word<std::int32_t>();result.property44=reader.Word<std::int32_t>();
    reader.Array(result.channels,0x1000u);
    if(result.indices16.empty()&&result.vertexCount>=0xffff)reader.Array(result.indices32);
    return result;
}
CarModelMeshData ReadMesh(Decoder& reader) {
    CarModelMeshData result;Capture capture(reader,result.serialized);
    for(auto* table:{&result.opaque,&result.transparent}) {
        table->resize(reader.Count(0x10000u));reader.Read(table->data(),table->size()*sizeof(CarModelMeshRow));
    }
    return result;
}
class ZSource final:public foundation::ZlibInputSource {
public:
    explicit ZSource(Cursor& source):source(source) {}
    std::int32_t TryRead(void* output,std::int32_t count) override {
        if(count<0)Fail("negative compressed read");
        auto size=std::min<std::size_t>(count,source.bytes.size()-source.position);
        if(!size)Fail("truncated zlib scene stream");
        source.Read(output,static_cast<std::int32_t>(size));return static_cast<std::int32_t>(size);
    }
    void SeekRelative(std::int32_t delta) override {
        const auto to=std::int64_t(source.position)+delta;
        if(to<0)Fail("invalid zlib unused-input rollback");source.Seek(static_cast<std::size_t>(to));
    }
    Cursor& source;
};
//Native zlib uses CRT malloc/free. Abandoned0070F464 intentionally leaves its
//codec state behind; this host scope reclaims only outstanding CRT allocations
//on an exception. The unmodified1.2.3 decoder and valid input path are retained.
struct CodecHeap {
    std::vector<void*> blocks;
    ~CodecHeap(){for(auto* value:blocks)std::free(value);}
    static void* Allocate(void* context,std::uint32_t bytes) {
        auto& self=*static_cast<CodecHeap*>(context);void* result=std::malloc(bytes);
        if(result)try{self.blocks.push_back(result);}catch(...){std::free(result);return nullptr;}
        return result;
    }
    static void Release(void* context,void* value) {
        auto& self=*static_cast<CodecHeap*>(context);
        auto found=std::find(self.blocks.begin(),self.blocks.end(),value);
        if(found!=self.blocks.end())self.blocks.erase(found);std::free(value);
    }
};
class ZProgress final:public foundation::ZlibProgress {
public:
    void OnProgress(const char*,std::int32_t) override {
        if(!stream)return;auto state=stream->State();
        if(!state.initialized||!state.availableOut){stalled=0;return;}
        if(state.totalIn==lastIn&&state.totalOut==lastOut) {
            if(++stalled>=3)Fail("zlib decoder made no progress before satisfying the declared bytes");
        } else stalled=0;
        lastIn=state.totalIn;lastOut=state.totalOut;
    }
    foundation::ZlibInput* stream=nullptr;
    std::uint32_t lastIn=0,lastOut=0;unsigned stalled=0;
};
struct WorkspaceGuard {
    foundation::ZlibWorkspace& workspace;
    explicit WorkspaceGuard(foundation::ZlibWorkspace& value):workspace(value) {
        if(value.busy)Fail("canonical zlib workspace is already in use");
    }
    ~WorkspaceGuard(){workspace.busy=false;}
};
class MappedTextures final:public sh::MaterialTextureResolver {
public:
    MappedTextures(const std::vector<std::uint32_t>& ids,sh::MaterialTextureResolver& outer):ids(ids),outer(outer){}
    std::int32_t Resolve(std::int32_t id)override {
        if(id==-1)return outer.Resolve(id);
        if(id<0||std::size_t(id)>=ids.size()||ids[id]>std::uint32_t(std::numeric_limits<std::int32_t>::max()))Fail("material local texture index has no original sTXP entry");
        return outer.Resolve(static_cast<std::int32_t>(ids[id]));
    }
    const std::vector<std::uint32_t>& ids;sh::MaterialTextureResolver& outer;
};
template<class F>void Inflate(Cursor& cursor,foundation::ZlibWorkspace& workspace,
    F read) {
    WorkspaceGuard guard(workspace);CodecHeap heap;ZSource source(cursor);ZProgress progress;
    foundation::ZlibInput stream(source,workspace,&progress,{&heap,CodecHeap::Allocate,CodecHeap::Release});
    progress.stream=&stream;read(stream);
    if(!stream.State().finished)Fail("declared records leave an unfinished native zlib stream");
}
std::int32_t ChannelBytes(std::uint32_t type) {
    switch(type) {
    case 0:case 0x40000:case 0x50000:case 0x60000:return 4;
    case 0x10000:case 0x70000:return 8;
    case 0x20000:return 12;case 0x30000:return 16;
    default:Fail("unknown original vertex-channel type");
    }
}
template<class T>T* Reserve(NativeScoreAllocator& allocator) {
    auto* result=static_cast<T*>(allocator.methods->allocate(&allocator,sizeof(T)));
    if(!result)throw std::bad_alloc();return result;
}
template<class T>void ReserveRows(ScoreNativeTable<T>& table,std::size_t count) {
    if(!count)return;
    const auto bytes=count*sizeof(T);
    if(bytes>std::numeric_limits<std::int32_t>::max())Fail("prepared rows exceed native allocation size");
    auto* rows=static_cast<T*>(table.allocator->methods->reallocate(table.allocator,table.entries,static_cast<std::int32_t>(bytes)));
    if(!rows)throw std::bad_alloc();table.entries=rows;
    table.capacity=table.allocator->methods->blockSize(table.allocator,rows)/sizeof(T);
    if(table.capacity<static_cast<std::int32_t>(count))Fail("native allocator returned short row storage");
}
template<class T>struct HeldRef {
    T* object=nullptr;
    explicit HeldRef(T* value=nullptr):object(value){if(object)AddActorReference(&object->reference);}
    HeldRef(HeldRef&& value)noexcept:object(std::exchange(value.object,nullptr)){}
    HeldRef& operator=(HeldRef&&)=delete;
    HeldRef(const HeldRef&)=delete;
    ~HeldRef(){if(object)ReleaseActorReference(&object->reference);}
};
}

CityShaderSceneData ReadNativeCityShaderSceneData(resources::ResourcePackInput& input,
    std::int32_t payloadBytes,foundation::ZlibWorkspace& workspace, bool standalone) {
    if(payloadBytes<0||payloadBytes>0x04000000)Fail("invalid scene payload size");
    CityShaderSceneData result{};result.beginPosition=input.Tell();
    if(std::int64_t(result.beginPosition)+payloadBytes>std::numeric_limits<std::int32_t>::max())Fail("native input offset overflow");
    std::vector<std::uint8_t> bytes(payloadBytes);
    if(payloadBytes) {
        input.Read(bytes.data(),payloadBytes);
    }
    result.endPosition=input.Tell();Cursor cursor(bytes);Decoder reader(cursor);
    if (standalone) {
        if (reader.Word<std::uint32_t>() != 0x316e6373u ||
            reader.Word<std::uint32_t>() != 0x72657620u ||
            reader.Word<std::uint32_t>() != 0x31312e31u)
            Fail("expected an scn1 scene with version 1.11");
        result.inputVersion = 0x31312e31u;
    } else result.inputVersion = reader.Word<std::uint32_t>();
    result.version = reader.Word<std::uint32_t>();
    // Before 20051221 the first DWORD is the lightmap count, and both
    // vertex sources and lightmaps are stored without zlib compression.
    const bool legacy = result.version < sceneVersion;
    if (legacy && result.version > 0x10000u) Fail("invalid legacy scene lightmap count");
    if (!legacy && result.version != sceneVersion) Fail("unsupported scene version");
    const auto lightmapCount = legacy ? std::size_t(result.version) : reader.Count(0x10000u);
    result.lightmapFormat = reader.Word<std::uint32_t>();
    result.legacyLayout = legacy;
    const bool dual = result.lightmapFormat == 0x4c415544u;
    if (lightmapCount && !dual && result.lightmapFormat != ddsFormat && result.lightmapFormat != hdrFormat)
        Fail("unsupported scene lightmap format");
    const auto offsetTable = cursor.position;
    std::vector<std::uint32_t> offsets(lightmapCount * (dual ? 2 : 1));
    reader.Read(offsets.data(), offsets.size()*4);
    if (standalone) {
        const auto count = reader.Count(0x10000u);
        result.textureNames.reserve(count);
        result.textureIndices.reserve(count);
        for (std::size_t i = 0; i < count; ++i) {
            result.textureNames.push_back(reader.Text());
            result.textureIndices.push_back(static_cast<std::uint32_t>(i));
        }
    } else {
        reader.Array(result.textureIndices,0x40000u);
        result.reservedWord=reader.Word<std::uint32_t>();
    }
    const auto materialCount=reader.Count(0x10000u);result.materials.reserve(materialCount);
    for(std::size_t at=0;at<materialCount;++at)result.materials.push_back(ReadMaterial(reader));
    const auto vertexCount=reader.Count(0x10000u);result.vertices.reserve(vertexCount);
    result.vertexCompressedOffset=static_cast<std::uint32_t>(cursor.position);
    if(vertexCount&&legacy)for(std::size_t at=0;at<vertexCount;++at)result.vertices.push_back(ReadVertex(reader));
    else if(vertexCount)Inflate(cursor,workspace,[&](foundation::ByteInput& stream) {
        Decoder compressed(stream);
        for(std::size_t at=0;at<vertexCount;++at)result.vertices.push_back(ReadVertex(compressed));
    });
    result.vertexCompressedBytes=static_cast<std::uint32_t>(cursor.position-result.vertexCompressedOffset);
    result.objects.resize(reader.Count(0x10000u));
    for(auto& object:result.objects) {
        object.name=reader.Text();reader.Read(object.center.data(),12);object.radius=reader.Word<float>();
        reader.Read(object.bounds.data(),24);object.shadowRadius=reader.Word<float>();
        object.lod=reader.Word<std::uint8_t>();object.flags=reader.Word<std::uint8_t>();
        object.shadowFlag=reader.Word<std::uint32_t>();reader.Array(object.shadowVertices);reader.Array(object.shadowTriangles);
        object.mesh=ReadMesh(reader);
    }
    result.objectTailOffset=static_cast<std::uint32_t>(cursor.position);
    //A block may legitimately carry zero lightmaps (water, lightmap-less streamed blocks): the payload then ends with the objects.
    const auto firstLightmap=offsets.empty()?std::uint64_t(bytes.size()):std::uint64_t(offsetTable)+*std::min_element(offsets.begin(),offsets.end());
    if(firstLightmap<cursor.position||firstLightmap>bytes.size())Fail("lightmap offset overlaps the object records");
    result.shadowSerialized.assign(bytes.begin()+cursor.position,bytes.begin()+static_cast<std::size_t>(firstLightmap));
    std::size_t consumed=static_cast<std::size_t>(firstLightmap);
    result.lightmaps.reserve(lightmapCount);
    for (std::size_t i = 0; i < lightmapCount; ++i) {
        // The DX9 DUAL path chooses the second stream of each pair.
        const auto offset = offsets[dual ? 2*i+1 : i];
        const auto position=std::uint64_t(offsetTable)+offset;
        if(position>bytes.size())Fail("lightmap offset exceeds the original scene payload");
        cursor.Seek(static_cast<std::size_t>(position));CitySceneLightmapData lightmap{};lightmap.relativeOffset=offset;
        lightmap.decodedBytes=reader.Word<std::uint32_t>();
        lightmap.compressedBytes=legacy ? lightmap.decodedBytes : reader.Word<std::uint32_t>();
        if(lightmap.decodedBytes<128||lightmap.decodedBytes>0x04000000u)Fail("invalid serialized DDS size");
        if(lightmap.compressedBytes>0x04000000u||lightmap.compressedBytes>bytes.size()-cursor.position)Fail("invalid compressed DDS size");
        lightmap.compressed.resize(lightmap.compressedBytes);reader.Read(lightmap.compressed.data(),lightmap.compressed.size());
        Cursor compressed(lightmap.compressed);lightmap.dds.resize(lightmap.decodedBytes);
        if (legacy) compressed.Read(lightmap.dds.data(), static_cast<std::int32_t>(lightmap.dds.size()));
        else Inflate(compressed,workspace,[&](foundation::ByteInput& stream){
            stream.Read(lightmap.dds.data(),static_cast<std::int32_t>(lightmap.dds.size()));
        });
        if(compressed.position!=lightmap.compressed.size()||std::memcmp(lightmap.dds.data(),"DDS ",4))Fail("lightmap does not contain its exact compressed DDS");
        consumed=std::max(consumed,cursor.position);result.lightmaps.push_back(std::move(lightmap));
    }
    result.trailer.assign(bytes.begin()+consumed,bytes.end());result.Validate();return result;
}
std::size_t CityShaderSceneData::MeshRows()const noexcept {
    std::size_t count=0;for(const auto& o:objects)count+=o.mesh.opaque.size()+o.mesh.transparent.size();return count;
}
std::uint64_t CityShaderSceneData::FaceCount()const noexcept {
    std::uint64_t count=0;for(const auto& o:objects)for(const auto* rows:{&o.mesh.opaque,&o.mesh.transparent})
        for(const auto& row:*rows)count+=static_cast<std::uint32_t>(row.faceCount);return count;
}
void CityShaderSceneData::Validate()const {
    for(const auto& material:materials)for(auto id:material.textureIndices)
        if(id<-1||(id>=0&&std::size_t(id)>=textureIndices.size()))Fail("material texture index exceeds its native local table");
    for(const auto& source:vertices) {
        if(source.vertexCount<0||source.property40<0||source.property58<0)Fail("negative source count/stride");
        std::int64_t stride=0;for(const auto& channel:source.channels)stride+=ChannelBytes(channel.words[0]);
        if(stride!=source.property58||stride*source.vertexCount!=std::int64_t(source.vertices.size()))Fail("source bytes disagree with the original channel declaration");
        if(!source.indices16.empty()&&!source.indices32.empty())Fail("source has both native index formats");
        for(auto index:source.indices16) {
            if(index>=std::uint32_t(source.vertexCount))Fail("16-bit vertex index exceeds the source");
        }
        for(auto index:source.indices32) {
            if(index>=std::uint32_t(source.vertexCount))Fail("32-bit vertex index exceeds the source");
        }
    }
    for(const auto& object:objects) {
        if(!std::isfinite(object.radius)||!std::isfinite(object.shadowRadius))Fail("nonfinite original object sphere");
        for(auto value:object.center)if(!std::isfinite(value))Fail("nonfinite original object center");
        for(auto value:object.bounds)if(!std::isfinite(value))Fail("nonfinite original object bounds");
        for(const auto* rows:{&object.mesh.opaque,&object.mesh.transparent})for(const auto& row:*rows) {
            if(row.materialIndex>=materials.size()||row.vertexSourceIndex<0||std::size_t(row.vertexSourceIndex)>=vertices.size())Fail("mesh references an absent material/source");
            const auto& source=vertices[row.vertexSourceIndex];
            if(row.firstVertex<0||row.vertexCount<0||std::int64_t(row.firstVertex)+row.vertexCount>source.vertexCount)Fail("mesh vertex range exceeds the source");
            const auto indexCount=source.indices16.empty()?source.indices32.size():source.indices16.size();
            if(row.firstIndex<0||row.faceCount<0||std::uint64_t(row.firstIndex)+std::uint64_t(row.faceCount)*3>indexCount)Fail("mesh index range exceeds the source");
        }
    }
}

struct GameProcessCitySceneData::State {
    struct Prepared {
        GameProcessFoundation& foundation;
        CityShaderSceneData data;
        std::vector<HeldRef<NativeGameShaderMaterial>> materials;
        std::vector<HeldRef<NativeGameGlobalVertexDataSource>> sources;
        std::vector<NativeGameShaderMeshData*> inputs;
        explicit Prepared(GameProcessFoundation& owner):foundation(owner){}
        ~Prepared(){for(auto* input:inputs){DestroyGameShaderMeshData(input);foundation.Bridge().ReleaseAnyMemory(input);}}
    };
    GameProcessFoundation& foundation;GameProcessShaderLibrary& library;GameProcessShaderMaterials& materials;
    GameNativeVertexDataServices& vertices;GameShaderMeshServices& meshes;
    foundation::ZlibWorkspace workspace;
    std::unique_ptr<Prepared> prepared;
    State(GameProcessFoundation& f,GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,
        GameNativeVertexDataServices& v,GameShaderMeshServices& mesh):foundation(f),library(l),materials(m),vertices(v),meshes(mesh){}
};
GameProcessCitySceneData::GameProcessCitySceneData(GameProcessFoundation& f,GameProcessShaderLibrary& l,
    GameProcessShaderMaterials& m,GameNativeVertexDataServices& v,GameShaderMeshServices& mesh)
    :state_(std::make_unique<State>(f,l,m,v,mesh)){}
GameProcessCitySceneData::~GameProcessCitySceneData(){Clear();}
void GameProcessCitySceneData::Prepare(resources::ResourcePackInput& input,std::int32_t payloadBytes,sh::MaterialTextureResolver& textures) {
    auto& s=*state_;
    if(!s.library.Loaded()||&GameNativeVertexDataServices::Required()!=&s.vertices||&GameShaderMeshServices::Required()!=&s.meshes||
       &GameShaderMaterialServices::Required()!=&s.materials.Materials()||&s.vertices.foundation!=&s.foundation.Bridge()||&s.meshes.foundation!=&s.foundation.Bridge())
        Fail("canonical live shader/material/vertex/mesh owners are required");
    auto prepared=std::make_unique<State::Prepared>(s.foundation);
    prepared->data=ReadNativeCityShaderSceneData(input,payloadBytes,s.workspace);const auto& data=prepared->data;
    MappedTextures mappedTextures(data.textureIndices,textures);
    prepared->materials.reserve(data.materials.size());
    for(const auto& source:data.materials) {
        sh::MaterialDescription description{};
        try {
            if(!source.ReadDescription(s.library.MaterialReader(),mappedTextures,description))Fail("shader-library material description is unavailable");
            auto* material=s.materials.Construct(description);prepared->materials.emplace_back(material);
            sh::DestroyMaterialDescription(s.library.MaterialReader(),description);
        }catch(...){sh::DestroyMaterialDescription(s.library.MaterialReader(),description);throw;}
    }
    prepared->sources.reserve(data.vertices.size());
    for(const auto& source:data.vertices) {
        //00896628 allocates source0x5c in009b6a28, not the score manager.
        auto* native=Reserve<NativeGameGlobalVertexDataSource>(*s.foundation.Bridge().RequiredDefaultAllocator());
        try{ConstructGameGlobalVertexDataSourceAt(native);}catch(...){s.foundation.Bridge().ReleaseAnyMemory(native);throw;}
        HeldRef<NativeGameGlobalVertexDataSource> held(native);
        foundation::MemoryInput bytes(source.serialized.data(),static_cast<std::int32_t>(source.serialized.size()));
        LoadGameGlobalVertexDataSource(*native,bytes);
        if(bytes.Tell()!=static_cast<std::int32_t>(source.serialized.size()))Fail("native source reader did not consume its exact record");
        prepared->sources.push_back(std::move(held));
    }
    prepared->inputs.reserve(data.objects.size());
    for(const auto& object:data.objects) {
        auto* native=Reserve<NativeGameShaderMeshData>(*s.foundation.Bridge().RequiredDefaultAllocator());ConstructGameShaderMeshData(native);
        try {
            auto fill=[&](ScoreNativeTable<NativeGameShaderMeshDataEntry>& table,const std::vector<CarModelMeshRow>& rows) {
                ReserveRows(table,rows.size());
                for(const auto& row:rows) {
                    auto& entry=table.entries[table.count];entry.material=prepared->materials[row.materialIndex].object;entry.flags=0;
                    entry.source=prepared->sources[row.vertexSourceIndex].object;entry.sourceIndex=row.vertexSourceIndex;
                    entry.sequence=row.sourcePart;entry.firstVertex=row.firstVertex;entry.vertexCount=row.vertexCount;
                    entry.firstFace=row.firstIndex;entry.faceCount=row.faceCount;
                    AddActorReference(&entry.material->reference);AddActorReference(&entry.source->reference);++table.count;
                }
            };
            fill(native->first,object.mesh.opaque);fill(native->second,object.mesh.transparent);prepared->inputs.push_back(native);
        }catch(...){DestroyGameShaderMeshData(native);s.foundation.Bridge().ReleaseAnyMemory(native);throw;}
    }
    s.prepared=std::move(prepared);
}
void GameProcessCitySceneData::Clear(){state_->prepared.reset();}
bool GameProcessCitySceneData::Prepared()const noexcept{return state_->prepared!=nullptr;}
const CityShaderSceneData& GameProcessCitySceneData::Data()const {if(!Prepared())Fail("no prepared city DATA");return state_->prepared->data;}
NativeGameShaderMaterial& GameProcessCitySceneData::Material(std::size_t at)const {Data();return *state_->prepared->materials.at(at).object;}
NativeGameGlobalVertexDataSource& GameProcessCitySceneData::VertexSource(std::size_t at)const {Data();return *state_->prepared->sources.at(at).object;}
NativeGameShaderMeshData& GameProcessCitySceneData::MeshInput(std::size_t at)const {Data();return *state_->prepared->inputs.at(at);}
foundation::ZlibWorkspace& GameProcessCitySceneData::Workspace()noexcept{return state_->workspace;}
}
