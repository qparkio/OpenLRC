#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "GameProcessBinaryDumpResources.h"
#include "LrcLog.h"
#include "GameProcessCityTextures.h"
#include "GameProcessFoundation.h"
#include "GameApplicationWorld.h"
#include "GameApplicationSceneLoading.h"
#include "GameShaderMaterialBridge.h"
#include "game/GameTrackStorage.h"
#include "recovery/lrc_level_pack.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <exception>
#include <limits>
#include <new>
#include <utility>

namespace lrc::game {
namespace {
constexpr std::uint32_t texp=0x50584554u,stxp=0x50585473u;
constexpr std::uint32_t envi=0x49564e45u,scn=0x4e435300u,scnh=0x484e4353u,end=0x444e4500u;
[[noreturn]] void Fail(const char* reason) {
    throw resources::ResourceError(std::string("Original DBLD resource owner: ")+reason);
}
[[noreturn]] void Unsupported(std::uint32_t tag) {
    char text[120];std::snprintf(text,sizeof(text),"required tag0x%08X has no complete resource endpoint in the bounded DBLD backend",tag);
    Fail(text);
}
template<class T>void Resize(ScoreNativeTable<T>& table,std::size_t count) {
    if(count>std::size_t(std::numeric_limits<std::int32_t>::max())/sizeof(T))Fail("native Tab size exceeds its signed byte range");
    if(count>std::size_t(table.capacity)) {
        auto* result=static_cast<T*>(table.allocator->methods->reallocate(table.allocator,table.entries,static_cast<std::uint32_t>(count*sizeof(T))));
        if(!result)throw std::bad_alloc();
        table.entries=result;table.capacity=table.allocator->methods->blockSize(table.allocator,result)/sizeof(T);
        if(table.capacity<static_cast<std::int32_t>(count))Fail("captured allocator returned a short Tab");
    }
    table.count=static_cast<std::int32_t>(count);
}
void AssignString(NativeScoreString& text,const char* value) {
    const auto length=std::strlen(value);
    if(length>=std::size_t(std::numeric_limits<std::int32_t>::max()))Fail("native String size overflow");
    auto* memory=static_cast<char*>(text.allocator->methods->allocate(text.allocator,static_cast<std::uint32_t>(length+1)));
    if(!memory)throw std::bad_alloc();
    text.characters=memory;text.count=static_cast<std::int32_t>(length+1);
    text.capacity=text.allocator->methods->blockSize(text.allocator,memory);
    if(text.capacity<text.count)Fail("captured allocator returned a short String");
    std::memcpy(memory,value,length+1);
}
struct FileLease {
    foundation::FileSystemRegistry* files=nullptr;
    foundation::FileHandle* handle=nullptr;
    FileLease(foundation::FileSystemRegistry& f,foundation::FileHandle* h):files(&f),handle(h){}
    FileLease(FileLease&& from)noexcept:files(from.files),handle(from.handle){from.handle=nullptr;}
    ~FileLease(){if(handle)files->Close(handle);}
    FileLease(const FileLease&)=delete;
};
// Actual VFS/FileInput, with a separate typed ResourcePackInput view. The
// declared member order destroys FileInput's blocks before closing its handle.
// Each load owns its I/O scope; it does not invent a second global .pak cache.
class DumpFileInput final:public resources::ResourcePackInput {
public:
    DumpFileInput(FileLease&& file,std::int32_t bytes):file_(std::move(file)),input_(file_.handle),end_(bytes){}
    void SetEntry(std::int32_t begin,std::int32_t bytes) {
        if(!blocks_.empty()||begin<0||bytes<0||std::int64_t(begin)+bytes>end_)Fail("invalid .pak entry input range");
        begin_=begin;end_=begin+bytes;SeekTo(begin);
    }
    void Read(void* output,std::int32_t bytes)override {
        const auto position=Tell();if(bytes<0||position<Lower()||std::int64_t(position)+bytes>Upper())Fail("read exceeds its genuine DBLD/active block range");
        input_.Read(output,bytes);
    }
    std::int32_t Tell()const override{return input_.Tell();}
    void SeekTo(std::int32_t position)override {
        if(position<Lower()||position>Upper())Fail("seek exceeds its genuine DBLD/active block range");input_.SeekTo(position);
    }
    void SeekRelative(std::int32_t delta)override {
        const auto position=std::int64_t(Tell())+delta;
        if(position<std::numeric_limits<std::int32_t>::min()||position>std::numeric_limits<std::int32_t>::max())Fail("relative input seek overflow");
        SeekTo(static_cast<std::int32_t>(position));
    }
    std::int32_t BeginBlock()override {
        const auto available=Upper()-Tell();if(available<4)Fail("truncated active block length");
        const auto length=input_.BeginBlock();
        if(length<0||length>available-4)Fail("nested input block exceeds its parent");
        blocks_.push_back({Tell(),Tell()+length});return length;
    }
    void EndBlock()override {
        if(blocks_.empty())Fail("EndBlock without its actual FileInput block");
        input_.EndBlock();blocks_.pop_back();
    }
    std::size_t Depth()const noexcept{return blocks_.size();}
    foundation::FileInput& FileInput()noexcept{return input_;}
private:
    std::int32_t Lower()const noexcept{return blocks_.empty()?begin_:blocks_.back().first;}
    std::int32_t Upper()const noexcept{return blocks_.empty()?end_:blocks_.back().second;}
    FileLease file_;
    mutable foundation::FileInput input_;
    std::int32_t begin_=0,end_;
    std::vector<std::pair<std::int32_t,std::int32_t>> blocks_;
};
struct OpenedDump {
    std::unique_ptr<DumpFileInput> input;
    BinaryDumpInputRange range;
};
std::unique_ptr<DumpFileInput> OpenFile(GameProcessFoundation& foundation,const char* name,std::int32_t& size) {
    auto& files=foundation.Files();auto* file=files.Open(name,0x11u); //006BC240's native level-read flags
    if(!file)return nullptr;
    FileLease lease(files,file);size=files.GetSize(*file);
    if(size<0)Fail("actual VFS file size is unavailable");
    return std::make_unique<DumpFileInput>(std::move(lease),size);
}
OpenedDump OpenDump(GameProcessFoundation& foundation,const char* requested,BinaryDumpInputPolicy policy) {
    OpenedDump result;
    if(!requested||!*requested)return result;
    result.range.requestedName=requested;
    const auto slash=result.range.requestedName.find_last_of("/\\");
    //006BCE55 terminates at the final separator; absent separators leave the
    //whole name as the prefix. The special separator-at-zero branch skips .pak.
    if(policy==BinaryDumpInputPolicy::ArchiveThenDirect&&slash!=0) {
        const auto archive=result.range.requestedName.substr(0,slash)+".pak.bin";
        std::int32_t size=0;auto input=OpenFile(foundation,archive.c_str(),size);
        if(input&&size>=4) {
            std::uint32_t magic=0;input->Read(&magic,4);
            if(magic==resources::LevelPackDirectoryView::Magic) {
                if(size<12)Fail("truncated genuine level-pack directory header");
                std::uint32_t bytes=0,count=0;input->Read(&bytes,4);input->Read(&count,4);
                if(bytes>static_cast<std::uint32_t>(size-12))Fail("level-pack metadata exceeds the actual file");
                std::vector<std::uint8_t> metadata(bytes);if(bytes)input->Read(metadata.data(),static_cast<std::int32_t>(bytes));
                resources::LevelPackDirectoryView directory(metadata.data(),bytes,count,size);
                for(std::uint32_t at=0;at<directory.Count();++at) {
                    const auto row=directory.Entry(at);
                    if(::_stricmp(row.name,requested)!=0)continue;
                    if(row.size>std::uint32_t(std::numeric_limits<std::int32_t>::max())||row.offset>std::uint32_t(std::numeric_limits<std::int32_t>::max()))Fail("level-pack entry exceeds the signed native input range");
                    result.range.openedName=archive;result.range.offset=static_cast<std::int32_t>(row.offset);
                    result.range.bytes=static_cast<std::int32_t>(row.size);result.range.archived=true;
                    input->SetEntry(result.range.offset,result.range.bytes);result.input=std::move(input);return result;
                }
                return result; //VALID archive, entry missing: original NO direct fallback
            }
        }
    }
    std::int32_t size=0;result.input=OpenFile(foundation,requested,size);
    if(result.input){result.range.openedName=requested;result.range.bytes=size;}
    return result;
}
const NativeCityDbldBlock* TextureBlock(const NativeCityDbldEnvelope& envelope) {
    const NativeCityDbldBlock* result=nullptr;
    for(const auto& block:envelope.blocks)if(block.tag==texp||block.tag==stxp) {
        if(result)Fail("multiple TEXP/sTXP blocks require the unbounded original resource dispatcher");result=&block;
    }
    return result;
}
void ValidateEnd(const NativeCityDbldEnvelope& envelope) {
    if(envelope.blocks.empty()||envelope.blocks.back().tag!=end)Fail("DBLD envelope has no terminal original END block");
    for(std::size_t at=0;at+1<envelope.blocks.size();++at)if(envelope.blocks[at].tag==end)Fail("blocks after original END are unsupported by this bounded load");
}
std::string TexturePackPath(resources::ResourcePackInput& input,const NativeCityDbldBlock& block) {
    if(block.tag!=texp||block.payloadBytes<8)Fail("master texture lease requires the genuine TEXP block");
    input.SeekTo(block.payloadOffset);std::uint32_t count=0;input.Read(&count,4);
    const auto aligned=(std::uint64_t(count)+3u)&~std::uint64_t(3u);
    if(!count||aligned+8u>std::uint32_t(block.payloadBytes))Fail("TEXP filename/alignment exceeds its genuine block");
    std::string path(count,'\0');input.Read(&path[0],static_cast<std::int32_t>(count));
    if(path.find('\0')!=std::string::npos)Fail("TEXP filename contains an embedded terminator");
    return path;
}
bool IsScene(std::uint32_t tag)noexcept{return tag==envi||tag==scn||tag==scnh;}
void ValidateSupported(std::uint32_t tag, const GameBinaryDumpListener& listener) {
    if (tag == 0x534c504fu && listener.HandlesPlacements()) return;
    //These native families have separate create/include/RT/placement readers,
    //not present in this finite owner. Never let a default listener mask them.
    switch(tag){case 0x58455400u:case 0x2e584554u:case 0x434e4900u:
        case 0x54520000u:case 0x534c504fu:Unsupported(tag);default:break;}
}
class JobProgress final {
public:
    NativeGameMaterialElementProgress prefix;
    NativeProcessSceneLoadingJob& job;
    explicit JobProgress(NativeProcessSceneLoadingJob& value):prefix{&methods},job(value) {
        if(!job.methods||!job.methods->source)Fail("native loading job has no genuine source callback");
    }
private:
    static void __fastcall Step(NativeGameMaterialElementProgress* p,void*,const char* file,std::int32_t line) {
        //Explicit composed prefix, not a cast of the original two-slot job.
        auto& self=*reinterpret_cast<JobProgress*>(p);(void)self.job.methods->source(&self.job,file,line);
    }
    static const NativeGameMaterialElementProgressMethods methods;
};
const NativeGameMaterialElementProgressMethods JobProgress::methods{
    reinterpret_cast<decltype(NativeGameMaterialElementProgressMethods::step)>(&JobProgress::Step)};
}

struct GameProcessBinaryDumpResources::State {
    struct FactoryBridge {
        NativeBinaryDumpPackFactory prefix;
        State* state;
    };
    struct Graph {
        struct Resolver final:dagor_native::shaders::MaterialTextureResolver {
            Graph& graph;explicit Resolver(Graph& value):graph(value){}
            std::int32_t Resolve(std::int32_t index)override {
                if(index==-1)return -1;
                if(index<0||index>=graph.localTextures.count)Fail("local texture index exceeds its actual DBLD table");
                const auto id=graph.localTextures.entries[index];graph.owner.ValidateId(id);return id;
            }
        } resolver;
        struct Publication {NativeGameShaderScene* scene;bool sky;bool attempted;};
        State& owner;
        NativeBinaryDumpMemberData* native=nullptr;
        ScoreNativeTable<std::int32_t> localTextures{};
        NativeScoreString packPath{};
        NativeCityDbldEnvelope envelope{};
        BinaryDumpInputRange route;
        BinaryDumpTextureSource source=BinaryDumpTextureSource::None;
        std::vector<Publication> publications;
        bool full=false,rollbackFailed=false,callbacksActive=false;
        std::int32_t resourceId=-1;
        Graph(State& s):resolver(*this),owner(s) {
            auto& bridge=s.foundation.Bridge();localTextures.initialize(bridge.RequiredDefaultAllocator());
            packPath={0,0,nullptr,bridge.RequiredStringAllocator()};
            auto* allocator=bridge.Manager2Allocator();if(!allocator)Fail("native Manager2 allocator is unavailable");
            native=static_cast<NativeBinaryDumpMemberData*>(allocator->methods->allocate(allocator,0x44));
            if(!native)throw std::bad_alloc();std::memset(native,0,0x44);
            try {
                native->rawTextures.initialize(bridge.RequiredScoreAllocator());native->textureIds.initialize(bridge.RequiredScoreAllocator());
                native->skies.initialize(bridge.RequiredScoreAllocator());native->scenes.initialize(bridge.RequiredScoreAllocator());
            }catch(...){bridge.ReleaseAnyMemory(native);native=nullptr;throw;}
        }
        ~Graph() {
            //Scenes are explicitly released BEFORE this storage destructor.
            //A graph's IDs and +40 context only borrow the canonical lease.
            if(native){native->scenes.release();native->skies.release();native->textureIds.release();native->rawTextures.release();owner.foundation.Bridge().ReleaseAnyMemory(native);}
            localTextures.release();track_storage::Release(packPath);
        }
        void Map(const NativeSceneFlareTextureMap& context) {
            Resize(localTextures,envelope.textureIndices.size());Resize(native->textureIds,envelope.textureIndices.size());
            for(std::size_t at=0;at<envelope.textureIndices.size();++at) {
                const auto index=envelope.textureIndices[at];
                if(index>=std::uint32_t(context.count))Fail("serialized pack index exceeds the canonical lease");
                const auto id=context.entries[index];owner.ValidateId(id);localTextures.entries[at]=id;native->textureIds.entries[at]=id;
            }
            native->registeredPack=source==BinaryDumpTextureSource::RegisteredPack?owner.lease:nullptr;
        }
    };
    class WorldListener:public GameBinaryDumpListener {
    public:
        State& owner;NativeGameApplicationWorldIdentity& world;
        WorldListener(State& s,NativeGameApplicationWorldIdentity& w):owner(s),world(w){}
        void ValidateBorrowedOwners(GameProcessFoundation& f,resources::ManagedTextureManager& m,resources::ResourceLoadingRuntime& l)const override {
            owner.worldDispatch->ValidateBorrowedOwners(f,m,l);owner.worldDispatch->ValidateWorld(world);
            const auto* t=world.methods;
            if(!t||!t->floatingPointTarget||!t->targetMode||!t->unusedWord||!t->environmentValue||!t->acceptsScene||!t->publishSky||!t->addScene||!t->extraBlock||!t->unused28||!t->removeScene||!t->clearScenes)
                Fail("World listener lacks its genuine complete callback table");
        }
        void ValidateExtraBlock(std::int32_t id,const NativeCityDbldBlock& block)const override {owner.worldDispatch->ValidateExtraBlock(world,id,block);}
        bool FloatingPointTarget()override{return world.methods->floatingPointTarget(&world)!=0;}
        std::int32_t TargetMode()override{return static_cast<std::int32_t>(world.methods->targetMode(&world));}
        std::uint32_t EnvironmentValue(const char* name)override{return world.methods->environmentValue(&world,reinterpret_cast<std::uint32_t>(name));}
        bool Accepts(std::int32_t id,std::uint32_t tag)override{return world.methods->acceptsScene(&world,id,tag)!=0;}
        std::uint32_t TexturePathPrefix()override{return world.methods->unused28(&world);}
        void PublishSky(std::int32_t id,NativeGameShaderScene& scene)override{world.methods->publishSky(&world,id,&scene);}
        void AddScene(std::int32_t id,NativeGameShaderScene&,streaming::StreamingScene& scene)override{(void)world.methods->addScene(&world,id,&scene);}
        bool ExtraBlock(std::int32_t id,std::uint32_t tag,resources::ResourcePackInput& input,const NativeSceneFlareTextureMap& context)override {
            return world.methods->extraBlock(&world,id,tag,&input,&context)!=0;
        }
        void Finished(const NativeBinaryDumpEndBounds& bounds)override{(void)world.methods->unusedWord(&world,reinterpret_cast<std::uint32_t>(&bounds));}
        void UndoPublication(std::int32_t id,NativeGameShaderScene& scene,bool sky)override {owner.worldDispatch->UndoPublication(world,id,scene,sky);}
    };
    GameProcessFoundation& foundation;
    resources::ManagedTextureManager& manager;
    GameProcessCityTextures& city;
    resources::ResourceLoadingRuntime& loading;
    NativeBinaryDumpRegisteredPack* lease=nullptr;
    FactoryBridge* factory=nullptr;
    NativeScoreAllocator* leaseAllocator=nullptr;
    std::string leasePath;
    std::vector<std::unique_ptr<Graph>> graphs;
    GameBinaryDumpSceneProvider* scenes=nullptr;
    GameBinaryDumpWorldDispatch* worldDispatch=nullptr;
    bool busy=false,retired=false;
    Graph* callbackGraph=nullptr;

