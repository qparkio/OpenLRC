#include "GameLocalCarPlayer.h"
#include "GameCarPlayerPaths.h"
#include "GamePlayer.h"
#include "LadaGameMode.h"
#include "ScoreGameplayContext.h"
#include "GameVehiclePhysicsControls.h"
#include "integration/GameCarPlayerLuaNotifications.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "GamePhysicalVector.h"

namespace lrc::game {
namespace {
//009c7414: the menu receives the original CP1251 bytes, including its newline.
const char localOutsideRoadText[]="\xc2\xe5\xf0\xed\xe8\xf2\xe5\xf1\xfc\n\xed\xe0 \xf2\xf0\xe0\xf1\xf1\xf3!";

void __fastcall localDestroy(NativeScoreModifierOwner* value,void*,std::uint32_t flags) { //00467c60
    DestroyGameCarPlayer(GameCarPlayerStorage(value),flags); //00467cc0; no suffix owns memory
}
void __fastcall localRelease(NativeScoreModifierOwner* value,void*) { //004b3f04
    if(value)CarPlayerMethods(value).destroy(value,1);
}
std::uint32_t __fastcall localQuery(NativeScoreModifierOwner*,void*,std::uint32_t id) { //00467e24
    return id==0x434364ebu||id==0x5a845c54u;
}
std::uint32_t __fastcall localInitialize(NativeScoreModifierOwner* value,void*) {
    return InitializeLocalCarPlayer(reinterpret_cast<NativeLocalGameCarPlayer*>(value));
}
void __fastcall localFinish(NativeScoreModifierOwner* value,void*) {
    FinishLocalCarPlayer(reinterpret_cast<NativeLocalGameCarPlayer*>(value));
}
const NativeGameCarPlayerMethods localMethods=[] { //009c7334, complete15slots
    auto value=BaseCarPlayerMethods();
    value.destroy=reinterpret_cast<decltype(value.destroy)>(&localDestroy);
    value.release=reinterpret_cast<decltype(value.release)>(&localRelease);
    value.advance=reinterpret_cast<decltype(value.advance)>(&AdvanceLocalCarPlayer);
    value.query=reinterpret_cast<decltype(value.query)>(&localQuery);
    value.initialize=reinterpret_cast<decltype(value.initialize)>(&localInitialize);
    value.finish=reinterpret_cast<decltype(value.finish)>(&localFinish);
    value.selectRoad=reinterpret_cast<decltype(value.selectRoad)>(&SelectLocalCarPlayerRoad);
    return value;
}();
}

const NativeGameCarPlayerMethods& LocalCarPlayerMethods() {return localMethods;}
NativeLocalGameCarPlayer* ConstructLocalCarPlayer(NativeLocalGameCarPlayer* value,
    NativeScoreVehicle* vehicle,NativeScorePlayer* player) { //00467e84
    //The original inlines004680bc with classWord0; both paths share the same
    //rating, allocator, live-player binding, and partial-byte initialization.
    ConstructGameCarPlayer(&value->base,vehicle,player,0);
    value->base.methods=&localMethods;
    value->initialized=0;
    value->roadSelectionInterval = .5f;
    value->roadSelectionTimer = value->outsideRoadTime = value->roadDistanceSampleElapsed = 0;
    value->roadDistanceSampleInterval = .8f;
    value->maximumRoadDistance = 100;
    value->previousRoadDistanceSquared = -1;
    //warningId+f0 and three bytes after initialized are untouched by this ctor.
    return value;
}
NativeLocalGameCarPlayer* CreateLocalCarPlayer(NativeScoreVehicle* vehicle,
    NativeScorePlayer* player) { //00467e54; class thunk ignores its third stack word
    auto* memory=lrc_score_host::scoreAllocator; //009b6a30
    auto* value=static_cast<NativeLocalGameCarPlayer*>(memory->methods->allocate(memory,0xf4));
    return value?ConstructLocalCarPlayer(value,vehicle,player):nullptr;
}
std::uint32_t InitializeLocalCarPlayer(NativeLocalGameCarPlayer* value) { //00469f7c
    value->outsideRoadTime = 0;
    InitializeGameCarPlayer(&value->base); //native discards its return value
    foundation::IniReader reader;
    GameIniFiles files(GameFoundationBridge::Required().Files());
    reader.LoadFileAndSelect("resources/game/local_player.cfg","game",files); //009bc6f4="game"
    value->maximumRoadDistance=static_cast<float>(ScoreIniReal(reader,"freeRideMaxRoadDist",
        value->maximumRoadDistance));
    value->warningId=-1;
    return 1;
}
void FinishLocalCarPlayer(NativeLocalGameCarPlayer* value) { //00469d2c
    FinishGameCarPlayer(&value->base);
    value->base.scorePaused=1;
    value->base.resetRequested=1;
    if(value->base.vehicle) {
        SetPhysicalVehicleResetValue(value->base.vehicle,nullptr,0);
        SetPhysicalVehicleResetRates(value->base.vehicle,nullptr,1);
    }
    if(value->base.player)value->base.player->finished=1;
}

void __fastcall UpdateLocalCarPlayerRoadParameter(NativeLocalGameCarPlayer* player) {
    auto& roads = ScoreGameplayContext::Required().roads.Registry();
    if (!roads.roads.count) return;
    auto& car = player->base;
    if (car.roadIndex == 0) car.roadPosition = car.mainRoadPosition;
    else if (car.vehicle) car.roadPosition = roads.PositionParameter(CarPlayerPosition(car.vehicle), car.roadIndex);
}

void __fastcall SelectLocalCarPlayerRoad(NativeLocalGameCarPlayer* player, void*,
                                         const NativeScoreVector* point) {
    if (!ScoreGameplayContext::Required().roads.Registry().roads.count) return;
    BaseCarPlayerMethods().selectRoad(ScoreCarOwner(&player->base), point);
    player->roadSelectionTimer = player->roadSelectionInterval;
    UpdateLocalCarPlayerRoadParameter(player);
}

void __fastcall AdvanceLocalCarPlayerRoadDistance(NativeLocalGameCarPlayer* player, void*, float dt) {
    auto* mode = GameModeServices::Required().state.mode;
    const auto& car = player->base;
    auto* vehicle = car.vehicle;
    if (mode->methods->startup(mode) == 1 || !car.path || !vehicle || !vehicle->activeInRace) return;
    const auto* paths = CurrentGameCarPlayerPaths();
    if (paths && paths->checkpoints.count) return;

    const double elapsed = double(player->roadDistanceSampleElapsed) + dt;
    player->roadDistanceSampleElapsed = float(elapsed);
    if (!(elapsed > player->roadDistanceSampleInterval)) return;

    // Free ride samples the cached road position, separate from the body origin.
    const auto position = vehicle_math::axis(vehicle->currentTransform, 3).store();
    NativeScoreVector nearest{};
    float parameter;
    FindGameCarPathParameter(car.path, nullptr, &position, &nearest, &parameter);
    const double squared = (vehicle_math::Vector(nearest) - vehicle_math::axis(vehicle->currentTransform, 3)).squared();
    const double limit = player->maximumRoadDistance;
    if (squared > limit * limit && float(squared) > player->previousRoadDistanceSquared) {
        const double outside = double(player->outsideRoadTime) + player->roadDistanceSampleElapsed;
        if (outside > 5) {
            vehicle->speedLimitWarning = 1;
            player->outsideRoadTime = 0;
        } else player->outsideRoadTime = float(outside);
        if (player->warningId < 0) {
            ShowGameMenuMessage(1, localOutsideRoadText);
            player->warningId = 666;
        }
    } else {
        const double remaining = double(player->outsideRoadTime) - dt;
        if (remaining < 0) {
            player->outsideRoadTime = 0;
            player->warningId = -1;
        } else player->outsideRoadTime = float(remaining);
    }
    player->roadDistanceSampleElapsed = 0;
    player->previousRoadDistanceSquared = float(squared);
}

void __fastcall AdvanceLocalCarPlayer(NativeLocalGameCarPlayer* player, void*, float dt) {
    auto& car = player->base;
    auto* owner = ScoreCarOwner(&car);
    if (!player->initialized)
        player->initialized = static_cast<std::uint8_t>(car.methods->initialize(owner));
    if (car.scorePaused) {
        car.resetRequested = 1;
        if (car.vehicle) {
            SetPhysicalVehicleResetRates(car.vehicle, nullptr, 1);
            SetPhysicalVehicleResetValue(car.vehicle, nullptr, 0);
        }
        return;
    }
    if (car.resetRequested) return;
    AdvanceGameCarPlayer(&car, dt);
    const double remaining = double(player->roadSelectionTimer) - dt;
    player->roadSelectionTimer = float(remaining);
    if (car.vehicle && !(remaining > 0)) {
        const auto point = CarPlayerPosition(car.vehicle);
        car.methods->selectRoad(owner, &point);
    } else UpdateLocalCarPlayerRoadParameter(player);
    AdvanceLocalCarPlayerRoadDistance(player, nullptr, dt);
}
} // namespace lrc::game
