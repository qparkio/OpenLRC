#include "GameVehicleFactory.h"
#include "GameVehiclePhysicalMethods.h"
#include "GameVehicleDamageOwners.h"
#include "GameVehiclePhysicalLifecycle.h"
#include "GameVehicleParameterBindings.h"
#include "GameGarageVisualServices.h"
#include "TrackInfo.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_datablock.h"
#include <algorithm>
#include <climits>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {

template<class T> NativeActorReferenceObject* reference(T* object) {
    return reinterpret_cast<NativeActorReferenceObject*>(object);
}
template<class T> const NativeVehicleFactoryCloneMethods& cloneMethods(T* object) {
    return *reinterpret_cast<const NativeVehicleFactoryCloneMethods*>(reference(object)->methods);
}
template<class T> void assignReference(T*& target, T* source) {
    auto* old = target;
    target = source; // native publishes the new pointer before AddReference
    if (source) AddActorReference(reference(source));
    if (old) ReleaseActorReference(reference(old));
}
template<class T> void assignTemporaryReference(T*& target, T* source) {
    if (source) AddActorReference(reference(source));
    try { assignReference(target, source); }
    catch (...) {
        //Original temporary-reference FH states2..6 precede mesh/BaseCar
        //unwind, including an exception from the replaced object's release.
        if (source) ReleaseActorReference(reference(source));
        throw;
    }
    if (source) ReleaseActorReference(reference(source));
}
NativeVehicleFactoryVisualView& visualView(NativeGarageVisualResource* object) {
    return *reinterpret_cast<NativeVehicleFactoryVisualView*>(object);
}
NativeGarageVisualResource* cloneVisual(NativeGarageVisualResource* object) {
    return reinterpret_cast<NativeGarageVisualResource*>(
        cloneMethods(object).cloneVisual(reference(object)));
}
void destroyUnretainedClone(NativeActorReferenceObject* object) {
    if (object && object->references == 0) object->methods->destroy(object, 1);
}

struct NativeParameterModeMethods {
    std::uintptr_t unknown00[16];
    void (__thiscall* enable)(NativeGarageMaterialController*); // +40
    void (__thiscall* disable)(NativeGarageMaterialController*); // +44
};
static_assert(offsetof(NativeParameterModeMethods, enable) == 0x40);

}

FactoryCarConstructionCloneLease::~FactoryCarConstructionCloneLease() { Clear(); }
void FactoryCarConstructionCloneLease::Capture(const NativePhysicalFactoryCar& self) {
    if (body_ || secondary_)
        throw std::logic_error("Factory construction clone lease is already captured");
    //Only newly allocated outer clones are owned here. The factory resource
    //continues to own its source visual and its source Shassi secondary visual.
    if (self.visual != self.resource->visual) body_ = reference(self.visual);
    if (self.secondaryVisual != self.resource->component34->secondary)
        secondary_ = self.secondaryVisual;
    if (body_) {
        AddActorReference(body_);
        bodyRetained_ = true;
    }
    if (secondary_) {
        AddActorReference(secondary_);
        secondaryRetained_ = true;
    }
}
void FactoryCarConstructionCloneLease::Clear() {
    //Call after native members have stopped borrowing their visual graph.
    //Clear publication before the actual deleting/reference operation.
    auto* secondary = secondary_; secondary_ = nullptr;
    const auto secondaryRetained = secondaryRetained_; secondaryRetained_ = false;
    if (secondary) {
        if (secondaryRetained) ReleaseActorReference(secondary);
        else destroyUnretainedClone(secondary);
    }
    auto* body = body_; body_ = nullptr;
    const auto bodyRetained = bodyRetained_; bodyRetained_ = false;
    if (body) {
        if (bodyRetained) ReleaseActorReference(body);
        else destroyUnretainedClone(body);
    }
}

void DestroyPhysicalCarProperty(NativePhysicalCarPropertyStorage* self, std::uint32_t flags) {
    //0048dff0 invokes00453994 (RET0), then the any-memory deleter for flag1.
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}