    State(GameProcessFoundation& f,resources::ManagedTextureManager& m,GameProcessCityTextures& c,resources::ResourceLoadingRuntime& l)
        :foundation(f),manager(m),city(c),loading(l){}
    struct BusyScope {
        State& state;explicit BusyScope(State& s):state(s){if(s.busy)Fail("recursive/concurrent DBLD I/O requires its original single loading scope");s.busy=true;}
        ~BusyScope(){state.busy=false;}
    };
    struct GraphCallbackScope {
        State& state;Graph& graph;
        GraphCallbackScope(State& owner,Graph& value):state(owner),graph(value) {
            if(state.callbackGraph||graph.callbacksActive)Fail("recursive DBLD scene callbacks require the original single loading scope");
            state.callbackGraph=&graph;graph.callbacksActive=true;
        }
        ~GraphCallbackScope(){graph.callbacksActive=false;state.callbackGraph=nullptr;}
    };
    void RequireFoundation()const {
        if(retired)Fail("DBLD owner has been retired");
        if(&GameFoundationBridge::Required()!=&foundation.Bridge())Fail("the canonical Foundation owner is not active");
    }
    void RequireLease()const {
        RequireFoundation();if(!lease||!factory||!city.Loaded())Fail("canonical master texture-pack lease has not been prepared");
        const auto& ids=city.TextureIds();
        if(lease->count!=static_cast<std::int32_t>(ids.size())||
            (lease->count&&std::memcmp(lease->entries,ids.data(),ids.size()*4)))Fail("canonical DTBP IDs changed while the DBLD lease was borrowed");
        for(auto id:ids)ValidateId(id);
    }
    void ValidateId(std::int32_t id)const {
        if(id!=-1&&(id<0||!manager.Record(id)))Fail("borrowed canonical managed texture ID has been retired");
    }
    void ValidateContext(const NativeSceneFlareTextureMap& context)const {
        RequireLease();if(context.count!=lease->count||(context.count&&!context.entries))Fail("stream context is not the SAME canonical master pack");
        if(context.count&&std::memcmp(context.entries,lease->entries,std::size_t(context.count)*4))Fail("stream context contains different canonical managed IDs");
    }
    Graph& RequireGraph(const NativeBinaryDumpMemberData* native)const {
        RequireFoundation();for(const auto& graph:graphs)if(graph->native==native)return *graph;
        Fail("DBLD data does not belong to this live resource owner");
    }
    void RequireFull()const {
        RequireFoundation();if(!scenes||!worldDispatch)Fail("full ShaderScene lifecycle and World tag dispatch have not been bound");
        for(const auto& graph:graphs)if(graph->rollbackFailed)Fail("failed DBLD publication requires actual listener/World cleanup before another full load");
        scenes->ValidateBorrowedOwners(foundation,manager,loading);worldDispatch->ValidateBorrowedOwners(foundation,manager,loading);
    }
    static FactoryBridge& Bridge(NativeBinaryDumpPackFactory* prefix) {
        if(!prefix||prefix->methods!=&factoryMethods)Fail("texture-pack callback is not this typed native bridge");
        auto& value=*reinterpret_cast<FactoryBridge*>(prefix);value.state->RequireLease();
        if(value.state->factory!=&value)Fail("texture-pack bridge is no longer owned");return value;
    }
    static void __fastcall RegisterName(NativeBinaryDumpPackFactory* p,void*,const char* name,std::int32_t id) {
        auto& bridge=Bridge(p);bridge.state->city.ManagedFactory().RegisterName(name,id); //native0070310C intentional no-op
    }
    static resources::RawTexture __fastcall CreateTexture(NativeBinaryDumpPackFactory* p,void*,std::int32_t id,std::int32_t variant) {
        auto& bridge=Bridge(p);bridge.state->ValidateId(id);return bridge.state->city.ManagedFactory().CreateTexture(id,variant);
    }
    static void __fastcall ReleaseTexture(NativeBinaryDumpPackFactory* p,void*,resources::RawTexture texture,std::int32_t id,std::int32_t variant) {
        auto& bridge=Bridge(p);bridge.state->city.ManagedFactory().ReleaseTexture(texture,id,variant);
    }
    static const NativeBinaryDumpPackFactoryMethods factoryMethods;
    void EnsureLease(const std::string& path) {
        RequireFoundation();
        if(lease){if(leasePath!=path)Fail("another master DTBP lease is still live");RequireLease();return;}
        auto* allocator=foundation.Bridge().Manager2Allocator();if(!allocator)Fail("native pack Manager2 allocator is unavailable");
        auto* native=static_cast<NativeBinaryDumpRegisteredPack*>(allocator->methods->allocate(allocator,0x0c));
        if(!native)throw std::bad_alloc();std::memset(native,0,0x0c);
        FactoryBridge* bridge=nullptr;
        try {
            bridge=static_cast<FactoryBridge*>(allocator->methods->allocate(allocator,sizeof(FactoryBridge)));
            if(!bridge)throw std::bad_alloc();bridge->prefix.methods=&factoryMethods;bridge->state=this;
            city.LoadPack(path.c_str()); //existing same-path pack is borrowed, not registered again
            const auto& ids=city.TextureIds();
            if(ids.size()>std::size_t(std::numeric_limits<std::int32_t>::max())/4)Fail("native texture-pack ID array overflow");
            native->count=static_cast<std::int32_t>(ids.size());
            if(native->count){native->entries=static_cast<std::int32_t*>(allocator->methods->allocate(allocator,static_cast<std::uint32_t>(ids.size()*4)));
                if(!native->entries)throw std::bad_alloc();std::memcpy(native->entries,ids.data(),ids.size()*4);}
            native->factory=&bridge->prefix;leasePath=path;
            leaseAllocator=allocator;factory=bridge;lease=native;
        }catch(...){if(native->entries)allocator->methods->release(allocator,native->entries);if(bridge)allocator->methods->release(allocator,bridge);allocator->methods->release(allocator,native);throw;}
    }
    std::unique_ptr<Graph> Prepare(OpenedDump& opened,const NativeSceneFlareTextureMap& context) {
        ValidateContext(context);auto result=std::make_unique<Graph>(*this);
        //Reuse the frozen exact DATA reader as a temporary transaction. Deep
        //copy POD/IDs into our own0x44; never mutate or steal its private owner.
        GameProcessBinaryDumpData parsed(foundation,manager);
        parsed.ReadEnvelopeData(*opened.input,opened.range.bytes,context);
        result->envelope=parsed.Envelope();ValidateEnd(result->envelope);
        result->route=opened.range;result->source=parsed.TextureSource();
        if(result->source==BinaryDumpTextureSource::RegisteredPack) {
            if(leasePath!=parsed.SerializedTexturePackPath())Fail("master TEXP filename differs from the canonical lease");
            AssignString(result->packPath,parsed.SerializedTexturePackPath());
        }
        const auto& local=parsed.LocalTextureContextData();Resize(result->localTextures,local.count);
        if(local.count)std::memcpy(result->localTextures.entries,local.entries,std::size_t(local.count)*4);
        const auto& ids=parsed.Data().textureIds;Resize(result->native->textureIds,ids.count);
        if(ids.count)std::memcpy(result->native->textureIds.entries,ids.entries,std::size_t(ids.count)*4);
        result->native->registeredPack=result->source==BinaryDumpTextureSource::RegisteredPack?lease:nullptr;
        return result;
    }
    void Rollback(Graph& graph,GameBinaryDumpListener& listener) {
        std::exception_ptr failure;
        //Host exception rollback is reverse publication order. Normal native
        //Release1 below retains its distinct forward sky->scene order.
        for(auto at=graph.publications.rbegin();at!=graph.publications.rend();++at) {
            if(at->attempted) {
                try{listener.UndoPublication(graph.resourceId,*at->scene,at->sky);at->attempted=false;}
                catch(...) {
                    if(!failure)failure=std::current_exception();
                    //The real registry may still own this publication. Do not
                    //destroy its storage and leave an externally dangling node.
                    continue;
                }
            }
            if(scenes->OwnsScene(*at->scene))try{scenes->DestroyScene(at->scene,1);}catch(...){if(!failure)failure=std::current_exception();}
        }
        if(failure)std::rethrow_exception(failure);
        graph.publications.clear();graph.native->skies.count=graph.native->scenes.count=0;
    }
    void Preflight(Graph& graph,GameBinaryDumpListener& listener) {
        RequireFull();listener.ValidateBorrowedOwners(foundation,manager,loading);
        for(const auto& block:graph.envelope.blocks) {
            ValidateSupported(block.tag, listener);
            if(block.tag!=end&&block.tag!=texp&&block.tag!=stxp&&!IsScene(block.tag))listener.ValidateExtraBlock(graph.resourceId,block);
        }
        //Reserve before publication so an allocation failure cannot leave a
        //published scene outside the owning native tables/rollback ledger.
        const auto skies=std::count_if(graph.envelope.blocks.begin(),graph.envelope.blocks.end(),[](const auto& b){return b.tag==envi;});
        const auto ordinary=std::count_if(graph.envelope.blocks.begin(),graph.envelope.blocks.end(),[](const auto& b){return b.tag==scn||b.tag==scnh;});
        Resize(graph.native->skies,skies);graph.native->skies.count=0;
        Resize(graph.native->scenes,ordinary);graph.native->scenes.count=0;
        graph.publications.reserve(skies+ordinary);
        //The native dispatcher begins with the serialized header lookup filled
        //with -1. Actual TEXP/sTXP mapping occurs only if Accepts allows its tag.
        Resize(graph.localTextures,graph.envelope.resourceReferences);
        std::fill_n(graph.localTextures.entries,graph.localTextures.count,-1);
        graph.native->textureIds.count=0;graph.native->registeredPack=nullptr;
    }
    void Dispatch(Graph& graph,DumpFileInput& input,GameBinaryDumpListener& listener,NativeGameMaterialElementProgress* progress) {
        const auto mode=listener.TargetMode();const auto hdr=listener.FloatingPointTarget();
        const auto flag=static_cast<std::uint8_t>(listener.EnvironmentValue(graph.route.requestedName.c_str()));
        const NativeSceneFlareTextureMap context{lease->entries,lease->count};
        try {
            for(const auto& block:graph.envelope.blocks) {
                input.SeekTo(block.payloadOffset-8);const auto length=input.BeginBlock();std::uint32_t tag=0;input.Read(&tag,4);
                if(tag!=block.tag||length!=block.payloadBytes+4)Fail("DBLD range changed after envelope preflight");
                if(tag==end) {
                    const auto largest=std::numeric_limits<float>::max();const NativeBinaryDumpEndBounds bounds{{largest,largest,largest},{-largest,-largest,-largest}};
                    listener.Finished(bounds);input.EndBlock();input.SeekTo(graph.envelope.endPosition);return;
                }
                if(!listener.Accepts(graph.resourceId,tag)){input.EndBlock();continue;}
                if(tag==texp||tag==stxp) {
                    if(tag==texp&&listener.TexturePathPrefix()!=0)Fail("TEXP listener path-prefix owner is not supported by the bounded native lease");
                    graph.Map(context);
                }else if(IsScene(tag)) {
                    if((tag==scn&&hdr)||(tag==scnh&&!hdr)){input.EndBlock();continue;}
                    const auto sky=tag==envi;
                    auto* scene=scenes->LoadScene(input,block,graph.resolver,!sky,mode,progress,sky?std::uint8_t(1):flag,graph.route.requestedName.c_str());
                    if(!scene)Fail("genuine full ShaderScene provider returned no scene");
                    graph.publications.push_back({scene,sky,false});
                    if(!scenes->OwnsScene(*scene)||!scene->methods)Fail("full provider returned unowned/incomplete ShaderScene storage");
                    if(sky)scenes->RemoveShadows(*scene);
                    auto& publication=graph.publications.back();publication.attempted=true;
                    if(sky){listener.PublishSky(graph.resourceId,*scene);graph.native->skies.entries[graph.native->skies.count++]=scene;}
                    else {auto& semantic=scenes->SemanticIdentity(*scene);listener.AddScene(graph.resourceId,*scene,semantic);graph.native->scenes.entries[graph.native->scenes.count++]=scene;}
                }else {
                    const NativeSceneFlareTextureMap local{graph.localTextures.entries,graph.localTextures.count};
                    if(!listener.ExtraBlock(graph.resourceId,tag,input,local))Unsupported(tag);
                }
                if(input.Depth()!=1)Fail("resource/listener left a nested native block open");
                if(input.Tell()>block.payloadOffset+block.payloadBytes||input.Tell()<block.payloadOffset)Fail("resource/listener consumed bytes outside its tagged payload");
                input.EndBlock();
            }
            Fail("native END callback was not reached");
        }catch(...) {
            const auto original=std::current_exception();
            try{Rollback(graph,listener);}catch(...) {
                //Retain true partially live resources for an explicit owner
                //cleanup, rather than dropping their only lifetime ledger.
                graph.full=true;graph.rollbackFailed=true;throw;
            }
            std::rethrow_exception(original);
        }
    }
    void ReleaseGraphs(Graph& graph,std::uint8_t flags) {
        if(!graph.full)Fail("complete Release cannot be called on named envelope DATA");
        if(!scenes)Fail("full ShaderScene release owner is unavailable");
        if(!flags) {
            for(auto* table:{&graph.native->skies,&graph.native->scenes})for(std::int32_t at=0;at<table->count;++at)
                if(table->entries[at]&&scenes->OwnsScene(*table->entries[at]))Fail("Release0 requires the real World/registry to destroy scenes first");
            //A throwing PublishSky/AddScene may never reach its native Tab
            //append. Its earlier owning ledger is equally part of the lifetime.
            for(const auto& publication:graph.publications)
                if(scenes->OwnsScene(*publication.scene))Fail("Release0 requires cleanup of every partial scene publication first");
        }else {
            if(graph.rollbackFailed)for(const auto& publication:graph.publications)
                if(publication.attempted&&scenes->OwnsScene(*publication.scene))Fail("Release1 cannot destroy a scene whose failed publication remains externally attached");
            //006BC0D0: forward sky array, then forward ordinary scene array.
            //Caller must detach any external publications before flags1.
            for(auto* table:{&graph.native->skies,&graph.native->scenes})for(std::int32_t at=0;at<table->count;++at) {
                auto*& value=table->entries[at];if(value&&scenes->OwnsScene(*value))scenes->DestroyScene(value,1);value=nullptr;
            }
            //Host-only failed rollback recovery: an unpublished scene can be
            //present in the ledger before either native array was appended.
            if(graph.rollbackFailed)for(auto at=graph.publications.rbegin();at!=graph.publications.rend();++at)
                if(scenes->OwnsScene(*at->scene))scenes->DestroyScene(at->scene,1);
        }
        //No canonical per-stream Unregister: this is the approved shared pack
        //lease adaptation. Full raw-texture tags remain preflight-unsupported.
        for(std::int32_t at=0;at<graph.native->rawTextures.count;++at) {
            auto*& texture=graph.native->rawTextures.entries[at];if(texture)texture->methods->Release(texture);texture=nullptr;
        }
        graph.native->registeredPack=nullptr;graph.publications.clear();
    }
};
const NativeBinaryDumpPackFactoryMethods GameProcessBinaryDumpResources::State::factoryMethods{
    reinterpret_cast<decltype(NativeBinaryDumpPackFactoryMethods::registerName)>(&State::RegisterName),
    reinterpret_cast<decltype(NativeBinaryDumpPackFactoryMethods::createTexture)>(&State::CreateTexture),
    reinterpret_cast<decltype(NativeBinaryDumpPackFactoryMethods::releaseTexture)>(&State::ReleaseTexture)};

GameProcessBinaryDumpResources::GameProcessBinaryDumpResources(GameProcessFoundation& f,
    resources::ManagedTextureManager& m,GameProcessCityTextures& c,resources::ResourceLoadingRuntime& l)
    :state_(std::make_unique<State>(f,m,c,l)){}
GameProcessBinaryDumpResources::~GameProcessBinaryDumpResources(){try{Shutdown();}catch(...){(void)state_.release();}}
const NativeBinaryDumpRegisteredPack& GameProcessBinaryDumpResources::PrepareMasterTextureLease(const char* name) {
    auto& s=*state_;s.RequireFoundation();State::BusyScope busy(s);auto opened=OpenDump(s.foundation,name,BinaryDumpInputPolicy::DirectFile);
    if(!opened.input)Fail("master DBLD file/pack entry is unavailable");
    const auto envelope=ReadNativeCityDbldEnvelope(*opened.input,opened.range.bytes);ValidateEnd(envelope);
    const auto* block=TextureBlock(envelope);if(!block||block->tag!=texp)Fail("master DBLD has no genuine TEXP source");
    const auto path=TexturePackPath(*opened.input,*block);s.EnsureLease(path);return *s.lease;
}
bool GameProcessBinaryDumpResources::MasterTextureLeasePrepared()const noexcept{return state_->lease!=nullptr;}
NativeSceneFlareTextureMap GameProcessBinaryDumpResources::PackContext()const {state_->RequireLease();return {state_->lease->entries,state_->lease->count};}
const NativeBinaryDumpRegisteredPack& GameProcessBinaryDumpResources::PackContextStorage()const {state_->RequireLease();return *state_->lease;}
NativeBinaryDumpMemberData* GameProcessBinaryDumpResources::PrepareEnvelopeData(const char* name,const NativeSceneFlareTextureMap& context,BinaryDumpInputPolicy policy) {
    auto& s=*state_;s.RequireFoundation();State::BusyScope busy(s);auto opened=OpenDump(s.foundation,name,policy);if(!opened.input)return nullptr;
    auto graph=s.Prepare(opened,context);auto* result=graph->native;s.graphs.push_back(std::move(graph));return result;
}
const NativeCityDbldEnvelope& GameProcessBinaryDumpResources::EnvelopeData(const NativeBinaryDumpMemberData& data)const{return state_->RequireGraph(&data).envelope;}
const BinaryDumpInputRange& GameProcessBinaryDumpResources::InputRangeData(const NativeBinaryDumpMemberData& data)const{return state_->RequireGraph(&data).route;}
BinaryDumpTextureSource GameProcessBinaryDumpResources::TextureSourceData(const NativeBinaryDumpMemberData& data)const{return state_->RequireGraph(&data).source;}
NativeSceneFlareTextureMap GameProcessBinaryDumpResources::LocalTextureContextData(const NativeBinaryDumpMemberData& data)const {const auto& t=state_->RequireGraph(&data).localTextures;return {t.entries,t.count};}
dagor_native::shaders::MaterialTextureResolver& GameProcessBinaryDumpResources::TextureResolverData(NativeBinaryDumpMemberData& data){return state_->RequireGraph(&data).resolver;}
void GameProcessBinaryDumpResources::ClearEnvelopeData(NativeBinaryDumpMemberData* data) {
    if(!data)return;auto& s=*state_;if(s.busy)Fail("cannot clear envelope storage inside an active DBLD load");auto& graph=s.RequireGraph(data);
    if(graph.full)Fail("full DBLD requires its actual Release lifecycle, not DATA clear");
    const auto found=std::find_if(s.graphs.begin(),s.graphs.end(),[data](const auto& p){return p->native==data;});s.graphs.erase(found);
}
std::size_t GameProcessBinaryDumpResources::EnvelopeCount()const noexcept{return state_->graphs.size();}
void GameProcessBinaryDumpResources::BindFullSceneProvider(GameBinaryDumpSceneProvider& provider,GameBinaryDumpWorldDispatch& world) {
    auto& s=*state_;s.RequireFoundation();if(s.busy)Fail("cannot replace providers during an active DBLD load");
    for(const auto& graph:s.graphs)if(graph->full)Fail("full DBLD lifetime still borrows the previous providers");
    provider.ValidateBorrowedOwners(s.foundation,s.manager,s.loading);world.ValidateBorrowedOwners(s.foundation,s.manager,s.loading);
    s.scenes=&provider;s.worldDispatch=&world;
}
GameSceneControllerBinaryDumpBackend& GameProcessBinaryDumpResources::ControllerBackend(){state_->RequireFull();return *this;}
void GameProcessBinaryDumpResources::ValidateBorrowedOwners(GameProcessFoundation& f,GameVideoClockServices& clock,resources::ResourceLoadingRuntime& loading)const {
    auto& s=*state_;if(&f!=&s.foundation||&loading!=&s.loading||&GameVideoClockServices::Required()!=&clock)Fail("scene controller supplied different canonical Foundation/clock/loading owners");s.RequireFull();
}
void* GameProcessBinaryDumpResources::LoadWithListener(const char* name,GameBinaryDumpListener& listener,const NativeSceneFlareTextureMap& context,
    std::int32_t id,NativeProcessSceneLoadingJob* job,BinaryDumpInputPolicy policy) {
    auto& s=*state_;s.RequireFull();State::BusyScope busy(s);
    listener.ValidateBorrowedOwners(s.foundation,s.manager,s.loading);
    auto opened=OpenDump(s.foundation,name,policy);if(!opened.input)return nullptr;
    //Read and preflight the complete envelope BEFORE any full scene or World
    //tag mutation. Master pack registration is a distinct truthful owner stage.
    const auto begin=opened.input->Tell();auto envelope=ReadNativeCityDbldEnvelope(*opened.input,opened.range.bytes);ValidateEnd(envelope);
    for(const auto& block:envelope.blocks){ValidateSupported(block.tag, listener);if(block.tag!=end&&block.tag!=texp&&block.tag!=stxp&&!IsScene(block.tag))listener.ValidateExtraBlock(id,block);}
    const auto* source=TextureBlock(envelope);
    if(source&&source->tag==texp)s.EnsureLease(TexturePackPath(*opened.input,*source));
    const auto actual=source&&source->tag==texp?NativeSceneFlareTextureMap{s.lease->entries,s.lease->count}:context;
    opened.input->SeekTo(begin);auto graph=s.Prepare(opened,actual);graph->resourceId=id;s.Preflight(*graph,listener);
    std::unique_ptr<JobProgress> progress;if(job)progress=std::make_unique<JobProgress>(*job);
    //Reserve the owning ledger BEFORE actual Scene callbacks. On a failed
    //rollback retain the graph and throw; no successful dump is published.
    s.graphs.reserve(s.graphs.size()+1);
    State::GraphCallbackScope callbacks(s,*graph);
    try{s.Dispatch(*graph,*opened.input,listener,progress?&progress->prefix:nullptr);}
    catch(...){if(graph->full)s.graphs.push_back(std::move(graph));throw;}
    graph->full=true;auto* result=graph->native;s.graphs.push_back(std::move(graph));return result;
}
void* GameProcessBinaryDumpResources::Load(const char* name,NativeGameApplicationWorldIdentity* world,const NativeSceneFlareTextureMap& context,
    std::int32_t id,NativeProcessSceneLoadingJob* progress) {
    auto& s=*state_;s.RequireFull();if(!world)Fail("native DBLD backend requires the real World identity");
    //Streaming fiber entry 006D2C1C calls the archive-first opener 006BC240.
    State::WorldListener listener(s,*world);return LoadWithListener(name,listener,context,id,progress,BinaryDumpInputPolicy::ArchiveThenDirect);
}
void* GameProcessBinaryDumpResources::LoadSingle(const char* path,
    GameApplicationBinaryDumpListener& listener, std::int32_t resourceId, NativeProcessSceneLoadingJob* job) {
    // Single-file scenes use the same registry and rollback as World. They
    // attach projectors and consume their own environment and object blocks.
    class ApplicationListener final : public State::WorldListener {
        GameApplicationBinaryDumpListener& target;
    public:
        ApplicationListener(State& state, GameApplicationBinaryDumpListener& sink)
            : WorldListener(state, GameApplicationWorldServices::Required().state.identity), target(sink) {}
        bool HandlesPlacements() const noexcept override { return true; }
        void ValidateExtraBlock(std::int32_t id, const NativeCityDbldBlock& block) const override {
            if (!target.AcceptsScene(id, block.tag)) return;
            switch (block.tag) {
            case 0x50564e45u: // ENVP
                if (block.payloadBytes < 24) Fail("Incomplete ENVP block");
                break;
            case 0x534c504fu: // OPLS
                if (block.payloadBytes < 4) Fail("Missing OPLS count");
                break;
            case 0x44324c00u: // L2D
            case 0x53495650u: // PVIS
                WorldListener::ValidateExtraBlock(id, block);
                break;
            case 0x4d414361u: // aCAM
            case 0x52414c46u: // FLAR
            case 0x72704552u: // REpr
                break;
            default:
                Unsupported(block.tag);
            }
        }
        bool FloatingPointTarget() override { return target.FloatingPointTarget() != 0; }
        std::int32_t TargetMode() override { return target.TargetMode(); }
        std::uint32_t EnvironmentValue(const char* name) override {
            return target.UnusedWord(reinterpret_cast<std::uint32_t>(name));
        }
        bool Accepts(std::int32_t id, std::uint32_t tag) override {
            return target.AcceptsScene(id, tag) != 0;
        }
        std::uint32_t TexturePathPrefix() override { return target.UnusedLastWord(); }
        void PublishSky(std::int32_t id, NativeGameShaderScene& sky) override {
            target.PublishSky(id, &sky);
        }
        void AddScene(std::int32_t id, NativeGameShaderScene&, streaming::StreamingScene& scene) override {
            target.AddScene(id, &scene);
        }
        bool ExtraBlock(std::int32_t id, std::uint32_t tag, resources::ResourcePackInput& input,
                        const NativeSceneFlareTextureMap& textures) override {
            return target.ExtraBlock(id, tag, input, &textures) != 0;
        }
        void Finished(const NativeBinaryDumpEndBounds& bounds) override {
            target.UnusedWord(reinterpret_cast<std::uint32_t>(&bounds));
        }
    };
    state_->RequireFull();
    ApplicationListener app(*state_, listener);
    return LoadWithListener(path, app, {nullptr, 0}, resourceId, job, BinaryDumpInputPolicy::DirectFile);
}

void* GameProcessBinaryDumpResources::LoadMaster(const char* name,NativeGameApplicationWorldIdentity* world,const NativeSceneFlareTextureMap& context,
    std::int32_t id,NativeProcessSceneLoadingJob* progress) {
    //006BCEBC (only callers 0042F569/00430131) opens the master DBLD with 79CB54(name,0x11) directly;
    //levels/<scene>/master.bin is not a member of the level .pak.bin.
    auto& s=*state_;s.RequireFull();if(!world)Fail("native DBLD backend requires the real World identity");
    State::WorldListener listener(s,*world);return LoadWithListener(name,listener,context,id,progress,BinaryDumpInputPolicy::DirectFile);
}
void GameProcessBinaryDumpResources::Release(void* dump,std::uint8_t flags) {
    if(!dump)return;auto& s=*state_;
    auto* data=static_cast<NativeBinaryDumpMemberData*>(dump);auto& graph=s.RequireGraph(data);
    //A streaming load yields from its callbacks while World can retire an
    //older DBLD. Protect the graph being dispatched, not every resident graph.
    if(graph.callbacksActive)Fail("cannot release a DBLD while its callbacks are active");
    if(s.busy)LrcLog("[DBLD_STREAM_RETIRE] resident='%s' dump=%p callbacksActive=0 loading='%s'\n",
        graph.route.requestedName.c_str(),dump,s.callbackGraph?s.callbackGraph->route.requestedName.c_str():"(opening)");
    s.ReleaseGraphs(graph,flags);
    const auto found=std::find_if(s.graphs.begin(),s.graphs.end(),[data](const auto& p){return p->native==data;});s.graphs.erase(found);
}
void GameProcessBinaryDumpResources::ReleaseMasterTextureLease() {
    auto& s=*state_;if(!s.lease)return;s.RequireFoundation();if(s.busy||!s.graphs.empty())Fail("master texture lease still has active DBLD borrowers");
    //Sole canonical owner performs actual async/factory/alias shutdown once.
    //Do not invoke006A6094/006A3904 on the explicit semantic callback bridge.
    s.city.Shutdown();auto* native=s.lease;auto* factory=s.factory;
    s.lease=nullptr;s.factory=nullptr;
    if(native->entries)s.leaseAllocator->methods->release(s.leaseAllocator,native->entries);
    s.leaseAllocator->methods->release(s.leaseAllocator,factory);s.leaseAllocator->methods->release(s.leaseAllocator,native);
    s.leaseAllocator=nullptr;s.leasePath.clear();s.retired=true;
}
void GameProcessBinaryDumpResources::Shutdown() {
    if(!state_||state_->retired)return;auto& s=*state_;s.RequireFoundation();if(s.busy)Fail("DBLD shutdown inside its active loading callback");
    //World owns complete scene lifetime. Never fake successful shutdown by
    //destroying a scene still registered externally or forcing alias refs.
    for(const auto& graph:s.graphs)if(graph->full) {
        if(!s.scenes)Fail("DBLD shutdown lost its genuine scene owner");
        for(auto* table:{&graph->native->skies,&graph->native->scenes})for(std::int32_t at=0;at<table->count;++at)
            if(table->entries[at]&&s.scenes->OwnsScene(*table->entries[at]))Fail("DBLD shutdown requires actual World scene teardown first");
        for(const auto& p:graph->publications)if(s.scenes->OwnsScene(*p.scene))Fail("failed DBLD rollback still has a genuine live scene");
    }
    for(const auto& graph:s.graphs)if(graph->full)s.ReleaseGraphs(*graph,0);
    s.graphs.clear();ReleaseMasterTextureLease();s.retired=true;
}
resources::ResourcePackInput& BinaryDumpResourceInput(foundation::ByteInput& input) {
    auto* actual=dynamic_cast<DumpFileInput*>(&input);if(!actual)Fail("input is not the actual scoped DBLD VFS family");return *actual;
}
foundation::FileInput& BinaryDumpFileInput(foundation::ByteInput& input) {
    auto* actual=dynamic_cast<DumpFileInput*>(&input);if(!actual)Fail("input is not the actual scoped DBLD FileInput family");return actual->FileInput();
}
}
