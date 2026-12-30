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

// Bind vehicle setup, traffic, physical scene callbacks and replay handlers
// to the race lifecycle used by NativeLadaGameMode::EnterGame.
void ComposeRaceSession(GameRaceCompositionInputs&);
void ShutdownRaceModules();
//Deferred composition: EnterGame invokes the provider once, when no session is bound yet.
void SetRaceCompositionProvider(std::function<void()>);
void RunRaceCompositionProvider();
}
