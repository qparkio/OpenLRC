#include "GameProcessWheelEffects.h"
#include "GameProcessFoundation.h"
#include "GameProcessWheelEffectsGpu.h"
#include "game/GamePlayerCar.h"
#include <cstring>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
GameProcessWheelEffects* activeProcessWheelEffects;
float wordFloat(std::uint32_t word) noexcept {float value;std::memcpy(&value,&word,4);return value;}
template<class T> void releaseTable(ScoreNativeTable<T>& table) {
    if(table.entries) table.allocator->methods->release(table.allocator,table.entries);
    table.entries=nullptr;table.capacity=table.count=0;
}
void loadPair(const foundation::DataBlock& parent,const char* name,float& first,float& second) {
    if(const auto* range=parent.GetBlockByName(name)) {
        first=range->GetReal("min",first);second=range->GetReal("max",second); //004cce08
    }
}
}
struct GameProcessWheelEffects::Storage {
    GameProcessFoundation& foundation;
    float field1a20=0,field1a24=0,pressureMinimum=0,pressureMaximum=0; //BSS
    std::int32_t vertexCount=0,frames=0;
    ScoreNativeTable<NativeWheelEffectStorage*> freeStorage{},allStorage{};
    ScoreNativeTable<NativeWheelEffect*> effects{};
    std::int32_t vertexLimit=8000,storageLimit=100; //PE0092a7b8/c8
    float verticalOffset=wordFloat(0x3d75c28f),halfWidth=wordFloat(0x3eb33333);
    float textureScale=wordFloat(0x3b03126f),finalizeTime=wordFloat(0x3f000000);
    float visibleDistance=wordFloat(0x42c80000);
    std::uint8_t currentEnabled=1,otherEnabled=1,colorInitialized=0;
    float currentPower=wordFloat(0x3f800000),otherPower=wordFloat(0x3f800000);
    float horizontalAngle=wordFloat(0x3f060a92),verticalAngle=wordFloat(0x3eb2b8c2);
    std::int32_t colorMinimum=0,colorMaximum=0; //first emit lazily writes50/255
    NativePhysicalWheelRenderOwner* renderer=nullptr; //00931a68,BSS0,not constructed here
    GameProcessWheelEffectsGpu* gpuOwner=nullptr;
    std::string textureName;
    GameVehicleWheelEffects owner;
    bool active=false,initialized=false,exitsRegistered=false;
    explicit Storage(GameProcessFoundation& memory):foundation(memory),
        owner({field1a20,field1a24,vertexCount,frames,freeStorage,pressureMinimum,pressureMaximum,
            allStorage,effects,vertexLimit,verticalOffset,halfWidth,textureScale,storageLimit,finalizeTime,
            colorInitialized,colorMinimum,colorMaximum}) {}
    void Check() const {
        if(!active||!initialized) throw std::logic_error("The canonical process wheel-effect storage is not active");
    }
    void ReleasePools() {
        if(!initialized) return;
        if(renderer&&!gpuOwner) throw std::logic_error("Wheel-effect renderer00931a68 requires its genuine GPU lifetime owner before cleanup");
        //Original004cc518 visits live effect pointers, then releases effects,
        //freeStorage and owning allStorage. Each0x44 destructor returns its
        //occupied storage to the pool through the original source method.
        for(std::int32_t index=0;index<effects.count;++index) {
            auto* effect=effects.entries[index];if(effect) effect->methods->destroy(effect,1);
        }
        releaseTable(effects);releaseTable(freeStorage);
        for(std::int32_t index=0;index<allStorage.count;++index)
            if(allStorage.entries[index]) DestroyPhysicalWheelEffectStorage(allStorage.entries[index],1);
        releaseTable(allStorage);
        if(gpuOwner) gpuOwner->Shutdown(); //004cc602..6fb,buffer then material then element
        vertexCount=0;initialized=false;
    }
};
GameProcessWheelEffects::GameProcessWheelEffects(GameProcessFoundation& foundation)
    :storage_(std::make_unique<Storage>(foundation)) {}
