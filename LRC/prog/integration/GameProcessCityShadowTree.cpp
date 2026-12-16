#include "GameProcessCityShadowTree.h"
#include "GameProcessFoundation.h"
#include "GameNativeVertexData.h"
#include "include/native_dx9_driver_dispatch.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <exception>
#include <limits>
#include <new>
#include <utility>

namespace lrc::game {
namespace {
namespace dx=dagor_native::dx9;
constexpr std::uint32_t oldVersion=0x20051101u,newVersion=0x20060109u;
[[noreturn]]void Fail(const char* reason){
    throw resources::ResourceError(std::string("Original city shadow receiver tree: ")+reason);
}
bool Recognized(std::uint32_t version){return version==oldVersion||version==newVersion;}

class DataCursor {
public:
    const std::vector<std::uint8_t>& bytes;std::size_t position=0;
    explicit DataCursor(const std::vector<std::uint8_t>& b):bytes(b){
        if(b.size()>0x04000000u)Fail("shadow DATA exceeds the finite city payload bound");
    }
    void Read(void* target,std::size_t count){
        if(count>bytes.size()-position)Fail("truncated original shadow field");
        if(count)std::memcpy(target,bytes.data()+position,count);position+=count;
    }
    template<class T>T Word(){T value;Read(&value,sizeof value);return value;}
    std::uint32_t Count(std::size_t minimumBytes){
        const auto value=Word<std::int32_t>();
        if(value<0||std::size_t(value)>(bytes.size()-position)/minimumBytes)
            Fail("serialized shadow count exceeds its bounded remaining bytes");
        return static_cast<std::uint32_t>(value);
    }
    void Box(){
        float bounds[6];Read(bounds,sizeof bounds);
        for(auto value:bounds)if(!std::isfinite(value))Fail("nonfinite original shadow bounds");
    }
};
void InspectNode(DataCursor& input,std::uint32_t level,NativeCityShadowTreeDataSummary& out,
    const CityShaderSceneData& data){
    ++out.internalNodes;input.Box();
    for(unsigned child=0;child<4;++child){
        if(!input.Word<std::uint32_t>())continue;
        //0066AACC..F7 compares the unsigned level with depth-1.
        if(level<out.depth-1){InspectNode(input,level+1,out,data);continue;}
        ++out.leafNodes;input.Box();
        const auto rows=input.Count(out.version>=newVersion?12:8);
        for(std::uint32_t at=0;at<rows;++at){
            ++out.receiverRows;const auto source=input.Word<std::int32_t>();
            if(source<0||std::size_t(source)>=data.vertices.size())
                Fail("receiver source index exceeds the actual serialized vertex table");
            out.sourceIndices.push_back(source);
            if(out.version>=newVersion)(void)input.Word<std::uint32_t>();
            const auto triangles=input.Count(4);out.triangleIndices+=triangles;
            const auto& vertex=data.vertices[source];
            const auto indices=vertex.indices16.empty()?vertex.indices32.size():vertex.indices16.size();
            for(std::uint32_t triangle=0;triangle<triangles;++triangle){
                //0066AEDB..E8 reads DWORD and stores DX: high bits are
                //intentionally discarded,not rejected or widened to DWORD.
                const auto index=static_cast<std::uint16_t>(input.Word<std::uint32_t>());
                if(std::size_t(index)>=indices/3)
                    Fail("truncated WORD triangle index exceeds its true source faces");
            }
        }
    }
}
void Read(NativeCityShadowTreeInput* input,void* target,std::int32_t bytes){
    if(!input||!input->methods||!input->methods->read)Fail("original native read+04 leaf is absent");
    input->methods->read(input,target,bytes);
}
template<class T>T Word(NativeCityShadowTreeInput* input){T value;Read(input,&value,sizeof value);return value;}
struct MemoryInput final:NativeCityShadowTreeInput {
    const std::vector<std::uint8_t>& bytes;std::size_t position=0;
    explicit MemoryInput(const std::vector<std::uint8_t>& b):bytes(b){methods=&Methods();}
    static void __fastcall ReadBytes(NativeCityShadowTreeInput* p,void*,void* out,std::int32_t count){
        auto& self=*static_cast<MemoryInput*>(p);
        if(count<0||std::size_t(count)>self.bytes.size()-self.position)Fail("native read crosses the validated shadow bytes");
        if(count)std::memcpy(out,self.bytes.data()+self.position,count);self.position+=count;
    }
    static void __fastcall Seek(NativeCityShadowTreeInput* p,void*,std::int32_t delta){
        auto& self=*static_cast<MemoryInput*>(p);const auto to=std::int64_t(self.position)+delta;
        if(to<0||std::uint64_t(to)>self.bytes.size())Fail("native seekRelative+14 crosses its shadow slice");
        self.position=static_cast<std::size_t>(to);
    }
    static const NativeCityShadowTreeInputMethods& Methods(){
        static const NativeCityShadowTreeInputMethods table{0,
            reinterpret_cast<decltype(NativeCityShadowTreeInputMethods::read)>(&ReadBytes),0,0,0,
            reinterpret_cast<decltype(NativeCityShadowTreeInputMethods::seekRelative)>(&Seek)};
        return table;
    }
};

NativeScoreAllocator* Temporary(){
    auto* allocator=lrc_score_host::temporaryAllocator;
    if(!allocator||!allocator->methods||!allocator->methods->allocate||!allocator->methods->release)
        Fail("captured native TEMP allocator009B6A38 is absent");
    return allocator;
}
NativeScoreAllocator* Score(){
    auto* allocator=lrc_score_host::scoreAllocator;
    if(!allocator||!allocator->methods||!allocator->methods->reallocate||
        !allocator->methods->blockSize||!allocator->methods->release)
        Fail("captured native SCORE allocator009B6A30 is absent");
    return allocator;
}
NativeGameSceneShadowTree* AllocateNode(bool leaf){
    auto* allocator=Temporary();
    auto* node=static_cast<NativeGameSceneShadowTree*>(allocator->methods->allocate(allocator,0x28));
    if(!node)throw std::bad_alloc();
    //0066AA2F..72 /0066AB57..A1. Initialize the union BEFORE publishing it
    //so any bounded read/OOM exception can safely use the native destructor.
    const float maximum=(std::numeric_limits<float>::max)();
    node->bounds.minimum={maximum,maximum,maximum};
    node->bounds.maximum={-maximum,-maximum,-maximum};
    if(leaf)node->geometry.initialize(Score());
    else for(auto*& child:node->children)child=nullptr;
    return node;
}
template<class T>void Reserve(ScoreNativeTable<T>& table,std::int32_t count){
    if(count<0||std::size_t(count)>std::size_t((std::numeric_limits<std::int32_t>::max)())/sizeof(T))
        Fail("native receiver allocation count overflow");
    if(count<=table.capacity)return;
    auto* entries=static_cast<T*>(table.allocator->methods->reallocate(table.allocator,table.entries,
        static_cast<std::uint32_t>(count*sizeof(T))));
    //The original null-return continuation cannot be safely dereferenced.
    //The host throws with the previous header intact instead of fake data.
    if(!entries)throw std::bad_alloc();
    table.entries=entries;table.capacity=table.allocator->methods->blockSize(table.allocator,entries)/sizeof(T);
    if(table.capacity<count)Fail("captured allocator returned a short native receiver array");
}
void ResizeGeometry(ScoreNativeTable<NativeGameSceneShadowSourceGeometry>& table,std::int32_t count){
    Reserve(table,count);
    if(count>table.count){
        for(auto at=table.count;at<count;++at){
            auto& row=table.entries[at];std::memset(&row,0,sizeof row);
            row.triangleIndices.initialize(Score());
        }
    }else for(auto at=count;at<table.count;++at)table.entries[at].triangleIndices.release();
    table.count=count;
}
const dagor_native::shaders::ShaderMeshDeclaration& Declaration(NativeGameGlobalVertexData& data){
    auto& declarations=GameNativeVertexDataServices::Required().declarations.declarations;
    if(data.declaration<0||data.declaration>=declarations.storage.count)
        Fail("receiver GVD has no actual canonical declaration index");
    return declarations[data.declaration];
}
void RequireRenderer(GameProcessCityShadowRenderer& owner){
    if(!owner.Active())Fail("the canonical shared shadow renderer leaf is inactive");
    //Idempotent Activate validates the SAME native material/buffer/cache/
    //allocator composition and rebinds its existing cells; no second owner.
    owner.Activate();
    auto* driver=owner.Materials().driver;
    if(!driver||!dx::Methods(*driver).GetDriverDevice||!dx::Methods(*driver).GetDriverDevice(driver))
        Fail("recognized shadow receivers require the actual initialized DX9 renderer before native mutation");
    auto* renderer=owner.RendererCell();
    if(renderer&&(renderer->references<=0||renderer->references==(std::numeric_limits<std::int32_t>::max)()))
        Fail("canonical shared shadow renderer reference count is invalid");
}
}

NativeCityShadowTreeDataSummary InspectNativeCityShadowTreeData(const CityShaderSceneData& data){
    DataCursor input(data.shadowSerialized);NativeCityShadowTreeDataSummary out;
    out.version=input.Word<std::uint32_t>();out.recognized=Recognized(out.version);
    if(!out.recognized)return out; //native seek(-4),no renderer,depth0
    out.depth=input.Word<std::uint32_t>();
    //A host guard for recursion/stack exhaustion,not a replacement of the
    //native quadtree policy. Shipped witnesses remain within this bound.
    if(out.depth>64)Fail("original receiver depth exceeds the finite native recursion boundary64");
    if(out.depth)InspectNode(input,0,out,data);
    out.trailingWord=input.Word<std::uint32_t>();out.consumedBytes=static_cast<std::uint32_t>(input.position);
    std::sort(out.sourceIndices.begin(),out.sourceIndices.end());
    out.sourceIndices.erase(std::unique(out.sourceIndices.begin(),out.sourceIndices.end()),out.sourceIndices.end());
    return out;
}

//0066A9B0's empty-tree construction/read body. All seven stack arguments
//are retained by this genuine native callback ABI (compiler emits RET1C).
void __fastcall ReadNativeCitySceneShadowTree(NativeCityShadowTreeMemberData* scene,void*,
    NativeGameSceneShadowTree** output,std::uint32_t level,std::uint32_t depth,
    NativeCityShadowTreeInput* input,NativeCitySceneObjectGetter* getter,
    NativeGameMeshVertexFactory* factory,std::uint32_t version){
    if(!scene||!output||*output||!depth||level>=depth||!Recognized(version))
        Fail("recursive receiver body requires an empty native output and valid original level/version");
    auto* node=AllocateNode(false);*output=node;Read(input,&node->bounds,24);
    for(unsigned child=0;child<4;++child){
        if(!Word<std::uint32_t>(input))continue;
        if(level<depth-1){
            ReadNativeCitySceneShadowTree(scene,nullptr,&node->children[child],level+1,depth,input,getter,factory,version);
            continue;
        }
        auto* leaf=AllocateNode(true);node->children[child]=leaf;Read(input,&leaf->bounds,24);
        ResizeGeometry(leaf->geometry,Word<std::int32_t>(input));
        for(std::int32_t at=0;at<leaf->geometry.count;++at){
            auto& row=leaf->geometry.entries[at];const auto index=Word<std::int32_t>(input);
            if(!getter||!getter->methods||!getter->methods->source)
                Fail("the original source getter+04 is absent");
            auto* source=getter->methods->source(getter,index);
            if(!factory||!factory->methods||!factory->methods->acquire)
                Fail("the original GVD factory+00 is absent");
            auto* vertices=factory->methods->acquire(factory,source,index); //borrowed,NO AddRef
            if(!vertices)Fail("original receiver factory returned no genuine GlobalGVD");
            //0066ADEE..AE2A: row+04 <- 0064C1C4 (declaration entry +08 = driver handle), row+0C <- 0064C1D0 (entry +0C = stride)
            row.vertices=vertices->vertices;row.declaration=Declaration(*vertices).driverHandle;
            row.indices=vertices->indices;row.stride=Declaration(*vertices).stride;
            row.flags=version>=newVersion?Word<std::uint32_t>(input):0;
            const auto triangles=Word<std::int32_t>(input);Reserve(row.triangleIndices,triangles);
            row.triangleIndices.count=triangles;
            for(std::int32_t triangle=0;triangle<triangles;++triangle)
                row.triangleIndices.entries[triangle]=static_cast<std::uint16_t>(Word<std::uint32_t>(input));
        }
    }
}
void __fastcall LoadNativeCitySceneShadowTree(NativeCityShadowTreeMemberData* scene,void*,
    NativeCityShadowTreeInput* input,NativeCitySceneObjectGetter* getter,NativeGameMeshVertexFactory* factory){
    if(!scene||scene->renderer||scene->root||scene->geometry.count||scene->geometry.entries)
        Fail("native receiver loader requires an empty shadow-only member frame");
    const auto version=Word<std::uint32_t>(input);
    if(!Recognized(version)){
        scene->depth=0;
        if(!input->methods->seekRelative)Fail("original unsupported-version seekRelative+14 leaf is absent");
        input->methods->seekRelative(input,-4);return; //0066A8F6..91A
    }
    scene->renderer=AcquireGameSceneShadowRenderer(); //0066A924,true shared-cell acquisition
    if(!scene->renderer)throw std::bad_alloc();
    scene->depth=Word<std::int32_t>(input);
    if(scene->depth)ReadNativeCitySceneShadowTree(scene,nullptr,&scene->root,0,
        static_cast<std::uint32_t>(scene->depth),input,getter,factory,version);
    (void)Word<std::uint32_t>(input); //original trailing DWORD,no invented magic
}

struct GameProcessCityShadowTree::State {
    GameProcessCityShadowRenderer& renderer;
    struct Graph {
        GameProcessCityShadowRenderer& owner;
        NativeScoreAllocator* temporary;
        NativeCityShadowTreeMemberData frame{};
        NativeCityShadowTreeDataSummary summary;
        GameProcessCitySceneLoader* loader;
        const NativeCityShaderSceneMemberData* memberIdentity;
        const NativeCitySceneLoadCallbackMemberData* callbackIdentity;
        NativeCitySceneLoadCallbackMemberData borrowed{}; //POD headers,NO owning destructor
        struct Source {std::int32_t index;NativeGameGlobalVertexDataSource* source;NativeGameGlobalVertexData* vertices;};
        std::vector<Source> sources;
        const std::uint8_t* shadowIdentity;
        std::size_t shadowBytes;
        Graph(GameProcessCityShadowRenderer& o,GameProcessCitySceneLoader& l,NativeCityShadowTreeDataSummary data)
            :owner(o),temporary(Temporary()),summary(std::move(data)),loader(&l),memberIdentity(&l.Members()),
             callbackIdentity(&l.LoadCallbackMembers()),borrowed(l.LoadCallbackMembers()),
             shadowIdentity(l.SerializedData().shadowSerialized.data()),shadowBytes(l.SerializedData().shadowSerialized.size()){
            frame.geometry.initialize(Score());
        }
        ~Graph(){try{Clear();}catch(...){std::terminate();}}
        void Clear(){
            if((frame.renderer||frame.root||frame.geometry.entries)&&!owner.Active())
                Fail("clear receiver borrowers before the canonical shadow renderer is deactivated");
            auto* root=frame.root;
            ClearNativeCitySceneShadowTreeMembers(&frame); //real0066D6C8,NO GVD/VB/IB release
            if(root)temporary->methods->release(temporary,root); //original Clear omits root0x28
            frame.depth=0;
        }
        void Validate()const{
            if(!loader->MembersPrepared()||&loader->Members()!=memberIdentity||
                &loader->LoadCallbackMembers()!=callbackIdentity)
                Fail("the borrowed city Loader was cleared or replaced before its receiver tree");
            const auto& cb=loader->LoadCallbackMembers();const auto& bytes=loader->SerializedData().shadowSerialized;
            if(cb.objects.methods!=borrowed.objects.methods||cb.vertex.factory.methods!=borrowed.vertex.factory.methods||
                cb.vertex.sources.entries!=borrowed.vertex.sources.entries||cb.vertex.sources.count!=borrowed.vertex.sources.count||
                cb.vertex.vertexData.entries!=borrowed.vertex.vertexData.entries||cb.vertex.vertexData.count!=borrowed.vertex.vertexData.count||
                bytes.data()!=shadowIdentity||bytes.size()!=shadowBytes)
                Fail("borrowed LoadCB/data table identity changed before receiver destruction");
            if(!sources.empty()&&!loader->MeshesBuilt())Fail("borrowed receiver GVDs are no longer built");
            for(const auto& value:sources)
                if(cb.vertex.sources.entries[value.index]!=value.source||cb.vertex.vertexData.entries[value.index]!=value.vertices)
                    Fail("borrowed receiver source/GlobalGVD identity changed");
            if(frame.renderer&&(!owner.Active()||owner.RendererCell()!=frame.renderer))
                Fail("receiver no longer borrows the canonical live shadow renderer");
        }
    };
    std::unique_ptr<Graph> graph;
    explicit State(GameProcessCityShadowRenderer& r):renderer(r){}
    Graph& Required()const{if(!graph)Fail("no original receiver tree has been loaded");graph->Validate();return *graph;}
    void ValidateSources(Graph& graph){
        auto& foundation=renderer.Foundation();auto& vertices=GameNativeVertexDataServices::Required();
        if(&GameFoundationBridge::Required()!=&foundation.Bridge()||&vertices.foundation!=&foundation.Bridge()||
            &vertices.declarations!=&renderer.RenderCache().declarations||
            graph.borrowed.vertex.factory.methods!=&NativeCityVertexFactoryMethods(NativeCityVertexFactoryKind::BinaryScene))
            Fail("receiver Loader must borrow the SAME Foundation/native vertex/declaration/BinaryGVD owners");
        const auto& source=graph.borrowed.vertex.sources;const auto& cached=graph.borrowed.vertex.vertexData;
        if(source.count<0||cached.count!=source.count||source.count!=std::int32_t(graph.loader->SerializedData().vertices.size())||
            (source.count&&(!source.entries||!cached.entries)))Fail("original parallel source/GlobalGVD cache tables differ");
        if(!graph.summary.sourceIndices.empty()&&!graph.loader->MeshesBuilt())
            Fail("build the genuine Loader GPU meshes/GVDs before borrowing receiver geometry");
        graph.sources.reserve(graph.summary.sourceIndices.size());
        for(const auto index:graph.summary.sourceIndices){
            auto* input=source.entries[index];auto* data=cached.entries[index];
            if(!input||input->reference.methods!=&NativeGameGlobalVertexDataSourceMethods().reference||
                !data||data->reference.methods!=&NativeGameGlobalVertexDataMethods().reference||
                !data->vertices||!data->indices||!data->vertices->vtableIdentity||!data->indices->vtableIdentity)
                Fail("receiver requires a genuine cached GlobalGVD and live native VB/IB,not CPU source data");
            const auto& declaration=Declaration(*data);
            if(declaration.stride<=0||declaration.driverHandle<0)Fail("receiver declaration lacks its real stride/driver handle");
            graph.sources.push_back({index,input,data}); //borrowed pointers only,NO AddRef
        }
    }
};

GameProcessCityShadowTree::GameProcessCityShadowTree(GameProcessCityShadowRenderer& renderer)
    :state_(std::make_unique<State>(renderer)){}
GameProcessCityShadowTree::~GameProcessCityShadowTree(){try{Clear();}catch(...){std::terminate();}}
void GameProcessCityShadowTree::LoadReceivers(GameProcessCitySceneLoader& loader){
    auto& state=*state_;
    if(!loader.MembersPrepared())Fail("prepare the actual city Loader before receiver loading");
    auto summary=InspectNativeCityShadowTreeData(loader.SerializedData()); //before mutation
    auto next=std::make_unique<State::Graph>(state.renderer,loader,std::move(summary));
    state.ValidateSources(*next);
    if(next->summary.recognized)RequireRenderer(state.renderer); //before any native allocation/acquisition
    MemoryInput input(loader.SerializedData().shadowSerialized);
    LoadNativeCitySceneShadowTree(&next->frame,nullptr,&input,&next->borrowed.objects,&next->borrowed.vertex.factory);
    if(input.position!=next->summary.consumedBytes||
        next->frame.depth!=std::int32_t(next->summary.depth))Fail("typed original receiver body consumed different DATA/depth");
    next->Validate();state.graph=std::move(next); //failure preserves existing tree/borrower
}
void GameProcessCityShadowTree::Clear(){
    if(!state_->graph)return;state_->graph->Clear();state_->graph.reset();
}
bool GameProcessCityShadowTree::Loaded()const noexcept{return state_->graph!=nullptr;}
const NativeCityShadowTreeDataSummary& GameProcessCityShadowTree::DataSummary()const{return state_->Required().summary;}
NativeGameSceneShadowTree* GameProcessCityShadowTree::Root()const{return state_->Required().frame.root;}
std::int32_t GameProcessCityShadowTree::Depth()const{return state_->Required().frame.depth;}
NativeGameSceneShadowRenderer* GameProcessCityShadowTree::Renderer()const{return state_->Required().frame.renderer;}
void GameProcessCityShadowTree::ValidateBorrowedScene()const{(void)state_->Required();}
}
