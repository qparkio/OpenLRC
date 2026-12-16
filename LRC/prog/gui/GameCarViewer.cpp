#include "GameCarViewer.h"
#include "integration/GameLuaStrings.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameCarViewerServices* activeViewer;
// These addresses alias the canonical cells, rather than containing a second
// camera or copies of Engine projection values.
NativeCarViewerOrbit** viewerCell;
float* psiMinimumCell;
float* psiMaximumCell;
float* perspectiveScaleCell;
float* projectionHalfFovCell;
NativeScoreVector* __fastcall viewerIniPoint3(foundation::IniReader* ini, void*,
    NativeScoreVector* result, const char* key, const NativeScoreVector* fallback) {
    const auto value = ini->GetPoint3(key, {fallback->x, fallback->y, fallback->z});
    result->x = value.x; result->y = value.y; result->z = value.z;
    return result;
}
float* __fastcall viewerIniPoint2(foundation::IniReader* ini, void*,
    float* result, const char* key, const float* fallback) {
    const auto value = ini->GetPoint2(key, {fallback[0], fallback[1]});
    result[0] = value.x; result[1] = value.y;
    return result;
}
double __cdecl viewerTanDouble(double value) {
    return math::TanDouble(GameCarViewerServices::Required().math, value);
}
#include "GameCarViewerMath.inc"
#include "GameCarViewerDebugMath.inc"
void rawCopy(NativeScoreVector& destination, const NativeScoreVector& source) {
    std::memcpy(&destination, &source, sizeof(source));
}
void setLimits(float* destination, const float* source) {
    std::memcpy(destination, source, 8);
}
}
GameCarViewerServices::GameCarViewerServices(NativeCarViewerState state,
    GameFoundationBridge& foundation, GameIniFiles& files, math::MathDispatchProvider& math,
    gui::ScreenLog& screenLog) noexcept
    : state(state), foundation(foundation), files(files), math(math), screenLog(screenLog) {}
GameCarViewerServices::~GameCarViewerServices() { Deactivate(); }
void GameCarViewerServices::Activate() {
    if (activeViewer && activeViewer != this) throw std::logic_error("Car viewer already composed");
    activeViewer = this;
    viewerCell = &state.owner;
    psiMinimumCell = &state.psiMinimumSentinel;
    psiMaximumCell = &state.psiMaximumSentinel;
    perspectiveScaleCell = &state.perspectiveScale;
    projectionHalfFovCell = &state.projectionHalfFov;
}
void GameCarViewerServices::Deactivate() noexcept {
    if (activeViewer != this) return;
    activeViewer = nullptr;
    viewerCell = nullptr; psiMinimumCell = psiMaximumCell = nullptr;
    perspectiveScaleCell = projectionHalfFovCell = nullptr;
}
GameCarViewerServices& GameCarViewerServices::Required() {
    if (!activeViewer) throw std::logic_error("Car viewer owner is required");
    return *activeViewer;
}
void InitializeCarViewerStatics() {
    auto& state = GameCarViewerServices::Required().state;
    state.initializationWords[0] = 0;
    state.initializationWords[1] = 1;
    for (std::uint32_t i = 0; i != 25; ++i) state.initializationWords[i + 2] = 100 + i;
    std::memset(&state.psiMinimumSentinel, 0, 4);
    std::memset(&state.psiMaximumSentinel, 0, 4);
    state.staticWord = 0;
}
std::uint32_t __fastcall CarViewerScreenLogCallback(std::uint32_t event, gui::ScreenLogEntry* entry) {
    if (!event) return 1;
    if (event != 1) return 0;
    auto& owner = GameCarViewerServices::Required();
    if (!owner.state.owner) {
        foundation::AssignStringStorage(entry->text, *entry->textAllocator, "no camera");
    } else {
        double values[3];
        viewerDebugAngles(&owner.state.owner->angles, values);
        owner.foundation.FormatScreenLogText(*entry, "pos = %.f, %.f, %.f",
            {reinterpret_cast<const unsigned char*>(values)});
    }
    return 1;
}
void ToggleCarViewerDebug() {
    auto& owner = GameCarViewerServices::Required();
    owner.state.debugEnabled = !owner.state.debugEnabled;
    if (owner.state.debugEnabled)
        owner.screenLog.Append("", reinterpret_cast<std::uint32_t>(&CarViewerScreenLogCallback),
                               0, 0xffffffffu);
}
void CreateCarViewer() {
    auto& services = GameCarViewerServices::Required();
    GameLuaString temporary;
    if (!temporary.value.allocator) temporary.value.allocator = services.foundation.RequiredStringAllocator();
    foundation::IniReader ini;
    ini.LoadFileAndSelect("resources/game/shop_camera.cfg", "shop_car_pos", services.files);
    auto* memory = services.foundation.ScoreAllocator(); //009b6a30, direct native allocation
    auto* result = static_cast<NativeCarViewerOrbit*>(memory->methods->allocate(memory, 0x108));
    if (result) initializeViewerKernel(result, &ini);
    services.state.owner = result;
}
void DestroyCarViewer() {
    auto& services = GameCarViewerServices::Required();
    if (services.state.owner) {
        services.foundation.ReleaseAnyMemory(services.state.owner);
        services.state.owner = nullptr;
    }
}
void SetCarViewerDestination(const NativeScoreVector* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) rawCopy(self->current, *value);
}
void SetCarViewerPsiLimits(const float* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) setLimits(self->psiLimits, value);
}
void SetCarViewerTetaLimits(const float* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) setLimits(self->tetaLimits, value);
}
void SetCarViewerFovLimits(const float* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) setLimits(self->fovLimits, value);
}
void ChangeCarViewerAngles(const NativeScoreVector* value) {
    (void)GameCarViewerServices::Required(); changeAnglesKernel(value, nullptr);
}
void SetCarViewerLookTo(const NativeScoreVector* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) rawCopy(self->destinationLookTo, *value);
}
void JumpCarViewerAngles() {
    if (auto* self = GameCarViewerServices::Required().state.owner) rawCopy(self->angles, self->current);
}
void GetCarViewerTransform(NativeScoreTransform* result) {
    (void)GameCarViewerServices::Required(); transformKernel(result, nullptr);
}
void AdvanceCarViewer(float time) {
    (void)GameCarViewerServices::Required(); advanceKernel(time);
}
void SetCarViewerVelocityFromTime(float time) {
    (void)GameCarViewerServices::Required(); velocityKernel(time);
}
void SetCarViewerRadius(float value) {
    if (auto* self = GameCarViewerServices::Required().state.owner)
        std::memcpy(&self->destinationRadius, &value, 4);
}
void SetCarViewerOffset(const NativeScoreVector* value, std::uint8_t immediate) {
    if (auto* self = GameCarViewerServices::Required().state.owner) {
        rawCopy(self->destinationOffset, *value);
        if (immediate) {
            rawCopy(self->offset, *value);
            self->offsetVelocity.x = self->offsetVelocity.y = self->offsetVelocity.z = 0.0f;
        }
    }
}
}
