#pragma once
#include "game/ScoreRoadGeometry.h"
#include "recovery/foundation_ini.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
struct NativeGameSectorNode;
void LoadRaceRoads(NativeScoreRoadRegistry&, const foundation::IniSection&);
NativeScoreRoad* __fastcall ConstructGameRoad00458340(NativeScoreRoad*,void*,NativeScoreRoadRegistry*);
void __stdcall ConfigureGameRoadDataBlock00457844(const foundation::IniSection*,NativeScoreProfileBlock*);
std::uint32_t __fastcall FindGameRoadStart004570d0(NativeScoreRoadRegistry*,void*,
    NativeGameSectorNode*,const char*);

// Sole native0x40 registry00930EC0 and its borrowed geometry facade. This
// initializes storage00458E14; it neither loads a road nor invents splines.
// Cubemap, replay and gameplay must borrow this same Registry()/Geometry().
class GameProcessRoadGeometry final {
public:
    explicit GameProcessRoadGeometry(GameProcessFoundation&);
    ~GameProcessRoadGeometry();
    GameProcessRoadGeometry(const GameProcessRoadGeometry&) = delete;
    GameProcessRoadGeometry& operator=(const GameProcessRoadGeometry&) = delete;

    void Activate(); //eager storage equivalent of lazy004566A0, one exit004564EC
    void Shutdown(); //004564F8/004565A8, after all borrowed road/path users
    void ClearTrack(); //004565a8, retains field24/defaultRoad and the CRT owner
    std::uint32_t ImportSceneSplines(NativeScoreRoad&,NativeGameSectorNode*,
        const char* nodeName,std::uint8_t clearExisting); //00458cdc→006e0f14/006e133c/006e1530
    static GameProcessRoadGeometry& Required();
    bool Initialized() const noexcept;
    ScoreRoadGeometry& Geometry();
    NativeScoreRoadRegistry& Registry();

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
