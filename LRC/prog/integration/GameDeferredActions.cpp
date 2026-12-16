#include "GameDeferredActions.h"
#include "GameGuiLua.h"
#include "GameFoundationBridge.h"
#include "GameModeEnterGame.h"
#include "gui/GameMenuController.h"
#include "game/LadaGameMode.h"
#include "game/GameSavedProfiles.h"
#include <cstring>
#include <cstdio>
#include <stdexcept>

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace {
GameDeferredActionServices* activeActions = nullptr;
char pendingRaceEntryFailure[512] = {};
bool requireRaceEntry() {
    //Host composition guard before native Enqueue/clearMenuAndDialog. Keep
    //the current screen when actual race/world owners are still absent. The
    //callback returns normally; main consumes this notice after WorkCycle.
    //Neither the VM nor the original destructive ShowScriptError is entered.
    try { RequireNativeRaceEntryOwners(); return true; }
    catch (const std::exception& error) {
        std::snprintf(pendingRaceEntryFailure, sizeof(pendingRaceEntryFailure),
            "Native C++ race dependency: %s", error.what());
        return false;
    }
}
void __fastcall destroy(NativeDeferredAction*, void*, std::uint32_t);
void __fastcall baseExecute(NativeDeferredAction*, void*) { _purecall(); } //007be2be, CRT purecall
const NativeDeferredActionMethods baseMethods{
    reinterpret_cast<decltype(NativeDeferredActionMethods::destroy)>(&destroy),
    reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&baseExecute)}; //009c97c0
void __fastcall destroy(NativeDeferredAction* self, void*, std::uint32_t flags) { //00521c6c
    self->methods = &baseMethods;
    if (flags & 1) GameDeferredActionServices::Required().foundation.ReleaseAnyMemory(self);
}
void clearMenuAndDialog() {
    auto& menu = GameMenuServices::Required();
    menu.ClearController(menu.state.controller); //00524738, direct derived clear
    auto* dialog = menu.state.dialog;
    if (dialog) dialog->methods->setValue(dialog, &menu.state.dialogValue);
}
void __fastcall executeMode(NativeDeferredAction* self, void*) { //005246d8
    auto& action = *static_cast<NativeModeDeferredAction*>(self);
    if (action.resetInitializationUid) ResetGameInitializationUid();
    auto* mode = GameModeServices::Required().state.mode;
    mode->methods->transition(mode, action.mode);
}
void __fastcall executeRace(NativeDeferredAction*, void*) { //00534e4c
    clearMenuAndDialog();
    auto* mode = GameModeServices::Required().state.mode;
    mode->methods->transition(mode, 1);
}
void __fastcall executeFreeRide(NativeDeferredAction*, void*) { //00524700
    clearMenuAndDialog();
    auto& state = GameModeServices::Required().state;
    state.quickRace = 1;
    auto* mode = state.mode;
    mode->methods->transition(mode, 1);
}
void __fastcall executeQuickRace(NativeDeferredAction*, void*) { //00524814
    clearMenuAndDialog();
    auto& state = GameModeServices::Required().state;
    state.restoreProfile = 1;
    state.previousProfile = NativeSavedProfileOwner().SelectedIndex();
    NativeSavedProfileOwner().Select(-1);
    auto* mode = state.mode;
    mode->methods->transition(mode, 1);
}
void __fastcall executeQuit(NativeDeferredAction*, void*) { //00534e44
    GameDeferredActionServices::Required().foundation.Diagnostics().Exit(0);
}
const NativeDeferredActionMethods modeMethods{baseMethods.destroy,
    reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&executeMode)}; //009d62ec
const NativeDeferredActionMethods raceMethods{baseMethods.destroy,
    reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&executeRace)}; //009d62f4
const NativeDeferredActionMethods freeRideMethods{baseMethods.destroy,
    reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&executeFreeRide)}; //009d62fc
const NativeDeferredActionMethods quickRaceMethods{baseMethods.destroy,
    reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&executeQuickRace)}; //009d6304
const NativeDeferredActionMethods quitMethods{baseMethods.destroy,
    reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&executeQuit)}; //009d630c
}
bool ConsumeNativeRaceEntryFailure(char* destination, std::size_t capacity) noexcept {
    if (!destination || !capacity || !pendingRaceEntryFailure[0]) return false;
    std::snprintf(destination, capacity, "%s", pendingRaceEntryFailure);
    pendingRaceEntryFailure[0] = '\0';
    return true;
}
GameDeferredActionServices::GameDeferredActionServices(
    ScoreNativeTable<NativeDeferredAction*>& queue, GameFoundationBridge& foundation) noexcept
    : queue(queue), foundation(foundation) {}
