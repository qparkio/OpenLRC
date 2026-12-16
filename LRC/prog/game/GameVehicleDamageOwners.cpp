#include "GameVehicleDamageOwners.h"
#include "GameVehiclePhysicalLifecycle.h"
#include "integration/GameFoundationBridge.h"
#include "GameTrackStorage.h"
#include <cstring>
#include <new>

namespace lrc::game {
namespace {

float storedFloat(std::uint32_t bits) noexcept {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

void __fastcall damageDestroyThunk(VehicleScoreDamage* self, void*, std::uint32_t flags) {
    DestroyVehicleScoreDamage(self, flags);
}
std::uint32_t __fastcall damageEnableThunk(VehicleScoreDamage* self, void*, std::uint32_t value) {
    self->deformEnabled = value; // 004c745c: full word, not a bool conversion
    return value;
}
const VehicleScoreDamageMethods baseDamageMethods{
    reinterpret_cast<decltype(VehicleScoreDamageMethods::destroy)>(&damageDestroyThunk),
    reinterpret_cast<decltype(VehicleScoreDamageMethods::setDeformEnabled)>(&damageEnableThunk)
};

void releaseStorage(const NativeVehicleEffectStorage& storage) {
    if (storage.entries)
        storage.allocator->methods->release(storage.allocator, storage.entries);
}

struct DamageNodeMapping { const char* name; std::int32_t group; };
#include "GameVehicleDamageGroupNames.inc"

struct DamageGroupMeshMethods {
    std::uintptr_t unknown00[19];
    std::int32_t (__thiscall* count)(NativeVehicleDamageMesh*); // +4c
    std::uintptr_t unknown50;
    const NativeScoreString* (__thiscall* nodeName)(NativeVehicleDamageMesh*, std::int32_t); // +54
};
static_assert(offsetof(DamageGroupMeshMethods, nodeName) == 0x54);

struct CapturedDamageName {
    NativeScoreString value;
    explicit CapturedDamageName(const NativeScoreString& source) {
        track_storage::CopyConstruct(value, source);
    }
    explicit CapturedDamageName(const char* name) {
        value = {0, 0, nullptr, lrc_score_host::stringAllocator};
        if (name) lrc_score_host::assignString(&value, name);
    }
    ~CapturedDamageName() { track_storage::Release(value); }
    const char* text() const { return track_storage::Text(value); }
};

NativeVehicleDamageGroup* constructGroup(VehicleScoreDamage* owner, const char* name) {
    auto* allocator = lrc_score_host::temporaryAllocator; //004c8f52 captures009b6a38
    auto* group = static_cast<NativeVehicleDamageGroup*>(allocator->methods->allocate(allocator, 0x24));
    if (group) {
        group->name = {0, 0, nullptr, lrc_score_host::stringAllocator};
        if (!group->name.allocator) group->name.allocator = lrc_score_host::requiredStringAllocator();
        group->nodes.initialize(lrc_score_host::scoreAllocator);
        group->owner = owner;
        lrc_score_host::assignString(&group->name, name);
    }
    return group;
}

}

const VehicleScoreDamageMethods& BaseVehicleDamageMethods() noexcept {
    return baseDamageMethods;
}

void BuildVehicleDamageGroups(VehicleScoreDamage* self) {
    ScoreNativeTable<DamageNodeMapping> mappings;
    mappings.initialize(lrc_score_host::scoreAllocator);
    struct ReleaseMappings {
        ScoreNativeTable<DamageNodeMapping>& mappings;
        ~ReleaseMappings() {
            if (mappings.entries)
                mappings.allocator->methods->release(mappings.allocator, mappings.entries);
        }
    } release{mappings};
    for (const auto& mapping : damageNodeMappings) mappings.append(mapping);
    for (std::int32_t i = 0; i < 6; ++i)
        self->groups.append(constructGroup(self, damageGroupNames[i]));
    auto methods = [&]() -> const DamageGroupMeshMethods& {
        return *reinterpret_cast<const DamageGroupMeshMethods*>(self->mesh->methods);
    };
    for (std::int32_t node = 0; node < methods().count(self->mesh); ++node) {
        CapturedDamageName nodeName(*methods().nodeName(self->mesh, node));
        for (std::int32_t i = 0; i < mappings.count; ++i) {
            const auto& mapping = mappings.entries[i];
            bool equal;
            {
                CapturedDamageName mappingName(mapping.name);
                equal = std::strcmp(mappingName.text(), nodeName.text()) == 0;
            } //004c92fa destroys the comparison String before appending the node
            if (equal) self->groups.entries[mapping.group]->nodes.append(node);
        }
    }
}

foundation::DataBlock& VehicleDamageProfile(VehicleScoreDamage& self) noexcept {
    return *std::launder(reinterpret_cast<foundation::DataBlock*>(self.profileStorage));
}

VehicleScoreDamage* ConstructVehicleScoreDamage(VehicleScoreDamage* self,
    std::uint32_t deformEnabled, NativeScoreModifierOwner* owner) {
    static_assert(sizeof(foundation::DataBlock) <= sizeof(self->profileStorage));
    static_assert(alignof(foundation::DataBlock) <= alignof(VehicleScoreDamage));
    self->methods = &baseDamageMethods;
    self->contacts = nullptr;
    self->contactCount = self->contactCapacity = 0;
    self->contactAllocator = lrc_score_host::scoreAllocator; // each ctor reads009b6a30
    self->nodeDamage = nullptr;
    self->nodeDamageCount = self->nodeDamageCapacity = 0;
    self->nodeDamageAllocator = lrc_score_host::scoreAllocator;
    new (self->profileStorage) foundation::DataBlock(); // native006806e4
    self->deformEnabled = deformEnabled;
    self->mesh = nullptr;
    self->owner = owner;
    self->resetOnDestroyed = 1;
    self->groups.initialize(lrc_score_host::scoreAllocator);
    self->totalDamage = 0.0f;
    self->field65 = self->field66 = 0;
    self->updateField68 = 0;
    self->minimumImpulse = storedFloat(0x47c35000);
    self->field74 = 10;
    self->impulseScale = storedFloat(0x358637bd);
    self->field7c = storedFloat(0x3dcccccd);
    self->energyScale = storedFloat(0x3f800000);
    self->maximumOpponentMass = storedFloat(0x459c4000);
    self->readOnlyDamage = 0;
    return self;
}

void DestroyVehicleDamageGroup(NativeVehicleDamageGroup* self, std::uint32_t flags) {
    DestroyPhysicalDamageGroup(self, nullptr, flags); //complete004c7244 with native FH3 cleanup
}

void DestroyVehicleScoreDamage(VehicleScoreDamage* self, std::uint32_t flags) {
    DestroyPhysicalDamageMembers(self); //complete004c759c and all four native unwind states
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}

}
