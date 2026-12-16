#include "GameProcessFactoryCarPostGeometry.h"
#include "GameProcessFactoryCarGeometry.h"
#include "GameProcessFactoryCarVisual.h"
#include "GameProcessFoundation.h"
#include "GameProcessScenePreparation.h"
#include "GameProcessVehicleDamageMaterials.h"
#include "GameProcessWheelEffects.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameVehicleEngineSounds.h"
#include "game/GameVehicleFactoryGeometry.h"
#include "game/GameVehicleFactoryLoaders.h"
#include "game/LadaGameMode.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
void CheckNativeTab(const NativePhysicalRawTable& t,std::uint32_t stride) {
    if (!t.allocator || !t.allocator->methods || !t.allocator->methods->blockSize ||
        !t.allocator->methods->release || t.capacity<0 || t.count<0 || t.count>t.capacity ||
        static_cast<std::uint32_t>(t.capacity)>
            static_cast<std::uint32_t>((std::numeric_limits<std::int32_t>::max)())/stride-8)
        throw std::logic_error("PostGeometry requires an original captured native Tab header");
    if (!t.entries) {
        if (t.count || t.capacity) throw std::logic_error("PostGeometry requires the native Tab backing");
    } else if (t.allocator->methods->blockSize(t.allocator,t.entries)/stride!=static_cast<std::uint32_t>(t.capacity))
        throw std::logic_error("PostGeometry rejects a damaged native Tab capacity before mutation");
}
template<class T> NativePhysicalRawTable& NativeTab(ScoreNativeTable<T>& t) noexcept {
    static_assert(sizeof(t)==sizeof(NativePhysicalRawTable));
    //Both are the same asserted native four-word Tab, not semantic containers.
    return reinterpret_cast<NativePhysicalRawTable&>(t);
}
NativePhysicalRawTable& SegmentTab(NativeReplaySegment& s,std::uint32_t offset) noexcept {
    //Native segment+78/+88/+98 are explicitly typed four-word Tabs.
    return *reinterpret_cast<NativePhysicalRawTable*>(reinterpret_cast<unsigned char*>(&s)+offset);
}
bool SameHeader(const NativePhysicalRawTable& a,const NativePhysicalRawTable& b) noexcept {
    return a.capacity==b.capacity && a.count==b.count && a.entries==b.entries && a.allocator==b.allocator;
}
struct CapturedPostGeometryTable {
    NativePhysicalRawTable* table;
    NativePhysicalRawTable before,completed;
    std::uint32_t stride;
    std::vector<unsigned char> previousBytes,completedBytes;
    CapturedPostGeometryTable(NativePhysicalRawTable& t,std::uint32_t size,std::int32_t maximumCount)
        :table(&t),before(t),completed(t),stride(size),
         previousBytes(static_cast<std::size_t>(t.count)*size),
         completedBytes(static_cast<std::size_t>((std::max)(t.count,maximumCount))*size) {
        if (before.count) std::memcpy(previousBytes.data(),t.entries,previousBytes.size());
    }
    void Capture() {
        if (table->count<0 || static_cast<std::size_t>(table->count)>completedBytes.size()/stride)
            throw std::logic_error("PostGeometry native table count exceeded its original bounded operation");
        completed=*table;
        if (completed.count) std::memcpy(completedBytes.data(),completed.entries,
            static_cast<std::size_t>(completed.count)*stride);
    }
    bool Unchanged() const noexcept {
        return SameHeader(*table,completed) && (!completed.count ||
            !std::memcmp(table->entries,completedBytes.data(),static_cast<std::size_t>(completed.count)*stride));
    }
    void RestoreBytesAndCount() noexcept {
        if (before.count) std::memcpy(table->entries,previousBytes.data(),previousBytes.size());
        table->count=before.count;
    }
};
bool CompleteSceneTable(const NativeActorSceneInstanceMethods* m) noexcept {
    return m && m->dispatch00 && m->flag04 && m->flag08 && m->releaseRenderOwner &&
        m->localMatrix && m->nodeMatrix && m->presentation && m->auxiliaryValue && m->destroy &&
        m->setLocalMatrix && m->lightingPosition && m->setPresentation && m->updatePresentation &&
        m->selectLevel && m->prepareRender && m->submitRender && m->submitSecondaryRender;
}
bool PoolContains(const ScoreNativeTable<NativeWheelEffect*>& pool,NativeWheelEffect* value) noexcept {
    for (auto at=0;at<pool.count;++at) if (pool.entries[at]==value) return true;
    return false;
}
void CheckFreshSelector(NativePhysicalMaterialSelector& selector,std::int32_t classCount) {
    CheckNativeTab(NativeTab(selector.classes),sizeof(void*));
    if (selector.classes.count!=classCount || selector.defaultSelection)
        throw std::logic_error("PostGeometry requires the same native material classes and fresh sound selectors");
    for (auto at=0;at<selector.classes.count;++at)
        if (selector.classes.entries[at]) throw std::logic_error("PostGeometry cannot replace a previously owned sound selector");
}
void ReleaseSelectorSounds(NativePhysicalMaterialSelector& selector) {
    for (auto at=0;at<selector.classes.count;++at) {
        auto* value=selector.classes.entries[at];
        selector.classes.entries[at]=nullptr;
        if (value) value->methods->destroy(value,1);
    }
    auto* value=selector.defaultSelection;selector.defaultSelection=nullptr;
    if (value) value->methods->destroy(value,1);
    //006911A4 also frees the class backing. This staged rollback keeps that
    //pre-existing backing for the actual Car's later native member destructor.
}
//The rollback implementation used by the production lease. Native DATA is
//copied as bytes, including ctor-unwritten fields; no synthetic transforms.
struct CapturedPostGeometryData {
    NativePhysicalFactoryCar& car;
    NativeFactoryVisualSetup& setup;
    GameVehicleWheelEffects& effects;
    std::array<unsigned char,sizeof(NativePhysicalFactoryCar)> beforeCar,completedCar;
    std::array<unsigned char,4> beforeCenter,completedCenter;
    std::vector<CapturedPostGeometryTable> tables;
    std::vector<NativeWheelEffect*> priorEffects;
    bool captured=false,restored=false;
    CapturedPostGeometryData(NativePhysicalFactoryCar& c,NativeFactoryVisualSetup& v,GameVehicleWheelEffects& e)
        :car(c),setup(v),effects(e) {
        std::memcpy(beforeCar.data(),&car,sizeof car);
        std::memcpy(beforeCenter.data(),&setup.base.centerIndex,4);
        auto& p=car.base.base.base;auto& vehicle=car.base.base;
        tables.reserve(10+static_cast<std::size_t>(p.segments.count)*3+5);
        tables.emplace_back(NativeTab(p.initialBodyPositions),sizeof(NativeScoreVector),p.bodies.count);
        tables.emplace_back(NativeTab(vehicle.transferNodes),sizeof(NativeReplayTransferNode),vehicle.transferNodes.count+3);
        tables.emplace_back(NativeTab(vehicle.materialControl.storage),sizeof(std::int32_t),vehicle.materialControl.storage.count+vehicle.wheels.count);
        tables.emplace_back(NativeTab(p.bodies),sizeof(NativeReplayBody),p.bodies.count);
        tables.emplace_back(NativeTab(p.segments),sizeof(NativeReplaySegment),p.segments.count);
        tables.emplace_back(NativeTab(p.constraints),sizeof(NativePhysicalBodyConstraint),p.constraints.count);
        tables.emplace_back(NativeTab(vehicle.wheels),sizeof(NativePhysicalFactoryWheel),vehicle.wheels.count);
        for (auto at=0;at<p.segments.count;++at) {
            auto& segment=p.segments.entries[at];
            tables.emplace_back(SegmentTab(segment,0x78),4,segment.bodyIndexCount);
            tables.emplace_back(SegmentTab(segment,0x88),sizeof(NativePhysicalSegmentElement),segment.elementCount);
            tables.emplace_back(SegmentTab(segment,0x98),sizeof(NativePhysicalSegmentMaterial),segment.storageCount);
        }
        tables.emplace_back(NativeTab(vehicle.selector394.classes),sizeof(void*),vehicle.selector394.classes.count);
        tables.emplace_back(NativeTab(vehicle.selector3ac.classes),sizeof(void*),vehicle.selector3ac.classes.count);
        for (auto& selector:vehicle.materialControl.selectors)
            tables.emplace_back(NativeTab(selector.classes),sizeof(void*),selector.classes.count);
        const auto& pool=effects.state.effects;
        priorEffects.reserve(pool.count);
        for (auto at=0;at<pool.count;++at) priorEffects.push_back(pool.entries[at]);
    }
    void Capture() {
        for (auto& table:tables) table.Capture();
        std::memcpy(completedCar.data(),&car,sizeof car);
        std::memcpy(completedCenter.data(),&setup.base.centerIndex,4);
        captured=true;
    }
    bool Unchanged() const noexcept {
        if (!captured || std::memcmp(completedCar.data(),&car,sizeof car) ||
            std::memcmp(completedCenter.data(),&setup.base.centerIndex,4)) return false;
        for (const auto& table:tables) if (!table.Unchanged()) return false;
        return true;
    }
    void Restore() {
        if (restored) return;
        auto& vehicle=car.base.base;
        auto* wheels=reinterpret_cast<NativePhysicalFactoryWheel*>(vehicle.wheels.entries);
        for (auto at=vehicle.wheels.count-1;at>=0;--at) {
            auto* effect=wheels[at].effect;wheels[at].effect=nullptr;
            if (!effect) continue;
            if (PoolContains(effects.state.effects,effect)) ReleasePhysicalWheelEffect(effect);
            else effect->methods->destroy(effect,1); //published wheel pointer, failed native Tab insertion
        }
        //Only an exceptional incomplete call can leave newly appended null or
        //unpublished entries. Preserve every effect that existed before it.
        if (!captured) {
            auto& pool=effects.state.effects;
            for (auto at=pool.count-1;at>=0;--at) {
                auto* value=pool.entries[at];
                if (std::find(priorEffects.begin(),priorEffects.end(),value)==priorEffects.end())
                    ReleasePhysicalWheelEffect(value);
            }
        }
        for (auto** slot:{&vehicle.sounds.engine,&vehicle.sounds.exhaust}) {
            auto* sound=*slot;*slot=nullptr;
            if (sound) sound->methods->release(sound); //0045D394 ->0045D094, actual FMOD stop
        }
        for (auto** slot:{&vehicle.sounds.horn,&vehicle.sounds.alarm}) {
            auto* sound=*slot;*slot=nullptr;
            if (sound) sound->methods->destroy(sound,1); //cache still belongs to ScenePreparation
        }
        ReleaseSelectorSounds(vehicle.selector394);ReleaseSelectorSounds(vehicle.selector3ac);
        for (auto& selector:vehicle.materialControl.selectors) ReleaseSelectorSounds(selector);
        auto* history=vehicle.wheelAngleSamples;vehicle.wheelAngleSamples=nullptr;
        if (history) lrc_score_host::releaseAnyMemory(history);
        //Only these three Tabs can grow within0056E688. Their real captured
        //backings/capacities remain owned by the Car, restoring prior counts.
        auto positions=car.base.base.base.initialBodyPositions;
        auto transfer=vehicle.transferNodes;
        auto indices=vehicle.materialControl.storage;
        for (auto& table:tables) table.RestoreBytesAndCount();
        positions.count=tables[0].before.count;transfer.count=tables[1].before.count;indices.count=tables[2].before.count;
        std::memcpy(&car,beforeCar.data(),sizeof car);
        car.base.base.base.initialBodyPositions=positions;
        car.base.base.transferNodes=transfer;
        car.base.base.materialControl.storage=indices;
        std::memcpy(&setup.base.centerIndex,beforeCenter.data(),4);
        restored=true;
    }
};
void CheckPreparedData(NativePhysicalFactoryCar& car,GameProcessScenePreparation& scene) {
    auto& p=car.base.base.base;auto& vehicle=car.base.base;
    for (const auto* table:{&NativeTab(p.bodies),&NativeTab(p.segments),&NativeTab(p.constraints),&NativeTab(p.initialBodyPositions)})
        CheckNativeTab(*table,table==&NativeTab(p.bodies)?sizeof(NativeReplayBody):
            table==&NativeTab(p.segments)?sizeof(NativeReplaySegment):sizeof(NativeScoreVector));
    CheckNativeTab(NativeTab(vehicle.wheels),sizeof(NativePhysicalFactoryWheel));
    CheckNativeTab(NativeTab(vehicle.transferNodes),sizeof(NativeReplayTransferNode));
    CheckNativeTab(NativeTab(vehicle.materialControl.storage),4);
    if (!car.definition || !car.segmentDefinition || !car.wheelDefinition || !p.bodies.count ||
        !p.segments.count || p.segments.count>8 || vehicle.wheels.count!=4 ||
        static_cast<std::int32_t>(p.replayParameter)<0 || p.replayParameter>=static_cast<std::uint32_t>(p.segments.count) ||
        !p.methods || !p.methods->segmentMaterial || !p.methods->wheelIndexByName || vehicle.wheelAngleSamples ||
        vehicle.sounds.engine || vehicle.sounds.exhaust || vehicle.sounds.horn || vehicle.sounds.alarm)
        throw std::logic_error("PostGeometry requires genuine four-wheel DATA, selected segment and fresh history/sounds");
    const auto classCount=scene.Materials().ClassCount();
    CheckFreshSelector(vehicle.selector394,classCount);CheckFreshSelector(vehicle.selector3ac,classCount);
    for (auto& selector:vehicle.materialControl.selectors) CheckFreshSelector(selector,classCount);
    for (auto at=0;at<p.segments.count;++at) {
        auto& s=p.segments.entries[at];
        CheckNativeTab(SegmentTab(s,0x78),4);CheckNativeTab(SegmentTab(s,0x88),sizeof(NativePhysicalSegmentElement));
        CheckNativeTab(SegmentTab(s,0x98),sizeof(NativePhysicalSegmentMaterial));
        if (s.bodyIndexCount<3 || s.storageCount!=s.elementCount)
            throw std::logic_error("PostGeometry requires complete native body/element/material segment data");
        for (auto body=0;body<s.bodyIndexCount;++body)
            if (s.bodyIndices[body]<0 || s.bodyIndices[body]>=p.bodies.count)
                throw std::logic_error("PostGeometry rejects an invalid native segment body index before mutation");
        for (auto element=0;element<s.storageCount;++element) {
            const auto material=s.storage[element].material;
            if (material<-1 || (material>=0 && static_cast<std::size_t>(material)>=scene.Materials().Materials().size()))
                throw std::logic_error("PostGeometry requires the genuinely loaded physical material referenced by each element");
        }
    }
    auto* wheels=reinterpret_cast<NativePhysicalFactoryWheel*>(vehicle.wheels.entries);
    std::int32_t driven=0;
    for (auto at=0;at<vehicle.wheels.count;++at) {
        const auto& wheel=wheels[at];
        if (wheel.effect || !wheel.scene || wheel.segmentIndex<0 || wheel.segmentIndex>=p.segments.count)
            throw std::logic_error("PostGeometry requires fresh effects and each original wheel SceneInstance/segment");
        for (auto body:wheel.bodyIndices)
            if (body<0 || body>=p.bodies.count)
                throw std::logic_error("PostGeometry rejects an invalid native wheel body index before mutation");
        if (wheel.flag115) ++driven;
    }
    if (driven!=2 && driven!=4)
        throw std::logic_error("Original0056A408 supports the actual two/four driven-wheel differential configuration");
}
}

