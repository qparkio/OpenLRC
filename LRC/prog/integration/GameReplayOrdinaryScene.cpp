#include "GameReplaySceneTable.h"
#include "GameReplayLua.h"
#include "LrcLog.h"
#include "GameReplayOrdinaryScene.h"
#include "GameCarPlayerLuaNotifications.h"
#include "GameHudState.h"
#include "GameProcessCameraGate.h"
#include "GameRaceGuiDialog.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameTrackCameraSelection.h"
#include "game/GamePlayer.h"
#include "game/GameVehicleFactoryHelpers.h"
#include "game/GameVehiclePhysicalDamage.h"
#include "game/GameVehicleWheelEffects.h"
#include "recovery/streaming.h"
#include "GameRacePhysicalSceneServices.h"
#include "OrdinaryReplaySlice.h"
#include "game/LadaGameMode.h"
#include "game/GameModeRoutines.h"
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
#include "GameReplayHighlights.h"
#include "GameSceneSelection.h"
#include "GameIniFiles.h"
#include "GameFoundationBridge.h"
#include "GameLuaStrings.h"
#include "game/GameTrackStorage.h"
#include "game/ReplaySampling.h"
#include <cstdio>
#include <memory>
#include "integration/GameRaceRenderState.h"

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
    std::int32_t frame, eventCursor, lookaheadCursor;
    float interpolation, trickTime, secondTrickTime;
    std::int32_t firstSelection, secondSelection, racer;
    float duration;
    ScoreNativeTable<NativeReplaySmartStep> steps;
    int smartIndex;
    NativeNewGamePreviewObject* catalog;
    NativeNewGamePreviewPosition* preview;
    void* cutscene;
    float savedPerspective;
};
static_assert(offsetof(ReplaySceneLifecycle, shortcuts) == 0x04);
static_assert(offsetof(ReplaySceneLifecycle, classes) == 0x08);
static_assert(offsetof(ReplaySceneLifecycle, wrapped) == 0x24);
static_assert(offsetof(ReplaySceneLifecycle, steps) == 0x50);
static_assert(offsetof(ReplaySceneLifecycle, catalog) == 0x64);
static_assert(offsetof(ReplaySceneLifecycle, preview) == 0x68);
static_assert(offsetof(ReplaySceneLifecycle, cutscene) == 0x6c);
static_assert(offsetof(ReplaySceneLifecycle, savedPerspective) == 0x70);

// A zero-frame activation can return to results before applying these changes.
// On regular exit the playback byte is already clear before +0C runs.
NativeReplaySceneActivation* appliedScene;
float savedTimeScale = 1.f;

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

