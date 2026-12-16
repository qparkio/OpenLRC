#include "GameProcessRoadGeometry.h"
#include "GameProcessFoundation.h"
#include "GameApplicationSceneLoading.h"
#include "game/GamePhysicalIniBindings.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessRoadGeometry* activeRoadOwner = nullptr;

// Observed native POD ownership views, not semantic Road/Spline classes.
// NativeScoreRoad's public prefix already exposes splines at+38. The owning
// one-slot container begins+34; its destructor004561E8 is table009C6160.
struct NativeRoadSplineOwner;
struct NativeRoadSplineOwnerMethods {
    void (__thiscall* destroy)(NativeRoadSplineOwner*,std::uint32_t);
};
struct NativeRoadSplineOwner {
    const NativeRoadSplineOwnerMethods* methods;
    ScoreNativeTable<NativeScoreSpline*> splines;
};
struct NativeRoadOwnership {
    ScoreNativeTable<NativeScoreRoadWidths> field00;
    std::uint8_t unknown10[0x10];
    ScoreNativeTable<NativeScoreRoadTextureMarker> field20;
    NativeScoreRoadRegistry* registry; //+30,constructor00458340 stack+4
    NativeRoadSplineOwner splineOwner;
    float mainRoadParameterScale; //+48,set by builder00459128,not by constructor
};
static_assert(sizeof(NativeRoadSplineOwnerMethods)==4);
static_assert(sizeof(NativeRoadSplineOwner)==0x14);
static_assert(offsetof(NativeRoadOwnership,splineOwner)==0x34);
static_assert(offsetof(NativeRoadOwnership,splineOwner)+offsetof(NativeRoadSplineOwner,splines)==0x38);
static_assert(sizeof(NativeRoadOwnership)==0x4c);

//A class4 sector object stores this native spline set at+04. It is not
//the class1 mesh geometry that shares the same sector-object prefix.
struct NativeRoadBezierKnot {
    NativeScoreVector incoming,position,outgoing; //+00/+0c/+18
    NativeScoreVector coefficients[3]; //+24/+30/+3c,006e1100 writes these
};
struct NativeRoadBezierSpline {
    ScoreNativeTable<NativeRoadBezierKnot> knots;
    std::uint8_t closed; //+10
    std::uint8_t untouched11[3];
};
using NativeRoadBezierSet=ScoreNativeTable<NativeRoadBezierSpline*>;
static_assert(sizeof(NativeRoadBezierKnot)==0x48);
static_assert(sizeof(NativeRoadBezierSpline)==0x14);
const std::uint32_t* roadSplineSqrtMantissas=nullptr; //borrowed sole0067ae9c MathTables
#include "GameRoadSplineLoadingNative.inc"

template<class T> void releaseCapturedArray(const ScoreNativeTable<T>& table) {
    if(table.entries)table.allocator->methods->release(table.allocator,table.entries);
}

void destroySpline(NativeScoreSpline* spline,std::uint32_t flags) { //00456178 RET4
    if(spline->segments) {
        auto* allocator=spline->segmentAllocator; //captured native Tab allocator+10
        allocator->methods->release(allocator,spline->segments);
    }
    if(flags&1u)lrc_score_host::releaseAnyMemory(spline); //007A792C
}
void __fastcall destroySplineOwner(NativeRoadSplineOwner*,void*,std::uint32_t);
const NativeRoadSplineOwnerMethods splineOwnerMethods{
    reinterpret_cast<decltype(NativeRoadSplineOwnerMethods::destroy)>(&destroySplineOwner)};
void __fastcall destroySplineOwner(NativeRoadSplineOwner* owner,void*,std::uint32_t flags) {
    //004561E8 RET4. Each occupied slot is destroyed and nulled before the
    //captured pointer array is released. No generic DObject/virtual deletion.
    owner->methods=&splineOwnerMethods;
    for(std::int32_t at=0;at<owner->splines.count;++at) {
        auto*& spline=owner->splines.entries[at];
        if(spline){destroySpline(spline,1);spline=nullptr;}
    }
    owner->splines.release();
    if(flags&1u)lrc_score_host::releaseAnyMemory(owner);
}
void destroyRoad(NativeScoreRoad* road,std::uint32_t flags) { //004562C4→004562E4
    auto& view=*reinterpret_cast<NativeRoadOwnership*>(road);
    //The nested destructor clears/releases its native Tab. The two plain
    //arrays are then released in original+20,+00 order; they own no objects.
    destroySplineOwner(&view.splineOwner,nullptr,0);
    releaseCapturedArray(view.field20);
    releaseCapturedArray(view.field00);
    if(flags&1u)lrc_score_host::releaseAnyMemory(road);
}

void transformSplineSet(NativeRoadBezierSet& set,const NativeScoreTransform& transform) {
    //006e0f14 RET4 reloads count after each transform callback.
    for(std::int32_t at=0;at<set.count;++at)
        if(auto* spline=set.entries[at])roadTransformBezier(spline,nullptr,&transform);
}