void SetPhysicalVehicleParameterMode(NativeScoreVehicle* vehicle, std::uint8_t enabled) {
    auto* self = reinterpret_cast<NativePhysicalCarStorage*>(vehicle);
    self->field664 = enabled;
    auto* setup = reinterpret_cast<NativeGarageVisualSetup*>(self->base.base.setup);
    auto* controller = setup->resource->controller;
    if (controller) {
        auto* methods = reinterpret_cast<const NativeParameterModeMethods*>(controller->methods);
        if (enabled) methods->enable(controller);
        else methods->disable(controller);
    }
}

void ConfigureFactoryVehicleDamage(VehicleScoreDamage* self, const foundation::DataBlock& block) {
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* settings = block.GetBlockByName("settings");
    if (!settings) settings = &empty;
    if (settings) {
        self->minimumImpulse = settings->GetReal("low_kin_energy_limit", self->minimumImpulse);
        self->field74 = settings->GetInt("redraw_delay_acts", self->field74);
        self->field7c = settings->GetReal("draw_damage_mult", self->field7c);
        self->energyScale = settings->GetReal("health_k", self->energyScale);
        self->maximumOpponentMass = settings->GetReal("phobj_mass_max_clamp", self->maximumOpponentMass);
        self->impulseScale = settings->GetReal("damage_mult", self->impulseScale);
        self->resetOnDestroyed = block.GetBool("MayExplode", true); // original uses the parent block
        auto& damage = car::VehicleScoreDamageServices::Required().state;
        damage.debug = settings->GetBool("debug_log", damage.debug != 0);
        const auto* race = NativeTrackCatalog().getCurrentRace();
        const auto* impulseKey = race && race->mode == 1 ? "impulse_damage_k_dm" : "impulse_damage_k";
        damage.collisionCoefficient = settings->GetReal(impulseKey, damage.collisionCoefficient);
        damage.impulseCoefficient = settings->GetReal("capsule_damage_k", damage.impulseCoefficient);
    }
    if (const auto* windows = block.GetBlockByName("windows")) {
        auto& state = GameVehicleFactory::Required().state;
        state.windowBreakDamage = windows->GetReal("break_damage", 3);
        state.windowNoneDamage = windows->GetReal("none_damage", 2 * state.windowBreakDamage);
    }
}

void BindFactoryDamageVisual(VehicleScoreDamage* self, NativeGarageVisualResource* visual) {
    self->visualResource = visual;
    self->mesh = reinterpret_cast<NativeVehicleDamageMesh*>(visualView(visual).mesh);
    const auto count = self->mesh->methods->beginUpdate(self->mesh);
    if (count < 0 || count > INT_MAX / int(sizeof(float)))
        throw std::runtime_error("Invalid vehicle damage mesh size");
    if (self->nodeDamageCapacity < count) {
        auto* heap = self->nodeDamageAllocator;
        auto* entries = static_cast<float*>(heap->methods->reallocate(heap, self->nodeDamage,
                                                                      count * sizeof(float)));
        if (!entries) throw std::bad_alloc();
        self->nodeDamage = entries;
        self->nodeDamageCapacity = heap->methods->blockSize(heap, entries) / sizeof(float);
    }
    self->nodeDamageCount = count;
    // Reload the mesh after each callback but stay inside this allocation.
    for (int i = 0; i < self->mesh->methods->beginUpdate(self->mesh) && i < count; ++i)
        self->nodeDamage[i] = 0;
    BuildVehicleDamageGroups(self);
}

VehicleScoreDamage* ConstructFactoryVehicleDamage(VehicleScoreDamage* self,
    NativeScoreProfileBlock* definition, NativeGarageVisualResource* visual) {
    ConstructVehicleScoreDamage(self, 0, nullptr);
    try {
    self->methods = &PhysicalFactoryDamageMethods();
    BindFactoryDamageVisual(self, visual);
    const auto* propertyName = GameVehicleFactory::Required().state.propertyName;
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* properties = ProfileObject(*definition).GetBlockByName(propertyName);
    ConfigureFactoryVehicleDamage(self, properties ? *properties : empty);
    return self;
    } catch (...) {
        //0055f78c native state0 ->004c759c. The outer allocation remains
        //with0055f14c until this damage owner is published at vehicle+798.
        DestroyPhysicalDamageMembers(self);
        throw;
    }
}

