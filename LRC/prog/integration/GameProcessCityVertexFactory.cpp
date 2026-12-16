#include "GameProcessCityVertexFactory.h"
#include "GameProcessFoundation.h"
#include "GameProcessCitySceneData.h"
#include "include/native_dx9_buffer_dispatch.h"
#include "include/native_dx9_driver_dispatch.h"
#include <cstring>
#include <limits>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
constexpr const char* filenamePath="../..\\prog/engine/Shaders\\scene.cpp";
constexpr const char* binaryPath="../..\\prog/engine/Shaders\\scene_binload.cpp";
[[noreturn]] void Fail(const char* reason) {
    throw resources::ResourceError(std::string("Original city GlobalGVD factory: ")+reason);
}
void RequireOwners(GameFoundationBridge& foundation) {
    auto& vertices=GameNativeVertexDataServices::Required();
    if(&GameFoundationBridge::Required()!=&foundation||&vertices.foundation!=&foundation||
       &GameActorEngineServices::Required()!=&vertices.actors)
        Fail("the SAME active Foundation/Actor/vertex/declaration services are required");
}
void Step(NativeCityVertexFactoryMemberData& data,const char* path,std::int32_t line) {
    if(!data.progress||!data.progress->methods||!data.progress->methods->step)
        Fail("the original native progress +00 callback is absent");
    data.progress->methods->step(data.progress,path,line);
}
void RequireDriver() {
    auto* driver=GameNativeVertexDataServices::Required().declarations.driver;
    if(!driver||!dagor_native::dx9::Methods(*driver).GetDriverDevice||
       !dagor_native::dx9::Methods(*driver).GetDriverDevice(driver))
        Fail("the live canonical DX9 driver is required before native GPU allocation");
}
template<class T>void ReleaseReferences(ScoreNativeTable<T*>& table) {
    for(std::int32_t at=0;at<table.count;++at) {
        auto* old=table.entries[at];table.entries[at]=nullptr;
        if(old)ReleaseActorReference(&old->reference);
    }
    table.release();
}
template<class T>void ReserveRows(ScoreNativeTable<T>& table,std::size_t count) {
    if(count>std::size_t(std::numeric_limits<std::int32_t>::max())/sizeof(T))
        Fail("native table size overflow");
    if(!count)return;
    auto* rows=static_cast<T*>(table.allocator->methods->allocate(table.allocator,count*sizeof(T)));
    if(!rows)throw std::bad_alloc();
    table.entries=rows;table.capacity=table.allocator->methods->blockSize(table.allocator,rows)/sizeof(T);
    if(table.capacity<static_cast<std::int32_t>(count))Fail("captured allocator returned a short table");
}
struct NativeRef {
    NativeGameGlobalVertexData* object;
    explicit NativeRef(NativeGameGlobalVertexData* value):object(value){AddActorReference(&object->reference);}
    ~NativeRef(){ReleaseActorReference(&object->reference);}
};
NativeGameGlobalVertexData* Acquire(NativeGameMeshVertexFactory* receiver,
    NativeGameGlobalVertexDataSource* source,std::int32_t sourceIndex,NativeCityVertexFactoryKind kind) {
    auto& foundation=GameFoundationBridge::Required();RequireOwners(foundation);
    if(!receiver||receiver->methods!=&NativeCityVertexFactoryMethods(kind))
        Fail("the genuine one-slot factory suffix is required");
    // Factory is the first member of the explicit native suffix, NEVER a
    // semantic DObject or the missing full IGenLoad implementation.
    auto& data=*reinterpret_cast<NativeCityVertexFactoryMemberData*>(receiver);
    const bool binary=kind==NativeCityVertexFactoryKind::BinaryScene;
    const auto* path=binary?binaryPath:filenamePath;
    Step(data,path,binary?0x84:0x277);
    if(sourceIndex<0||sourceIndex>=data.sources.count) {
        foundation.Diagnostics().SetContext(path,binary?0x90:0x284);
        foundation.Diagnostics().FatalWithShutdown(
            "Global vertex data %X #%d not found in LoadCB while loading '%s'",
            reinterpret_cast<std::uintptr_t>(source),sourceIndex,data.diagnosticFilename);
        // Original fatal jumps back into the invalid indexed read if it
        // returns. Do not dereference outside the table on a returning host.
        Fail("native source index is outside the LoadCB table");
    }
    if(data.vertexData.count!=data.sources.count||!data.vertexData.entries)
        Fail("the original parallel GlobalGVD cache table is absent");
    auto*& cached=data.vertexData.entries[sourceIndex];
    if(cached)return cached; //genuine borrowed return: NO extra AddRef
    Step(data,path,binary?0x96:0x28A);
    // Original always reached this callback with the driver initialized.
    // Explicit host-composition refusal avoids dereferencing a missing driver
    // inside existing00647254. It supplies no GPU-success substitute.
    RequireDriver();
    if(!source||source->reference.methods!=&NativeGameGlobalVertexDataSourceMethods().reference)
        Fail("Upload requires a genuine native GlobalVertexDataSrc");
    auto* memory=foundation.RequiredScoreAllocator();
    auto* created=static_cast<NativeGameGlobalVertexData*>(memory->methods->allocate(memory,sizeof(NativeGameGlobalVertexData)));
    if(!created)throw std::bad_alloc(); //original OOM continuation cannot be safely dereferenced
    try{ConstructGameGlobalVertexData(created);}
    catch(...){foundation.ReleaseAnyMemory(created);throw;}
    {
        NativeRef held(created); //0065C7E6 / 0089653A local Ptr
        auto* old=cached;cached=created;AddActorReference(&created->reference);
        if(old)ReleaseActorReference(&old->reference);
    } //native table now owns EXACTLY one ref, BEFORE Upload
    UploadGameGlobalVertexData(created,nullptr,source,data.progress);
    if(binary) {
        Step(data,path,0x9B);
        if(!created->vertices||!created->vertices->vtableIdentity)
            Fail("binary factory requires its actual native vertex buffer for PreLoad");
        auto* vertices=static_cast<const dagor_native::dx9::BufferResourceMethods*>(created->vertices->vtableIdentity);
        if(!vertices->PreLoad)Fail("native vertex buffer PreLoad slot is absent");
        vertices->PreLoad(created->vertices);
        Step(data,path,0x9D);
        if(!created->indices||!created->indices->vtableIdentity)
            Fail("binary factory requires its actual native index buffer for PreLoad");
        auto* indices=static_cast<const dagor_native::dx9::BufferResourceMethods*>(created->indices->vtableIdentity);
        if(!indices->PreLoad)Fail("native index buffer PreLoad slot is absent");
        indices->PreLoad(created->indices);
        Step(data,path,0x9F);
    }
    return data.vertexData.entries[sourceIndex];
}
}

