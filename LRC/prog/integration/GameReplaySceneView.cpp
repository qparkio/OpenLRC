#include "GameReplaySceneView.h"

#include "GameCameraSelection.h"
#include "GameCurrentScene.h"
#include "GameState.h"
#include "GameRaceReplayLifecycle.h"
#include "GameReplayOrdinaryScene.h"
#include "GameReplaySceneTable.h"
#include "GameTrackCamera.h"
#include "GameProcessGui.h"
#include "GameProcessGuiDrawing.h"
#include "game/GameRendererRoutines.h"
#include "lifted/Lifted_race.h"
#include "GameTrackCameraSelection.h"

#include <cmath>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
template<class T>
T ReadReplaySceneField(const NativeReplaySceneActivation& scene, std::size_t offset) {
    T value;
    const auto address = reinterpret_cast<std::uintptr_t>(&scene) + offset;
    std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
    return value;
}

NativeReplaySceneActivation* WrappedReplayScene(const NativeReplaySceneActivation& scene) {
    return ReadReplaySceneField<NativeReplaySceneActivation*>(scene, 0x24);
}

NativeReplayStorage& ReplayStorage(const NativeReplayState& state) {
    if (!state.storage)
        throw std::logic_error("Replay scene requires active replay storage");
    return *state.storage;
}

NativeScoreVehicle* RecordedSmartCameraPlayer(std::int32_t index) {
    auto& storage = ReplayStorage(ScoreReplayServices::Required().NativeState());
    if (index < 0)
        return storage.negativeVehicle;
    if (!storage.registeredVehicles.entries || index >= storage.registeredVehicles.count)
        throw std::logic_error("Smart replay camera player is outside the recording");
    return storage.registeredVehicles.entries[index];
}

void WriteReplayCameraStage(NativeReplaySceneStage& stage, NativeScoreTransform* output) {
    auto* animation = reinterpret_cast<NativeTrackCameraAnimation*>(&stage);
    if (!animation->methods || !animation->methods->transform)
        throw std::logic_error("Replay camera stage requires its native transform writer");
    alignas(std::uint32_t) std::byte scratch[0x8c];
    animation->methods->transform(animation, scratch, output);
}

bool ReadSmartReplayCatalogCamera(const NativeReplaySceneActivation& scene,
                                  std::int32_t playerIndex, NativeScoreTransform* output) {
    auto* position = ReadReplaySceneField<NativeNewGamePreviewPosition*>(scene, 0x68);
    if (!position)
        return false;
    auto* catalog = ReadReplaySceneField<NativeNewGamePreviewObject*>(scene, 0x64);
    auto* player = RecordedSmartCameraPlayer(playerIndex);
    if (!catalog || !player)
        throw std::logic_error("Smart replay requires the recorded camera player and track catalog");

    NativeScoreVector reference;
    ReplayVehicleRoadPosition(&reference, player, static_cast<std::int32_t>(player->replayParameter));
    track_catalog::bindTrackCameraPlayer(catalog, nullptr, &player->controller);
    NativeScoreVector eye;
    float rotation[4], perspective;
    if (!track_catalog::sampleCatalogCamera(
            catalog, nullptr, position, 0.0f, &reference, &eye, rotation, &perspective))
        return false;
    track_catalog::catalogTransform(&eye, rotation, output);
    racePerspectiveScale = perspective;
    raceProjection.get<float, 0x4>() = std::atan(1.0f / perspective);
    return true;
}

bool ReadSmartReplayCamera(const NativeReplaySceneActivation& scene,
                           const ScoreNativeTable<NativeReplaySmartStep>& sequence,
                           NativeScoreTransform* output) {
    if (sequence.count == 0)
        return false;
    const auto index = ReadReplaySceneField<std::int32_t>(scene, 0x60);
    if (!sequence.entries || index < 0 || index >= sequence.count)
        throw std::logic_error("Smart replay camera interval is outside the sequence");
    const auto& step = sequence.entries[index];
    if (!step.cameraStage)
        return ReadSmartReplayCatalogCamera(scene, step.playerIndex, output);

    auto& gate = *NativeGameCameraGate();
    if (CurrentGameCameraStage(&gate) != step.cameraStage &&
        !SelectSmartReplayRecordedCamera(gate, RecordedSmartCameraPlayer(step.playerIndex), step.cameraStage))
        throw std::logic_error("Smart replay camera stage is absent from its recorded player's gate group");
    WriteReplayCameraStage(*step.cameraStage, output);
    return true;
}

void DrawReplayPlayerNames() {
    DrawRaceDriverLabels(true);
}

