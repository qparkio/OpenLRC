#include <cstdio>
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
NativeNewGamePreviewPosition** previewScratchPositionCell;
using PreviewControllerCompare = std::int32_t (__fastcall*)(
    NativePreviewCameraController* const*, NativePreviewCameraController* const*);
std::int32_t __fastcall previewControllerCompare(NativePreviewCameraController* const* left,
    NativePreviewCameraController* const* right) {
    const auto rightPriority = (*right)->methods->priority(*right);
    const auto leftPriority = (*left)->methods->priority(*left);
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(rightPriority) -
                                    static_cast<std::uint32_t>(leftPriority));
}
int compareControllerRecords(void* context, const void* left, const void* right) {
    return (*static_cast<PreviewControllerCompare*>(context))(
        static_cast<NativePreviewCameraController* const*>(left),
        static_cast<NativePreviewCameraController* const*>(right));
}
void __fastcall previewSortControllers(NativePreviewCameraController** records, std::int32_t count,
    std::uint32_t stride, PreviewControllerCompare compare) {
    foundation::SortRecords(records, count, stride, compareControllerRecords, &compare);
}
std::int32_t __fastcall previewInsertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at,
    std::int32_t added, std::int32_t bytes, const void* values, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator, at, added, bytes, values, growth);
}
float __cdecl previewAtanFloat(float value) {
    return math::AtanFloat(GameCarViewerServices::Required().math, value);
}
void* __cdecl previewCopyBytes(void* destination, const void* source, std::uint32_t bytes) {
    return std::memcpy(destination, source, bytes);
}
alignas(8) const double previewProjectionOne = 1.0; //008fc688
__declspec(naked) float __stdcall previewAtanScale(float) {
    __asm {
        fld qword ptr [previewProjectionOne]
        fdiv dword ptr [esp + 4]
        sub esp, 4
        fstp dword ptr [esp]
        call previewAtanFloat
        add esp, 4
        ret 4
    }
}
#include "GameNewGamePreviewMath.inc"
}
GameNewGamePreviewServices::GameNewGamePreviewServices(NativeNewGamePreviewState state,
    GameFoundationBridge& foundation) noexcept : state(state), foundation(foundation) {}
GameNewGamePreviewServices::~GameNewGamePreviewServices() { Deactivate(); }
void GameNewGamePreviewServices::Activate() {
    if (activePreview && activePreview != this) throw std::logic_error("New game preview already composed");
    activePreview = this;
    previewScratchPositionCell = &state.cameraScratchPosition;
}
void GameNewGamePreviewServices::Deactivate() noexcept {
    if (activePreview != this) return;
    activePreview = nullptr;
    previewScratchPositionCell = nullptr;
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
    GameNewGamePreviewServices::Required().state.cameraScratchPosition = position;
    NativeScoreVector cameraPosition;
    float orientation[4];
    const auto result = previewDispatch(object, nullptr, position, deltaTime, name,
                                       &cameraPosition, orientation, scale);
    if (!static_cast<std::uint8_t>(result)) return 0;
    previewPoseMatrix(&cameraPosition, orientation, transform);
    return 1;
}
void AdvanceNewGamePreview(float deltaTime) {
    auto& state = GameNewGamePreviewServices::Required().state;
    if (!state.object || !state.position) return;
    if (state.carSelect) { AdvanceCarViewer(deltaTime); return; }
    advancePreviewPosition(&state.current, &state.destination, deltaTime, state.movementSpeed);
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
    projection.projectionHalfFov = previewAtanScale(state.cameraScale);
    return 1;
}
void JumpCarViewerToDestination() {
    auto* viewer = GameNewGamePreviewServices::Required().state.carViewer;
    if (viewer) std::memcpy(&viewer->current, &viewer->destination, 12);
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
        auto character = lrc_score_players::SelectedCharacter();
        float stored;
        __asm {
            fild character
            fstp stored
        }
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
