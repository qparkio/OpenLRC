#include "GameProcessBinaryDumpData.h"
#include "GameProcessFoundation.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
constexpr std::uint32_t texp=0x50584554u,stxp=0x50585473u;
constexpr std::uint32_t scn=0x4e435300u,scnh=0x484e4353u;
[[noreturn]] void Fail(const char* reason) {
    throw resources::ResourceError(std::string("Original DBLD envelope/reference DATA: ")+reason);
}
template<class T>void Resize(ScoreNativeTable<T>& table,std::uint32_t count) {
    if(count>std::uint32_t(std::numeric_limits<std::int32_t>::max())/sizeof(T))
        Fail("native Tab count exceeds its signed byte range");
    if(count>static_cast<std::uint32_t>(table.capacity)) {
        auto* result=static_cast<T*>(table.allocator->methods->reallocate(
            table.allocator,table.entries,count*sizeof(T)));
        if(!result)throw std::bad_alloc();
        table.entries=result;
        table.capacity=table.allocator->methods->blockSize(table.allocator,result)/sizeof(T);
        if(table.capacity<static_cast<std::int32_t>(count))
            Fail("captured allocator returned a short native Tab");
    }
    table.count=static_cast<std::int32_t>(count);
}
}

struct GameProcessBinaryDumpData::State {
    struct Graph {
        GameProcessFoundation& foundation;
        NativeBinaryDumpMemberData* native=nullptr;
        ScoreNativeTable<std::int32_t> localTextures{}; //006BC240's capturedDefault temporary Tab
        NativeScoreString packPath{}; //captured native String allocator; outside0x44
        NativeCityDbldEnvelope envelope{};
        BinaryDumpTextureSource source=BinaryDumpTextureSource::None;

        explicit Graph(GameProcessFoundation& f):foundation(f) {
            auto& bridge=f.Bridge();
            localTextures.initialize(bridge.RequiredDefaultAllocator());
            packPath={0,0,nullptr,bridge.StringAllocator()};
            auto* allocation=bridge.Manager2Allocator(); //direct009B6A2C outer storage
            if(!allocation)Fail("native Manager2 allocator is unavailable");
            native=static_cast<NativeBinaryDumpMemberData*>(allocation->methods->allocate(
                allocation,sizeof(NativeBinaryDumpMemberData)));
            if(!native)throw std::bad_alloc();
            std::memset(native,0,sizeof(*native));
            try {
                //Four original007A7E44 calls capture each Tab's actual Score owner.
                native->rawTextures.initialize(bridge.RequiredScoreAllocator());
                native->textureIds.initialize(bridge.RequiredScoreAllocator());
                native->skies.initialize(bridge.RequiredScoreAllocator());
                native->scenes.initialize(bridge.RequiredScoreAllocator());
            }catch(...){bridge.ReleaseAnyMemory(native);native=nullptr;throw;}
        }
        ~Graph() {
            //Only DATA storage exists here. Never call complete006BC0D0 on
            //borrowed global pack IDs or incomplete scene-member pointers.
            if(native) {
                native->scenes.release();native->skies.release();
                native->textureIds.release();native->rawTextures.release();
                foundation.Bridge().ReleaseAnyMemory(native);
            }
            localTextures.release();track_storage::Release(packPath);
        }
        void Path(const std::vector<char>& bytes) {
            if(bytes.size()>=std::size_t(std::numeric_limits<std::int32_t>::max()))
                Fail("TEXP filename exceeds its native String range");
            if(!packPath.allocator)packPath.allocator=foundation.Bridge().RequiredStringAllocator();
            const auto count=static_cast<std::uint32_t>(bytes.size()+1);
            auto* buffer=static_cast<char*>(packPath.allocator->methods->allocate(packPath.allocator,count));
            if(!buffer)throw std::bad_alloc();
            packPath.characters=buffer;
            packPath.capacity=packPath.allocator->methods->blockSize(packPath.allocator,buffer);
            packPath.count=static_cast<std::int32_t>(count);
            if(!bytes.empty())std::memcpy(buffer,bytes.data(),bytes.size());
            buffer[bytes.size()]=0;
        }
    };
    struct Resolver final:dagor_native::shaders::MaterialTextureResolver {
        State& state;
        explicit Resolver(State& value):state(value) {}
        std::int32_t Resolve(std::int32_t index)override{return state.Resolve(index);}
    } resolver;
    GameProcessFoundation& foundation;
    resources::ManagedTextureManager& manager;
    std::unique_ptr<Graph> graph;

    State(GameProcessFoundation& f,resources::ManagedTextureManager& m)
        :resolver(*this),foundation(f),manager(m) {}
    void RequireFoundation()const {
        if(&GameFoundationBridge::Required()!=&foundation.Bridge())
            Fail("the captured process Foundation is not active");
    }
    const Graph& RequireGraph()const {
        RequireFoundation();
        if(!graph)Fail("native envelope/reference DATA has not been prepared");
        return *graph;
    }
    void ValidateId(std::int32_t id)const {
        if(id!=-1&&(id<0||!manager.Record(id)))
            Fail("pack mapping refers to an unavailable canonical managed ID");
    }
    std::int32_t Resolve(std::int32_t index)const {
        const auto& data=RequireGraph().localTextures;
        if(index==-1)return -1;
        if(index<0||index>=data.count)Fail("local material texture index is outside its DBLD table");
        const auto id=data.entries[index];ValidateId(id);return id;
    }
    void Map(Graph& result,const NativeSceneFlareTextureMap& pack)const {
        const auto& indices=result.envelope.textureIndices;
        Resize(result.localTextures,static_cast<std::uint32_t>(indices.size()));
        Resize(result.native->textureIds,static_cast<std::uint32_t>(indices.size()));
        for(std::size_t at=0;at<indices.size();++at) {
            const auto index=indices[at];
            if(index>=static_cast<std::uint32_t>(pack.count))
                Fail("serialized texture index is outside the borrowed DTBP context");
            const auto id=pack.entries[index];ValidateId(id);
            result.localTextures.entries[at]=id;
            result.native->textureIds.entries[at]=id;
        }
    }
};

