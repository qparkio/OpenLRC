#include "GameProcessPhysicalControls.h"
#include "GameState.h"
#include "GameProcessFoundation.h"
#include "GameProcessPhysics.h"
#include "game/GamePlayerCar.h"
#include "game/GameVehicleFactory.h"
#include "game/GamePhysicalIniBindings.h"
#include "memory/MemoryManagers.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include "LrcLog.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessPhysicalControls* activePhysicalControlBindings;
enum class DeviceConversion { Direct,AngleDouble,SpeedDouble,AngleFloat,DegreeFloat,SpeedFloat,
    MultiplySpeedFloat,CosDegree,Point3 };
struct DeviceField {std::uint32_t offset;const char* key;std::uint32_t fallback;DeviceConversion conversion;};
struct InputField {std::uint32_t index;const char* name;};
#include "GamePhysicalControlConfiguration.inc"

float wordFloat(std::uint32_t word) {float result;std::memcpy(&result,&word,4);return result;}
float convert(float value,DeviceConversion conversion,std::uint32_t& cpu) {
    //These are the original data constants/widths from004a9cc8. Keep x87
    //evaluation until its final FSTP; the cosine argument has its own float
    //store and dispatch through the already recovered007abc50 backends.
    const float pi=wordFloat(0x40490fdb),degree=wordFloat(0x3c8efa35),
        speedDivisor=wordFloat(0x40666666),speedCoefficient=wordFloat(0x3e8e38e4),
        degrees180=180.0f;
    const double divisor180=180.0,divisor36=3.6;
    float result=value;
    if(conversion==DeviceConversion::AngleDouble) {
        __asm {
            fld value
            fmul pi
            fdiv divisor180
            fstp result
        }
    } else if(conversion==DeviceConversion::SpeedDouble) {
        __asm {
            fld value
            fdiv divisor36
            fstp result
        }
    } else if(conversion==DeviceConversion::AngleFloat) {
        __asm {
            fld value
            fmul pi
            fdiv degrees180
            fstp result
        }
    } else if(conversion==DeviceConversion::DegreeFloat || conversion==DeviceConversion::CosDegree) {
        __asm {
            fld value
            fmul degree
            fstp result
        }
    } else if(conversion==DeviceConversion::SpeedFloat) {
        __asm {
            fld value
            fdiv speedDivisor
            fstp result
        }
    } else if(conversion==DeviceConversion::MultiplySpeedFloat) {
        __asm {
            fld value
            fmul speedCoefficient
            fstp result
        }
    }
    if(conversion==DeviceConversion::CosDegree) {
        auto backend=math::SelectMathBackend(cpu);
        if(backend==math::MathBackend::Initialize) {math::InitializeMathCpu(cpu);backend=math::SelectMathBackend(cpu);}
        std::uint32_t bits;std::memcpy(&bits,&result,4);
        bits=backend==math::MathBackend::Simd ? math::CosFloatSimd(bits) : math::CosFloatBaseline(bits);
        std::memcpy(&result,&bits,4);
    }
    return result;
}
float brakeOverturnVelocitySlope(float minimum) {
    const double maximum=27.77777777777778,one=1.0;
    float result;
    __asm {
        fld maximum
        fsub minimum
        fdivr one
        fstp result
    }
    return result;
}
void replaceClass(foundation::GlobalNameMap*& names,std::int32_t& value,const char* text) {
    const auto previous=value;
    value=names->Acquire(text); //006df4d0, caller owns this reference
    if(previous!=-1) names->Release(previous); //reload same live009a1e24 cell
}
}

input::GuiShortcutCreationBindings GamePhysicsShortcutCreationBindings(GameProcessFoundation& foundation) {
    return {&foundation,
        [](void* context)->foundation::ContainerAllocator* {
            auto& process=*static_cast<GameProcessFoundation*>(context);
            return &process.Bridge().CapturedAllocator(process.Bridge().RequiredScoreAllocator());
        },[](void* context,foundation::ContainerAllocator& allocator,void* block,std::uint32_t bytes) {
            auto& bridge=static_cast<GameProcessFoundation*>(context)->Bridge();
            auto* native=bridge.NativeAllocatorForBackend(allocator);
            return native->methods->hasCapacity(native,block,bytes); //007a8814,actual bool contract
        },[](void* context,foundation::ContainerAllocator& allocator,void* block,std::uint32_t bytes) {
            auto& process=*static_cast<GameProcessFoundation*>(context);
            if(process.Bridge().NativeAllocatorForBackend(allocator)!=process.Bridge().ScoreAllocator())
                throw std::logic_error("Native shortcut class buffer captured an unavailable allocator+18");
            memory::ShrinkGlobal(process.MemoryState(),process.MemoryPlatform(),block,bytes); //007a7c64
        },[](void* context,const char* file,std::int32_t line) {
            static_cast<GameProcessFoundation*>(context)->Diagnostics().SetContext(file,line);
        },[](void* context,const char* format,const char* group) {
            static_cast<GameProcessFoundation*>(context)->Diagnostics().FatalWithShutdown(format,group);
        }};
}
void DeleteGamePhysicsShortcutSet(void* context,input::GuiShortcutSet* set) {
    static_cast<GameProcessFoundation*>(context)->Bridge().ReleaseAnyMemory(set);
}