void UnwindPhysicalFactoryCarConstruction(NativePhysicalFactoryCar* self) {
    //The host owns the construction-registry entry. The native FH chain
    //0055f14c state1->0 releases mesh+0xa54 before BaseCar0048e104 and does
    //not release resource+0xa20 or delete the outer0xa5c allocation.
    GamePlayerCarServices::Required().RemoveConstructedVehicleStorage(
        reinterpret_cast<NativeScoreVehicle*>(self));
    auto* mesh = self->mesh;
    self->mesh = nullptr;
    if (mesh) ReleaseActorReference(reference(mesh));
    DestroyPhysicalCarMembers(&self->base);
}

NativePhysicalFactoryCar* ConstructPhysicalFactoryCarStoragePrefix(NativePhysicalFactoryCar* self,
    NativeVehicleFactoryResource* resource, std::uint8_t constructionMode, std::uint8_t enabled) {
    auto* address = reinterpret_cast<NativeScoreVehicle*>(self);
    auto& state = GameVehicleFactory::Required().state;
    ConstructPhysicalCarStorage(&self->base, constructionMode, PhysicalCarConstructionDispatch(),
        car::VehicleScoreDamageServices::Required().materials);
    self->base.base.base.methods = &PhysicalFactoryCarMethods();
    self->base.controller.methods = reinterpret_cast<const NativeScoreVehicleControllerMethods*>(
        &PhysicalPrimaryFactoryMethods());
    self->base.secondaryController.methods = reinterpret_cast<const NativeScoreVehicleControllerMethods*>(
        &PhysicalSecondaryFactoryMethods());
    self->resource = resource;
    self->definition = resource->definition->block;
    self->definition28 = resource->component1c->definition->block;
    self->definition2c = resource->component20->definition->block;
    self->definition30 = resource->component24->definition->block;
    self->definition34 = resource->component2c->definition->block;
    self->segmentDefinition = resource->component30->definition->block;
    self->wheelDefinition = resource->component34->definition->block;
    self->mesh = nullptr;
    NativeActorReferenceObject* unretainedBodyClone = nullptr;
    NativeActorReferenceObject* unretainedSecondaryClone = nullptr;
    try {
    self->enabled = enabled;
    assignReference(self->base.additionalResource,
        reinterpret_cast<NativeGarageVisualResource*>(resource->component34->primary));
    self->secondaryVisual = resource->component34->secondary;
    assignReference(self->base.resource, resource->component24->primary);
    assignTemporaryReference(self->base.parameterSource,
        reinterpret_cast<NativeVehicleDamageParameterSource*>(resource->component24->secondary));
    self->visual = resource->visual;
    if (visualView(self->visual).paint->partCount <= 0) {
        auto* mesh = visualView(self->visual).mesh;
        assignTemporaryReference(self->mesh, cloneMethods(mesh).cloneMesh(mesh));
        cloneMethods(self->mesh).setFlags(self->mesh, 0);
    } else {
        if (resource->cloneMode > 1) {
            self->visual = cloneVisual(self->visual);
            if (self->visual != resource->visual)
                unretainedBodyClone = reference(self->visual);
        }
        assignTemporaryReference(self->mesh, visualView(self->visual).mesh);
    }
    if (visualView(self->base.additionalResource).paint->partCount > 0) {
        assignTemporaryReference(self->base.additionalResource, cloneVisual(self->base.additionalResource));
        if (self->secondaryVisual) {
            self->secondaryVisual = cloneMethods(self->secondaryVisual).cloneVisual(self->secondaryVisual);
            if (self->secondaryVisual != resource->component34->secondary)
                unretainedSecondaryClone = self->secondaryVisual;
        }
        if (self->base.parameterSource) {
            assignTemporaryReference(self->base.parameterSource,
                reinterpret_cast<NativeVehicleDamageParameterSource*>(
                    cloneMethods(self->base.parameterSource).cloneMesh(reference(self->base.parameterSource))));
        }
    }
    if (self->base.effects) {
        self->base.effects->methods->destroy(self->base.effects, 1);
        self->base.effects = nullptr;
    }
    auto* effectsAllocator = lrc_score_host::scoreAllocator;
    auto* effects = static_cast<NativeVehicleImpactEffects*>(
        effectsAllocator->methods->allocate(effectsAllocator, 0x144));
    if (effects) {
        try { ConstructVehicleAttachedEffects(effects, address, PhysicalAttachedEffectMethods()); }
        catch (...) { lrc_score_host::releaseAnyMemory(effects); throw; } //native state7
        effects->methods = &PhysicalFactoryEffectMethods(); //0055f75c
    }
    self->base.effects = effects;
    if (self->base.property) {
        DestroyPhysicalCarProperty(self->base.property, 1);
        self->base.property = nullptr;
    }
    auto* propertyAllocator = lrc_score_host::scoreAllocator;
    auto* property = static_cast<NativePhysicalCarPropertyStorage*>(
        propertyAllocator->methods->allocate(propertyAllocator, 0xa4));
    if (property) property->vehicle = address; //0055f778 ->004c98e8, remaining bytes untouched
    self->base.property = property;
    const auto* propertyName = state.propertyName;
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* properties = ProfileObject(*self->definition).GetBlockByName(propertyName);
    if (!properties) properties = &empty;
    if (self->base.damage) {
        self->base.damage->methods->destroy(self->base.damage, 1);
        self->base.damage = nullptr;
    }
    if (visualView(self->visual).mesh) {
        auto* allocator = lrc_score_host::temporaryAllocator; //0055f644, not scoreAllocator
        auto* damage = static_cast<VehicleScoreDamage*>(allocator->methods->allocate(allocator, 0x9c));
        if (damage) {
            try { ConstructFactoryVehicleDamage(damage, self->definition2c, self->visual); }
            catch (...) { lrc_score_host::releaseAnyMemory(damage); throw; } //native state9
        }
        self->base.damage = damage;
    } else self->base.damage = nullptr;
    self->base.base.cabrio = properties->GetBool("isCabrio", false);
    return self;
    } catch (...) {
        UnwindPhysicalFactoryCarConstruction(self);
        //No setup or wheel SceneInstance exists within this prefix. Its two
        //raw outer clones have not been retained/adopted, so Release(refs0)
        //would be invalid. Their real virtual deleting methods own their graph.
        destroyUnretainedClone(unretainedSecondaryClone);
        destroyUnretainedClone(unretainedBodyClone);
        throw;
    }
}