void DrawEmptyReplay() {
    auto& drawing = GameProcessGui::Required().Drawing();
    struct Frame {
        GameProcessGuiDrawing& drawing;
        bool started;
        ~Frame() noexcept(false) { if (started) drawing.End(); }
    } frame{drawing, !gui::GetGuiRendererActive(drawing.Parameters())};
    if (frame.started) drawing.Begin(640, 480);
    if (!drawing.Fonts().selected) return;

    constexpr char message[] = "NO DATA";
    const auto& clip = gui::GetGuiClipRectangle(drawing.Parameters());
    const auto& bounds = gui::MeasureGuiText(drawing.Measurement(), message, -1);
    auto& text = drawing.TextDrawing();
    const auto previousCursor = text.cursor;
    const auto previousColor = text.draw.color;
    text.cursor = {(clip.left + clip.right - (bounds.right - bounds.left)) * 0.5f,
                   clip.top + (clip.bottom - clip.top) * (2.0f / 3.0f)};
    gui::SetGuiDrawColor(text.draw, 0x32640000u);
    gui::DrawGuiText(text, drawing.TextBindings(), message, -1);
    text.cursor = previousCursor;
    gui::SetGuiDrawColor(text.draw, previousColor);
}
}

const char* __fastcall ReplaySceneName00504AD8(NativeReplaySceneActivation*) {
    return "smart_replay";
}

std::uint8_t __fastcall ReplaySceneMouse00504AE0(NativeReplaySceneActivation* scene, void*,
    float x, float y, std::uint32_t buttons, std::uint32_t previousButtons,
    events::EventRecord* event) {
    auto* wrapped = WrappedReplayScene(*scene);
    if (!wrapped)
        return 0;
    return GameExtendedSceneDispatch(*wrapped).mouse(wrapped, x, y, buttons, previousButtons, event);
}

void __fastcall UpdateReplayScene00509D94(NativeReplaySceneActivation* scene) {
    if (ReadReplaySceneField<std::int32_t>(*scene, 0x40) == -1 ||
        ReadReplaySceneField<std::int32_t>(*scene, 0x44) == -1)
        return;

    const auto& replay = ScoreReplayServices::Required().NativeState();
    if (!ReplayStorage(replay).playerWriter)
        throw std::logic_error("Active replay scene requires its player writer");
}

void __fastcall RenderReplaySceneOverlay00509C74(NativeReplaySceneActivation*) {
    const auto& replay = ScoreReplayServices::Required().NativeState();
    if (!replay.playback)
        return;
    if (GameRaceReplayLifecycleServices::Required().state.configuration.showPlayerNames)
        DrawReplayPlayerNames();

    if (ReplayStorage(replay).frameCount != 0) {
        const auto& lua = GameReplayLuaServices::Required().state;
        if (!lua.smartMode || lua.smartSequence.count != 0)
            return;
    }
    DrawEmptyReplay();
}

std::uint32_t __fastcall ReadOrdinaryReplaySceneCamera00509994(
    NativeReplaySceneActivation* scene, void*, NativeScoreTransform* output) {
    auto* wrapped = WrappedReplayScene(*scene);
    if (wrapped)
        return GameExtendedSceneDispatch(*wrapped).getCamera(wrapped, output);

    const auto& lua = GameReplayLuaServices::Required().state;
    if (lua.smartMode && ReadSmartReplayCamera(*scene, lua.smartSequence, output))
        return 1;

    if (!CurrentGameCameraStage(NativeGameCameraGate()))
        return 0;

    auto* stage = CurrentGameCameraStage(NativeGameCameraGate());
    if (!stage)
        throw std::logic_error("Replay camera gate changed during stage dispatch");
    WriteReplayCameraStage(*stage, output);
    return 1;
}

std::uint8_t __fastcall ReplaySceneShowCursor00504B08(NativeReplaySceneActivation* scene) {
    auto* wrapped = WrappedReplayScene(*scene);
    if (!wrapped)
        return 1;
    return GameExtendedSceneDispatch(*wrapped).showCursor(wrapped);
}

std::uint32_t __fastcall ReplaySceneFlag00504B1C(NativeReplaySceneActivation* scene) {
    auto* wrapped = WrappedReplayScene(*scene);
    if (!wrapped)
        return 0;
    // Original PhysicalScene and MenuScene supply the extended +34 slot.
    const auto& methods = *reinterpret_cast<const NativeExtendedReplaySceneMethods*>(wrapped->methods);
    return methods.flag34(wrapped);
}
}