struct GameProcessPhysicalControls::Storage {
    GameProcessFoundation& foundation;
    GameProcessPhysics& physics;
    input::GuiShortcutCreationContext& creation;
    foundation::GlobalNameMap** expectedInputNames;
    // The assembly routines and physical controls share these settings.
    NativePhysicalSceneStorage& physicalScene=raceVehiclePhysics.get<NativePhysicalSceneStorage, 0x160>(); //actual0x178,PE zero-filled virtual tail
    NativePhysicalDeviceParameters& parameters=raceControls.get<NativePhysicalDeviceParameters>(); //PE BSS,all80 overwritten by004a9cc8
    input::GuiShortcutSet*& replayShortcuts=raceReplay.get<input::GuiShortcutSet*, 0x24>(); //009320c4
    std::int32_t (&replayClasses)[6]=raceReplay.get<std::int32_t[6], 0x28>(); //original ClassId defaults-1
    std::uint8_t& replayInitialized=raceReplay.get<std::uint8_t, 0x40>();
    float (&nitroValues)[5]=raceNitro; //0092a784..94,actual PE words below
    NativeScoreVehicle*& currentVehicle=raceEffects.get<NativeScoreVehicle*, 0xf8>(); //00931818,PE BSS
    GamePhysicalControlSceneServices* sceneServices=nullptr;
    bool active=false,storageReady=false,exitRegistered=false;
    Storage(GameProcessFoundation& process,GameProcessPhysics& physical,
        input::GuiShortcutCreationContext& shortcuts,foundation::GlobalNameMap** names)
        :foundation(process),physics(physical),creation(shortcuts),expectedInputNames(names) {
        //Inline native ctor004a969a: the original base009c9410 token is
        //replaced by009c97e0 before any callback. Tokens are never callable.
        physicalScene.originalTableToken=0x009c97e0u;
        physicalScene.flag315cc=1;
        std::fill(std::begin(physicalScene.vehicleClasses),std::end(physicalScene.vehicleClasses),-1);
        std::fill(std::begin(replayClasses),std::end(replayClasses),-1);
        for(std::size_t index=0;index<5;++index) nitroValues[index]=wordFloat(nitroDefaultBits[index]);
    }
    void Check() {
        if(!active || !storageReady) throw std::logic_error("Physical control binding storage is not active");
        if(!creation.runtime.names || (expectedInputNames && creation.runtime.names!=*expectedInputNames))
            throw std::logic_error("Physical controls require the actual shared input NameMap009a1e24");
    }
    void ReleaseReplayShortcutSet() {
        if(replayShortcuts) input::RemoveGuiShortcutSet(replayShortcuts,creation.runtime);
        replayShortcuts=nullptr;
    }
    void ReleaseClassIds(std::int32_t* classes,std::int32_t count) {
        for(std::int32_t index=count-1;index>=0;--index)
            if(classes[index]!=-1) {creation.runtime.names->Release(classes[index]);classes[index]=-1;}
    }
    void ReleaseStorage() {
        if(!storageReady) return;
        //Each set releases its own ClassId references/definitions; only then
        //release the original ClassId arrays' independent acquired references.
        ReleaseReplayShortcutSet();
        if(physicalScene.vehicleShortcuts) input::RemoveGuiShortcutSet(physicalScene.vehicleShortcuts,creation.runtime);
        physicalScene.vehicleShortcuts=nullptr;
        ReleaseClassIds(replayClasses,6);
        ReleaseClassIds(physicalScene.vehicleClasses,35);
        //Original scene exit004a9910/0048f0a0:35ClassIds, then+bc Tab,
        //then+ac Tab, each using its ctor-captured allocator, then base token.
        //Host clears the raw headers after release for idempotent shutdown.
        for(auto* table : {&physicalScene.secondOwnedTable,&physicalScene.firstOwnedTable}) {
            if(table->entries) table->allocator->methods->release(table->allocator,table->entries);
            table->entries=nullptr;table->count=table->capacity=0;
        }
        physicalScene.originalTableToken=0x009c93d8u;
        physicalScene.initialized=replayInitialized=physicalScene.flag315cf=0;storageReady=false;
        LrcLog("[PHYSICAL_CONTROLS] Native35+6 ClassIds and shortcut sets released\n");
    }
};
GameProcessPhysicalControls::GameProcessPhysicalControls(GameProcessFoundation& foundation,
    GameProcessPhysics& physics,input::GuiShortcutCreationContext& creation,foundation::GlobalNameMap** names)
    :storage_(std::make_unique<Storage>(foundation,physics,creation,names)) {}
