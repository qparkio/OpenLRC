#include "streaming.h"
#include <limits>
#include <stdexcept>

namespace lrc::streaming {

namespace {
double DistanceSquared(const Position& point,const Position& center) {
    const double x=double(point.x)-center.x;
    const double y=double(point.y)-center.y;
    const double z=double(point.z)-center.z;
    return (x*x+y*y)+z*z;
}
}

Region MakeRegion(Position center,float radius,float loadMargin,float unloadMargin,
    std::int32_t nameIndex,std::uint32_t selectorId) {
    // Native spills the load sum to binary32 before multiplication. The unload
    // sum remains on the x87 stack until its squared value is stored.
    const float loadSum=static_cast<float>(double(radius)+loadMargin);
    const double unloadSum=double(radius)+unloadMargin;
    return {center,radius,static_cast<float>(double(loadSum)*loadSum),
        static_cast<float>(unloadSum*unloadSum),nameIndex,-1,selectorId};
}

void Controller::PreloadAt(const Position& position,float margin) {
    observer = position;
    observer.y = 0.0f;
    // Native reloads count each iteration: callbacks may alter the collection.
    for (std::size_t i=0;i<listeners.size();++i)
        listeners[i]->OnPreloadRequested(margin);
}

void Controller::MoveObserver(const Position& position) {
    observer = position;
    observer.y = 0.0f;
    for (std::size_t i=0;i<listeners.size();++i)
        listeners[i]->OnObserverChanged();
}

bool Controller::IsExcludedFromZClip(const char* path,LowercasePath lowercase) const {
    if (zClipExclusions.empty()) return false;
    if (!path || !lowercase) throw std::invalid_argument("streaming path/lowercase policy");
    for (const auto& fragment:zClipExclusions) {
        // Original lowercases a fresh copy for each fragment. The fragments
        // themselves remain case-sensitive, and an empty fragment matches.
        std::string candidate(path);
        lowercase(candidate);
        if (candidate.find(fragment)!=std::string::npos) return true;
    }
    return false;
}

const char* Controller::ResourceName(std::int32_t index) const {
    // Native NameMap::getName returns null for an invalid index, not "".
    return index>=0 && static_cast<std::size_t>(index)<resourceNames.size()
        ? resourceNames[index].c_str() : nullptr;
}

void Controller::PrimeResources(ResourceProvider& provider) {
    provider.PrepareNamedResources();
    for (std::size_t i=0;i<regions.size();++i) {
        regions[i].resourceHandle=provider.RequestSynchronous(ResourceName(regions[i].nameIndex));
        // The original releases the acquired name while retaining its handle.
        // Reload index/name after the callback, just as the original does.
        provider.ReleaseByName(ResourceName(regions[i].nameIndex));
    }
}

void Controller::UpdateResidency(std::uint32_t selectorId,ResourceProvider& provider) {
    std::vector<std::size_t> pendingUnloads;
    for(auto remaining=regions.size();remaining>0;--remaining) {
        const auto index=remaining-1;
        const auto& region=regions[index];
        if(region.selectorId==selectorId && region.resourceHandle!=-1 &&
            DistanceSquared(observer,region.center)>region.unloadRadiusSquared)
            pendingUnloads.push_back(index);
    }
    for(auto remaining=regions.size();remaining>0;--remaining) {
        const auto index=remaining-1;
        const auto& region=regions[index];
        // JAE rejects ordered >=, but accepts unordered NaN in the native load
        // branch. Do not replace this with a positive '<' predicate.
        if(region.selectorId!=selectorId || region.resourceHandle!=-1 ||
            DistanceSquared(observer,region.center)>=region.loadRadiusSquared)
            continue;
        const auto handle=provider.RequestAsynchronous(ResourceName(region.nameIndex));
        regions[index].resourceHandle=handle;
        for(auto pending=pendingUnloads.size();pending>0;--pending) {
            if(regions[pendingUnloads[pending-1]].resourceHandle==regions[index].resourceHandle)
                pendingUnloads.erase(pendingUnloads.begin()+static_cast<std::ptrdiff_t>(pending-1));
        }
    }
    for(const auto index:pendingUnloads) {
        provider.ReleaseByName(ResourceName(regions[index].nameIndex));
        regions[index].resourceHandle=-1;
    }
}

void Controller::Preload(std::uint32_t selectorId,float margin,ResourceProvider& provider) {
    for(auto remaining=regions.size();remaining>0;--remaining) {
        const auto index=remaining-1;
        const auto& region=regions[index];
        const double radius=double(region.radius)-margin;
        if(region.selectorId==selectorId && region.resourceHandle==-1 &&
            radius*radius>DistanceSquared(observer,region.center)) {
            const auto handle=provider.RequestSynchronous(ResourceName(region.nameIndex));
            regions[index].resourceHandle=handle;
        }
    }
}

float Controller::NearestActiveDistanceSquared(std::int32_t handle) const {
    double nearest=std::numeric_limits<float>::max();
    for (auto i=regions.size();i>0;--i) {
        const auto& region=regions[i-1];
        if (region.resourceHandle!=handle) continue;
        const double squared=DistanceSquared(observer,region.center);
        // Native FCOM/JAE rejects >=, including equality, and retains x87
        // precision until return. Negated >= also preserves unordered behavior.
        if (!(squared>=region.loadRadiusSquared) && !(squared>=nearest))
            nearest=squared;
    }
    return static_cast<float>(nearest);
}

void Controller::DrawRegions(ResourceProvider& provider,DebugDraw& draw) const {
    draw.Begin(true,true);
    for(auto remaining=regions.size();remaining>0;--remaining) {
        const auto index=remaining-1;
        std::uint32_t color=0xFF00A0A0;
        if(provider.IsRequested(regions[index].resourceHandle))
            color=provider.IsReady(regions[index].resourceHandle)?0xFFFFA0A0:0xFFC8C8C8;
        const auto& region=regions[index];
        draw.Circle(region.center,{0,0,1},{1,0,0},region.radius,color,24);
    }
    draw.End();
}

void LodSelector::Update(Controller& controller,ResourceProvider& provider,bool asynchronous) {
    if(levels.empty()) return;
    bool outsideEveryRegion=true;
    bool insideLoadRegion=false;
    for(auto remaining=controller.regions.size();remaining>0;--remaining) {
        const auto& region=controller.regions[remaining-1];
        if(region.selectorId!=identity) continue;
        const double distance=DistanceSquared(controller.observer,region.center);
        outsideEveryRegion=outsideEveryRegion && distance>region.unloadRadiusSquared;
        insideLoadRegion=insideLoadRegion || !(distance>=region.loadRadiusSquared);
    }
    if(outsideEveryRegion) {
        for(auto& level:levels) {
            if(level.resourceHandle==-1) continue;
            provider.ReleaseByName(controller.ResourceName(level.nameIndex));
            level.resourceHandle=-1;
            level.transitionFinished=false;
        }
        currentLevel=-1;
    }
    if(insideLoadRegion) {
        const double distance=DistanceSquared(controller.observer,center);
        bool retain=false;
        if(currentLevel==0) retain=!(distance>=levels[0].unloadRadiusSquared);
        else if(currentLevel>0) retain=!(distance>=levels[currentLevel].unloadRadiusSquared)
            && distance>levels[currentLevel-1].loadRadiusSquared;
        if(retain && levels[currentLevel].transitionFinished) retain=false;
        if(!retain) {
            auto selected=static_cast<std::int32_t>(levels.size()-1);
            for(auto remaining=levels.size();remaining>0;--remaining)
                if(!(distance>=levels[remaining-1].loadRadiusSquared))
                    selected=static_cast<std::int32_t>(remaining-1);
            if(selected!=currentLevel) {
                currentLevel=selected;
                const char* name=controller.ResourceName(levels[currentLevel].nameIndex);
                const auto handle=asynchronous?provider.RequestAsynchronous(name):provider.RequestSynchronous(name);
                levels[currentLevel].resourceHandle=handle;
                levels[currentLevel].transitionFinished=false;
            }
        }
    }
    if(currentLevel!=-1 && !levels[currentLevel].transitionFinished &&
        provider.IsReady(levels[currentLevel].resourceHandle)) {
        for(std::size_t index=0;index<levels.size();++index) {
            if(static_cast<std::int32_t>(index)==currentLevel) continue;
            // Native releases every other name here, even if its handle is -1.
            provider.ReleaseByName(controller.ResourceName(levels[index].nameIndex));
            levels[index].resourceHandle=-1;
            levels[index].transitionFinished=false;
        }
        levels[currentLevel].transitionFinished=true;
    }
}

} // namespace lrc::streaming
