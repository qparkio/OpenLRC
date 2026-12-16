#include "GameReplayOrdinaryScene.h"
#include "GameCameraSelection.h"
#include "GameCurrentScene.h"
#include "GameFlyScene.h"
#include "GameInputShortcuts.h"
#include "GameState.h"
#include "GameProcessScreenLog.h"
#include "game/EndRace.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameVehicleCarStorage.h"
#include "game/GameVehicleFactory.h"
#include "game/GameVehicleFactoryGeometry.h"
#include "game/GameVehiclePhysicalMethods.h"
#include "gui/GameNewGamePreview.h"
#include "lifted/Lifted_race.h"

#include <cmath>
#include <cstddef>

namespace lrc::game {
namespace {
enum ReplayShortcut : std::size_t { Exit, Fly, NextRacer, PreviousRacer, NextCamera, PreviousCamera };
constexpr std::uint32_t replayCameraMask = 5;

struct ReplaySceneLifecycle {
    NativeReplaySceneActivation activation;
    input::GuiShortcutSet* shortcuts;
    std::int32_t classes[6];
    std::uint8_t unused20[4];
    NativeReplaySceneActivation* wrapped;
    std::uint8_t unused28[0x3c];
    NativeNewGamePreviewObject* catalog;
    NativeNewGamePreviewPosition* preview;
    void* cutscene;
    float savedPerspective;
};
static_assert(offsetof(ReplaySceneLifecycle, shortcuts) == 0x04);
static_assert(offsetof(ReplaySceneLifecycle, classes) == 0x08);
static_assert(offsetof(ReplaySceneLifecycle, wrapped) == 0x24);
static_assert(offsetof(ReplaySceneLifecycle, catalog) == 0x64);
static_assert(offsetof(ReplaySceneLifecycle, preview) == 0x68);
static_assert(offsetof(ReplaySceneLifecycle, cutscene) == 0x6c);
static_assert(offsetof(ReplaySceneLifecycle, savedPerspective) == 0x70);

// A zero-frame activation can return to results before applying these changes.
// On regular exit the playback byte is already clear before +0C runs.
NativeReplaySceneActivation* appliedScene;

struct ReplayCameraBodyMode {
    NativeReplayCameraController* controller = nullptr;
    NativeGarageVisualSetup* setup = nullptr;
    NativeGarageVisualResource* resource = nullptr;
};
ReplayCameraBodyMode activeCameraBodyMode;

struct ShortcutReference {
    foundation::GlobalNameMap& names;
    const std::int32_t id;