struct FactoryCarPostGeometryStorage::State {
    GameProcessFoundation& foundation;
    GameProcessWheelEffects& wheels;
    GameProcessScenePreparation& scene;
    GameVehicleEngineSounds* engineSounds;
    FactoryCarSegmentGeometryStorage& geometry;
    const FactoryCarVisualStorage& visual;
    NativePhysicalFactoryCar* car;
    CapturedPostGeometryData data;
    std::int32_t mode;
    bool prepared=false;
    State(GameProcessFoundation& f,GameProcessWheelEffects& w,GameProcessScenePreparation& s,
        GameVehicleEngineSounds* engine,FactoryCarSegmentGeometryStorage& g,
        const FactoryCarVisualStorage& v,NativePhysicalFactoryCar& c,std::int32_t m)
        :foundation(f),wheels(w),scene(s),engineSounds(engine),geometry(g),visual(v),car(&c),
         data(c,*v.Setup(),w.Effects()),mode(m) {}
    void CheckLive() const {
        if (&GameFoundationBridge::Required()!=&foundation.Bridge() || !wheels.Active() ||
            &GameVehicleWheelEffects::Required()!=&wheels.Effects() || !scene.Initialized() ||
            &GameVehicleObjectSounds::Required()!=&scene.ObjectSounds() ||
            ((car->base.base.sounds.engine || car->base.base.sounds.exhaust) &&
                (!engineSounds || &GameVehicleEngineSounds::Required()!=engineSounds)))
            throw std::logic_error("Clear PostGeometry before its canonical wheel-effect/material/audio/foundation owners");
        if (!geometry.SegmentGeometryPrepared() || geometry.CarStorage()!=car || !visual.Prepared() ||
            visual.CarStorage()!=car || visual.Setup()!=&data.setup || car->base.base.base.setup!=&data.setup ||
            (prepared && !data.Unchanged()))
            throw std::logic_error("Clear later Car consumers before PostGeometry, then its same live Geometry/Visual leases");
    }
};
FactoryCarPostGeometryStorage::FactoryCarPostGeometryStorage(std::unique_ptr<State> value) noexcept :state_(std::move(value)) {}
FactoryCarPostGeometryStorage::~FactoryCarPostGeometryStorage() { Clear(); }
bool FactoryCarPostGeometryStorage::PostGeometryPrepared() const noexcept { return state_ && state_->car && state_->prepared; }
std::int32_t FactoryCarPostGeometryStorage::WheelCount() const noexcept { return PostGeometryPrepared()?state_->car->base.base.wheels.count:0; }
std::int32_t FactoryCarPostGeometryStorage::WheelEffectsCreated() const noexcept { return WheelCount(); }
std::int32_t FactoryCarPostGeometryStorage::SteeringHistoryCount() const noexcept { return PostGeometryPrepared() && state_->car->base.base.wheelAngleSamples?state_->car->base.base.wheelAngleSampleCount:0; }
std::int32_t FactoryCarPostGeometryStorage::SoundMode() const noexcept { return PostGeometryPrepared()?state_->mode:-1; }
const NativePhysicalFactoryCar* FactoryCarPostGeometryStorage::CarStorage() const noexcept { return state_?state_->car:nullptr; }
void FactoryCarPostGeometryStorage::Clear() {
    if (!state_ || !state_->car) return;
    state_->CheckLive();state_->data.Restore();state_->car=nullptr;state_->prepared=false;
}
GameProcessFactoryCarPostGeometry::GameProcessFactoryCarPostGeometry(GameProcessFoundation& f,GameVehicleFactory& factory,
    GameProcessWheelEffects& wheels,GameProcessVehicleDamageMaterials& damage,GameProcessScenePreparation& scene,
    NativeLadaGameMode*& mode,NativeAudioEventSystem*& events,GameVehicleEngineSounds* engine) noexcept
    :foundation_(f),factory_(factory),wheels_(wheels),damage_(damage),scene_(scene),mode_(mode),events_(events),engineSounds_(engine) {}