GameProcessBinaryDumpData::GameProcessBinaryDumpData(GameProcessFoundation& f,
    resources::ManagedTextureManager& m):state_(std::make_unique<State>(f,m)) {}
GameProcessBinaryDumpData::~GameProcessBinaryDumpData() {
    try{ClearData();}catch(...){(void)state_.release();}
}
void GameProcessBinaryDumpData::ReadEnvelopeData(resources::ResourcePackInput& input,
    std::int32_t entryBytes,const NativeSceneFlareTextureMap& packIds) {
    auto& state=*state_;state.RequireFoundation();
    const auto begin=input.Tell();
    try {
        if(packIds.count<0||(packIds.count&&!packIds.entries))
            Fail("borrowed texture pack context requires a valid pointer/count pair");
        auto replacement=std::make_unique<State::Graph>(state.foundation);
        replacement->envelope=ReadNativeCityDbldEnvelope(input,entryBytes);
        //The serialized third header word initializes the original temporary
        //lookup with -1 before tag dispatch. It is not acquired GRP references.
        Resize(replacement->localTextures,replacement->envelope.resourceReferences);
        for(std::int32_t at=0;at<replacement->localTextures.count;++at)
            replacement->localTextures.entries[at]=-1;
        const NativeCityDbldBlock* source=nullptr;
        for(const auto& block:replacement->envelope.blocks)if(block.tag==texp||block.tag==stxp) {
            if(source)Fail("multiple TEXP/sTXP sources require the complete original tag dispatcher");
            source=&block;
        }
        if(source) {
            replacement->source=static_cast<BinaryDumpTextureSource>(source->tag);
            if(source->tag==texp) {
                input.SeekTo(source->payloadOffset);
                if(source->payloadBytes<8)Fail("truncated TEXP filename/count header");
                std::uint32_t length=0;input.Read(&length,4);
                const auto aligned=(std::uint64_t(length)+3u)&~std::uint64_t(3u);
                if(aligned+8u>static_cast<std::uint32_t>(source->payloadBytes))
                    Fail("TEXP filename/alignment exceeds its tagged block");
                std::vector<char> bytes(length);if(length)input.Read(bytes.data(),static_cast<std::int32_t>(length));
                input.SeekRelative(static_cast<std::int32_t>(aligned-length));
                replacement->Path(bytes);
                std::uint32_t count=0;input.Read(&count,4);
                if(std::uint64_t(count)*4u>std::uint32_t(source->payloadBytes)-aligned-8u)
                    Fail("TEXP pack-index count exceeds its tagged block");
                replacement->envelope.textureIndices.resize(count);
                if(count)input.Read(replacement->envelope.textureIndices.data(),static_cast<std::int32_t>(count*4u));
            }
            state.Map(*replacement,packIds);
        }
        input.SeekTo(replacement->envelope.endPosition);
        state.graph=std::move(replacement); //strong DATA replacement; old aliases untouched
    }catch(...){try{input.SeekTo(begin);}catch(...){}throw;}
}
void GameProcessBinaryDumpData::ClearData() {
    if(!state_||!state_->graph)return;
    state_->RequireFoundation();state_->graph.reset();
}
bool GameProcessBinaryDumpData::Prepared()const noexcept{return state_&&state_->graph!=nullptr;}
const NativeCityDbldEnvelope& GameProcessBinaryDumpData::Envelope()const{return state_->RequireGraph().envelope;}
const NativeBinaryDumpMemberData& GameProcessBinaryDumpData::Data()const{return *state_->RequireGraph().native;}
BinaryDumpTextureSource GameProcessBinaryDumpData::TextureSource()const{return state_->RequireGraph().source;}
const char* GameProcessBinaryDumpData::SerializedTexturePackPath()const{return track_storage::Text(state_->RequireGraph().packPath);}
NativeSceneFlareTextureMap GameProcessBinaryDumpData::LocalTextureContextData()const {
    const auto& values=state_->RequireGraph().localTextures;return {values.entries,values.count};
}
std::int32_t GameProcessBinaryDumpData::ResolveLocalTexture(std::int32_t index)const{return state_->Resolve(index);}
dagor_native::shaders::MaterialTextureResolver& GameProcessBinaryDumpData::TextureResolver() {
    (void)state_->RequireGraph();return state_->resolver;
}
std::vector<NativeCityDbldBlock> GameProcessBinaryDumpData::SelectedSceneBlocks(bool hdr)const {
    std::vector<NativeCityDbldBlock> result;
    for(const auto& block:Envelope().blocks)if(block.tag==(hdr?scnh:scn))result.push_back(block);
    return result;
}
}
