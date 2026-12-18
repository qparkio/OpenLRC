#pragma once
#include "integration/GameApplicationStartup.h"
#include "core/ConsoleDisplay.h"
#include <cstdarg>
#include "integration/GameDeferredActions.h"
#include "integration/GameInputShortcuts.h"
#include "integration/GameProcessPhysicalControls.h"
#include "integration/GameRaceGuiDialog.h"
#include "game/LadaGameMode.h"
#include "game/scoremods.h"
#include "game/ScoreContactEvents.h"
#include "game/ScorePresentation.h"
#include "game/GamePlayerCar.h"
#include "game/TrackInfo.h"
#include "integration/GameActorEngine.h"
#include "integration/GameCameraSelection.h"
#include "integration/GameDataBlockFiles.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameMultiplayerLua.h"

// Register arguments at the remaining x86 call sites follow the old member
// calling convention. DataBlock instances are constructed by GameLiftedDataBlock.
namespace {
using lrc::game::SelectedCameraGroup;
using lrc::game::CurrentCameraController;
using lrc::game::GameCameraStageAt;
using lrc::game::SelectFirstCameraStage;
using lrc::game::NextCameraStage;
using lrc::game::PreviousCameraStage;
using lrc::game::SelectCameraStage;
using lrc::game::LookupCameraStage;

using RaceDataBlock = lrc::foundation::DataBlock;
int __fastcall loadRaceBlock(RaceDataBlock* block, void*, const char* path) {
    return lrc::game::LoadActorDataBlock(*block, path);
}
int __fastcall writeRaceBlock(const RaceDataBlock* block, void*, const char* path) {
    return lrc::game::SaveGameDataBlockText(*block, path);
}
void __fastcall clearRaceBlock(RaceDataBlock* block) {
    lrc::game::ClearProfileContents(*lrc::game::ProfileHandle(*block));
}
int __fastcall raceParameterId(const RaceDataBlock* block, void*, int index) {
    if (index < 0 || index >= block->ParamCount()) return -1;
    return block->FindName(block->ParamName(index));
}
void __fastcall deleteRacePlayer(NativeScorePlayer* player, void*, unsigned flags) {
    player->destroy(flags);
}
unsigned __fastcall reloadRaceCatalog(NativeScoreRaceRegistry* catalog) {
    return lrc::game::ReloadNativeTrackCatalog(*catalog);
}
NativeScoreRaceGroup* __fastcall raceCatalogGroup(NativeScoreRaceRegistry* catalog, void*, int index) {
    return catalog->getGroup(index);
}
NativeScoreRace* __fastcall raceInGroup(NativeScoreRaceGroup* group, void*, int index) {
    return group->getRace(index);
}
void __fastcall enqueueGameAction(lrc::game::NativeDeferredAction* action) {
    lrc::game::GameDeferredActionServices::Required().Enqueue(action);
}
void __fastcall initializeVehicleControls(std::uint8_t enabled) {
    lrc::game::GameProcessPhysicalControls::Required().Initialize(enabled);
}
void __fastcall activateGameScene(lrc::game::NativeReplaySceneActivation* scene) {
    lrc::game::SetGameSceneActivation(scene);
}
void __fastcall updateScoreModifiers(ScoreMods* mods, void*, float dt) {
    mods->update(dt);
}
void __fastcall updateScoreHud(ScoreHudTable* hud, void*, float dt) {
    hud->update(dt);
}
void __fastcall bindScoreContacts(ScoreContactEvents* events, void*, ScoreMods* mods) {
    events->bind(mods);
}
void __fastcall deleteGarageRegistry(NativeGarageModelRegistry* registry, void*, unsigned flags) {
    lrc::game::GamePlayerCarServices::Required().DestroyRegistry(*registry, flags);
}
void __fastcall deleteAnimationGraph(NativeActorAnimationGraph* graph, void*, unsigned flags) {
    lrc::game::DestroyActorAnimationGraph(graph, flags);
}
void __fastcall clearScoreModifiers(ScoreMods* mods) { mods->clear(); }
using lrc::game::CanShowSmartReplay;

void __fastcall writeRaceConsole(const char* text) {
    auto& startup = lrc::game::GameApplicationStartupServices::Required();
    lrc::console::WriteConsoleText(startup.console, text);
}
void __cdecl printRaceConsole(const char* format, ...) {
    auto& startup = lrc::game::GameApplicationStartupServices::Required();
    va_list arguments;
    va_start(arguments, format);
    lrc::console::VPrintConsole(startup.console, startup.consoleFormatting, format,
        {reinterpret_cast<const unsigned char*>(arguments)});
    va_end(arguments);
}

}