NativeGameGlobalVertexData* __fastcall AcquireNativeFilenameCityVertexData(
    NativeGameMeshVertexFactory* receiver,void*,NativeGameGlobalVertexDataSource* source,std::int32_t index) {
    return Acquire(receiver,source,index,NativeCityVertexFactoryKind::FilenameScene);
}
NativeGameGlobalVertexData* __fastcall AcquireNativeBinaryCityVertexData(
    NativeGameMeshVertexFactory* receiver,void*,NativeGameGlobalVertexDataSource* source,std::int32_t index) {
    return Acquire(receiver,source,index,NativeCityVertexFactoryKind::BinaryScene);
}
const NativeGameMeshVertexFactoryMethods& NativeCityVertexFactoryMethods(NativeCityVertexFactoryKind kind) {
    using Callback=decltype(NativeGameMeshVertexFactoryMethods::acquire);
    static const NativeGameMeshVertexFactoryMethods filename{reinterpret_cast<Callback>(&AcquireNativeFilenameCityVertexData)};
    static const NativeGameMeshVertexFactoryMethods binary{reinterpret_cast<Callback>(&AcquireNativeBinaryCityVertexData)};
    if(kind==NativeCityVertexFactoryKind::FilenameScene)return filename;
    if(kind==NativeCityVertexFactoryKind::BinaryScene)return binary;
    Fail("unknown original LoadCB factory kind");
}
void InitializeNativeCityVertexFactoryMembers(NativeCityVertexFactoryMemberData& data,
    GameFoundationBridge& foundation,NativeGameMaterialElementProgress& progress,NativeCityVertexFactoryKind kind,
    const char* filename,void* stream) {
    RequireOwners(foundation);
    if(!filename||!progress.methods||!progress.methods->step)Fail("borrowed diagnostic filename/native progress is required");
    auto* allocator=foundation.RequiredDefaultAllocator();
    data.factory.methods=&NativeCityVertexFactoryMethods(kind);
    data.materialReferences.initialize(allocator);data.sources.initialize(allocator);
    data.vertexData.initialize(allocator);data.scratch.initialize(allocator);
    data.borrowedStream=stream;data.diagnosticFilename=filename;data.progress=&progress;
}
void ClearNativeCityVertexFactoryMembers(NativeCityVertexFactoryMemberData& data) {
    data.factory.methods=nullptr; //unpublish BEFORE releasing references
    data.scratch.release();
    ReleaseReferences(data.vertexData);ReleaseReferences(data.sources);ReleaseReferences(data.materialReferences);
    data.borrowedStream=nullptr;data.diagnosticFilename=nullptr;data.progress=nullptr;
}

