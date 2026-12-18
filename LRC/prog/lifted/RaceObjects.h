#pragma once
#include "integration/GameActorEngine.h"
#include "integration/GameState.h"

namespace {
using RaceReference = NativeActorReferenceObject;
auto& raceObjectRegistry() {
    return raceScene.get<ScoreNativeTable<RaceReference*>, 0xc>();
}
auto* raceObjectMethods() {
    return reinterpret_cast<const NativeActorReferenceMethods*>(lrcVt_009becb0);
}

void* __fastcall registerObject(void* address) {
    auto& object = *static_cast<RaceReference*>(address);
    object = {raceObjectMethods(), 0, 0};
    lrc::game::RegisterActorReference(raceObjectRegistry(), object,
        raceEditor.get<NativeScoreAllocator*, 0x442c>());
    return address;
}
void __fastcall unregisterObject(void* address) {
    auto& object = *static_cast<RaceReference*>(address);
    object.methods = raceObjectMethods();
    lrc::game::UnregisterActorReference(raceObjectRegistry(), object);
}
void __fastcall retainObject(void* address) {
    lrc::game::AddActorReference(static_cast<RaceReference*>(address));
}
void __fastcall releaseObject(void* address) {
    lrc::game::ReleaseActorReference(static_cast<RaceReference*>(address));
}

template<bool Enabled>
void __fastcall traceReference(RaceReference* object) {
    if (bool(object->flags & 1u) != Enabled) object->methods->className(object);
    if (Enabled) object->flags |= 1u;
    else object->flags &= ~1u;
}

unsigned __fastcall isRaceObject(void*, void*, unsigned id) {
    return id == lrc::game::GameActorEngineServices::Required().state.objectClass;
}
template<auto& Storage, std::size_t Offset>
unsigned __fastcall isRaceClass(void* self, void*, unsigned id) {
    return id == Storage.template get<unsigned, Offset>() || isRaceObject(self, nullptr, id);
}
unsigned __fastcall isDerivedAudioClass(void* self, void*, unsigned id) {
    return id == raceGameAudio.get<unsigned, 0x2f0>() ||
        isRaceClass<raceGameAudio, 0x2ec>(self, nullptr, id);
}
} // namespace