void AdjustReplayCollisionGeometry(bool entering) {
    const auto& vehicles = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    const auto radius = entering ? raceReplayInterval : -raceReplayInterval;
    const auto height = entering ? raceReplayStep : -raceReplayStep;
    for (std::int32_t vehicleIndex = 0; vehicleIndex < vehicles.count; ++vehicleIndex) {
        auto& vehicle = *vehicles.entries[vehicleIndex];
        for (std::int32_t segmentIndex = 0; segmentIndex < vehicle.segmentCount; ++segmentIndex) {
            auto& segment = vehicle.segments[segmentIndex];
            if (segment.wheelIndex >= 0) continue;
            for (std::int32_t index = 0; index < segment.elementCount; ++index) {
                auto& element = segment.elements[index];
                element.radius += radius;
                element.first.y += height;
                element.second.y += height;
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


namespace {
NativeScoreVehicle* RecordedVehicle(const NativeReplayStorage& storage, int index) {
    if (index < 0) return storage.negativeVehicle;
    const auto& cars = storage.registeredVehicles;
    return cars.entries && index < cars.count ? cars.entries[index] : nullptr;
}

void ResetRecordedVehicle(NativeScoreVehicle& vehicle) {
    vehicle.methods->activate(&vehicle);
    if (auto* driver = vehicle.driver)
        driver->methods->distances(driver, raceReplayDistance, raceReplayDistance);
    auto& car = reinterpret_cast<NativePhysicalCarStorage&>(vehicle);
    if (car.property) {
        for (int i = 0; i < 4; ++i) SetPhysicalWindow(car.property, nullptr, i, 0);
        SetPhysicalWindow(car.property, nullptr, 1, 2);
    }
    ResetPhysicalWheelEffects();
    vehicle.resetting = 0;
    car.base.boostRequested = 0;
    car.fields5ec[0] = car.fields5ec[1] = car.fields5ec[2] = 0;
}
} // namespace

void ResetReplayScene(NativeReplaySceneActivation& activation) {
    auto& scene = reinterpret_cast<ReplaySceneLifecycle&>(activation);
    auto* storage = raceReplay.get<NativeReplayStorage*, 0x94>();
    if (!storage) return;
    for (int i = 0; i < lrc_score_players::getActivePlayerCount(); ++i)
        if (auto* car = RecordedVehicle(*storage, i)) ResetRecordedVehicle(*car);

    scene.cutscene = nullptr;
    if (raceSmartMode) scene.smartIndex = 0;
    if (raceSmartMode && scene.preview && scene.catalog) {
        auto* car = RecordedVehicle(*storage, lrc_score_players::getLocalActiveIndex());
        track_catalog::bindTrackCameraPlayer(scene.catalog, nullptr, car ? &car->controller : nullptr);
    } else {
        auto& gate = GameProcessCameraGate::Required().Backing();
        gate.methods->start(&gate);
    }
    if (auto* environment = raceVideo.get<GameProcessStreamingEnvironment*, 0x440>()) {
        auto* car = RecordedVehicle(*storage, lrc_score_players::getLocalActiveIndex());
        const auto* sample = ScoreReplayServices::Required().SampleFromStorage(
            storage, 0, car, car ? car->replayParameter : 0);
        const auto& p = sample->position;
        environment->PreloadAt({p.x, p.y, p.z}, 0.f);
    }
    scene.trickTime = scene.secondTrickTime = -1.f;
}

namespace {
struct LogFont { std::uint8_t header[0x48]; NativeScoreString name; };
static_assert(sizeof(LogFont) == 0x58);
void ConfigureReplayLog() {
    raceDialogs.get<float, 0x2dc>() = 20.0f;
    raceDialogs.get<float, 0x2e0>() = 0.5f * raceDialogs.get<float, 0x984>();
    const auto& fonts = raceDialogs.get<ScoreNativeTable<LogFont>, 0x900>();
    int selected = 0;
    for (int i = 0; i < fonts.count; ++i) {
        const auto& name = fonts.entries[i].name;
        if (name.count > 0 && name.characters && !_stricmp(name.characters, "Verdana24b")) {
            selected = i;
            break;
        }
    }
    raceDialogs.get<int, 0x2e4>() = selected;
}

void LeaveReplay() {
    if (PlaybackSceneActive()) {
        SelectGameHudVehicle(nullptr);
        SetGameSceneActivation(nullptr);
        auto* mode = GameModeServices::Required().state.mode;
        mode->methods->transition(mode, 1);
    } else {
        FinishGameRace(0);
    }
}

void ReleasePlaybackState(ReplaySceneLifecycle& state) {
    auto& clock = GameReplayLuaServices::Required().state;
    clock.paused = clock.stopRequested = 0;
    clock.timeScale = savedTimeScale;
    state.wrapped = nullptr;
    LrcLog("[REPLAY] Released playback at frame %d, smart=%d\n", state.frame, int(raceSmartMode));
    state.cutscene = nullptr;
    if (state.preview) {
        auto& sampledPosition = raceFrame.get<NativeNewGamePreviewPosition*, 0x30>();
        if (sampledPosition == state.preview) sampledPosition = nullptr;
        DeleteNewGamePreviewPosition(state.preview, 1);
        state.preview = nullptr;
    }
    if (state.catalog) {
        bindRaceCameraGate(state.catalog, nullptr, nullptr);
        state.catalog = nullptr;
    }
    raceReplayPlayback = 0;
    input::DisableGuiShortcutSet(state.shortcuts, GameInputShortcutServices::Required().runtime.registry);
    racePerspectiveScale = state.savedPerspective;
    raceProjection.get<float, 0x4>() = std::atan(1.0f / state.savedPerspective);
    AdjustReplayCollisionGeometry(false);
    GameProcessScreenLog::ClearActive();
}

struct ReplayCameraProbe {
    NativeNewGamePreviewPosition* value = CreateNewGamePreviewPosition();
    ReplayCameraProbe() = default;
    ReplayCameraProbe(const ReplayCameraProbe&) = delete;
    ReplayCameraProbe& operator=(const ReplayCameraProbe&) = delete;
    ~ReplayCameraProbe() {
        auto& current = raceFrame.get<NativeNewGamePreviewPosition*, 0x30>();
        if (current == value) current = nullptr;
        if (value) DeleteNewGamePreviewPosition(value, 1);
    }
};
std::vector<int> CameraCuts(NativeNewGamePreviewObject* catalog,
                            const NativeReplayStorage& storage, NativeScoreVehicle& vehicle) {
    std::vector<int> cuts;
    if (!catalog) return cuts;
    ReplayCameraProbe probe;
    if (!probe.value) return cuts;
    track_catalog::bindTrackCameraPlayer(catalog, nullptr, &vehicle.controller);
    const auto* sample = FindReplaySample(&storage, 0, &vehicle, vehicle.replayParameter);
    if (!sample || !storage.vehicleWriter || static_cast<std::int64_t>(storage.frameCount) *
        storage.vehicleSampleCount * sizeof(NativeReplaySample) > storage.vehicleWriter->length) return cuts;
    int previous = -1;
    for (int i = 0; i < storage.frameCount; ++i) {
        const auto& position = sample[i*storage.vehicleSampleCount].position;
        const int id = track_catalog::cameraIdentifier(catalog, nullptr, probe.value, &position, 1);
        if (id == previous) continue;
        cuts.push_back(i);
        previous = id;
    }
    return cuts;
}

float ReplayJeepDelay() {
    GameLuaString path;
    ResolveConfiguredScene(&path.value);
    GameIniFiles files(GameFoundationBridge::Required().Files());
    foundation::IniReader ini;
    ini.LoadFileAndSelect(path.CStr(), "jeep", files);
    return ini.GetReal("delay", 0);
}

void PrependReplayCameras(std::vector<NativeReplaySmartStep>& steps,
                          const NativeReplayStorage& storage, NativeReplaySceneGate& gate) {
    const auto& prefix = raceReplayName.get<NativeScoreString>();
    const int length = prefix.characters && prefix.count > 0 ? prefix.count-1 : 0;
    int choice = 0;
    for (int i = storage.playerCount-1; i >= 0; --i) {
        auto* car = RecordedVehicle(storage, i);
        if (!car || (!raceReplayEnabled && car != storage.negativeVehicle)) continue;
        NativeReplaySceneGroup* group = nullptr;
        for (int g = 0; g < gate.groupCount; ++g) {
            auto* candidate = gate.groups[g];
            if (candidate && static_cast<void*>(QueryGameCameraController(candidate)) == &car->controller) {
                group = candidate;
                break;
            }
        }
        if (!group) continue;
        std::vector<NativeReplaySceneStage*> matching;
        for (int n = 0; n < group->count; ++n) {
            auto* stage = GameCameraStageAt(group, nullptr, n);
            if (!stage) break;
            if (!length || !_strnicmp(track_storage::Text(stage->name), prefix.characters, length))
                matching.push_back(stage);
        }
        if (matching.empty()) continue;
        if (++choice >= int(matching.size())) choice = 0;
        auto* stage = matching[choice];
        // The animation stage extends the common NativeReplaySceneStage prefix.
        float duration;
        std::memcpy(&duration, reinterpret_cast<const unsigned char*>(stage)+0x114, sizeof(duration));
        if (!(duration >= 0 && duration < storage.frameCount)) continue;
        const auto last = (std::min)(storage.frameCount-1, int(5 + double(duration)*10));
        auto intro = replay_highlights::interval(storage, i, 5, last);
        intro.cameraStage = stage;
        steps.insert(steps.begin(), intro);
    }
}

void ReportReplayIntervals(const ReplaySceneLifecycle& scene, NativeReplayStorage& storage) {
    using File = std::unique_ptr<std::FILE, decltype(&std::fclose)>;
    File out(std::fopen("intervals.txt", "wt"), std::fclose);
    if (!out) return;
    const auto players = (std::min)(storage.playerCount, int(lrc_score_players::getActivePlayerCount()));
    const auto cameras = (std::min)(players, 5);
    std::vector<ReplayCameraProbe> probes(cameras);
    for (int i = 0; i < players; ++i) std::fprintf(out.get(), "ds%d\tfds%d\t", i, i);
    for (int i = 1; i <= scene.steps.count; ++i) std::fprintf(out.get(), "i%d\t", i);
    for (int i = 1; i <= cameras; ++i) std::fprintf(out.get(), "camID%d%c", i, i == cameras ? '\n' : '\t');
    for (int f = 0; f < storage.frameCount; ++f) {
        for (int i = 0; i < players; ++i) {
            const auto v = replay_highlights::sample(storage, f, i);
            std::fprintf(out.get(), "%.3f\t%.3f\t", v.score, v.activity);
        }
        for (int i = 0; i < scene.steps.count; ++i) {
            const auto& step = scene.steps.entries[i];
            std::fprintf(out.get(), "%d\t", f >= step.firstFrame && f <= step.pastEndFrame ? 11 : 0);
        }
        for (int i = 0; i < cameras; ++i) {
            auto* player = lrc_score_players::getActivePlayer(i);
            auto* car = player ? player->getSelectedCar() : nullptr;
            auto* vehicle = car ? car->resource.vehicle : nullptr;
            if (!vehicle && car && car->equipment) vehicle = car->equipment->resource.vehicle;
            int id = -1;
            if (vehicle && scene.catalog && probes[i].value) {
                const auto* data = ScoreReplayServices::Required().SampleFromStorage(
                    &storage, f, vehicle, vehicle->replayParameter);
                id = track_catalog::cameraIdentifier(scene.catalog, nullptr, probes[i].value, &data->position, 1);
            }
            std::fprintf(out.get(), "%d%c", id, i+1 == cameras ? '\n' : '\t');
        }
    }
}

void PrepareSmartReplay(ReplaySceneLifecycle& scene, NativeReplaySceneGate& gate, NativeReplayStorage& storage) {
    using namespace replay_highlights;
    if (scene.catalog) {
        scene.preview = CreateNewGamePreviewPosition();
        bindRaceCameraGate(scene.catalog, nullptr, &gate);
    }
    scene.steps.release();
    if (storage.frameCount <= 0 || !storage.frameIndex.entries || storage.frameIndex.count < storage.frameCount) return;
    const auto* playerData = storage.playerWriter;
    const bool haveSamples = storage.playerCount > 0 && playerData && playerData->data &&
        std::int64_t(storage.frameCount)*storage.playerCount*8 <= playerData->length;
    std::vector<Step> selected;
    if (!CanShowSmartReplay() || !haveSamples) {
        auto full = interval(storage, scene.racer, 0, storage.frameCount-1);
        full.presentationStart = full.playbackStart;
        full.timestamp = full.playbackEnd;
        selected.push_back(full);
    } else {
        const float delay = ReplayJeepDelay();
        const int first = delay > 0 && delay < storage.frameCount ? int(double(delay)*10) : 0;
        const Settings settings{(std::min)(first, storage.frameCount-1), raceHistoryCapacity,
            int(double(raceSamplePeriod)*10), raceSampleCount, int(double(raceReplayScale)*10), raceReplayRange};
        for (int i = 0; i < storage.playerCount; ++i) {
            if (auto* vehicle = RecordedVehicle(storage, i))
                addPlayerSteps(selected, storage, i, settings, CameraCuts(scene.catalog, storage, *vehicle));
        }
        selectHighlights(selected, storage, scene.racer, settings);
        if (raceReplayReady && delay >= 2.0f) PrependReplayCameras(selected, storage, gate);
        setPresentationTimes(selected);
    }
    for (const auto& step : selected) scene.steps.append(step);
    if (haveSamples && raceReplayClock != 0.0f && !std::isnan(raceReplayClock))
        ReportReplayIntervals(scene, storage);
}

bool StartPlayback(ReplaySceneLifecycle& scene, NativeReplayStorage& storage) {
    raceStopRequested = 0;
    OrdinaryReplayPosition position{scene.frame, scene.eventCursor, scene.lookaheadCursor,
        scene.interpolation, raceReplay.get<float, 0x9c>(), raceReplay.get<float, 0xa0>()};
    if (storage.frameCount <= 0 || !RewindOrdinaryReplayPosition(storage, position)) {
        LeaveReplay();
        return false;
    }
    scene.wrapped = nullptr;
    auto& clock = GameReplayLuaServices::Required().state;
    savedTimeScale = clock.timeScale;
    clock.paused = 0;
    clock.timeScale = 1.f;
    scene.trickTime = scene.secondTrickTime = -1.f;
    scene.interpolation = 0.f;
    ModeOwnerCall00510d50();
    if (!raceReplayPlayback && !raceSuppressProgress)
        LoadGameMenu("resources/gui/scripts/race/replay.gui");
    raceReplayPlayback = 1;
    scene.racer = lrc_score_players::getLocalActiveIndex();
    auto& gate = *NativeGameCameraGate();
    for (int i = 0; i < gate.groupCount; ++i)
        SelectFirstCameraStage(gate.groups[i], nullptr, replayCameraMask);
    auto* car = RecordedVehicle(storage, scene.racer);
    BindRaceCameraController(&GameProcessCameraGate::Required().Backing(), nullptr,
        car ? &car->controller : nullptr, 0);
    scene.firstSelection = scene.secondSelection = -1;
    scene.catalog = GamePhysicalCameraCatalog();
    scene.cutscene = nullptr;
    if (raceSmartMode) PrepareSmartReplay(scene, gate, storage);
    ResetReplayScene(scene.activation);
    input::EnableGuiShortcutSet(scene.shortcuts, GameInputShortcutServices::Required().runtime);
    scene.savedPerspective = racePerspectiveScale;
    AdjustReplayCollisionGeometry(true);
    scene.duration = 0.f;
    ConfigureReplayLog();
    LrcLog("[REPLAY] Playback started: %d frames, %d events, %d players, smart=%d, intervals=%d\n",
        storage.frameCount, storage.eventCount, storage.playerCount, int(raceSmartMode), scene.steps.count);
    return true;
}
} // namespace

void __fastcall StopGameReplayPlayback(std::uint8_t resume) {
    auto* storage = raceReplay.get<NativeReplayStorage*, 0x94>();
    if (!raceReplayPlayback || GameCurrentScene() != &OrdinaryReplayScene()) return;
    if (storage && !raceSmartMode && resume && CanShowSmartReplay()) {
        auto& scene = raceReplay.get<ReplaySceneLifecycle, 0x20>();
        ReleasePlaybackState(scene);
        raceSmartMode = 1;
        if (!StartPlayback(scene, *storage)) appliedScene = nullptr;
        return;
    }
    raceReplayPlayback = 0;
    InvokeGameMenuFunction("deleteNodes");
    ClearGameMenu();
    LeaveReplay();
}

extern "C" void __fastcall ReplayOrdinaryActivate(NativeReplaySceneActivation* scene) {
    auto* storage = raceReplay.get<NativeReplayStorage*, 0x94>();
    if (!IsOrdinaryReplayScene(scene) || GameCurrentScene() != scene) return;
    if (!storage || !CanPlayRecordedRace(*storage)) {
        FinishGameRace(0);
        return;
    }
    if (!StartPlayback(*reinterpret_cast<ReplaySceneLifecycle*>(scene), *storage)) return;
    appliedScene = scene;
    RememberReplayCameraBodyMode(ActiveReplayGroup(*NativeGameCameraGate()));
}

extern "C" void __fastcall ReplayOrdinaryDeactivate(NativeReplaySceneActivation* scene) {
    if (scene != appliedScene) return;
    appliedScene = nullptr;
    StopActiveReplayCamera(*NativeGameCameraGate());
    ReleasePlaybackState(*reinterpret_cast<ReplaySceneLifecycle*>(scene));
}

extern "C" std::uint8_t __fastcall ReplayOrdinaryKeyboard(NativeReplaySceneActivation* scene, void*,
    std::int32_t key, std::uint32_t down, events::EventRecord* event) {
    if (!IsOrdinaryReplayScene(scene) || GameCurrentScene() != scene || !event) return 0;
    auto& state = *reinterpret_cast<ReplaySceneLifecycle*>(scene);
    auto& runtime = GameInputShortcutServices::Required().runtime;
    const auto& inputEvent = *reinterpret_cast<const input::InputEvent*>(event);
    const ShortcutReference shortcut{*runtime.names, input::FindGuiShortcut(inputEvent, runtime)};
    if (shortcut.Matches(state.classes[Exit])) {
        StopGameReplayPlayback(PlaybackSceneActive());
        return 1;
    }
    if (shortcut.Matches(state.classes[NextRacer])) SelectReplayRacer(*NativeGameCameraGate(), 1);
    else if (shortcut.Matches(state.classes[PreviousRacer])) SelectReplayRacer(*NativeGameCameraGate(), -1);
    else if (shortcut.Matches(state.classes[NextCamera])) SelectReplayCamera(*NativeGameCameraGate(), true);
    else if (shortcut.Matches(state.classes[PreviousCamera])) SelectReplayCamera(*NativeGameCameraGate(), false);
    else if (shortcut.Matches(state.classes[Fly]))
        state.wrapped = state.wrapped ? nullptr : FindGameScene("flymode");

    auto* wrapped = ReplayCameraDelegate(*scene);
    return wrapped ? GameExtendedSceneDispatch(*wrapped).key(wrapped, key, down, event) : 0;
}
}