NativeScoreVehicle* ConstructPhysicalVehicle(NativeScoreVehicle* address,
    NativeVehicleFactoryResource* resource, std::uint8_t constructionMode, std::uint8_t enabled) {
    auto* self = reinterpret_cast<NativePhysicalFactoryCar*>(address);
    ConstructPhysicalFactoryCarStoragePrefix(self, resource, constructionMode, enabled);
    auto* bodyClone = self->visual != resource->visual ? reference(self->visual) : nullptr;
    auto* secondaryClone = self->secondaryVisual != resource->component34->secondary
        ? self->secondaryVisual : nullptr;
    try {
        PreparePhysicalFactoryCar(self);
        BindPhysicalVehicleParameters(address);
        SetPhysicalVehicleParameterMode(address, 0);
        return address;
    } catch (...) {
        //Preserve the full constructor's successful native reference sequence.
        //An outer clone not yet adopted by setup/SceneInstances is still refs0.
        //Delete it BEFORE those members can release/delete adopted clones;
        //mesh+A54 owns its own reference and damage cleanup does not read the
        //borrowed visual pointer. Already adopted clones are left to native
        //member teardown, with no extra Release from the construction host.
        destroyUnretainedClone(secondaryClone);
        destroyUnretainedClone(bodyClone);
        UnwindPhysicalFactoryCarConstruction(self);
        throw;
    }
}

}
