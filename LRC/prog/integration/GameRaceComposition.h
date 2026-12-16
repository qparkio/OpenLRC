#pragma once
#include <functional>

namespace lrc::game {
class GameApplicationWorldServices;
class GameModeServices;
class GameProcessCameraGate;
class GameProcessFoundation;
class GameProcessPhysicalConsole;
class GameProcessPhysicalControls;
class GameProcessPhysicalObjects;
class GameProcessPhysicalSceneInput;
class GameProcessPhysics;
class GameProcessScreenLog;
class GameProcessStreamingEnvironment;
class GameReplayLuaServices;
class GameTrackCatalogServices;
class GameProcessVehicleEffectPrototypes;
class GameVehiclePhysicalRuntime;
class ScoreReplayServices;
struct ScoreReplayWorldServices;

ScoreReplayWorldServices& GameCommandLineReplayWorld();

struct GameRaceCompositionInputs {
    GameProcessFoundation& process;
    GameApplicationWorldServices& world;
    GameProcessStreamingEnvironment& environment;
    GameProcessPhysicalControls& controls;
    GameProcessCameraGate& gate;
    GameVehiclePhysicalRuntime& physical;
    ScoreReplayServices& replay;
    GameReplayLuaServices& replayLua;
    GameProcessScreenLog& screenLog;
    GameProcessPhysics& physics;
    GameProcessPhysicalObjects& objects;
    GameProcessPhysicalConsole& console;
    GameProcessPhysicalSceneInput& input;
    GameTrackCatalogServices& tracks;
    GameProcessVehicleEffectPrototypes& effectPrototypes;
};

//Composes the race session graph: the lifted original bodies (tools/lift, lifted/Lifted_race.cpp)
//for everything not restored as typed C++ (traffic, checkpoints, RebuildPlayerVehicles, the
//14-slot physical scene, the default replay handlers) plus the restored lifecycle owners, and
//binds GameRaceSessionServices so that NativeLadaGameMode::EnterGame runs the complete order.
void ComposeRaceSession(GameRaceCompositionInputs&);
//Deferred composition: EnterGame invokes the provider once, when no session is bound yet.
void SetRaceCompositionProvider(std::function<void()>);
void RunRaceCompositionProvider();
}
