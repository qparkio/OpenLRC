#pragma once

#include "GameProcessCameraGate.h"
#include "GameProcessPhysicalControls.h"

namespace lrc::game {
class GameProcessFoundation;
class GameProcessPhysics;
class GameProcessPhysicalObjects;
class GameProcessPhysicalConsole;
class GameProcessPhysicalSceneInput;
class GameVehiclePhysicalRuntime;
class GameModeServices;
class ScoreReplayServices;
class GameTrackCatalogServices;
struct NativeGameSectorNode;
struct NativeGameCarNetwork;

//The original00931880 Tab's0x2C row. Only the fields actually consumed by
//004ADFBC/004AE1D0 are named. No semantic class/INI object is overlaid here.
//004AE160 captures007A7E38 once and registers004AE1D0; this service borrows
//that same table, rather than owning another placement registry.
struct NativeRacePhysicalPlacementRecord {
    NativeScoreString first;                 //+00
    NativeScoreString second;                //+10
    std::uintptr_t field20;                  //cleared by004ADFBC
    std::uint32_t field24;
    NativeGameSectorNode* sector;            //+28,004ADF9C ->006D6E80
};

//Actual paired0049D328/0049D574 race bodies. This binding owns no car, gate,
//camera, input, table, scene, replay or allocator. It does not publish the
//incomplete PhysicalScene14 table, register a scene, or activate it on bind.
//The caller must complete the original car/camera/scene owner graph first.
class GameRacePhysicalSceneServices final {
public:
    GameRacePhysicalSceneServices(GameProcessFoundation&,GameModeServices&,
        GameProcessPhysics&,GameProcessPhysicalControls&,GameProcessCameraGate&,
        GameProcessPhysicalObjects&,GameProcessPhysicalConsole&,
        GameProcessPhysicalSceneInput&,GameVehiclePhysicalRuntime&,
        ScoreReplayServices&,GameTrackCatalogServices&,
        ScoreNativeTable<NativeRacePhysicalPlacementRecord>& placements00931880,
        std::int32_t& lapLimit0092A79C) noexcept;
    ~GameRacePhysicalSceneServices();
    void ActivateBindings();
    void DeactivateBindings() noexcept;
    static GameRacePhysicalSceneServices& Required();

    void Initialize(); //0049D328; first currentVehicle write precedes camera
    void Release();    //0049D574; repeated-race cleanup, not module shutdown
    void ClearPlacementRecords(); //complete004ADFBC,outer Tab retained
    void ClearPhysicalVehicles(); //complete004720E0,spatial/vehicle teardown

    NativePhysicalSceneStorage& SceneStorage() noexcept;
    NativeScoreVehicle*& CurrentVehicle() noexcept;
private:
    void ResetPhysicalClasses(); //complete00476A04,not Lighting2D reset
    GameProcessFoundation& process_;
    GameModeServices& mode_;
    GameProcessPhysics& physics_;
    GameProcessPhysicalControls& controls_;
    GameProcessCameraGate& gate_;
    GameProcessPhysicalObjects& objects_;
    GameProcessPhysicalConsole& console_;
    GameProcessPhysicalSceneInput& input_;
    GameVehiclePhysicalRuntime& physical_;
    ScoreReplayServices& replay_;
    GameTrackCatalogServices& tracks_;
    ScoreNativeTable<NativeRacePhysicalPlacementRecord>& placements_;
    std::int32_t& lapLimit_;
};

void InitializeGameRacePhysicalScene(); //0049D328,cdecl
void ReleaseGameRacePhysicalScene(); //0049D574,cdecl
void ClearGameRacePhysicalPlacementRecords(); //004ADFBC,cdecl;ECX unused
void ClearGameRacePhysicalVehicles(); //004720E0,cdecl

//The two original gate operations are not SelectGameCamera006E053C: +0470
//restarts the newly selected group's existing stage, including old==new when
//forced. Neither operation owns or copies a gate/controller/group/stage.
void __fastcall SelectRaceCameraGroup(NativeCameraGateBacking*,void*,
    std::int32_t group,std::uint8_t force); //006E0470,RET8
NativeReplaySceneGroup* __fastcall BindRaceCameraController(
    NativeCameraGateBacking*,void*,const void* controller,std::uint8_t force); //006E040C,RET8
void __fastcall SetGameRaceNetworkCountdown(NativeGameCarNetwork*,void*,
    float delay,std::int32_t lapLimit); //0046AC2C,RET8
}

static_assert(sizeof(lrc::game::NativeRacePhysicalPlacementRecord)==0x2C);
static_assert(offsetof(lrc::game::NativeRacePhysicalPlacementRecord,second)==0x10);
static_assert(offsetof(lrc::game::NativeRacePhysicalPlacementRecord,sector)==0x28);
