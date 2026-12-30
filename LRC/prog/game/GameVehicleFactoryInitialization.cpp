#include "GameVehicleFactory.h"
#include "GameVehicleFactoryEvents.h"
#include "GameVehicleFactoryLoaders.h"
#include "GameVehicleFactoryPreparation.h"
#include "GameVehicleFactoryHelpers.h"
#include "GameVehicleFactoryVisual.h"
#include "GameVehicleFactoryEffects.h"
#include "GameVehicleGroundClone.h"
#include "GameTrackStorage.h"
#include "integration/GameFoundationBridge.h"
#include <cstring>

namespace {
using namespace lrc::game;

const lrc::foundation::DataBlock& child(const lrc::foundation::DataBlock& parent, const char* name) {
    //Each native lookup obtains/resets canonical emptyBlock before searching.
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* block = parent.GetBlockByName(name);
    return block ? *block : empty;
}
struct HelperName {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit HelperName(const char* text) {
        if (!text) return;
        const auto count = static_cast<std::int32_t>(std::strlen(text) + 1u);
        auto* allocator = value.allocator;
        auto* data = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, count));
        const auto bytes = allocator->methods->blockSize(allocator, data); //called even for a null result
        if (data) {
            value = {static_cast<std::int32_t>(bytes), count, data, allocator};
            std::memmove(data, text, count);
        }
    }
    ~HelperName() { track_storage::Release(value); }
    const char* text() const { return track_storage::Text(value); }
    bool begins(const char* prefix) const {
        auto* source = reinterpret_cast<const unsigned char*>(text());
        auto* pattern = reinterpret_cast<const unsigned char*>(prefix);
        while (*pattern) if (*source++ != *pattern++) return false;
        return true; //00795e64,prefix comparison
    }
};
NativeActorReferenceObject* reference(NativePhysicalFactoryEventSink* event) {
    return reinterpret_cast<NativeActorReferenceObject*>(event);
}
void publishEvents(NativePhysicalFactoryCar* self, NativePhysicalFactoryEventSink* event) {
    if (event) AddActorReference(reference(event));
    try {
        auto* previous = self->base.eventSink;
        self->base.eventSink = reinterpret_cast<NativeScoreVehicleEventSink*>(event);
        if (event) AddActorReference(reference(event));
        if (previous) ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(previous));
    } catch (...) {
        if (event) ReleaseActorReference(reference(event));
        throw;
    }
    if (event) ReleaseActorReference(reference(event));
}
}

namespace lrc::game {
void PreparePhysicalFactoryBodyWheelStorage(NativePhysicalFactoryCar* self) {
    //0055fb58..0055fbd4. Publish each owner at the original point. Both the
    //full constructor and explicitly named storage preparation use this slice.
    self->modelOrigin = {0, 0, 0};
    auto& state = GameVehicleFactory::Required().state;
    self->base.base.base.ground = CreateVehicleGroundCollectionClone(state.groundMeshes, state.groundRevision);
    LoadPhysicalFactoryConfiguration(self);
    self->base.base.base.remainingLife = self->base.base.base.initialLife;
    LoadPhysicalFactorySegments(self, ProfileObject(*self->segmentDefinition));
    LoadPhysicalFactoryWheels(self, ProfileObject(*self->wheelDefinition));
}

void PreparePhysicalFactoryCar(NativePhysicalFactoryCar* self) {
    PreparePhysicalFactoryBodyWheelStorage(self);
    auto& state = GameVehicleFactory::Required().state;

    const auto& helpers = child(ProfileObject(*self->definition), "helpers");
    for (std::int32_t at = 0; ; ++at) {
        const auto* block = helpers.GetBlock(at);
        if (!block) break;
        HelperName name(block->BlockName());
        if (!std::strcmp(name.text(), "character")) {
            self->base.driverTransform = CreatePhysicalFactoryHelper(self, *block);
        } else if (!std::strcmp(name.text(), "engine")) {
            self->base.base.engineHelper = CreatePhysicalFactoryHelper(self, *block);
        } else if (name.begins("exhaust") && !self->base.base.exhaustHelper) {
            self->base.base.exhaustHelper = CreatePhysicalFactoryHelper(self, *block);
        }
    }
    LoadPhysicalAttachedHelpers(self->base.effects, helpers);
    LoadPhysicalWindowHelpers(self->base.property, helpers);
    auto* eventAllocator = lrc_score_host::temporaryAllocator;
    auto* event = static_cast<NativePhysicalFactoryEventSink*>(
        eventAllocator->methods->allocate(eventAllocator, 0x60));
    if (event) {
        try {
            ConstructPhysicalFactoryEventSink(event, self,
                reinterpret_cast<NativeVehicleDamageMesh*>(self->mesh), helpers);
        } catch (...) { lrc_score_host::releaseAnyMemory(event); throw; } //native state5→00703408
    }
    publishEvents(self, event);

    const auto& physical = child(ProfileObject(*self->segmentDefinition), "phys");
    LoadPhysicalFactoryHelperBodyLinks(self, physical, ProfileObject(*self->wheelDefinition));
    auto* visualAllocator = lrc_score_host::scoreAllocator;
    auto* setup = static_cast<NativeFactoryVisualSetup*>(
        visualAllocator->methods->allocate(visualAllocator, 0xd4));
    if (setup) {
        try { ConstructFactoryVisualSetup(setup, self->visual); }
        catch (...) { lrc_score_host::releaseAnyMemory(setup); throw; } //native state8→00703408
    }
    self->base.base.base.setup = setup;
    const auto& properties = child(ProfileObject(*self->definition), state.propertyName);
    const auto& indicators = child(properties, "IndicatorsRange");
    ConfigurePhysicalIndicators(self, &setup->base, indicators); //native allocation-failure branch still reaches this call
    setup->base.renderOwner = VehicleProjectorRenderer();
    auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(self);
    if (!VehicleSelectedSegment(vehicle) && self->base.base.base.segments.count != 0) {
        self->base.base.base.replayParameter = 0;
        std::memcpy(&self->base.base.base.segments.entries[0].remainingLife,
            &self->base.base.base.remainingLife, 4); //native MOV copies the stored word without conversion
    }
    for (std::int32_t at = 0; at < self->base.base.base.segments.count; ++at) {
        InitializePhysicalSegment(self->base.base.base.segments.entries + at, nullptr,
            self->base.base.base.bodies.entries);
    }
    CalculatePhysicalConstraintLengths(self); //exact original x87 region005600bd..0056012d
    PostInitializePhysicalFactoryEffects(self);
}
}
