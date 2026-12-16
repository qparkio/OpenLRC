#define _CRT_SECURE_NO_WARNINGS
#include "GameProcessStreamingEnvironmentData.h"
#include "GameProcessFoundation.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <cstdlib>
#include <limits>
#include <new>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
constexpr std::uint32_t strm=0x4D525453u,envp=0x50564E45u;
[[noreturn]]void Fail(const char* reason) {
    throw resources::ResourceError(std::string("Original streaming Environment DATA: ")+reason);
}
bool Named(const char* name,const char* expected) {return name&&std::strcmp(name,expected)==0;}
void CheckRange(const NativeCityDbldBlock& block,std::uint32_t expected,std::int32_t minimum) {
    if(block.tag!=expected||block.payloadOffset<0||block.payloadBytes<minimum||
        std::int64_t(block.payloadOffset)+block.payloadBytes>std::numeric_limits<std::int32_t>::max())
        Fail("tagged payload has an invalid tag/range");
}
void CheckContext(const NativeSceneFlareTextureMap& context) {
    if(context.count<0||(context.count&&!context.entries))
        Fail("borrowed texture pack context requires two valid words");
}
const char* Name(const foundation::NameMap32& map,std::int32_t id) {
    if(id<0||id>=map.count)return nullptr;
    return reinterpret_cast<const char* const*>(static_cast<std::uintptr_t>(map.names))[id];
}
template<class T>void Append(ScoreNativeTable<T>& table,const T& value) {
    if(table.count==std::numeric_limits<std::int32_t>::max()/sizeof(T))
        Fail("native Tab exceeds its signed byte range");
    if(table.append(value)<0)throw std::bad_alloc();
}
double DistanceSquared(const streaming::Position& a,const streaming::Position& b) {
    const double x=double(a.x)-b.x,y=double(a.y)-b.y,z=double(a.z)-b.z;
    return (x*x+y*y)+z*z;
}
}

struct GameProcessStreamingEnvironmentData::State {
    struct Graph {
        GameProcessFoundation& foundation;
        NativeStreamingEnvironmentData* data=nullptr;
        bool namesStarted=false,ownsOuter=true;
        std::vector<NativeStreamingLodSelectorData*> selectors; //non-owning index of listeners
        std::vector<StreamingStartupRequestData> startup;
        NativeSceneFlareTextureMap context{}; //borrowed,never bound into provider
        std::string filename;
        NativeCityDbldBlock embedded{strm,0,0};

