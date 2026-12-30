#pragma once
#include "game/GameSavedProfiles.h"
#include "game/GameHdrWaterServices.h"
#include "postfx.h"
#include "integration/GameRaceGuiDialog.h"
#include "game/GameCarNetwork.h"
#include "game/GameParticles.h"
#include "RaceVehicleGeometry.h"
#include "game/GameVehicleGroundTrace.h"
#include "integration/GameNativeModules.h"
#include "integration/GameRaceReplayLifecycle.h"
#include "integration/GameVideoClock.h"
#include <intrin.h>
#include <cstring>

namespace {
namespace actor_callbacks {
template<Word Tag>
Word __fastcall matchesPlayer(void* owner, void*, Word id) {
    return id == Tag || isCarPlayerClass(owner, nullptr, id) != 0;
}
void __fastcall destroyNetworkPlayer(NativeGameCarPlayer* self, void*, unsigned flags) {
    writeMember(self, 0, lrcVt_009d85e0);
    clearCarPlayer(self);
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall releaseHandle(Byte* handle) {
    if (!handle) return;
    reinterpret_cast<ScoreNativeTable<Byte>*>(handle + 4)->release();
    lrc_score_host::releaseAnyMemory(handle);
}
void* __fastcall queryTrafficInterface(void* self, void*, int type) {
    return type == 8 ? self : nullptr;
}
void applyTrafficLight(NativeGamePlayerActor* actor) {
    NativeScoreVector position;
    actor->methods->getPosition(actor, &position);
    NativeVehicleSceneLightOutput lighting;
    lrc::game::QueryVehicleSceneLighting(&position, &lighting);
    for (float& value : lighting.values) value *= 2.0f;
    NativeActorPresentationData data;
    static_assert(sizeof(data) == sizeof(lighting));
    std::memcpy(&data, &lighting, sizeof(data));
    actor->methods->setPresentation(actor, &data);
}
void __fastcall updateTrafficLight(void* self, void*, const NativeScoreTransform* transform) {
    auto* actor = readMember<NativeGamePlayerActor*>(self, 4);
    actor->methods->setTransform(actor, transform);
    applyTrafficLight(readMember<NativeGamePlayerActor*>(self, 4));
}
template<int slot>
Word __fastcall trafficAction(void* self, void*, Word arg) {
    auto getState = [&] {
        auto* actor = readMember<void*>(self, 4);
        return guiMethod<void* (__thiscall*)(void*)>(actor, 0x54)(actor);
    };
    if constexpr (slot == 8) (void)getState();
    auto* state = getState();
    return guiMethod<Word (__thiscall*)(void*, Word)>(state, slot)(state, arg);
}

struct ClassEntry { Word fields[4]; const char* name; };
int lookup(const char* name) {
    const auto& classes = raceSpatial.get<ScoreNativeTable<ClassEntry>, 0xa0>();
    for (int i = 0; i < classes.count; ++i) {
        const auto* text = classes.entries[i].name;
        if (text && !std::strcmp(text, name)) return i;
    }
    return 0;
}
void __fastcall setTrafficClass(void* self, void*, const char* name) {
    const int missing = lookup(raceText_unexistent);
    const int id = lookup(name);
    writeMember(readMember<void*>(self, 8), 0x264, id == missing ? lookup(raceCarClassName) : id);
}
int __fastcall networkPhase() {
    auto* network = lrc::game::CurrentGameCarNetwork();
    if (network->countdown > 0) return 0;
    return readControlFlag(network) ? 2 : 1;
}
Byte __fastcall traceGround(void*, void*, const NativeScoreVector* point,
        const NativeScoreVector* direction, float* distance, NativeScoreVector* normal) {
    int material;
    return lrc::game::TracePhysicalGroundNormal(point, direction, distance, normal, &material);
}
void __fastcall releaseReplayInput(RaceMemoryInput* self, void*, unsigned flags) {
    self->input.methods = reinterpret_cast<const RaceInputMethods*>(lrcVt_009bf120);
    self->data = nullptr;
    closeRaceMemoryInput(self);
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall destroyModule(lrc::game::NativeGameModule* self, void*, unsigned flags) {
    lrc::game::DestroyGameNativeModuleBase(self);
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
template<bool invert>
int __fastcall activeVehicle() {
    auto* car = raceEffects.get<NativeScoreVehicle*, 0xf8>();
    const bool active = car && car->gameOwner && readMember<Byte>(car->gameOwner, 0x11)
        && lrc::game::SavedProfileNetworkActive();
    return active != invert;
}
void __fastcall loadGameMenu() {
    lrc::game::OpenGameRaceGuiDialog(raceText_resources_gui_scripts_race_gamemenu_gui);
}
void __fastcall releaseModules() {
    resetRaceResources();
    lrc::game::ReloadGameParticlesConfiguration();
    if (auto* owner = raceDialogs.get<void*, 0x1d4c>())
        lrc::game::EndGameWater(static_cast<lrc::game::NativeGameWaterRenderer*>(owner));
}
void __fastcall pauseMenu() {
    lrc::game::ResetGamePostFX();
    lrc::game::RefreshGamePauseFrame();
}
Word __fastcall queryScene(void*, void*, Word arg) {
    return lrc::game::GameAIPlayerServices::Required().commands.Execute(reinterpret_cast<const char*>(arg));
}
void __fastcall emitMessage(void*, void*, const char* text, Word color) {
    lrc::game::aiAddDebugText(text, nullptr, nullptr, color);
}
} // namespace actor_callbacks

struct ContactTables {
    ScoreNativeTable<Byte> groups[2];
    Word initial[6];
};
ContactTables* __fastcall initContactTables(ContactTables* self) {
    for (auto& group : self->groups) group.initialize(raceEditor.get<NativeScoreAllocator*, 0x4430>());
    std::fill_n(self->initial, 6, 0u);
    return self;
}
int __cdecl networkRaceActive() {
    auto* client = raceNetwork.get<void*, 0x20>();
    return client && guiMethod<Byte (__thiscall*)(void*)>(client, 0x20)(client)
        && raceMinimap.get<Word, 0xa0>() >= 2;
}
void __cdecl resetNetworkClock() {
    lrc::game::CalibrateGameVideoClock();
    raceNetworkSequence = 100u * raceViewportCount;
    raceNetwork.get<std::uint64_t>() = __rdtsc();
}
} // namespace
using lrc::game::StartGameRaceReplayRecording;

namespace {
void __fastcall restoreSelectedProfile() {
    savedProfiles()->SetEnabled(0);
    auto* owner = racePlayers.get<void*, 0x1c0>();
    if (guiMethod<int (__thiscall*)(void*)>(owner, 8)(owner) == 1 || commandLineReplayActive()) return;
    auto* profiles = savedProfiles();
    const auto& last = savedSession()->last;
    const char* filename = last.characters && last.count > 0 ? last.characters : "";
    selectProfile(profiles, nullptr, profiles->FindFilename(filename));
}
int __fastcall matchesEffectClass(void*, void*, Word first, Word second) {
    return first == 0 && second == 1;
}
void __fastcall destroyConsoleProcessor(void* self, void*, unsigned flags) {
    reinterpret_cast<void (__fastcall*)(void*)>(lrcTarget_0067b220)(self);
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
Byte* __fastcall makeRoadColor(Byte* out, void*, Byte red, Byte green, Byte blue, Byte alpha) {
    out[0] = blue;
    out[1] = green;
    out[2] = red;
    out[3] = alpha;
    return out;
}
void __fastcall freeVehiclePart(void* self, void*, unsigned flags) {
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall updateVehicleInput(void* car, void*, float input) {
    if (input > 0.0f) guiMethod<void (__thiscall*)(void*)>(car, 0x7c)(car);
    writeMember(car, 0x2b8, limitAnalogValue(input, -1.0f, 1.0f));
}
void __fastcall updateSteeringInput(void* car, void*, float input) {
    if (!(readMember<float>(car, 0x110) > 0)) return;
    if (std::fabs(input) > 0.0f) guiMethod<void (__thiscall*)(void*)>(car, 0x7c)(car);
    writeMember(car, 0x2b0, limitAnalogValue(input, -1.0f, 1.0f));
}
void __fastcall prepareVehicleModel(void* car) {
    auto* owner = readMember<void*>(car, 0x230);
    if (!readMember<Byte>(car, 0x118) || !owner) return;
    writeMember(car, 0x118, Byte{0});
    auto& mask = raceVehiclePhysics.get<Byte, 0xcc>();
    if (!(mask & 1)) {
        mask |= 1;
        raceEffects.get<void**, 0x30>() = lrcVt_009c97d0;
    }
    if (auto* model = readMember<race_models::Model*>(owner, 0xc))
        race_models::prepareVehicleGeometry(*model);
}

struct VehicleEffects {
    void** methods;
    void* owner;
    Byte flag08, flag09, reserved0a[6];
    ScoreNativeTable<Word> channels;
    Word state[6];
    ScoreNativeTable<Word> parameters[2];
    Word values[16];
    ScoreNativeTable<Word> entries;
    Byte reserveda8[0x54];
    Word valuefc;
    Byte reserved100[0x28];
    Word last[2];
};
static_assert(offsetof(VehicleEffects, entries) == 0x98 && offsetof(VehicleEffects, last) == 0x128);
VehicleEffects* __fastcall initVehicleEffects(VehicleEffects* self, void*, void* owner) {
    auto* allocator = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    self->methods = lrcVt_009c6b88;
    self->owner = owner;
    self->flag08 = self->flag09 = 1;
    self->channels.initialize(allocator);
    std::fill_n(self->state, 6, 0u);
    for (auto& list : self->parameters) list.initialize(allocator);
    std::fill_n(self->values, 16, 0u);
    self->entries.initialize(allocator);
    self->valuefc = self->last[0] = self->last[1] = 0;
    return self;
}
VehicleEffects* __fastcall initCarEffects(VehicleEffects* self, void*, void* owner) {
    initVehicleEffects(self, nullptr, owner);
    self->methods = lrcVt_009dc6a0;
    return self;
}
int __fastcall isDialogClass(void*, void*, Word id) {
    return id == raceDialogs.get<Word, 0x174>();
}
void* __cdecl allocateSceneData(Word size) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    return heap->methods->allocate(heap, size);
}
const char* __cdecl currentResourcePath() {
    const auto& name = raceProjection.get<NativeScoreString, 0x44>();
    return name.characters && name.count > 0 ? name.characters : "";
}
int __fastcall closeResourceFile(void** file) {
    if (!file) return 0;
    auto* owner = file[0];
    if (!guiMethod<int (__thiscall*)(void*, void*)>(owner, 0xc)(owner, file[1])) return 0;
    lrc_score_host::releaseAnyMemory(file);
    return 1;
}
} // namespace
