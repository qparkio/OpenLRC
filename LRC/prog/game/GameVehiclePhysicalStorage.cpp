#include "GameVehiclePhysicalStorage.h"
#include "GameVehiclePhysicalLifecycle.h"
#include "recovery/physical_materials.h"
#include <algorithm>
#include <cstring>

namespace {
float storedFloat(std::uint32_t bits) noexcept {
    float result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}
void initializeRaw(NativePhysicalRawTable& storage, NativeScoreAllocator* allocator) {
    storage.entries = nullptr;
    storage.count = storage.capacity = 0;
    storage.allocator = allocator;
}
void releaseRaw(NativePhysicalRawTable& storage) {
    if (storage.entries) storage.allocator->methods->release(storage.allocator, storage.entries);
}
template<class T> void initializeRaw(ScoreNativeTable<T>& storage, NativeScoreAllocator* allocator) {
    storage.entries = nullptr;
    storage.count = storage.capacity = 0;
    storage.allocator = allocator;
}
template<class T> void releaseRaw(ScoreNativeTable<T>& storage) {
    if (storage.entries) storage.allocator->methods->release(storage.allocator, storage.entries);
}
template<class T> bool resizeStorage(ScoreNativeTable<T>& table, std::int32_t count) {
    if (count > table.capacity) {
        auto* allocator = table.allocator;
        auto* replacement = static_cast<T*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(count) * sizeof(T)));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) return false;
        table.capacity = bytes / sizeof(T);
        table.entries = replacement;
    }
    return true;
}
}

namespace lrc::game {

NativePhysicalMaterialSelector* ConstructPhysicalMaterialSelector(
    NativePhysicalMaterialSelector* self, std::uint8_t enabled,
    std::uint32_t requestedCount, physics::PhysicalMaterials& materials) {
    self->classes.initialize(lrc_score_host::requiredScoreAllocator());
    self->defaultSelection = nullptr;
    self->enabled = enabled;
    const auto count = requestedCount == 0xffffffffu ? materials.ClassCount()
        : static_cast<std::int32_t>(requestedCount);
    if (resizeStorage(self->classes, count)) self->classes.count = count;
    for (std::int32_t index = 0; index < self->classes.count; ++index)
        self->classes.entries[index] = nullptr;
    return self;
}

void DestroyPhysicalMaterialSelector(NativePhysicalMaterialSelector* self) {
    auto count = self->classes.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* entry = self->classes.entries[index];
        if (entry) {
            entry->methods->destroy(entry, 1);
            self->classes.entries[index] = nullptr;
            count = self->classes.count;
        }
    }
    if (auto* selection = self->defaultSelection) {
        selection->methods->destroy(selection, 1);
        self->defaultSelection = nullptr;
    }
    if (self->classes.entries)
        self->classes.allocator->methods->release(self->classes.allocator, self->classes.entries);
    // 006911a4 leaves the released table header unchanged.
}

NativePhysicalScratch* ConstructPhysicalScratch(NativePhysicalScratch* self) {
    self->unknown00[0] = self->unknown00[1] = self->unknown00[2] = 0;
    self->values = nullptr;
    auto* allocator = lrc_score_host::requiredScoreAllocator();
    self->values = static_cast<float*>(allocator->methods->allocate(allocator, 0x14));
    // The original writes five words unconditionally after the allocation.
    std::fill_n(self->values, 5, 0.0f);
    self->capacity = 5;
    self->unknown14[0] = self->unknown14[1] = self->unknown14[2] = 0;
    return self;
}
void DestroyPhysicalScratch(NativePhysicalScratch* self) {
    if (self->values) lrc_score_host::releaseAnyMemory(self->values);
    self->values = nullptr;
}

NativePhysicalMaterialControl* ConstructPhysicalMaterialControl(
    NativePhysicalMaterialControl* self, physics::PhysicalMaterials& materials) {
    ConstructPhysicalMaterialSelector(&self->selectors[0], 1, 0xffffffffu, materials);
    ConstructPhysicalMaterialSelector(&self->selectors[1], 1, 0xffffffffu, materials);
    ConstructPhysicalMaterialSelector(&self->selectors[2], 0, 0xffffffffu, materials);
    self->field48 = self->field4c = 0;
    self->field50 = self->field54 = -1;
    initializeRaw(self->storage, lrc_score_host::requiredScoreAllocator());
    return self;
}
void DestroyPhysicalMaterialControl(NativePhysicalMaterialControl* self) {
    DestroyPhysicalMaterialControlMembers(self); //complete004a221c,including native partial-member unwind
}

