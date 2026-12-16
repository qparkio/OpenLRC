#include "GameShopLua.h"
#include "GameMeshDagExport.h"
#include "game/GameModeRoutines.h"
#include "gui/GameMenuController.h"
#include "game/GameRendererRoutines.h"
#include "GameProcessMovies.h"
#include "GameSplashPainter.h"
#include "GameApplicationFrame.h"
#include "GameEditorEnvironmentRuntime.h"
#include "GameEditorEnvironmentCameraBodies.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameApplicationWorld.h"
#include <stdexcept>
#include "GameIniFiles.h"
#include "GameState.h"
#include "GameDeferredActions.h"
#include "GameRacePhysicalSceneServices.h"
#include "GameRaceReplayLifecycle.h"
#include "../lifted/Lifted_race.h"
#include "LrcLog.h"
#include "game/LadaGameMode.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

// Final-link placeholders explicitly approved on 2026-10-10. Keep the
// canonical declarations and calling conventions. Startup movie/transition
// endpoints below are now connected to the process owners; the unrelated
// shop/world/export placeholders remain pending reconstruction.
namespace lrc::game::GameShopLua {

int shop_quitToMainMenu(lua_State*) { //00534dc0
    auto* action = CreateGameModeDeferredAction(0, 0);
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
int shop_testGearBox(lua_State*) { return 0; }
int shop_renderCarAdvPicture(lua_State*) { return 0; }
int shop_freeCarAdvPicture(lua_State*) { return 0; }
int shop_forceScreenPicture(lua_State*) { return 0; }
int shop_playMovie(lua_State* state) {
    PlayGameMovie(luaL_checkstring(state, 1));
    return 0;
}

}

namespace lrc::game {

namespace {
dagor_native::dx9::VideoFramePainter*& savedTransitionPainter() {
    //00410610/00410674 lazily allocate the same four-byte manager2 owner.
    //Keep its native cell shared with code that still uses00930238.
    auto*& storage=raceAmbientMaterials.get<dagor_native::dx9::VideoFramePainter**, 0x18>();
    if(!storage) {
        auto* allocator=GameFoundationBridge::Required().RequiredManager2Allocator();
        storage=static_cast<dagor_native::dx9::VideoFramePainter**>(
            allocator->methods->allocate(allocator,sizeof(*storage)));
        if(!storage) throw std::bad_alloc();
        *storage=nullptr;
    }
    return *storage;
}
}
void BeginTransitionProgress(const char* name) { //00410610
    auto& saved=savedTransitionPainter();
    if(saved) return;
    saved=GameProcessVideo::Required().Painter();
    if(auto* dialog=raceDialogs.get<NativeMenuDialog*, 0x2f4>())
        dialog->methods->setValue(dialog,&raceDialogs.get<std::int32_t, 0x308>());
    if(name) {
        StartupSplashPainter().Begin(name);
        LrcLog("[TRANSITION] Splash painter installed; saved=%p\n",saved);
        auto& frame=GameApplicationFrameServices::Required();
        //The ordinary WorkCycle may return at its10ms frame limiter. Loading must
        //present its selected painter before synchronous teardown/resource work begins.
        //Use the same untimed frame path as GameProcessStartupProgress::RenderFrame.
        PumpGameWindowMessages();
        frame.input.PumpAcquisitions(frame.window.state.active!=0);
        CheckGameVideoDevice();
        frame.DrawFrame(0);
        auto* driver=frame.video.Driver().current;
        frame.state.presented=dagor_native::dx9::Methods(*driver).Present(driver,1);
        if(!frame.state.presented)throw std::runtime_error("Cannot present transition loading screen");
    }
}
void EndTransitionProgress() { //00410674
    auto& saved=savedTransitionPainter();
    if(!saved) return;
    auto* previous=saved;
    SetGameVideoFramePainter(previous);
    saved=nullptr;
    LrcLog("[TRANSITION] Previous scene painter restored: %p\n",previous);
}
void PlayGameMovie(const char* name) {
    if (!GameProcessMovies::Required().PlayMovie(name))
        GameApplicationFrameServices::Required().foundation.Diagnostics().Exit(0);
}
void SetupGameShopCamera() { //004e025c
    foundation::IniReader ini;
    GameIniFiles files(GameModeServices::Required().foundation.Files());
    ini.LoadFileAndSelect("resources/game/shop_camera.cfg", "shop_car_pos", files);
    const auto position = ini.GetPoint3("pos", {0.0f, 0.0f, 0.0f});
    if (position.x == 0.0f && position.y == 0.0f && position.z == 0.0f) return; //all-zero config leaves the camera alone
    auto& camera = GameEditorEnvironmentCameraServices::Required().state.camera;
    camera.position = {position.x, position.y, position.z};                       //009799c0..c8
    camera.inverse.columns[9] = position.x;                                       //00979a20..28
    camera.inverse.columns[10] = position.y;
    camera.inverse.columns[11] = position.z;
    GameEditorEnvironmentRuntime::Required().SetPositionAndInverse(position.x, position.y, position.z); //006f48e0
    //004e025c: when the Environment cell 009309d0 is set, 006a5824(&pos,0) synchronously loads every region
    //around the shop car, so the room is there with the very first frame.
    if (GameApplicationWorldServices::Required().state.environment != nullptr) { //cell 009309d0
        auto* environment = GameProcessStreamingEnvironment::ActiveOwner();
        if (!environment) throw std::logic_error("shop camera preload: the Environment cell 009309d0 is set but no live streaming Environment owns it");
        environment->PreloadAt({position.x, position.y, position.z}, 0.0f);
    }
}

void ModeOwnerCall00407158() { __asm call lrcFn_00407158 }
void ModeOwnerCall0050dde4() {}
void ModeOwnerCall00510d50() { StopGameRaceReplayRecording(); }
void ModeOwnerCall00510b34(void*) {}
void ModeOwnerCall0050af98() {}
void ModeOwnerCall005c05c4() {}
void ModeOwnerCall00405af4() { __asm call lrcFn_00405af4 }
void ModeOwnerCall0049d574() {ReleaseGameRacePhysicalScene();}

std::uint32_t __fastcall ExportGameMeshDag(const char*, NativeGameMeshPacking*,
    const dagor_native::dx9::MatrixTransform*, const char*) {
    return 0;
}

}

