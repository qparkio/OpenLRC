#include "GameVehicleAttachedEffects.h"
#include "GameVehiclePhysicalLifecycle.h"

namespace lrc::game {
namespace {

void releaseArray(const NativeVehicleEffectStorage& storage) {
    if (storage.entries)
        storage.allocator->methods->release(storage.allocator, storage.entries);
}
template<class T> void releaseArray(const ScoreNativeTable<T>& storage) {
    if (storage.entries)
        storage.allocator->methods->release(storage.allocator, storage.entries);
}

}

NativeVehicleImpactEffects* ConstructVehicleAttachedEffects(
    NativeVehicleImpactEffects* self, NativeScoreVehicle* vehicle,
    const NativeVehicleImpactEffectsMethods& methods) {
    self->methods = &methods;
    self->vehicle = vehicle;
    self->enabled08 = self->enabled09 = 1;
    self->effects.initialize(lrc_score_host::scoreAllocator);
    self->shadows = {0, 0, nullptr, lrc_score_host::scoreAllocator};
    self->exhaustTransforms.initialize(lrc_score_host::scoreAllocator);
    self->data = nullptr;
    self->source = nullptr;
    self->dust = nullptr;
    self->burnSmoke = nullptr;
    self->splash = nullptr;
    self->source6c = nullptr;
    for (auto& word : self->unknown84) word = 0;
    self->wheelFlameCounters.initialize(lrc_score_host::scoreAllocator);
    self->exhaustFieldfc = 0;
    self->smokeField128 = self->smokeField12c = 0;
    self->projectorNode = 0;
    for (auto& value : self->projectorParameters) value = 0.0f;
    self->activeTrash = nullptr;
    self->activeDust = nullptr;
    self->activeBurnSmoke = nullptr;
    self->activeSplash = nullptr;
    self->activeSource6c = nullptr;
    // Exhaust, smoke, neon values and padding are assigned by post-load init.
    return self;
}

void ReleaseVehicleAttachedTrash(NativeVehicleImpactEffects* self) {
    if (self->source) {
        self->source->methods->release(self->source);
        self->source = nullptr;
    }
    if (self->data) {
        lrc_score_host::releaseAnyMemory(self->data);
        self->data = nullptr;
    }
}

void ReleaseVehicleAttachedParticles(NativeVehicleImpactEffects* self) {
    // Reload every member after its virtual release, matching0046119c.
    if (self->dust) {
        self->dust->methods->release(self->dust);
        self->dust = nullptr;
    }
    if (self->burnSmoke) {
        self->burnSmoke->methods->release(self->burnSmoke);
        self->burnSmoke = nullptr;
    }
    if (self->splash) {
        self->splash->methods->release(self->splash);
        self->splash = nullptr;
    }
    if (self->source6c) {
        self->source6c->methods->release(self->source6c);
        self->source6c = nullptr;
    }
}

void DestroyVehicleAttachedEffects(NativeVehicleImpactEffects* self,
    std::uint32_t flags, const NativeVehicleImpactEffectsMethods&) {
    DestroyPhysicalAttachedEffectMembers(self); //complete00462a10 with the source base table/FH3 map
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}

}