void importSplineSet(NativeRoadSplineOwner& owner,NativeRoadBezierSet* source) {
    //006e133c RET4. Reset owned distance splines before inspecting the source.
    destroySplineOwner(&owner,nullptr,0);
    if(!source)return;
    auto& destination=owner.splines;
    const auto requested=source->count;
    if(requested<1)destination.count=requested;
    else {
        auto* allocator=destination.allocator;
        auto* replacement=static_cast<NativeScoreSpline**>(
            allocator->methods->reallocate(allocator,nullptr,requested*4));
        const auto bytes=allocator->methods->blockSize(allocator,replacement);
        if(replacement) {
            destination.count=requested;
            destination.capacity=bytes>>2;
            destination.entries=replacement;
        }
    }
    std::int32_t accepted=0;
    for(std::int32_t at=0;at<source->count;++at) {
        auto* sourceSpline=source->entries[at];
        if(!sourceSpline||sourceSpline->knots.count<2) {
            const auto remaining=destination.count-at-1;
            if(remaining>0)std::memmove(destination.entries+at,destination.entries+at+1,
                remaining*4); //native forward-copy007bde60,lower destination
            --destination.count;
            continue;
        }
        auto* allocator=destination.allocator;
        auto* spline=static_cast<NativeScoreSpline*>(allocator->methods->allocate(allocator,0x18));
        if(spline) {
            spline->segments=nullptr;
            spline->segmentCount=spline->segmentCapacity=0;
            spline->segmentAllocator=allocator;
            spline->closed=0; //length and padding untouched by native constructor
        }
        destination.entries[accepted]=spline;
        //Original does not turn allocation failure into successful readiness.
        roadBuildDistanceSpline(spline,nullptr,sourceSpline);
        ++accepted;
    }
}

std::uint32_t findAndImportSplines(NativeGameSectorNode* node,const char* name,
    NativeRoadSplineOwner& owner,std::uint8_t clearExisting) {
    //00458cdc ECX=node,EDX=name,stack=owner/clear RET8;return consumed throughAL.
    if(!node)return 0;
    if(node->name&&node->object&&node->object->methods->isClass(node->object,4)
        &&_stricmp(node->name,name)==0&&node->object->geometry) {
        auto& source=*reinterpret_cast<NativeRoadBezierSet*>(node->object->geometry);
        transformSplineSet(source,node->world);
        if(clearExisting)destroySplineOwner(&owner,nullptr,0);
        importSplineSet(owner,&source);
        return 1;
    }
    for(std::int32_t at=0;at<node->children.count;++at)
        if(findAndImportSplines(node->children.entries[at],name,owner,clearExisting)&0xffu)return 1;
    return 0;
}
}

NativeScoreRoad* __fastcall ConstructGameRoad00458340(NativeScoreRoad* road,void*,
    NativeScoreRoadRegistry* registry) {
    auto& value=*reinterpret_cast<NativeRoadOwnership*>(road);
    auto* score=GameFoundationBridge::Required().RequiredScoreAllocator();
    value.field00.initialize(score);
    std::memset(value.unknown10,0,sizeof(value.unknown10));
    value.field20.initialize(score);
    value.registry=registry;
    value.splineOwner.methods=&splineOwnerMethods;
    value.splineOwner.splines.initialize(score);
    return road; //native EAX retains self,RET4
}

void __stdcall ConfigureGameRoadDataBlock00457844(const foundation::IniSection* section,
    NativeScoreProfileBlock* handle) {
    ClearProfileContents(*handle); //006856d8,retains shared NameMap/root name
    auto& block=ProfileObject(*handle);
    auto& common=block.AddBlock("CommonParams");
    common.SetStr("roadfile",PhysicalIniSectionString(section,nullptr,"roadfile",""));
    common.SetStr("borderfile",PhysicalIniSectionString(section,nullptr,"road_borders",""));
    common.SetStr("start",PhysicalIniSectionString(section,nullptr,"start","start"));
    const foundation::Vector2 fallback{3.5f,3.5f};foundation::Vector2 widths;
    PhysicalIniSectionPoint2(section,nullptr,&widths,"def_road_width",&fallback);
    common.SetReal("def_road_width_l",widths.x);
    common.SetReal("def_road_width_r",widths.y);
    auto& main=block.AddBlock("MainRoad");
    main.SetStr("road",PhysicalIniSectionString(section,nullptr,"road","road"));
    main.SetStr("border",PhysicalIniSectionString(section,nullptr,"road_border_name",""));
}

