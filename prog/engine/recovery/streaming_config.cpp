#include "streaming_config.h"
#include <cstring>

namespace lrc::streaming {
namespace {
bool Named(const char* actual,const char* expected) {
    return actual && std::strcmp(actual,expected)==0;
}
void LowerAscii(std::string& text) {
    // Constructor uses native String::toLower (00795E14), an ASCII A-Z loop,
    // rather than the locale-aware CRT lowercasing used during path queries.
    for(char& ch:text) if(ch>='A' && ch<='Z') ch=static_cast<char>(ch+'a'-'A');
}
class RegionListener final:public ObserverListener {
public:
    RegionListener(Controller& controller,ResourceProvider& provider):controller_(controller),provider_(provider) {}
    void OnObserverChanged() override {controller_.UpdateResidency(0,provider_);}
    void OnPreloadRequested(float margin) override {controller_.Preload(0,margin,provider_);}
private:
    Controller& controller_;
    ResourceProvider& provider_;
};
class LodListener final:public ObserverListener {
public:
    LodListener(Controller& controller,ResourceProvider& provider,LodSelector& selector)
        :controller_(controller),provider_(provider),selector_(selector) {}
    void OnObserverChanged() override {selector_.Update(controller_,provider_,true);} // 006A3DC0
    void OnPreloadRequested(float) override {selector_.Update(controller_,provider_,false);} // 006A40CC
private:
    Controller& controller_;
    ResourceProvider& provider_;
    LodSelector& selector_;
};
}

std::int32_t ConfiguredController::AddResourceName(const char* directory,const char* stream) {
    // Format and slash are intentional; native does not canonicalize case,
    // separators or duplicate directory separators before interning the name.
    const std::string name=std::string(directory?directory:"(null)")+"/"+(stream?stream:"(null)")+".strlev.bin";
    for(std::size_t index=0;index<state.resourceNames.size();++index)
        if(state.resourceNames[index]==name) return static_cast<std::int32_t>(index);
    state.resourceNames.push_back(name);
    return static_cast<std::int32_t>(state.resourceNames.size()-1);
}

void ConfiguredController::AddSphere(const foundation::DataBlock& block,const char* directory,
    float loadMargin,float unloadMargin,std::uint32_t selector) {
    const auto center=block.GetPoint3("center",{});
    const auto radius=block.GetReal("rad",1);
    const auto load=block.GetReal("loadRad",loadMargin);
    const auto unload=block.GetReal("unloadRad",unloadMargin);
    const auto name=AddResourceName(directory,block.GetStr("stream",nullptr));
    state.regions.push_back(MakeRegion({center.x,center.y,center.z},radius,load,unload,name,selector));
}

ConfiguredController::ConfiguredController(ConfigurationProvider& provider,const void* resourceContext,
    const foundation::DataBlock& configuration,const char* directory):provider_(provider) {
    provider.BindResourceContext(resourceContext);
    if(const auto* startup=configuration.GetBlockByName("loadAtStart")) {
        for(std::int32_t index=0;index<startup->ParamCount();++index) {
            if(startup->GetParamType(index)!=foundation::ParamType::String) continue;
            const char* parameter=startup->ParamName(index);
            if(!Named(parameter,"load") && !Named(parameter,"stream")) continue;
            const auto name=AddResourceName(directory,startup->GetStr(index));
            if(Named(parameter,"load")) provider.RequestSynchronous(state.resourceNames[name].c_str());
            else provider.RequestAsynchronous(state.resourceNames[name].c_str());
        }
    }
    const auto loadMargin=configuration.GetReal("def_loadrad",0);
    const auto unloadMargin=configuration.GetReal("def_unloadrad",100);
    if(const auto* exclusions=configuration.GetBlockByName("donotZClip")) {
        for(std::int32_t index=0;index<exclusions->ParamCount();++index) {
            if(exclusions->GetParamType(index)!=foundation::ParamType::String ||
                !Named(exclusions->ParamName(index),"stream")) continue;
            const char* text=exclusions->GetStr(index);
            std::string fragment=text?text:"";
            LowerAscii(fragment);state.zClipExclusions.push_back(std::move(fragment));
        }
    }
    listenerStorage_.push_back(std::make_unique<RegionListener>(state,provider));
    state.listeners.push_back(listenerStorage_.back().get());
    for(std::int32_t index=0;index<configuration.BlockCount();++index) {
        const auto& block=*configuration.GetBlock(index);
        if(Named(block.BlockName(),"sphere")) AddSphere(block,directory,loadMargin,unloadMargin,0);
        else if(Named(block.BlockName(),"selector")) {
            // Native reads/compares "class" with "lod" but does not branch on
            // the comparison result; every selector enters the LOD constructor.
            (void)block.GetStr("class",nullptr);
            auto selector=std::make_unique<LodSelector>();
            selector->identity=static_cast<std::uint32_t>(selectors.size()+1);
            const auto center=block.GetPoint3("center",{});
            selector->center={center.x,center.y,center.z};
            for(std::int32_t levelIndex=0;levelIndex<block.BlockCount();++levelIndex) {
                const auto& level=*block.GetBlock(levelIndex);
                if(!Named(level.BlockName(),"lod")) continue;
                const double load=level.GetReal("loadRad",0),unload=level.GetReal("unloadRad",0);
                selector->levels.push_back({static_cast<float>(load*load),static_cast<float>(unload*unload),
                    AddResourceName(directory,level.GetStr("stream",nullptr)),-1,false});
            }
            listenerStorage_.push_back(std::make_unique<LodListener>(state,provider,*selector));
            state.listeners.push_back(listenerStorage_.back().get());
            for(std::int32_t sphereIndex=0;sphereIndex<block.BlockCount();++sphereIndex) {
                const auto& sphere=*block.GetBlock(sphereIndex);
                if(Named(sphere.BlockName(),"sphere")) AddSphere(sphere,directory,loadMargin,unloadMargin,selector->identity);
            }
            selectors.push_back(std::move(selector));
        }
    }
}

ConfiguredController::~ConfiguredController() {
    // 006A570F..006A571D passes the address of TWO zero words to provider +24.
    // A null pointer is not the same callback argument. The pair's resource
    // type remains opaque until the backend is recovered.
    const std::uint32_t emptyContext[2]{};
    provider_.BindResourceContext(emptyContext);
    // Native frees listener storage directly, then regions, exclusions and
    // names. Owning C++ containers additionally reclaim each LOD's level array;
    // the original non-virtual listener free did not run that array destructor.
    state.listeners.clear();
    listenerStorage_.clear();
    selectors.clear();
    state.regions.clear();
    state.zClipExclusions.clear();
    state.resourceNames.clear();
}

} // namespace lrc::streaming
