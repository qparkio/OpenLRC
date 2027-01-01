#pragma once
#include "game/GameCareer.h"
#include "game/GameModeRoutines.h"
#include "game/TrackInfo.h"
#include "integration/GameAudioScene.h"
#include "integration/GameHudState.h"
#include "integration/GameRaceGuiDialog.h"
#include "integration/GameLuaDataBlock.h"
#include <stdexcept>

namespace lrc::game {
extern "C" void* __fastcall lrcTrackFinishCamera(const NativeScoreRaceGroup*, void*);
}

namespace {
namespace race_finish {
using Transform = NativeScoreTransform;
struct Scene {
    void** methods;
    void* camera;
    float elapsed;
    Byte reserved0c[8];
    Word field14, field18;
    Byte active, next, back, waiting;
    int page;
    Byte frozen, padding[3];
    Transform world;
    Byte pending, padding59[3], requested;
};
static_assert(offsetof(Scene, world) == 0x28 && offsetof(Scene, pending) == 0x58 &&
              offsetof(Scene, requested) == 0x5c);

void __fastcall releaseCamera(Scene* scene, void*) {
    if (scene->camera)
        guiMethod<void (__thiscall*)(void*)>(scene->camera, 0x0c)(scene->camera);
    scene->camera = nullptr;
}

void __fastcall release(Scene* scene, void*, Word flags) {
    scene->methods = lrcVt_009d32f8;
    releaseCamera(scene, nullptr);
    scene->methods = lrcVt_009c93d8;
    if (flags & 1) lrc_score_host::releaseAnyMemory(scene);
}

void __fastcall enter(Scene* scene, void*) {
    using namespace lrc::game;
    scene->page = 0;
    scene->elapsed = 0;
    scene->field14 = scene->field18 = 0;
    scene->waiting = 1;
    scene->next = scene->back = 0;
    SelectGameHudVehicle(nullptr);
    auto& catalog = NativeTrackCatalog();
    if (auto* group = catalog.getGroup(catalog.selectedGroupIndex)) {
        scene->camera = lrcTrackFinishCamera(group, nullptr);
        if (scene->camera)
            guiMethod<void (__thiscall*)(void*)>(scene->camera, 0x10)(scene->camera);
    }
    LoadGameMenu("resources/gui/scripts/race/EndRaceMenu.gui");
    scene->frozen = !scene->requested;
    if (scene->frozen) scene->elapsed = 2;
}

int __fastcall getWorld(Scene* scene, void*, Transform* result) {
    if (scene->frozen) *result = scene->world;
    else {
        if (!scene->camera) return 0;
        Transform inverse;
        using Matrices = void (__thiscall*)(void*, Transform*, Transform*);
        guiMethod<Matrices>(scene->camera, 0x1c)(scene->camera, &inverse, result);
    }
    return 1;
}

void advancePage(Scene& scene) {
    using namespace lrc::game;
    if (scene.pending) {
        savedProfiles()->SetEnabled(1);
        saveProfile(savedProfiles(), nullptr, 0);
        scene.pending = 0;
    }
    switch (scene.page) {
    case 0:
        scene.page = 1;
        ModeOwnerCall00510d50();
        guiMethod<int (__thiscall*)(Scene*, Transform*)>(&scene, 0x28)(&scene, &scene.world);
        scene.frozen = 1;
        raceCamera.get<Transform, 0x3c>() = scene.world;
        raceCamera.get<Transform, 0x0c>() = lrc::game::InverseCameraTransform(scene.world);
        std::copy_n(scene.world.columns + 9, 3, raceCamera.get<float[3], 0>());
        lrc::game::PauseGameScene();
        break;
    case 1: scene.page = 2; break;
    case 2: scene.page = SavedProfileNetworkActive() ? 4 : 3; break;
    case 3: scene.page = 4; break;
    default: throw std::logic_error("Invalid end race mode");
    }
}

void showResults() {
    using namespace lrc::game;
    lrc::game::PauseGameScene();
    lrc::foundation::DataBlock results;
    racePlayers.get<NativeGameCareer*, 0x1e4>()->WriteRaceResult(results, 0, 0);
    results.SetBool("freeRide", raceShop.get<Byte, 0x138>());
    results.SetBool("quickRace", raceShop.get<Byte, 0x13c>());
    if (auto* script = GameMenuScript()) {
        lua_getglobal(script, "showMenu");
        PushDataBlockTable(script, results);
        lua_call(script, 1, 0);
        AddRecordedRaceActions(script);
    }
}

void leave() {
    using namespace lrc::game;
    StopGameAudio(1);
    ClearGameMenu();
    auto& owner = racePlayers.get<NativeLadaGameMode*, 0x1c0>();
    const bool returnToStart = owner->methods->startup(owner) == 1;
    if (!aiActivePlayerCount()) throw std::logic_error("No race players at end of race");
    for (int i = 0; i < aiActivePlayerCount(); ++i)
        clearScoreModifiers(aiActivePlayer(i)->liveCar->modifiers);
    activateGameScene(nullptr);
    const int mode = returnToStart ? 1 : (raceShop.get<Byte, 0x13c>() ? 0 : 3);
    owner->methods->transition(owner, mode);
}

void __fastcall update(Scene* scene, void*, Word, Word) {
    if (scene->camera)
        guiMethod<void (__thiscall*)(void*, float)>(scene->camera, 0x18)(scene->camera, 10);
    if (scene->waiting) {
        const float previous = scene->elapsed;
        const double elapsed = previous + 0.01;
        scene->elapsed = float(elapsed);
        if (previous <= 2 && elapsed > 2) showResults();
        return;
    }
    if (scene->next) {
        advancePage(*scene);
        scene->next = 0;
    } else if (scene->back) {
        if (scene->page > 1) --scene->page;
        scene->back = 0;
    }
    if (scene->page == 4) leave();
}
} // namespace race_finish

unsigned __fastcall matchesDialogClass(void*, void*, int id) {
    GuiClassHandle argument(id, false);
    const auto* name = argument.name();
    GuiClassHandle type(raceDialogs.get<int, 0xa58>());
    return name == type.name();
}
} // namespace