std::uint32_t __fastcall FindGameRoadStart004570d0(NativeScoreRoadRegistry* registry,void*,
    NativeGameSectorNode* node,const char* name) {
    if(!node)return 0;
    if(node->name&&_stricmp(node->name,name)==0) {
        NativeScoreVector point;
        std::memcpy(&point,node->world.columns+9,sizeof(point)); //original+68/+6c/+70 captured before query
        //PositionParameter004566d4 calls the exact existing00458eb8 search.
        //PE constants31c/320/328 equal37c/380/388 bit-for-bit:1e-4,1,-1.
        registry->startParameter=registry->PositionParameter(point,-1);
        return 1;
    }
    for(std::int32_t at=0;at<node->children.count;++at)
        if(FindGameRoadStart004570d0(registry,nullptr,node->children.entries[at],name)&0xffu)return 1;
    return 0;
}

struct GameProcessRoadGeometry::State {
    struct ExitTicket { State* owner; };
    GameProcessFoundation& foundation;
    NativeScoreRoadRegistry registry{}; //actual00930EC0 BSS storage
    ScoreRoadGeometry geometry;
    std::uint8_t guard=0; //00930F00, lazy004566A0 retains bit1 after destruction
    bool retired=false;
    ExitTicket* ticket=nullptr; //owned by the process exit queue once registered

    explicit State(GameProcessFoundation& memory):foundation(memory),geometry(registry) {}
    ~State() {
        Destroy();
        //The exit queue has no removal API. Its ticket stays owned until
        //execution, but never retains a pointer into a destroyed host owner.
        if(ticket)ticket->owner=nullptr;
    }
    static void Exit(void* context) { //bounded host context for original004564EC
        std::unique_ptr<ExitTicket> entry(static_cast<ExitTicket*>(context));
        if(entry->owner) {
            auto& owner=*entry->owner;owner.ticket=nullptr;owner.Destroy();
        }
    }
    void Initialize() {
        if(retired)throw std::logic_error("Native road storage has already been destroyed");
        if(guard&1u)return;
        //Existing00458E14 constructs all three native Tabs with manager3,
        //sets the two3.5 width floats and startParameter, preserves defaultRoad+20.
        registry.initialize(foundation.Bridge().RequiredScoreAllocator());
        auto entry=std::make_unique<ExitTicket>();entry->owner=this;
        const auto exits=foundation.Exits();
        exits.add(exits.context,&State::Exit,entry.get());
        ticket=entry.release();guard|=1u;
    }
    void ClearTrack() { //004565a8, reused before loading the next track
        //004565A8 clears the owned roads, then the first plain array. +20
        //defaultRoad is preserved by the original teardown, even when it
        //was borrowed from an owned road. It cannot be used after retirement.
        //The original reloads the Tab count and entries after destroying an
        //occupied slot; these are not a snapshot across the callback.
        for(std::int32_t at=0;at<registry.roads.count;++at)
            if(auto* road=registry.roads.entries[at])destroyRoad(road,1);
        registry.roads.release();
        registry.resetAreas.release();
        registry.startParameter=0.0f;
    }
    void Destroy() {
        if(!(guard&1u)||retired)return;
        ClearTrack();
        //004564F8 subsequently releases+24. This native POD destructor does
        //not rewrite that header; the retirement guard prevents a second free.
        releaseCapturedArray(registry.field24);
        retired=true;
    }
};

GameProcessRoadGeometry::GameProcessRoadGeometry(GameProcessFoundation& foundation)
    :state_(std::make_unique<State>(foundation)) {}
GameProcessRoadGeometry::~GameProcessRoadGeometry() {
    if(activeRoadOwner==this)activeRoadOwner=nullptr;
}
void GameProcessRoadGeometry::Activate() {
    if(activeRoadOwner&&activeRoadOwner!=this)
        throw std::logic_error("Another canonical native road registry is already active");
    state_->Initialize();activeRoadOwner=this;
}
void GameProcessRoadGeometry::Shutdown(){state_->Destroy();}
void GameProcessRoadGeometry::ClearTrack(){Activate();state_->ClearTrack();}
std::uint32_t GameProcessRoadGeometry::ImportSceneSplines(NativeScoreRoad& road,
    NativeGameSectorNode* root,const char* name,std::uint8_t clearExisting) {
    Activate();
    roadSplineSqrtMantissas=state_->foundation.MathTables().SqrtMantissas().data();
    return findAndImportSplines(root,name,reinterpret_cast<NativeRoadOwnership&>(road).splineOwner,
        clearExisting);
}
GameProcessRoadGeometry& GameProcessRoadGeometry::Required() {
    if(!activeRoadOwner||!activeRoadOwner->Initialized())
        throw std::logic_error("Canonical native road registry is not composed");
    return *activeRoadOwner;
}
bool GameProcessRoadGeometry::Initialized()const noexcept {
    return (state_->guard&1u)!=0&&!state_->retired;
}
ScoreRoadGeometry& GameProcessRoadGeometry::Geometry(){Activate();return state_->geometry;}
NativeScoreRoadRegistry& GameProcessRoadGeometry::Registry(){Activate();return state_->registry;}
}