GameProcessWheelEffects::~GameProcessWheelEffects() {Shutdown();}
void GameProcessWheelEffects::Activate() {
    auto& s=*storage_;if(s.active) return;
    if(activeProcessWheelEffects&&activeProcessWheelEffects!=this)
        throw std::logic_error("Another canonical process wheel-effect owner is active");
    if(&GameFoundationBridge::Required()!=&s.foundation.Bridge())
        throw std::logic_error("Wheel effects must borrow the canonical Foundation owner");
    auto* allocator=s.foundation.Bridge().RequiredScoreAllocator(); //007a7e44->009b6a30
    s.allStorage.initialize(allocator);s.freeStorage.initialize(allocator);s.effects.initialize(allocator);
    s.owner.Activate();s.initialized=true;s.active=true;activeProcessWheelEffects=this;
    if(!s.exitsRegistered) {
        const auto exits=s.foundation.Exits();
        //The native CRT captures three distinct Tab headers with this same
        //allocator004ccd24/4d/76. Their exit callbacks free remaining raw Tab
        //storage; Shutdown already destroys their elements and clears headers.
        exits.add(exits.context,[](void* context){releaseTable(static_cast<Storage*>(context)->allStorage);},&s);
        exits.add(exits.context,[](void* context){releaseTable(static_cast<Storage*>(context)->freeStorage);},&s);
        exits.add(exits.context,[](void* context){releaseTable(static_cast<Storage*>(context)->effects);},&s);
        s.exitsRegistered=true;
    }
}
void GameProcessWheelEffects::Shutdown() {
    auto& s=*storage_;if(!s.active) return;
    s.ReleasePools();s.owner.Deactivate();s.active=false;
    if(activeProcessWheelEffects==this) activeProcessWheelEffects=nullptr;
}
GameProcessWheelEffects& GameProcessWheelEffects::Required() {
    if(!activeProcessWheelEffects)
        throw std::logic_error("The canonical process wheel-effect owner is not active");
    return *activeProcessWheelEffects;
}
void GameProcessWheelEffects::ReleaseScene() {
    auto& s=*storage_;s.Check();
    s.ReleasePools();
    //004cc518 retires scene-owned elements and raw Tab storage, retaining the
    //CRT-captured allocator words. It does not unregister the process binding.
    s.initialized=true;
}
bool GameProcessWheelEffects::Active() const noexcept {return storage_->active;}
GameVehicleWheelEffects& GameProcessWheelEffects::Effects() noexcept {return storage_->owner;}
NativeWheelEffectConfigurationState GameProcessWheelEffects::ConfigurationState() noexcept {
    auto& s=*storage_;return {s.currentEnabled,s.otherEnabled,s.currentPower,s.otherPower,
        s.horizontalAngle,s.verticalAngle,s.visibleDistance};
}
NativePhysicalWheelRenderOwner*& GameProcessWheelEffects::Renderer() noexcept {return storage_->renderer;}
void GameProcessWheelEffects::BindGpuOwner(GameProcessWheelEffectsGpu& owner) {
    if(storage_->gpuOwner&&storage_->gpuOwner!=&owner)
        throw std::logic_error("Another GPU owner already borrows the canonical wheel renderer00931a68");
    storage_->gpuOwner=&owner;
}
void GameProcessWheelEffects::UnbindGpuOwner(GameProcessWheelEffectsGpu& owner) noexcept {
    if(storage_->gpuOwner==&owner) storage_->gpuOwner=nullptr;
}
bool GameProcessWheelEffects::LoadConfiguration(const char* filename) {
    storage_->Check();foundation::DataBlock source;const auto loaded=LoadGameDataBlockFile(source,filename);
    LoadConfiguration(source);return loaded;
}
void GameProcessWheelEffects::LoadConfiguration(const foundation::DataBlock& source) {
    auto& s=*storage_;s.Check();
    if(const auto* spawn=source.GetBlockByName("SpawnParams")) {
        const auto* enable=spawn->GetBlockByName("enable");
        if(enable) {
            s.currentEnabled=enable->GetBool("current",s.currentEnabled!=0);
            s.otherEnabled=enable->GetBool("other",s.otherEnabled!=0);
        }
        if(spawn->GetBlockByName("power")) {
            //004ccf15..004ccf3f keeps ECX=EBX (the enable block), despite
            //testing the power lookup in EAX. Preserve the actual caller.
            if(!enable) throw std::logic_error("Native wheel power004ccf1b dereferences the missing enable block");
            s.currentPower=enable->GetReal("current",s.currentPower);
            s.otherPower=enable->GetReal("other",s.otherPower);
        }
        loadPair(*spawn,"carside_speed",s.pressureMinimum,s.pressureMaximum);
        s.finalizeTime=spawn->GetReal("finalizeTime",s.finalizeTime);
    }
    if(const auto* visual=source.GetBlockByName("VisualParams")) {
        s.verticalOffset=visual->GetReal("slope",s.verticalOffset);
        s.vertexLimit=visual->GetInt("vertexCount",s.vertexLimit);
        if(s.vertexLimit<=32) {
            auto& diagnostics=s.foundation.Diagnostics();
            diagnostics.SetContext("../..\\LRC/prog/car\\TireTracks.cpp",0x240);
            diagnostics.FatalWithShutdown("Vertex count (%d) for tire tracks must be > 32!",s.vertexLimit);
        }
        if(visual->GetBlockByName("critical_angle")) {
            //004ccfe8/004ccffa retain EBX=VisualParams rather than EAX=child.
            s.horizontalAngle=visual->GetReal("horizontal",s.horizontalAngle);
            s.verticalAngle=visual->GetReal("vertical",s.verticalAngle);
        }
        s.halfWidth=visual->GetReal("width",s.halfWidth);
        loadPair(*visual,"length",s.field1a20,s.field1a24);
        s.storageLimit=visual->GetInt("maxTrackCount",s.storageLimit);
        s.visibleDistance=visual->GetReal("maxVisibleDist",s.visibleDistance);
    }
    s.textureName.clear();
    if(const auto* texture=source.GetBlockByName("Texture")) {
        if(const auto* name=texture->GetStr("name",nullptr)) s.textureName=name;
        s.frames=texture->GetInt("frames",s.frames);
        s.textureScale=texture->GetReal("spacing",s.textureScale);
    }
}
const char* GameProcessWheelEffects::TextureName() const noexcept {
    return storage_->textureName.empty()?nullptr:storage_->textureName.c_str();
}
void GameProcessWheelEffects::InitializeScene(const char* filename) {
    if(!storage_->gpuOwner) {
        (void)LoadConfiguration(filename);
        throw std::logic_error("InitializeSceneWheelEffects004cce54 requires genuine0064dfd0 renderer0x1c and00698448/00650dd4 tires_default ShaderMaterial/ShaderElement before publication");
    }
    storage_->gpuOwner->InitializeScene(filename);
}
}
