#pragma once

#include "GameModeEnterGame.h"
#include "GameRacePlayerVehicleBindings.h"
#include "GameRaceReplayLifecycle.h"

namespace lrc::game {
class GameApplicationWorldServices;
class GameProcessFoundation;
class GameProcessPhysicalControls;
class GameProcessCameraGate;
class GameProcessScreenLog;
class GameProcessStreamingEnvironment;
class GameVehiclePhysicalRuntime;
class ScoreReplayServices;
class GameRacePhysicalSceneServices;

//Required source implementations of the remaining native race family. This
//is a semantic composition contract, NEVER a native method-table overlay.
//There is no default implementation, empty callback or successful fallback.
//Restoring the ordering below does not supply any of these missing bodies.
class GameRaceSessionBackend {
public:
    virtual ~GameRaceSessionBackend() = default;
    virtual void RebuildPlayerVehicles(std::uint8_t mode) = 0; //004db3d4
    virtual void ReloadTrafficDefinitions() = 0; //004061fc
    virtual void PrepareTrafficActors() = 0; //00406084
    virtual void ClearTrafficActors() = 0; //00405af4
    virtual void InitializeCheckpointActors() = 0; //004075b4
    virtual void ClearCheckpointActors() = 0; //00407158
    virtual void BeginNetworkRace() = 0; //00543d94
    virtual void StopReplayPlayback(std::uint8_t resumeGame) = 0; //00510b34, native CL boolean
};

//Native mode ordering over the sole process owners. GameRaceComposition
//supplies the original backend bodies and complete14-slot physical scene;
//NativeLadaGameMode delegates both entry and exit to this graph. Restoring
//this ordering does not establish parity of every backend/rendering path.
class GameRaceSessionServices final {
public:
    GameRaceSessionServices(GameProcessFoundation&, GameModeServices&,
        GameApplicationWorldServices&, GameProcessStreamingEnvironment&,
        GameProcessPhysicalControls&, GameProcessCameraGate&,
        GameVehiclePhysicalRuntime&, ScoreReplayServices&, GameRaceReplayLifecycleServices&,
        const NativeDefaultRaceReplayHandlers&, GameProcessScreenLog&,
        GameRacePhysicalSceneServices&, NativeReplaySceneActivation& completePhysicalScene,
        GameRaceSessionBackend&) noexcept;
    ~GameRaceSessionServices();
    void ActivateBindings(); //cold references only; does not load/activate any scene
    void DeactivateBindings() noexcept;
    static GameRaceSessionServices& Required();
    static GameRaceSessionServices* Bound() noexcept; //null until the composed graph is activated

    void EnterGameBody(NativeLadaGameMode&, std::int32_t previousMode); //complete004e09bc order
    void ContinueEnterGame(NativeLadaGameMode&, std::int32_t, const NativeRaceEntryPreparation&);
    void ExitGameBody(NativeLadaGameMode&, std::int32_t nextMode); //complete004e0810 order

private:
    void PreloadRacePositions(NativeCarPlayerPathRegistry*);
    void PlayRaceBackground(NativeLadaGameMode&);
    void StopModeAudio(NativeLadaGameMode&);
    GameProcessFoundation& process_;
    GameModeServices& mode_;
    GameApplicationWorldServices& world_;
    GameProcessStreamingEnvironment& environment_;
    GameProcessPhysicalControls& controls_;
    GameProcessCameraGate& gate_;
    GameVehiclePhysicalRuntime& physical_;
    ScoreReplayServices& replay_;
    GameRaceReplayLifecycleServices& replayLifecycle_;
    const NativeDefaultRaceReplayHandlers& replayHandlers_;
    GameProcessScreenLog& screenLog_;
    GameRacePhysicalSceneServices& physicalLifecycle_;
    NativeReplaySceneActivation& physicalScene_;
    GameRaceSessionBackend& backend_;
};

} //namespace lrc::game