struct GameProcessCityVertexFactory::State {
    GameProcessFoundation& foundation;GameNativeVertexDataServices& vertices;
    NativeGameMaterialElementProgress& progress;NativeCityVertexFactoryKind kind;
    NativeCityVertexFactoryMemberData data{};std::string diagnosticFilename;bool prepared=false;
    State(GameProcessFoundation& f,GameNativeVertexDataServices& v,NativeGameMaterialElementProgress& p,NativeCityVertexFactoryKind k)
        :foundation(f),vertices(v),progress(p),kind(k){}
    void Require() {
        RequireOwners(foundation.Bridge());
        if(&GameNativeVertexDataServices::Required()!=&vertices)Fail("a second native vertex service was supplied");
    }
};
GameProcessCityVertexFactory::GameProcessCityVertexFactory(GameProcessFoundation& f,GameNativeVertexDataServices& v,
    NativeGameMaterialElementProgress& p,NativeCityVertexFactoryKind k):state_(std::make_unique<State>(f,v,p,k)){}
GameProcessCityVertexFactory::~GameProcessCityVertexFactory(){Clear();}
void GameProcessCityVertexFactory::PrepareSources(NativeGameGlobalVertexDataSource*const* sources,
    std::size_t count,const char* filename) {
    auto& s=*state_;s.Require();
    if(!filename||(count&&!sources))Fail("source table/diagnostic filename is absent");
    if(count>std::size_t(std::numeric_limits<std::int32_t>::max())/sizeof(void*))Fail("source table size overflow");
    NativeCityVertexFactoryMemberData next{};
    std::string nextFilename(filename);
    InitializeNativeCityVertexFactoryMembers(next,s.foundation.Bridge(),s.progress,s.kind,nextFilename.c_str());
    try {
        ReserveRows(next.sources,count);ReserveRows(next.vertexData,count);
        for(std::size_t at=0;at<count;++at) {
            auto* source=sources[at];
            if(!source||source->reference.methods!=&NativeGameGlobalVertexDataSourceMethods().reference)
                Fail("source DATA contains a non-native GlobalVertexDataSrc");
            AddActorReference(&source->reference);
            next.sources.entries[next.sources.count++]=source;
            next.vertexData.entries[next.vertexData.count++]=nullptr;
        }
    }catch(...){ClearNativeCityVertexFactoryMembers(next);throw;}
    Clear();s.diagnosticFilename.swap(nextFilename);s.data=next;
    s.data.diagnosticFilename=s.diagnosticFilename.c_str();s.prepared=true;
}
void GameProcessCityVertexFactory::PrepareSources(GameProcessCitySceneData& source,const char* filename) {
    const auto count=source.Data().vertices.size();
    std::vector<NativeGameGlobalVertexDataSource*> native;native.reserve(count);
    for(std::size_t at=0;at<count;++at)native.push_back(&source.VertexSource(at));
    PrepareSources(native.data(),native.size(),filename);
}
bool GameProcessCityVertexFactory::Prepared() const noexcept{return state_->prepared;}
NativeGameMeshVertexFactory& GameProcessCityVertexFactory::Factory() {
    auto& s=*state_;s.Require();if(!s.prepared)Fail("source DATA is not prepared");return s.data.factory;
}
NativeGameGlobalVertexData* GameProcessCityVertexFactory::Acquire(NativeGameGlobalVertexDataSource& source,std::int32_t index) {
    auto& factory=Factory();return factory.methods->acquire(&factory,&source,index);
}
NativeGameGlobalVertexData* GameProcessCityVertexFactory::Acquire(std::int32_t index) {
    auto& factory=Factory();auto& s=*state_;
    auto* source=index>=0&&index<s.data.sources.count?s.data.sources.entries[index]:nullptr;
    return factory.methods->acquire(&factory,source,index);
}
const NativeCityVertexFactoryMemberData& GameProcessCityVertexFactory::Members() const {
    if(!state_->prepared)Fail("source DATA is not prepared");return state_->data;
}
NativeGameGlobalVertexData* GameProcessCityVertexFactory::Cached(std::int32_t index) const {
    const auto& data=Members();return index>=0&&index<data.vertexData.count?data.vertexData.entries[index]:nullptr;
}
void GameProcessCityVertexFactory::Clear() {
    auto& s=*state_;s.prepared=false;ClearNativeCityVertexFactoryMembers(s.data);s.diagnosticFilename.clear();
}
}
