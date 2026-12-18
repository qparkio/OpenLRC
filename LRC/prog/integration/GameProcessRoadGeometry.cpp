#include "GameProcessRoadGeometry.h"
#include "GameRoadSplineLoadingNative.inc"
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

using SplineOwner = road_splines::Owner;
using DestroyOwner = void (__thiscall*)(SplineOwner*, unsigned);
void __fastcall destroySplineOwner(SplineOwner*, void*, unsigned);
const DestroyOwner splineOwnerMethods = reinterpret_cast<DestroyOwner>(&destroySplineOwner);
void __fastcall destroySplineOwner(SplineOwner* owner, void*, unsigned flags) {
    owner->methods = &splineOwnerMethods;
    road_splines::clear(owner->splines);
    if (flags & 1) lrc_score_host::releaseAnyMemory(owner);
}
}

NativeScoreRoad* __fastcall ConstructGameRoad00458340(NativeScoreRoad* road, void*,
        NativeScoreRoadRegistry* registry) {
    auto* score = GameFoundationBridge::Required().RequiredScoreAllocator();
    road->widths.initialize(score);
    road->selectAreaStart = road->selectAreaEnd = 0;
    road->mainStart = road->mainEnd = 0.0f;
    road->textureMarkers.initialize(score);
    road->registry = registry;
    road->splineOwnerMethods = &splineOwnerMethods;
    road->splines.initialize(score);
    return road;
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
    void ClearTrack() { road_splines::clearTrack(registry); }
    void Destroy() {
        if(!(guard&1u)||retired)return;
        ClearTrack();
        //004564F8 subsequently releases+24. This native POD destructor does
        //not rewrite that header; the retirement guard prevents a second free.
        if (registry.field24.entries) registry.field24.allocator->methods->release(
            registry.field24.allocator, registry.field24.entries);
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
    // An import always replaces the previous set, including on the append path.
    (void)clearExisting;
    return road_splines::findAndImport(root, name, road.splines,
        state_->foundation.MathTables().SqrtMantissas().data());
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