        Graph(GameProcessFoundation& f,const NativeProcessSceneController& provider,
            const NativeSceneFlareTextureMap& pack,NativeStreamingEnvironmentData* external=nullptr)
            :foundation(f),ownsOuter(external==nullptr),context(pack) {
            auto& bridge=f.Bridge();
            auto* outer=bridge.Manager2Allocator(); //original caller direct009B6A2C
            if(!outer)Fail("native Manager2 storage is unavailable");
            data=external?external:static_cast<NativeStreamingEnvironmentData*>(outer->methods->allocate(outer,sizeof(*data)));
            if(!data)throw std::bad_alloc();
            std::memset(data,0,sizeof(*data));
            try {
                data->provider=&provider;
                namesStarted=true;
                InitializeActorNameMap(data->names,bridge.RequiredDefaultAllocator(),1); //006A4127..4138
                data->exclusions.initialize(bridge.Manager2Allocator()); //direct009B6A2C
                data->regions.initialize(bridge.Manager2Allocator());
                data->listeners.initialize(bridge.ScoreAllocator()); //direct009B6A30
                if(!data->exclusions.allocator||!data->regions.allocator||!data->listeners.allocator)
                    Fail("original captured Tab allocator is unavailable");
            }catch(...){Release();throw;}
        }
        ~Graph(){Release();}
        void Release() {
            if(!data)return;
            //DATA has never called provider+24. Detaching here would mutate a
            //borrowed controller that this finite owner did not configure.
            for(auto* selector:selectors)selector->levels.release();
            selectors.clear();
            for(std::int32_t at=0;at<data->listeners.count;++at)
                foundation.Bridge().ReleaseAnyMemory(data->listeners.entries[at]);
            data->listeners.release();data->regions.release();
            track_storage::ClearStrings(data->exclusions);
            if(namesStarted){DestroyActorNameMap(data->names);namesStarted=false;}
            if(ownsOuter)foundation.Bridge().ReleaseAnyMemory(data);data=nullptr;
        }
        std::int32_t AddName(const char* directory,const char* stream) {
            //006A46C2... uses exactly%s/%s.strlev.bin, without normalization.
            const std::string path=std::string(directory?directory:"(null)")+"/"+
                (stream?stream:"(null)")+".strlev.bin";
            const auto result=AddNativeGameName(data->names,path.c_str());
            if(result<0)throw std::bad_alloc();
            return result;
        }
        void Exclusion(const char* text) {
            NativeScoreString value{};track_storage::Initialize(value,false);
            if(!value.allocator)value.allocator=foundation.Bridge().RequiredStringAllocator();
            const auto length=std::strlen(text?text:"");
            if(length>=std::size_t(std::numeric_limits<std::int32_t>::max()))
                Fail("Z-clip fragment exceeds its native String range");
            value.characters=static_cast<char*>(value.allocator->methods->allocate(value.allocator,
                static_cast<std::uint32_t>(length+1)));
            if(!value.characters)throw std::bad_alloc();
            value.capacity=value.allocator->methods->blockSize(value.allocator,value.characters);
            value.count=static_cast<std::int32_t>(length+1);
            std::memcpy(value.characters,text?text:"",length+1);
            //00795E14 is the original ASCII String lowercase, unlike Value's
            //locale-aware CRT lowercase. Preserve duplicates and empty strings.
            for(std::size_t at=0;at<length;++at)if(value.characters[at]>='A'&&value.characters[at]<='Z')
                value.characters[at]=static_cast<char>(value.characters[at]+'a'-'A');
            try{Append(data->exclusions,value);}catch(...){track_storage::Release(value);throw;}
        }
        void Region(const foundation::DataBlock& block,const char* directory,float load,float unload,
            NativeStreamingEnvironmentListenerData* selector) {
            const auto center=block.GetPoint3("center",{});
            const auto value=streaming::MakeRegion({center.x,center.y,center.z},block.GetReal("rad",1),
                block.GetReal("loadRad",load),block.GetReal("unloadRad",unload),
                AddName(directory,block.GetStr("stream",nullptr)),
                static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(selector)));
            Append(data->regions,value);
        }
        template<class T>T* Listener() {
            auto* allocator=foundation.Bridge().TemporaryAllocator(); //direct009B6A38
            if(!allocator)Fail("native Temporary listener allocator is unavailable");
            auto* value=static_cast<T*>(allocator->methods->allocate(allocator,sizeof(T)));
            if(!value)throw std::bad_alloc();
            std::memset(value,0,sizeof(T));
            auto* listener=reinterpret_cast<NativeStreamingEnvironmentListenerData*>(value);
            listener->environment=data; //methods intentionally NULL in DATA
            try{Append(data->listeners,listener);}catch(...){foundation.Bridge().ReleaseAnyMemory(value);throw;}
            return value;
        }
        void Configure(const foundation::DataBlock& root,const char* directory) {
            if(const auto* initial=root.GetBlockByName("loadAtStart")) {
                for(std::int32_t at=0;at<initial->ParamCount();++at) {
                    if(initial->GetParamType(at)!=foundation::ParamType::String)continue;
                    const auto* key=initial->ParamName(at);
                    if(!Named(key,"load")&&!Named(key,"stream"))continue;
                    const auto id=AddName(directory,initial->GetStr(at));
                    startup.push_back({id,Named(key,"load")?StreamingStartupRequestKind::Synchronous:
                        StreamingStartupRequestKind::Asynchronous});
                }
            }
            const auto load=root.GetReal("def_loadrad",0),unload=root.GetReal("def_unloadrad",100);
            if(const auto* exclusions=root.GetBlockByName("donotZClip")) {
                for(std::int32_t at=0;at<exclusions->ParamCount();++at)
                    if(exclusions->GetParamType(at)==foundation::ParamType::String&&
                        Named(exclusions->ParamName(at),"stream"))Exclusion(exclusions->GetStr(at));
            }
            auto* defaultListener=Listener<NativeStreamingEnvironmentListenerData>();
            for(std::int32_t at=0;at<root.BlockCount();++at) {
                const auto& block=*root.GetBlock(at);
                if(Named(block.BlockName(),"sphere"))Region(block,directory,load,unload,defaultListener);
                else if(Named(block.BlockName(),"selector")) {
                    //006A4472..4484 comparesclass/lod but never branches on
                    //the result. Every selector uses the original LOD schema.
                    (void)block.GetStr("class",nullptr);
                    auto* selector=Listener<NativeStreamingLodSelectorData>();
                    selector->levels.initialize(foundation.Bridge().ScoreAllocator());
                    selector->currentLevel=-1;
                    selectors.push_back(selector);
                    const auto center=block.GetPoint3("center",{});
                    selector->center={center.x,center.y,center.z};
                    for(std::int32_t levelAt=0;levelAt<block.BlockCount();++levelAt) {
                        const auto& level=*block.GetBlock(levelAt);
                        if(!Named(level.BlockName(),"lod"))continue;
                        const double loadRad=level.GetReal("loadRad",0),unloadRad=level.GetReal("unloadRad",0);
                        const NativeStreamingLodLevelData row{static_cast<float>(loadRad*loadRad),
                            static_cast<float>(unloadRad*unloadRad),AddName(directory,level.GetStr("stream",nullptr)),
                            -1,0,{0,0,0}};
                        Append(selector->levels,row);
                    }
                    for(std::int32_t sphereAt=0;sphereAt<block.BlockCount();++sphereAt) {
                        const auto& sphere=*block.GetBlock(sphereAt);
                        if(Named(sphere.BlockName(),"sphere"))Region(sphere,directory,load,unload,&selector->listener);
                    }
                }
            }
        }
    };
    GameProcessFoundation& foundation;
    GameProcessSceneController& controller;
    GamePlayerCarServices& configurationFiles;
    std::unique_ptr<Graph> graph;
    NativeStreamingEnvpData envpData{};
    bool envpPrepared=false;
    const void* listenerRuntime=nullptr;
    State(GameProcessFoundation& f,GameProcessSceneController& c,GamePlayerCarServices& files)
        :foundation(f),controller(c),configurationFiles(files) {}
    void RequireOwners()const {
        if(&GameFoundationBridge::Required()!=&foundation.Bridge())
            Fail("the canonical process Foundation is not active");
        (void)controller.ColdData(); //same real owner,never asks for Provider
        (void)GameActorEngineServices::Required(); //true NameMap DObject registry
    }
    const Graph& RequireGraph()const {
        RequireOwners();
        if(!graph)Fail("configuration DATA has not been prepared");
        if(graph->data->provider!=&controller.ColdData())
            Fail("borrowed SceneController storage changed after configuration DATA");
        return *graph;
    }
};

