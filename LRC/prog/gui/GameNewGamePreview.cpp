#include "game/ScoreAffineTransform.h"
#include <algorithm>
#include <climits>
#include "GameNewGamePreview.h"
#include "GameCarViewer.h"
#include "game/GameTrackStorage.h"
#include "game/PlayerTab.h"
#include "recovery/foundation_sort.h"
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
GameNewGamePreviewServices* activePreview = nullptr;
using Controller = NativePreviewCameraController;
using Controllers = ScoreNativeTable<Controller*>;

int compareControllers(void*, const void* left, const void* right) {
    auto* a = *static_cast<Controller* const*>(left);
    auto* b = *static_cast<Controller* const*>(right);
    const auto second = b->methods->priority(b);
    const auto first = a->methods->priority(a);
    return int(unsigned(second) - unsigned(first));
}

void appendControllers(Controllers& table, const Controllers& extra) {
    if (extra.count <= 0) return;
    if (!extra.entries || extra.count > INT_MAX / int(sizeof(Controller*)) - 15 - table.count)
        throw std::length_error("Invalid preview camera list");
    const int required = table.count + extra.count;
    if (required > table.capacity) {
        const auto capacity = (required + 15) & ~15;
        auto* allocator = table.allocator;
        auto** entries = static_cast<Controller**>(allocator->methods->reallocate(
            allocator, table.entries, capacity * sizeof(Controller*)));
        if (!entries) {
            const int at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, allocator, table.count, extra.count,
                sizeof(Controller*), extra.entries, 16);
            if (at < 0) throw std::bad_alloc();
            return;
        }
        table.entries = entries;
        table.capacity = allocator->methods->blockSize(allocator, entries) / sizeof(Controller*);
    }
    std::copy_n(extra.entries, extra.count, table.entries + table.count);
    table.count = required;
}

Controller* chooseController(NativeNewGamePreviewPosition& position) {
    const auto& list = position.controllers;
    if (!list.count) return nullptr;

    // Keep an active camera on equal priority. An unavailable higher-priority
    // candidate must not interrupt a still-valid transition.
    auto* first = list.entries[0];
    auto* current = position.selected;
    bool higher = !current;
    if (current) {
        const auto priority = first->methods->priority(first);
        higher = priority > current->methods->priority(current);
    }
    if (higher && first->methods->available(first)) return first;
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == current && current->methods->available(current)) return current;
    for (int i = 0; i < list.count; ++i) {
        auto* controller = list.entries[i];
        if (controller->methods->available(controller)) return controller;
    }
    return nullptr;
}

void advancePreviewPosition(NativeScoreVector& current, const NativeScoreVector& destination,
        float deltaTime, float speed) {
    const double limit = double(speed)*deltaTime;
    const auto advance = [&](float from, float to) {
        const double delta = double(to) - from;
        return float(from + (delta > limit ? limit : (delta < -limit ? -limit : delta)));
    };
    current = {advance(current.x, destination.x), advance(current.y, destination.y),
               advance(current.z, destination.z)};
}
}
GameNewGamePreviewServices::GameNewGamePreviewServices(NativeNewGamePreviewState state,
    GameFoundationBridge& foundation) noexcept : state(state), foundation(foundation) {}