GameProcessPhysicalControls::~GameProcessPhysicalControls() {
    if(activePhysicalControlBindings==this) activePhysicalControlBindings=nullptr;
}
void GameProcessPhysicalControls::Activate() {
    auto& storage=*storage_;
    if(storage.active) return;
    if(activePhysicalControlBindings && activePhysicalControlBindings!=this)
        throw std::logic_error("The canonical physical input/control owner is already active");
    if(&GameProcessPhysics::Required()!=&storage.physics)
        throw std::logic_error("Physical control bindings require the canonical process World/Controls");
    if(!storage.creation.runtime.names ||
       (storage.expectedInputNames && storage.creation.runtime.names!=*storage.expectedInputNames))
        throw std::logic_error("Physical controls require the actual input NameMap009a1e24");
    auto* score=&storage.foundation.ScoreBackend();
    if(storage.creation.objects!=score || storage.creation.runtime.nameAllocator!=score)
        throw std::logic_error("Physical shortcuts must capture009b6a30/manager3, not the009b6a34 string allocator");
    if(!storage.creation.runtime.deleteObject || !storage.creation.bindings.resizeInPlace)
        throw std::logic_error("Physical shortcuts require actual object deletion and allocator+18 bindings");
    //Native inline ctor captures current009b6a30 independently in both Tabs.
    //Do this at canonical owner activation, while foundation is still live.
    auto* capturedScore=storage.foundation.ScoreBackendCell(); //current009b6a30
    if(capturedScore!=score)
        throw std::logic_error("Physical scene storage requires the current canonical009b6a30 allocator");
    auto* nativeScore=storage.foundation.Bridge().NativeAllocatorForBackend(*capturedScore);
    storage.physicalScene.firstOwnedTable.allocator=nativeScore;
    storage.physicalScene.secondOwnedTable.allocator=nativeScore;
    storage.storageReady=true;storage.active=true;
    if(!storage.exitRegistered) {
        const auto exits=storage.foundation.Exits();
        exits.add(exits.context,[](void* context){static_cast<Storage*>(context)->ReleaseStorage();},&storage);
        storage.exitRegistered=true;
    }
    activePhysicalControlBindings=this;
    LrcLog("[PHYSICAL_CONTROLS] Canonical bindings composed input=%p currentVehicle=%p devices=%p; scene unavailable=%u\n",
        storage.creation.runtime.names,&storage.currentVehicle,&storage.parameters,storage.sceneServices ? 0u : 1u);
}
void GameProcessPhysicalControls::Shutdown() {storage_->ReleaseStorage();}
void GameProcessPhysicalControls::ReleaseReplayShortcutSet() {storage_->ReleaseReplayShortcutSet();}
void GameProcessPhysicalControls::ReleaseReplayClassIds() {
    storage_->ReleaseClassIds(storage_->replayClasses,6);
    storage_->replayInitialized=0;
}
GameProcessPhysicalControls& GameProcessPhysicalControls::Required() {
    if(!activePhysicalControlBindings) throw std::logic_error("The canonical physical control bindings are not active");
    return *activePhysicalControlBindings;
}
NativePhysicalControlBindingsState GameProcessPhysicalControls::State() noexcept {
    auto& s=*storage_;
    auto& physical=s.physicalScene;
    return {physical.vehicleShortcuts,physical.vehicleClasses,physical.initialized,physical.flag315cf,physical.sceneContext,s.parameters,
        s.replayShortcuts,s.replayClasses,s.replayInitialized,s.nitroValues,s.currentVehicle};
}
NativePhysicalSceneStorage& GameProcessPhysicalControls::SceneStorage() noexcept {return storage_->physicalScene;}
bool GameProcessPhysicalControls::SceneStorageAlive() const noexcept {return storage_->storageReady;}
NativeScoreVehicle*& GameProcessPhysicalControls::CurrentVehicle() noexcept {return storage_->currentVehicle;}
void GameProcessPhysicalControls::BindSceneServices(GamePhysicalControlSceneServices& services) noexcept {
    storage_->sceneServices=&services;
}
bool GameProcessPhysicalControls::SceneInitializationAvailable() const noexcept {return storage_->sceneServices!=nullptr;}
void GameProcessPhysicalControls::AcquireVehicleBindings() {
    auto& s=*storage_;s.Check();
    auto& physical=s.physicalScene;
    if(physical.vehicleShortcuts) return;
    for(const auto& input:vehicleInputs) replaceClass(s.creation.runtime.names,physical.vehicleClasses[input.index],input.name);
    physical.vehicleShortcuts=input::CreateGuiShortcutSet("vehicle",physical.vehicleClasses,35,s.creation);
    if(!physical.vehicleShortcuts) throw std::bad_alloc();
    input::EnableGuiShortcutSet(physical.vehicleShortcuts,s.creation.runtime);
}
void GameProcessPhysicalControls::InitializeReplayBindings() {
    auto& s=*storage_;s.Check();
    if(s.replayInitialized) return;
    for(const auto& input:replayInputs) replaceClass(s.creation.runtime.names,s.replayClasses[input.index],input.name);
    s.replayShortcuts=input::CreateGuiShortcutSet("replay",s.replayClasses,6,s.creation);
    if(!s.replayShortcuts) throw std::bad_alloc();
    s.replayInitialized=1; //native0051220a;set stays disabled until actual replay scene activation
}
bool GameProcessPhysicalControls::LoadDeviceConfiguration() {
    auto& s=*storage_;s.Check();
    foundation::DataBlock source;
    const auto loaded=LoadGameDataBlockFile(source,"resources/game/devices.blk");
    LoadDeviceConfiguration(source);
    LrcLog("[PHYSICAL_DEVICES] Native devices.blk loaded=%u fields=80 nitroCost=%.9g\n",loaded ? 1u : 0u,s.parameters.values[0]);
    return loaded;
}
void GameProcessPhysicalControls::LoadDeviceConfiguration(const foundation::DataBlock& source) {
    auto& s=*storage_;s.Check();
    for(const auto& field:deviceFields) {
        if(field.conversion==DeviceConversion::Point3) {
            const auto point=source.GetPoint3(field.key,{0,0,0});
            std::memcpy(reinterpret_cast<unsigned char*>(&s.parameters)+field.offset,&point,12);
        } else {
            const auto value=source.GetReal(field.key,wordFloat(field.fallback));
            s.parameters.values[field.offset/4]=convert(value,field.conversion,s.foundation.MathCpuClassification());
            if(field.offset==0x74) s.parameters.values[0x6c/4]=brakeOverturnVelocitySlope(s.parameters.values[0x70/4]);
        }
    }
}
void GameProcessPhysicalControls::LoadNitroConfiguration() {
    auto& s=*storage_;s.Check();
    auto& factory=GameVehicleFactory::Required();
    (void)factory.EnsurePhysicsConfiguration();
    auto& reader=factory.PhysicsConfiguration();
    reader.SelectSection("nitro"); //native007990a8;missing section clears selection
    (void)factory.EnsurePhysicsConfiguration();
    (void)reader.GetString("file",nullptr); //original result unused
    for(std::size_t index=0;index<5;++index) {
        (void)factory.EnsurePhysicsConfiguration();
        s.nitroValues[index]=static_cast<float>(ScoreIniReal(reader,nitroKeys[index],wordFloat(nitroReadFallbackBits[index])));
    }
}
void GameProcessPhysicalControls::Initialize(std::uint8_t enabled) {
    auto& s=*storage_;s.Check();
    if(!s.sceneServices)
        throw std::logic_error("InitializePhysicalControls004aa820 requires genuine physical scene00931460 registration and HUD owners");
    auto& scene=*s.sceneServices;
    auto& physical=s.physicalScene;
    if(!physical.initialized) {
        AcquireVehicleBindings();
        scene.RegisterPhysicalScene(); //actual006d21d4,NOT an invented empty activation
        (void)LoadDeviceConfiguration();
        physical.initialized=1;physical.flag315cf=0;
    }
    InitializeReplayBindings(); //original called outside the35-key lazy guard
    if(scene.HudEnabled() && enabled && scene.GameMode()==1) {
        scene.SelectHudVehicle(nullptr);
        scene.LoadHudMenu();
    }
    LoadNitroConfiguration();
}
}