std::unique_ptr<FactoryCarPostGeometryStorage> GameProcessFactoryCarPostGeometry::PreparePostGeometry(
    FactoryCarSegmentGeometryStorage& geometry,const FactoryCarVisualStorage& visual) {
    if (&GameFoundationBridge::Required()!=&foundation_.Bridge() || &GameVehicleFactory::Required()!=&factory_ ||
        !damage_.Active() || &car::VehicleScoreDamageServices::Required()!=&damage_.Services() ||
        &damage_.Services().materials!=&scene_.Materials() || !scene_.Initialized() ||
        &GameVehicleObjectSounds::Required()!=&scene_.ObjectSounds() || !wheels_.Active() ||
        &GameVehicleWheelEffects::Required()!=&wheels_.Effects() ||
        reinterpret_cast<void*>(&GameGarageVisualServices::Required().state.mode)!=static_cast<void*>(&mode_) ||
        !mode_ || !mode_->methods || !mode_->methods->current)
        throw std::logic_error("PostGeometry requires the same actual Foundation/Factory/materials/audio/wheel-effect/mode owners");
    const auto mode=mode_->methods->current(mode_); //004DFDB4, original00931EC0 vtable+04
    if (mode==1 && scene_.ObjectSounds().state.system) {
        if (!engineSounds_ || &GameVehicleEngineSounds::Required()!=engineSounds_ || &engineSounds_->state.events!=&events_ ||
            !engineSounds_->imports.isPlaying || !engineSounds_->imports.getParameter || !engineSounds_->imports.start ||
            !engineSounds_->imports.getRange || !engineSounds_->imports.setValue || !engineSounds_->imports.set3DAttributes || !engineSounds_->imports.stop)
            throw std::logic_error("Original soundmode1 requires its canonical00930B60 engine-sound owner and genuine FMOD event imports");
    }
    if (!geometry.SegmentGeometryPrepared() || !geometry.CarStorage() || !visual.Prepared() ||
        visual.CarStorage()!=geometry.CarStorage() || !visual.Setup() || !CompleteSceneTable(visual.Setup()->base.methods))
        throw std::logic_error("PostGeometry requires the same genuinely prepared Geometry/Visual Car and native SceneInstance table");
    auto& car=*const_cast<NativePhysicalFactoryCar*>(geometry.CarStorage());
    if (car.base.base.base.setup!=visual.Setup() || visual.Setup()->base.resource!=reinterpret_cast<NativeActorSceneResource*>(car.visual))
        throw std::logic_error("PostGeometry requires the prepared Car's actual visual resource/setup");
    CheckPreparedData(car,scene_);
    auto& pool=wheels_.Effects().state.effects;CheckNativeTab(NativeTab(pool),sizeof(void*));
    for (auto at=0;at<pool.count;++at)
        if (!pool.entries[at]) throw std::logic_error("PostGeometry requires the genuine wheel-effect registry without an earlier failed null entry");
    auto result=std::unique_ptr<FactoryCarPostGeometryStorage>(new FactoryCarPostGeometryStorage(
        std::make_unique<FactoryCarPostGeometryStorage::State>(foundation_,wheels_,scene_,engineSounds_,geometry,visual,car,mode)));
    try {
        PostInitializePhysicalFactoryGeometry(&car); //unaltered original0056E688, including its native sound gates
        const auto* wheels=reinterpret_cast<const NativePhysicalFactoryWheel*>(car.base.base.wheels.entries);
        for (auto at=0;at<car.base.base.wheels.count;++at)
            if (!wheels[at].effect || !PoolContains(pool,wheels[at].effect)) throw std::bad_alloc();
        result->state_->data.Capture();result->state_->prepared=true;
    } catch (...) {
        result->state_->data.Restore();result->state_->car=nullptr;throw;
    }
    return result;
}
}