GameNewGamePreviewServices::~GameNewGamePreviewServices() { Deactivate(); }
void GameNewGamePreviewServices::Activate() {
    if (activePreview && activePreview != this) throw std::logic_error("New game preview already composed");
    activePreview = this;
}
void GameNewGamePreviewServices::Deactivate() noexcept {
    if (activePreview != this) return;
    activePreview = nullptr;
}
GameNewGamePreviewServices& GameNewGamePreviewServices::Required() {
    if (!activePreview) throw std::logic_error("New game preview services are not active");
    return *activePreview;
}
void InitializeNewGamePreviewStatics() {
    auto& state = GameNewGamePreviewServices::Required().state;
    state.initializationWords[0] = 0;
    state.initializationWords[1] = 1;
    for (std::uint32_t i = 0; i != 25; ++i) state.initializationWords[i + 2] = 100 + i;
    auto& text = state.menu;
    text = {0, 0, nullptr, lrc_score_host::stringAllocator};
    try {
        if (!text.allocator) {
            auto* allocator = GameNewGamePreviewServices::Required().foundation.RequiredStringAllocator();
            if (allocator != text.allocator) {
                if (text.characters) {
                    auto* replacement = static_cast<char*>(allocator->methods->allocate(allocator, text.count));
                    const auto capacity = allocator->methods->blockSize(allocator, replacement);
                    if (replacement) {
                        std::memcpy(replacement, text.characters, text.count);
                        if (text.characters) text.allocator->methods->release(text.allocator, text.characters);
                        text.allocator = allocator;
                        text.characters = replacement;
                        text.capacity = capacity;
                    }
                } else text.allocator = allocator;
            }
        }
    } catch (...) { track_storage::Release(text); throw; }
    std::atexit(ReleaseNewGamePreviewStaticMenu);
    std::memset(&state.current, 0, sizeof(state.current));
    std::memset(&state.destination, 0, sizeof(state.destination));
}
void ReleaseNewGamePreviewStaticMenu() {
    track_storage::Release(GameNewGamePreviewServices::Required().state.menu);
}
NativeNewGamePreviewObject* GamePhysicalCameraCatalog() {
    return GameNewGamePreviewServices::Required().state.worldObject; //004b5878
}
NativeNewGamePreviewPosition* CreateNewGamePreviewPosition() {
    auto& owner=GameNewGamePreviewServices::Required();
    auto* memory=owner.foundation.RequiredScoreAllocator();
    auto* value=static_cast<NativeNewGamePreviewPosition*>(memory->methods->allocate(memory,0x20));
    if (!value) return nullptr;
    ::new(value) NativeNewGamePreviewPosition;
    value->controllers.initialize(lrc_score_host::scoreAllocator); //capture current009b6a30 after getter
    value->selected=nullptr;
    value->value.x=value->value.y=value->value.z=0.0f;
    return value;
}
void InitializeNewGamePreview() {
    auto& state=GameNewGamePreviewServices::Required().state;
    state.object=GamePhysicalCameraCatalog();
    state.position=state.object?CreateNewGamePreviewPosition():nullptr;
    state.cameraAvailable=0;
    auto* words=reinterpret_cast<unsigned char*>(&state.cameraTransform);
    const std::uint32_t zero=0,one=0x3f800000u;
    for (std::int32_t index=0;index<12;++index) std::memcpy(words+index*4,&zero,4);
    std::memcpy(words+8*4,&one,4);
    std::memcpy(words+4*4,&one,4);
    std::memcpy(words,&one,4);
    state.cameraScale=1.3f; //native word3fa66666
    state.carSelect=0;
    state.current.x=state.current.y=state.current.z=0.0f;
    state.destination.x=state.destination.y=state.destination.z=0.0f;
    SetNewGamePreviewMenu("origin"); //immutable original literal009d73d8
}
void DeleteNewGamePreviewPosition(NativeNewGamePreviewPosition* position, std::uint8_t flags) {
    if (position->controllers.entries)
        position->controllers.allocator->methods->release(position->controllers.allocator,
                                                        position->controllers.entries);
    if (flags & 1) GameNewGamePreviewServices::Required().foundation.ReleaseAnyMemory(position);
}
void ShutdownNewGamePreview() {
    auto& state = GameNewGamePreviewServices::Required().state;
    if (state.object && state.position) DeleteNewGamePreviewPosition(state.position, 1);
    state.object = nullptr;
    state.position = nullptr;
}
void RenderNewGamePreview() {
    // All three native instructions are present in the export: both branches
    // end at00536e69 RET. The object cell is still read by the native CMP.
    auto& object = GameNewGamePreviewServices::Required().state.object;
    (void)*static_cast<NativeNewGamePreviewObject* volatile*>(&object);
}
std::uint32_t __fastcall EvaluateNewGamePreviewCamera(NativeNewGamePreviewObject* object, void*,
    NativeNewGamePreviewPosition* position, float deltaTime, const char* name,
    NativeScoreTransform* transform, float* scale) {
    if (!object || !position || !transform || !scale) return 0;
    auto& scratch = GameNewGamePreviewServices::Required().state.cameraScratchPosition;
    scratch = position;
    auto& list = position->controllers;
    list.count = 0;
    for (int i = 0; i < object->count; ++i) {
        const auto& record = object->entries[i];
        if (record.type == 3 && !_stricmp(track_storage::Text(record.name), name ? name : ""))
            appendControllers(list, record.controllers);
    }
    if (list.count > 1)
        foundation::SortRecords(list.entries, list.count, sizeof(Controller*), compareControllers);
    scratch = position;
    auto* controller = chooseController(*position);
    scratch = position;
    if (!controller) {
        position->selected = nullptr;
        return 0;
    }
    if (position->selected != controller) controller->methods->reset(controller);
    position->selected = controller;
    NativeScoreVector center{};
    float q[4]{};
    controller->methods->evaluate(controller, deltaTime, &position->value, &center, q, scale);
    *transform = QuaternionTransform(center, q[0], q[1], q[2], q[3]);
    return 1;
}
void AdvanceNewGamePreview(float deltaTime) {
    auto& state = GameNewGamePreviewServices::Required().state;
    if (!state.object || !state.position) return;
    if (state.carSelect) { AdvanceCarViewer(deltaTime); return; }
    advancePreviewPosition(state.current, state.destination, deltaTime, state.movementSpeed);
    std::memcpy(&state.position->value, &state.current, 12); //006f15d8
    const auto* name = state.menu.characters && state.menu.count > 0 ? state.menu.characters : "";
    state.cameraAvailable = static_cast<std::uint8_t>(EvaluateNewGamePreviewCamera(
        state.object, nullptr, state.position, deltaTime, name, &state.cameraTransform, &state.cameraScale));
}
std::uint32_t __fastcall GetNewGamePreviewTransform(NativeScoreTransform* result) {
    auto& state = GameNewGamePreviewServices::Required().state;
    if (state.carSelect) { GetCarViewerTransform(result); return 1; }
    if (!state.cameraAvailable) return 0;
    std::memcpy(result, &state.cameraTransform, sizeof(*result));
    auto& projection = GameCarViewerServices::Required().state;
    std::memcpy(&projection.perspectiveScale, &state.cameraScale, 4);
    projection.projectionHalfFov = math::AtanFloat(GameCarViewerServices::Required().math,
        float(1.0 / state.cameraScale));
    return 1;
}
void JumpCarViewerToDestination() {
    auto* viewer = GameNewGamePreviewServices::Required().state.carViewer;
    if (viewer) viewer->targetAngles = viewer->originAngles;
}
void __fastcall SetNewGamePreviewPosition(const NativeScoreVector* value, std::uint8_t setDestination) {
    auto& state = GameNewGamePreviewServices::Required().state;
    if (!state.object || !state.position) return;
    std::memcpy(&state.current, value, 12);
    std::memcpy(&state.position->value, &state.current, 12); //006f15d8
    if (setDestination) std::memcpy(&state.destination, value, 12);
}
void __fastcall SetNewGamePreviewDestination(const NativeScoreVector* value) {
    auto& state = GameNewGamePreviewServices::Required().state;
    if (!state.object || !state.position) return;
    std::memcpy(&state.destination, value, 12);
}
void SetNewGamePreviewMenu(const char* name) {
    auto& state = GameNewGamePreviewServices::Required().state;
    if (!state.object || !state.position) return;
    lrc_score_host::assignString(&state.menu, name);
    const auto previousCarSelect = state.carSelect;
    state.carSelect = _stricmp(track_storage::Text(state.menu), "CarSelect") == 0;
    if (_stricmp(track_storage::Text(state.menu), "Statistics") == 0) {
        const float stored = float(lrc_score_players::SelectedCharacter());
        if (state.object && state.position) {
            state.current.x = stored;
            state.current.y = state.current.z = 0.0f;
            std::memcpy(&state.position->value, &state.current, 12); //006f15d8, raw words
            state.destination.x = stored;
            state.destination.y = state.destination.z = 0.0f;
        }
    }
    if (!previousCarSelect && state.carSelect) JumpCarViewerToDestination();
}
}