NativePhysicalObjectStorage* ConstructPhysicalObjectStorage(
    NativePhysicalObjectStorage* self, const NativeScoreVehicleMethods& methods) {
    self->methods = &methods;
    self->enabled04 = 1;
    self->field18 = 0;
    self->initialBodyPositions.initialize(lrc_score_host::scoreAllocator);
    self->field5c = 0;
    self->field94 = storedFloat(0x3d4ccccd);
    self->field98 = storedFloat(0x3e4ccccd);
    self->field9c = storedFloat(0x3d4ccccd);
    self->fielda0 = storedFloat(0x3ca3d70a);
    std::fill_n(self->objectSounds, 4, nullptr);
    ConstructPhysicalScratch(&self->scratchB4);
    ConstructPhysicalScratch(&self->scratchD4);
    self->name.characters = nullptr;
    self->name.count = self->name.capacity = 0;
    self->name.allocator = lrc_score_host::scoreAllocator;
    if (!self->name.allocator)
        self->name.allocator = lrc_score_host::requiredStringAllocator();
    self->field104 = 0;
    self->constructionMode = 0;
    self->collisionOwner = nullptr;
    self->field120 = storedFloat(0x3f800000);
    self->field124 = storedFloat(0x49742400);
    self->angularScale = {1, 1, 1};
    self->field164 = 0;
    self->velocity = {0, 0, 0};
    self->angularVelocity = {0, 0, 0};
    self->position = {0, 0, 0};
    std::fill_n(self->fields18c, 9, 0u);
    self->field1b0 = self->field1b4 = 1;
    self->bodies.initialize(lrc_score_host::scoreAllocator);
    initializeRaw(self->storage1cc, lrc_score_host::scoreAllocator);
    self->constraints.initialize(lrc_score_host::scoreAllocator);
    self->segments.initialize(lrc_score_host::scoreAllocator);
    self->field21c = storedFloat(0x3c23d70a);
    self->field228 = 0;
    self->replayParameter = 0xffffffffu;
    self->setup = nullptr;
    self->ground = nullptr;
    const float limit = storedFloat(0x7f7fffff);
    const float negativeLimit = storedFloat(0xff7fffff);
    self->minimum = {limit, limit, limit};
    self->maximum = {negativeLimit, negativeLimit, negativeLimit};
    self->flags = 0;
    std::fill_n(self->field254, 3, 0u);
    self->field108 = self->field10c = 1;
    self->field110 = self->field114 = 0;
    self->field264 = 0;
    self->field1b8 = 1;
    self->field268 = 0;
    std::fill_n(self->spatialMinimum, 3, 0);
    std::fill_n(self->spatialMaximum, 3, -1);
    self->field90 = 0;
    self->enabled05 = 1;
    self->minimum = {limit, limit, limit};
    self->maximum = {negativeLimit, negativeLimit, negativeLimit};
    return self;
}

NativePhysicalVehicleStorage* ConstructPhysicalVehicleStorage(
    NativePhysicalVehicleStorage* self, const NativeScoreVehicleMethods& baseMethods,
    const NativeScoreVehicleMethods& vehicleMethods, physics::PhysicalMaterials& materials) {
    ConstructPhysicalObjectStorage(&self->base, baseMethods);
    self->base.methods = &vehicleMethods;
    self->field2a4 = storedFloat(0x40a00000);
    self->cabrio = 0;
    self->scratchValues = nullptr;
    self->wheelAngleSamples = nullptr;
    self->field390 = 0;
    ConstructPhysicalMaterialSelector(&self->selector394, 1, 0xffffffffu, materials);
    ConstructPhysicalMaterialSelector(&self->selector3ac, 0, 0xffffffffu, materials);
    self->classScratch.initialize(lrc_score_host::scoreAllocator);
    self->classFields.initialize(lrc_score_host::scoreAllocator);
    ConstructPhysicalMaterialControl(&self->materialControl, materials);
    self->fields450[0] = self->fields450[1] = 0;
    self->fields450[4] = self->fields450[5] = 0;
    self->field468 = storedFloat(0x3e570a3d);
    self->field46c = 1;
    self->field470 = storedFloat(0x3e570a3d);
    self->field474 = 1;
    self->field478 = 0;
    self->engineHelper = self->exhaustHelper = nullptr;
    self->field484 = self->field488 = 0;
    self->helpers.initialize(lrc_score_host::scoreAllocator);
    self->transferNodes.initialize(lrc_score_host::scoreAllocator);
    self->wheels.initialize(lrc_score_host::scoreAllocator);
    self->field4c4 = 0;
    self->working.initialize(lrc_score_host::scoreAllocator);
    self->field550 = storedFloat(0x42c80000);
    self->field554 = storedFloat(0x43480000);
    self->skidValue = 0;
    self->airborne = self->field5ad = self->cleanLandingAirborne = 0;
    self->fields2a8[0] = self->fields2a8[1] = 0;
    self->resetValue = 0;
    std::fill_n(self->resetRates, 8, 1.0f);
    self->fields2a8[4] = self->fields2a8[2] = self->fields2a8[3] = 0;
    self->field300 = 0;
    self->torqueBoost = 0;
    self->initialEnergy = 0;
    std::fill_n(self->fields2e8, 3, 0u);
    self->field4cc = self->field4d0 = -1;
    self->field4d8 = 0;
    self->field2e4 = 1;
    std::fill_n(self->fields570, 7, 0.0f);
    self->base.field268 = 1;
    if (self->scratchValues) lrc_score_host::releaseAnyMemory(self->scratchValues);
    auto* allocator = lrc_score_host::requiredScoreAllocator();
    self->scratchValues = static_cast<float*>(allocator->methods->allocate(allocator, 0x10));
    std::fill_n(self->scratchValues, 4, 0.0f);
    self->scratchCapacity = 4;
    std::fill_n(self->scratchFields, 4, 0u);
    self->field4b0 = 0;
    self->field4dc = self->field4e0 = 1;
    self->field4e4 = 0;
    self->automaticGearbox = 1;
    self->fields450[2] = self->fields450[3] = 0;
    const auto scratchCount = materials.ClassCount(); // separate first006b7c10 call
    if (resizeStorage(self->classScratch, scratchCount)) {
        const auto previousCount = self->classScratch.count;
        if (previousCount < scratchCount) {
            for (auto index = previousCount; index < scratchCount; ++index)
                ConstructPhysicalScratch(&self->classScratch.entries[index]);
        } else {
            for (auto index = scratchCount; index < self->classScratch.count; ++index)
                DestroyPhysicalScratch(&self->classScratch.entries[index]);
        }
        self->classScratch.count = scratchCount;
    }
    const auto fieldCount = materials.ClassCount(); // the original reads class count again
    if (resizeStorage(self->classFields, fieldCount)) self->classFields.count = fieldCount;
    return self;
}

}
