#include "GameSceneFlarePass.h"
#include "GameApplicationSceneLoading.h"
#include "game/GameTrackStorage.h"
#include <stdexcept>
#include <utility>

namespace lrc::game {
namespace {
GameSceneFlareServices* activeFlares;

struct FlareInput : NativeCameraInput {
    foundation::ByteInput* source;
};
void __fastcall readFlareInput(NativeCameraInput* input, void*, void* target, std::int32_t bytes) {
    static_cast<FlareInput*>(input)->source->Read(target, bytes);
}
void __fastcall seekFlareInput(NativeCameraInput* input, void*, std::int32_t bytes) {
    GameApplicationWorldServices::Required().engine.SeekInputRelative(
        *static_cast<FlareInput*>(input)->source, bytes);
}
const NativeCameraInputMethods flareInputMethods{
    0,
    reinterpret_cast<decltype(NativeCameraInputMethods::read)>(&readFlareInput),
    {0, 0, 0},
    reinterpret_cast<decltype(NativeCameraInputMethods::seekRelative)>(&seekFlareInput)};
} // namespace
GameSceneFlareServices::GameSceneFlareServices(NativeGameSceneFlareState state,
                                               GameProcessFoundation& process,
                                               resources::ManagedTextureManager& textures,
                                               GamePortalVisibilityServices& visibility) noexcept
    : state(state), process(process), textures(textures), visibility(visibility) {}
GameSceneFlareServices::~GameSceneFlareServices() {
    Deactivate();
}
void GameSceneFlareServices::Activate() {
    if (activeFlares && activeFlares != this) throw std::logic_error("Scene flare owner already active");
    activeFlares = this;
}

void GameSceneFlareServices::Deactivate() noexcept {
    if (activeFlares == this) activeFlares = nullptr;
}

GameSceneFlareServices& GameSceneFlareServices::Required() {
    if (!activeFlares) throw std::logic_error("Scene flare owner is not active");
    return *activeFlares;
}
std::uint32_t LoadGameSceneFlares(foundation::ByteInput& input, const NativeSceneFlareTextureMap& textures) {
    FlareInput adapter{{&flareInputMethods}, &input};
    return LoadNativeGameSceneFlares(&adapter, &textures);
}

void __fastcall DestroyGameSceneFlares(NativeGameSceneFlares* owner, void*, std::uint32_t flags) {
    flares::releaseBuffers(*owner);
    for (int i = 0; i < owner->records.count; ++i) {
        auto& flare = owner->records.entries[i];
        resources::ReleaseManagedTexture(flares::host().textures, flare.textureId, 0);
        if (auto* tag = std::exchange(flare.visibility, nullptr)) tag->methods->destroy(tag, 1);
    }
    owner->records.release();
    track_storage::ClearStrings(owner->names);
    if (flags & 1) lrc_score_host::releaseAnyMemory(owner);
}

void ClearGameSceneFlares() {
    auto& s = flares::host().state;
    if (auto* primary = std::exchange(s.primary, nullptr)) DestroyGameSceneFlares(primary, nullptr, 1);
    if (auto* secondary = std::exchange(s.secondary, nullptr)) DestroyGameSceneFlares(secondary, nullptr, 1);
}
} // namespace lrc::game