GameProcessStreamingEnvironmentData::GameProcessStreamingEnvironmentData(GameProcessFoundation& f,
    GameProcessSceneController& c,GamePlayerCarServices& files):state_(std::make_unique<State>(f,c,files)) {}
GameProcessStreamingEnvironmentData::~GameProcessStreamingEnvironmentData() {
    try{ClearData();}catch(...){(void)state_.release();}
}
void GameProcessStreamingEnvironmentData::PrepareConfigurationData(const foundation::DataBlock& config,
    const char* directory,const NativeSceneFlareTextureMap& context) {
    auto& s=*state_;s.RequireOwners();CheckContext(context);
    if(s.listenerRuntime)Fail("cannot replace configuration while native listener callbacks borrow it");
    auto replacement=std::make_unique<State::Graph>(s.foundation,s.controller.ColdData(),context);
    replacement->Configure(config,directory);
    s.graph.swap(replacement);
}
void GameProcessStreamingEnvironmentData::PrepareConfigurationAt(NativeStreamingEnvironmentData& storage,
    const foundation::DataBlock& config,const char* directory,const NativeSceneFlareTextureMap& context) {
    auto& s=*state_;s.RequireOwners();CheckContext(context);
    if(s.graph||s.listenerRuntime)Fail("caller storage construction requires an empty configuration owner");
    auto replacement=std::make_unique<State::Graph>(s.foundation,s.controller.ColdData(),context,&storage);
    replacement->Configure(config,directory);s.graph.swap(replacement);
}
bool GameProcessStreamingEnvironmentData::BorrowsOuterStorage()const noexcept {
    return state_->graph&&!state_->graph->ownsOuter;
}
void GameProcessStreamingEnvironmentData::ReadStrmConfigurationData(resources::ResourcePackInput& input,
    const NativeCityDbldBlock& block,const char* directory,const NativeSceneFlareTextureMap& context) {
    auto& s=*state_;s.RequireOwners();CheckContext(context);const auto begin=input.Tell();
    if(s.listenerRuntime)Fail("cannot replace STRM while native listener callbacks borrow it");
    try {
        CheckRange(block,strm,4);input.SeekTo(block.payloadOffset);
        std::uint32_t length=0;input.Read(&length,4);
        const auto aligned=(std::uint64_t(length)+3u)&~std::uint64_t(3u);
        if(aligned+4u>static_cast<std::uint32_t>(block.payloadBytes))Fail("STRM filename/alignment exceeds its tagged payload");
        std::string filename(length,'\0');if(length)input.Read(&filename[0],static_cast<std::int32_t>(length));
        if(filename.find('\0')!=std::string::npos)Fail("serialized STRM filename contains an embedded NUL");
        input.SeekRelative(static_cast<std::int32_t>(aligned-length));
        const auto afterName=input.Tell();
        foundation::DataBlock config;
        if(!s.configurationFiles.LoadBlock(config,filename.c_str()))
            Fail("00682160 could not load the external STRM configuration filename");
        auto replacement=std::make_unique<State::Graph>(s.foundation,s.controller.ColdData(),context);
        replacement->filename=std::move(filename);
        replacement->embedded={strm,afterName,block.payloadOffset+block.payloadBytes-afterName};
        replacement->Configure(config,directory);
        input.SeekTo(block.payloadOffset+block.payloadBytes);
        s.graph.swap(replacement);
    }catch(...){input.SeekTo(begin);throw;}
}
void GameProcessStreamingEnvironmentData::ReadEnvpData(resources::ResourcePackInput& input,
    const NativeCityDbldBlock& block) {
    auto& s=*state_;s.RequireOwners();const auto begin=input.Tell();
    try {
        CheckRange(block,envp,sizeof(NativeStreamingEnvpData));input.SeekTo(block.payloadOffset);
        NativeStreamingEnvpData replacement{};input.Read(&replacement,sizeof replacement);
        input.SeekTo(block.payloadOffset+block.payloadBytes);
        s.envpData=replacement;s.envpPrepared=true;
    }catch(...){input.SeekTo(begin);throw;}
}
void GameProcessStreamingEnvironmentData::ClearData(){
    if(state_->listenerRuntime)Fail("cannot clear configuration while native listener callbacks borrow it");
    state_->graph.reset();state_->envpPrepared=false;
}
NativeStreamingEnvironmentData& GameProcessStreamingEnvironmentData::AcquireListenerRuntime(const void* owner) {
    if(!owner)Fail("listener runtime lease needs a real owner identity");
    auto& s=*state_;auto& graph=s.RequireGraph();
    if(s.listenerRuntime&&s.listenerRuntime!=owner)Fail("another live runtime already borrows this configuration");
    s.listenerRuntime=owner;return *graph.data;
}
void GameProcessStreamingEnvironmentData::ReleaseListenerRuntime(const void* owner)noexcept {
    if(owner&&state_->listenerRuntime==owner)state_->listenerRuntime=nullptr;
}
bool GameProcessStreamingEnvironmentData::ListenerRuntimeBorrowed()const noexcept {
    return state_->listenerRuntime!=nullptr;
}
bool GameProcessStreamingEnvironmentData::Prepared()const noexcept{return state_->graph!=nullptr;}
const NativeStreamingEnvironmentData& GameProcessStreamingEnvironmentData::Data()const{return *state_->RequireGraph().data;}
const NativeStreamingLodSelectorData& GameProcessStreamingEnvironmentData::SelectorData(std::size_t index)const {
    const auto& selectors=state_->RequireGraph().selectors;if(index>=selectors.size())Fail("selector index is outside its DATA graph");
    return *selectors[index];
}
std::size_t GameProcessStreamingEnvironmentData::SelectorCount()const{return state_->RequireGraph().selectors.size();}
const std::vector<StreamingStartupRequestData>& GameProcessStreamingEnvironmentData::StartupRequests()const{return state_->RequireGraph().startup;}
const char* GameProcessStreamingEnvironmentData::ResourceName(std::int32_t id)const{return Name(state_->RequireGraph().data->names,id);}
const char* GameProcessStreamingEnvironmentData::ConfigurationFilename()const{return state_->RequireGraph().filename.c_str();}
NativeCityDbldBlock GameProcessStreamingEnvironmentData::EmbeddedConfigurationRange()const{return state_->RequireGraph().embedded;}
NativeSceneFlareTextureMap GameProcessStreamingEnvironmentData::BorrowedPackContextData()const{return state_->RequireGraph().context;}
bool GameProcessStreamingEnvironmentData::Value(const char* path)const {
    return IsStreamingPathExcluded(*state_->RequireGraph().data, path);
}
bool IsStreamingPathExcluded(const NativeStreamingEnvironmentData& data, const char* path) {
    const auto& exclusions = data.exclusions;
    if(!exclusions.count)return false;
    if(!path)Fail("Z-clip path query requires a readable string");
    std::string candidate(path);
    _strlwr(candidate.data());
    for(std::int32_t at=0;at<exclusions.count;++at) {
        if(std::strstr(candidate.c_str(),track_storage::Text(exclusions.entries[at])))return true;
    }
    return false;
}
float GameProcessStreamingEnvironmentData::Scalar(std::int32_t handle)const {
    return NearestStreamingRegionSquared(*state_->RequireGraph().data, handle);
}
float NearestStreamingRegionSquared(const NativeStreamingEnvironmentData& data, std::int32_t handle) {
    double nearest=std::numeric_limits<float>::max(); //original00904518
    for(std::int32_t at=data.regions.count;at>0;--at) {
        const auto& region=data.regions.entries[at-1];if(region.resourceHandle!=handle)continue;
        const auto distance=DistanceSquared(data.observer,region.center);
        if(!(distance>=region.loadRadiusSquared)&&!(distance>=nearest))nearest=distance;
    }
    return static_cast<float>(nearest);
}
void GameProcessStreamingEnvironmentData::UpdateObserverData(const streaming::Position& position) {
    auto& data=*state_->RequireGraph().data;data.observer=position;data.observer.y=0;
}
bool GameProcessStreamingEnvironmentData::EnvpPrepared()const noexcept{return state_->envpPrepared;}
const NativeStreamingEnvpData& GameProcessStreamingEnvironmentData::EnvpData()const {
    state_->RequireOwners();if(!state_->envpPrepared)Fail("ENVP DATA has not been read");return state_->envpData;
}
}