GameDeferredActionServices::~GameDeferredActionServices() { Deactivate(); }
void GameDeferredActionServices::Activate() {
    if (activeActions && activeActions != this) throw std::logic_error("Deferred actions already composed");
    if (!activeActions) pendingRaceEntryFailure[0] = '\0';
    activeActions = this;
}
void GameDeferredActionServices::Deactivate() noexcept { if (activeActions == this) activeActions = nullptr; }
GameDeferredActionServices& GameDeferredActionServices::Required() {
    if (!activeActions) throw std::logic_error("Deferred actions are not composed");
    return *activeActions;
}
void GameDeferredActionServices::Enqueue(NativeDeferredAction* action) { //0068ea70
    if (!action) return;
    if (queue.count + 1 <= queue.capacity) {
        queue.entries[queue.count++] = action;
        return;
    }
    const auto requested = ((queue.count + 100) / 100) * 100;
    auto* memory = queue.allocator;
    auto* replacement = static_cast<NativeDeferredAction**>(
        memory->methods->reallocate(memory, queue.entries, requested * 4));
    const auto bytes = memory->methods->blockSize(memory, replacement);
    if (replacement) {
        queue.capacity = bytes >> 2;
        queue.entries = replacement;
        queue.entries[queue.count++] = action;
    } else {
        lrc_score_host::insertArray(reinterpret_cast<void**>(&queue.entries),
            &queue.capacity, &queue.count, memory, queue.count, 1, 4, &action, 100);
    }
}
void GameDeferredActionServices::Drain() { //0068ebe8, before any platform/frame operations
    while (queue.count != 0) {
        auto* action = queue.entries[0];
        const auto tail = queue.count - 1;
        if (tail > 0) std::memmove(queue.entries, queue.entries + 1, tail * 4);
        --queue.count;
        if (action) {
            action->methods->execute(action);
            action->methods->destroy(action, 1);
        }
    }
}
// Factories intentionally leave padding and unused payload words untouched.
NativeDeferredAction* CreateModeDeferredAction(std::uint8_t resetUid) {
    return CreateGameModeDeferredAction(3, resetUid);
}
NativeDeferredAction* CreateGameModeDeferredAction(std::int32_t mode, std::uint8_t resetUid) {
    auto& service = GameDeferredActionServices::Required();
    auto* memory = service.foundation.TemporaryAllocator();
    auto* action = static_cast<NativeModeDeferredAction*>(memory->methods->allocate(memory, 0x0c));
    if (action) { action->methods = &modeMethods; action->mode = mode; action->resetInitializationUid = resetUid; }
    return action;
}
NativeDeferredAction* CreateRaceDeferredAction(std::uint8_t contract) {
    auto* memory = GameDeferredActionServices::Required().foundation.TemporaryAllocator();
    auto* action = static_cast<NativeRaceDeferredAction*>(memory->methods->allocate(memory, 8));
    if (action) { action->methods = &raceMethods; action->contract = contract; }
    return action;
}
NativeDeferredAction* CreateSimpleDeferredAction(const NativeDeferredActionMethods& methods) {
    auto* memory = GameDeferredActionServices::Required().foundation.TemporaryAllocator();
    auto* action = static_cast<NativeDeferredAction*>(memory->methods->allocate(memory, 4));
    if (action) action->methods = &methods;
    return action;
}
const NativeDeferredActionMethods& GameDeferredActionBaseMethods() noexcept { return baseMethods; }
namespace GameGuiLua {
int newGame(lua_State*) { //00529848
    auto* action = CreateModeDeferredAction();
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
int continueGame(lua_State*) { //005298d4, same observed payload as newGame
    auto* action = CreateModeDeferredAction();
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
int startRace(lua_State*) { //00534b7c
    if (!requireRaceEntry()) return 0;
    auto* action = CreateRaceDeferredAction(0);
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
int startContractRace(lua_State*) { //00534af8
    if (!requireRaceEntry()) return 0;
    auto* action = CreateRaceDeferredAction(1);
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
int startFreeRide(lua_State*) { //0052a1d8
    if (!requireRaceEntry()) return 0;
    auto* action = CreateSimpleDeferredAction(freeRideMethods);
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
int startQuickRace(lua_State*) { //0052a258
    if (!requireRaceEntry()) return 0;
    auto* action = CreateSimpleDeferredAction(quickRaceMethods);
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
int quitGame(lua_State*) { //00534bfc
    auto* action = CreateSimpleDeferredAction(quitMethods);
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
}
}