    ~ShortcutReference() { if (id != -1) names.Release(id); }
    bool Matches(std::int32_t target) const {
        return id != -1 && target != -1 && names.Name(id) == names.Name(target);
    }
};

NativeReplaySceneStage* ReplayStage(const NativeReplaySceneGroup& group, std::int32_t index) {
    if (!group.entries || index < 0 || index >= group.count)
        return nullptr;
    return group.entries[index];
}

NativeReplaySceneGroup* ActiveReplayGroup(const NativeReplaySceneGate& gate) {
    if (!gate.groups || gate.selected < 0 || gate.selected >= gate.groupCount)
        return nullptr;
    return gate.groups[gate.selected];
}

NativePhysicalCarStorage* LiveReplayCameraCar(NativeReplayCameraController* controller) {
    if (!controller)
        return nullptr;
    const auto& cars = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    for (std::int32_t index = 0; cars.entries && index < cars.count; ++index) {
        auto* vehicle = cars.entries[index];
        if (!vehicle || (vehicle->methods != &PhysicalCarMethods() &&
                         vehicle->methods != &PhysicalFactoryCarMethods()))
            continue;
        auto* car = reinterpret_cast<NativePhysicalCarStorage*>(vehicle);
        if (static_cast<const void*>(&car->controller) == static_cast<const void*>(controller))
            return car;
    }
    return nullptr;
}

void RememberReplayCameraBodyMode(NativeReplaySceneGroup* group) {
    activeCameraBodyMode = {};
    if (!group)
        return;
    auto* controller = QueryGameCameraController(group);
    auto* car = LiveReplayCameraCar(controller);
    if (!car || car->field664)
        return;
    auto* setup = reinterpret_cast<NativeGarageVisualSetup*>(car->base.base.setup);
    if (setup && setup->resource && setup->resource->controller)
        activeCameraBodyMode = {controller, setup, setup->resource};
}

void StopActiveReplayCamera(NativeReplaySceneGate& gate) {
    if (auto* group = ActiveReplayGroup(gate)) {
        if (auto* current = ReplayStage(*group, group->selected))
            current->methods->stop(current);
    }

    const auto owned = activeCameraBodyMode;
    activeCameraBodyMode = {};
    auto* car = LiveReplayCameraCar(owned.controller);
    if (!car || !car->field664 || car->base.base.setup != owned.setup)
        return;
    if (owned.setup->resource == owned.resource && owned.resource->controller)
        SetPhysicalVehicleParameterMode(reinterpret_cast<NativeScoreVehicle*>(car), 0);
}

void StartReplayCamera(NativeReplaySceneGate& gate, std::int32_t groupIndex,
                       std::int32_t stageIndex, NativeReplaySceneStage& stage) {
    StopActiveReplayCamera(gate);
    auto& group = *gate.groups[groupIndex];
    group.selected = stageIndex;
    gate.selected = groupIndex;
    RememberReplayCameraBodyMode(&group);
    stage.methods->start(&stage);
    CurrentGameCameraStage(&gate);
}

std::int32_t StepReplayCameraPreference(
    const NativeReplaySceneGroup& group, std::int32_t index, bool next,
    std::uint32_t mask = replayCameraMask) {
    if (!group.entries || group.count <= 0)
        return -1;
    for (std::int32_t visited = 0; visited < group.count; ++visited) {
        if (next)
            index = (index < 0 || index >= group.count - 1) ? 0 : index + 1;
        else
            index = (index <= 0 || index >= group.count) ? group.count - 1 : index - 1;
        auto* stage = group.entries[index];
        if (stage && (stage->flags & mask))
            return index;
    }
    return -1;
}

std::int32_t FindReplayCameraGroup(const NativeReplaySceneGate& gate, const NativeScoreVehicle* player) {
    if (!gate.groups)
        return -1;
    const void* controller = player ? &player->controller : nullptr;
    for (std::int32_t index = 0; index < gate.groupCount; ++index) {
        auto* group = gate.groups[index];
        if (group && QueryGameCameraController(group) == controller)
            return index;
    }
    return -1;
}

void SelectReplayRacer(NativeReplaySceneGate& gate, std::int32_t direction) {
    const auto count = gate.groupCount;
    if (!gate.groups || count <= 0) return;
    auto index = gate.selected;
    if (index < 0 || index >= count) index = direction > 0 ? count - 1 : 0;
    for (std::int32_t checked = 0; checked < count; ++checked) {
        index = (index + direction + count) % count;
        if (index == gate.selected) return;
        auto* group = gate.groups[index];
        if (!group) continue;
        auto* controller = QueryGameCameraController(group);
        if (!controller) continue;
        const auto* prefix = reinterpret_cast<const NativeCameraControllerProbePrefix*>(
            reinterpret_cast<const std::uint8_t*>(controller) - sizeof(NativeCameraControllerProbePrefix));
        if ((prefix->flags & 0x10000u) == 0) {
            SelectOrdinaryReplayRacerCamera(gate, index);
            return;
        }
    }
}

void SelectReplayCamera(NativeReplaySceneGate& gate, bool next) {
    if (!gate.groups)
        return;
    const auto activeGroup = gate.selected;
    for (std::int32_t index = 0; index < gate.groupCount; ++index) {
        auto* group = gate.groups[index];
        if (!group) continue;
        const auto preference = StepReplayCameraPreference(*group, group->selected, next);
        if (preference == -1)
            continue;
        if (index == activeGroup) {
            StartReplayCamera(gate, index, preference, *group->entries[preference]);
            continue;
        }
        // Preserve the camera preference without applying an inactive stage's
        // vehicle body, wheel, or lens state.
        group->selected = preference;
    }
}

void RestoreReplayCollisionGeometry() {
    const auto& vehicles = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    const auto radius = raceReplayInterval;
    const auto height = raceReplayStep;
    for (std::int32_t vehicleIndex = 0; vehicleIndex < vehicles.count; ++vehicleIndex) {
        auto& vehicle = *vehicles.entries[vehicleIndex];
        for (std::int32_t segmentIndex = 0; segmentIndex < vehicle.segmentCount; ++segmentIndex) {
            auto& segment = vehicle.segments[segmentIndex];
            if (segment.wheelIndex >= 0) continue;
            for (std::int32_t index = 0; index < segment.elementCount; ++index) {
                auto& element = segment.elements[index];
                element.radius -= radius;
                element.first.y -= height;
                element.second.y -= height;
            }
        }
    }
}
}

void SelectOrdinaryReplayRacerCamera(NativeReplaySceneGate& gate, std::int32_t groupIndex) {
    if (!gate.groups || groupIndex < 0 || groupIndex >= gate.groupCount || groupIndex == gate.selected)
        return;
    auto* group = gate.groups[groupIndex];
    if (!group)
        return;
    auto index = group->selected;
    auto* target = ReplayStage(*group, index);
    if (!target || !(target->flags & replayCameraMask)) {
        index = StepReplayCameraPreference(*group, -1, true);
        target = ReplayStage(*group, index);
        if (!target)
            return;
    }

    StartReplayCamera(gate, groupIndex, index, *target);
}

bool SelectSmartReplayRecordedCamera(NativeReplaySceneGate& gate, NativeScoreVehicle* player,
                                     NativeReplaySceneStage* stage) {
    const auto groupIndex = FindReplayCameraGroup(gate, player);
    if (groupIndex < 0 || !stage)
        return false;
    auto& group = *gate.groups[groupIndex];
    for (std::int32_t index = 0; group.entries && index < group.count; ++index) {
        if (group.entries[index] == stage) {
            StartReplayCamera(gate, groupIndex, index, *stage);
            return true;
        }
    }
    return false;
}

bool AdvanceSmartReplayPlayerCamera(NativeReplaySceneGate& gate, NativeScoreVehicle* player) {
    auto index = FindReplayCameraGroup(gate, player);
    if (index < 0)
        index = gate.selected;
    if (!gate.groups || index < 0 || index >= gate.groupCount || !gate.groups[index])
        return false;

    auto& group = *gate.groups[index];
    const auto stageIndex = StepReplayCameraPreference(group, group.selected, true, 4);
    if (stageIndex == -1)
        return false;
    StartReplayCamera(gate, index, stageIndex, *group.entries[stageIndex]);
    return true;
}

extern "C" void __fastcall EnableReplaySceneShortcuts(void* shortcuts) {
    input::EnableGuiShortcutSet(static_cast<input::GuiShortcutSet*>(shortcuts),
        GameInputShortcutServices::Required().runtime);
}

extern "C" void __fastcall ReplayOrdinaryActivate(NativeReplaySceneActivation* scene) {
    const auto* storage = raceReplay.get<NativeReplayStorage*, 0x94>();
    if (!storage || storage->frameCount == 0) {
        FinishGameRace(0);
        return;
    }
    __asm { mov ecx, scene
            call lrcFn_0050f270 }
    appliedScene = scene;
    RememberReplayCameraBodyMode(ActiveReplayGroup(*NativeGameCameraGate()));
}

extern "C" void __fastcall ReplayOrdinaryDeactivate(NativeReplaySceneActivation* scene) {
    if (scene != appliedScene) return;
    appliedScene = nullptr;
    StopActiveReplayCamera(*NativeGameCameraGate());
    auto& state = *reinterpret_cast<ReplaySceneLifecycle*>(scene);
    state.cutscene = nullptr;
    if (state.preview) {
        auto& sampledPosition = raceFrame.get<NativeNewGamePreviewPosition*, 0x30>();
        if (sampledPosition == state.preview)
            sampledPosition = nullptr;
        DeleteNewGamePreviewPosition(state.preview, 1);
        state.preview = nullptr;
    }
    if (auto* catalog = state.catalog) {
        __asm { mov ecx, catalog
                push 0
                call lrcFn_006f15ec }
        state.catalog = nullptr;
    }
    raceReplayPlayback = 0;
    input::DisableGuiShortcutSet(state.shortcuts, GameInputShortcutServices::Required().runtime.registry);
    racePerspectiveScale = state.savedPerspective;
    raceProjection.get<float, 0x4>() = std::atan(1.0f / state.savedPerspective);
    RestoreReplayCollisionGeometry();
    GameProcessScreenLog::ClearActive();
}

extern "C" std::uint8_t __fastcall ReplayOrdinaryKeyboard(NativeReplaySceneActivation* scene, void*,
    std::int32_t key, std::uint32_t down, events::EventRecord* event) {
    auto& state = *reinterpret_cast<ReplaySceneLifecycle*>(scene);
    auto& runtime = GameInputShortcutServices::Required().runtime;
    const auto& inputEvent = *reinterpret_cast<const input::InputEvent*>(event);
    const ShortcutReference shortcut{*runtime.names, input::FindGuiShortcut(inputEvent, runtime)};
    if (shortcut.Matches(state.classes[Exit])) {
        const std::uint8_t resume = PlaybackSceneActive();
        __asm { movzx ecx, resume
                call lrcFn_00510b34 }
        return 1;
    }
    if (shortcut.Matches(state.classes[NextRacer])) SelectReplayRacer(*NativeGameCameraGate(), 1);
    else if (shortcut.Matches(state.classes[PreviousRacer])) SelectReplayRacer(*NativeGameCameraGate(), -1);
    else if (shortcut.Matches(state.classes[NextCamera])) SelectReplayCamera(*NativeGameCameraGate(), true);
    else if (shortcut.Matches(state.classes[PreviousCamera])) SelectReplayCamera(*NativeGameCameraGate(), false);
    else if (shortcut.Matches(state.classes[Fly]))
        state.wrapped = state.wrapped ? nullptr : FindGameScene("flymode");

    auto* wrapped = state.wrapped;
    return wrapped ? GameExtendedSceneDispatch(*wrapped).key(wrapped, key, down, event) : 0;
}
}
