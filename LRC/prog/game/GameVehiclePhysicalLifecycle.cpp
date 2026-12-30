#include "GameVehiclePhysicalLifecycle.h"
#include "GameVehiclePhysicalMethods.h"
#include "GameVehicleFactory.h"
#include "GameVehicleFactoryLoaders.h"
#include "GameVehicleDamageOwners.h"
#include "GameVehicleWheelEffects.h"
#include "GameVehicleObjectSounds.h"
#include "GameVehicleEngineSounds.h"
#include "GameVehicleGroundClone.h"
#include "GamePhysicalVector.h"
#include "GamePlayer.h"
#include "ScoreContactEvents.h"
#include "ScoreReplayServices.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_global_names.h"
#include "recovery/game_resources.h"
#include <windows.h>
#include <exception>
#include <utility>

extern "C" int __cdecl _purecall();

namespace {
using namespace lrc;
using namespace lrc::game;

// Destruction also runs for placement objects. Register the members in
// construction order so the compiler unwinds the rest if a callback throws.
template<class F> struct Member {
    F destroy;
    ~Member() noexcept(false) { destroy(); }
};
template<class F> Member(F) -> Member<F>;

foundation::GlobalNameMap** deviceNames;

template<class T> void releaseMemory(T*& memory) {
    if (memory) lrc_score_host::releaseAnyMemory(memory);
    memory = nullptr;
}

template<class T> void releaseReference(T*& slot) {
    auto* object = std::exchange(slot, nullptr);
    if (object) ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(object));
}

// A table destructor releases its allocation but leaves the header intact.
// Only groups.release() below explicitly clears the table for reuse.
void releaseBuffer(NativeScoreAllocator* allocator, void* entries) {
    if (entries) allocator->methods->release(allocator, entries);
}
template<class T> void releaseTable(const T& table) {
    releaseBuffer(table.allocator, table.entries);
}
void releaseText(const NativeScoreString& name) {
    releaseBuffer(name.allocator, name.characters);
}
void releaseSegments(ScoreNativeTable<NativeReplaySegment>& segments) {
    for (int i = 0; i < segments.count; ++i) {
        auto& segment = segments.entries[i];
        Member name{[&] { releaseText(segment.name); }};
        Member bodies{[&] { releaseBuffer(segment.bodyIndexAllocator, segment.bodyIndices); }};
        Member elements{[&] { releaseBuffer(segment.elementAllocator, segment.elements); }};
        releaseBuffer(segment.storageAllocator, segment.storage);
    }
    releaseTable(segments);
}
NativePhysicalFactoryWheel& wheelAt(NativePhysicalVehicleStorage& vehicle, int index) {
    static_assert(sizeof(NativePhysicalFactoryWheel) == sizeof(NativeScoreWheel));
    return reinterpret_cast<NativePhysicalFactoryWheel*>(vehicle.wheels.entries)[index];
}
void releaseWheelNames(NativePhysicalVehicleStorage& vehicle) {
    for (int i = 0; i < vehicle.wheels.count; ++i)
        releaseText(wheelAt(vehicle, i).name);
    releaseTable(vehicle.wheels);
}
void releaseSteering(NativePhysicalSteeringConfiguration& steering) {
    releaseMemory(steering.secondKeySamples);
    releaseMemory(steering.firstKeySamples);
    releaseMemory(steering.speedSamples);
}
void __fastcall releaseBinding(NativeVehicleParameterBinding* binding) {
    releaseReference(binding->owner);
}
void __fastcall releaseName(std::int32_t* handle) {
    if (*handle != -1) (*deviceNames)->Release(*handle);
}

template<class T, size_t N> void releaseArray(T (&entries)[N], void (__fastcall* destroy)(T*)) {
    DestroyPhysicalArray(entries, sizeof(T), N,
        reinterpret_cast<NativePhysicalElementDestructor>(destroy));
}

template<class T> void destroyOwned(T*& object) {
    if (object) {
        object->methods->destroy(object, 1);
        object = nullptr;
    }
}
template<class T> void destroyScene(T*& scene) {
    auto* instance = reinterpret_cast<NativeActorSceneInstance*>(scene);
    if (instance) {
        instance->methods->destroy(instance, 1);
        scene = nullptr;
    }
}
void releaseSound(NativeVehicleEngineSound*& sound) {
    if (sound) {
        sound->release();
        sound = nullptr;
    }
}

using Primary = NativePhysicalPrimaryController;
using Secondary = NativePhysicalSecondaryController;

NativePhysicalCarStorage& parent(Primary* self) {
    return *reinterpret_cast<NativePhysicalCarStorage*>(
        reinterpret_cast<unsigned char*>(self) - offsetof(NativePhysicalCarStorage, controller));
}
NativePhysicalCarStorage& parent(Secondary* self) {
    return *reinterpret_cast<NativePhysicalCarStorage*>(
        reinterpret_cast<unsigned char*>(self) - offsetof(NativePhysicalCarStorage, secondaryController));
}
NativeScoreVehicle* __fastcall vehicle(Primary* self) {
    return reinterpret_cast<NativeScoreVehicle*>(&parent(self));
}
void __fastcall destroyBase(Primary* self, void*, std::uint32_t flags) {
    self->methods = &PhysicalPrimaryBaseMethods();
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall destroyCar(Primary* self, void*, std::uint32_t flags) {
    DestroyPhysicalCar(vehicle(self), nullptr, flags);
}
void __fastcall destroyFactoryCar(Primary* self, void*, std::uint32_t flags) {
    DestroyPhysicalFactoryCar(vehicle(self), nullptr, flags);
}
void __fastcall writeTransform(Primary* self, void*, NativeScoreTransform* output) {
    auto* car = vehicle(self);
    car->methods->writeTransform(car, output);
}
void __fastcall writeVelocity(Primary* self, void*, NativeScoreVector* output) {
    *output = parent(self).base.base.velocity;
}
void __fastcall writeAngularVelocity(Primary* self, void*, NativeScoreVector* output) {
    *output = parent(self).base.base.angularVelocity;
}
void __fastcall setEnabled(Primary* self, void*, std::uint8_t enabled) {
    parent(self).base.base.enabled04 = enabled;
}
float __fastcall boostValue(Primary* self) {
    const auto& base = parent(self).base;
    if (!(base.torqueBoost >= 0.01f)) return 0;
    const double mean = double(base.sampleSum) / base.scratchCapacity;
    return float((lrc::game::vehicle_math::Vector(base.base.velocity).length() * mean) * base.torqueBoost);
}
void __fastcall writeBounds(Secondary* self, void*, NativePhysicalControllerBounds* bounds) {
    auto& car = parent(self);
    ModifierVehiclePosition(reinterpret_cast<NativeScoreVehicle*>(&car), &bounds->position);
    bounds->radius = car.base.base.field1b0;
    bounds->radiusSquared = bounds->radius * bounds->radius;
}
std::uint8_t __fastcall queryState(Secondary* self) {
    return parent(self).base.base.reflectionRenderState == 2;
}
void __fastcall writePresentation(Secondary* self, void*, NativeActorPresentationData* output) {
    auto* setup = static_cast<NativeActorSceneInstance*>(parent(self).base.base.setup);
    // This interface requests the full 0x6c record at node 0, including
    // the words following the transform. The scene's +18 slot is distinct.
    using GetRecord = const NativeActorPresentationData* (__thiscall*)(NativeActorSceneInstance*, int);
    *output = *reinterpret_cast<GetRecord>(setup->methods->nodeMatrix)(setup, 0);
}
void __fastcall submit(Secondary* self, void*, std::uint32_t value) {
    SubmitPhysicalVehicle(reinterpret_cast<NativeScoreVehicle*>(&parent(self)), nullptr, value);
}
std::uint8_t __fastcall hasField(Secondary* self) { return self->field04 != 0; }
void __fastcall setField(Secondary* self, void*, std::uint32_t value) { self->field04 = value; }
std::uint32_t __fastcall bindVisual(VehicleScoreDamage* self, void*, std::uint32_t value) {
    BindFactoryDamageVisual(self, reinterpret_cast<NativeGarageVisualResource*>(value));
    return value;
}

// The original vtables use thiscall. Fastcall callbacks with stack arguments
// reserve the otherwise unused EDX parameter and have the same stack cleanup.
template<class Function, class Source> Function controllerCallback(Source source) {
    return reinterpret_cast<Function>(source);
}
const NativePhysicalPrimaryControllerMethods primaryBase = {
    controllerCallback<decltype(primaryBase.destroy)>(&destroyBase),
    reinterpret_cast<decltype(primaryBase.writeTransform)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.writeVelocity)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.writeAngularVelocity)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.setEnabled)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.vehicle)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.queryValue)>(&_purecall),
};
const NativePhysicalPrimaryControllerMethods primaryCar = {
    controllerCallback<decltype(primaryCar.destroy)>(&destroyCar),
    controllerCallback<decltype(primaryCar.writeTransform)>(&writeTransform),
    controllerCallback<decltype(primaryCar.writeVelocity)>(&writeVelocity),
    controllerCallback<decltype(primaryCar.writeAngularVelocity)>(&writeAngularVelocity),
    controllerCallback<decltype(primaryCar.setEnabled)>(&setEnabled),
    controllerCallback<decltype(primaryCar.vehicle)>(&vehicle),
    controllerCallback<decltype(primaryCar.queryValue)>(&boostValue),
};
const NativePhysicalPrimaryControllerMethods primaryFactory = {
    controllerCallback<decltype(primaryFactory.destroy)>(&destroyFactoryCar),
    controllerCallback<decltype(primaryFactory.writeTransform)>(&writeTransform),
    controllerCallback<decltype(primaryFactory.writeVelocity)>(&writeVelocity),
    controllerCallback<decltype(primaryFactory.writeAngularVelocity)>(&writeAngularVelocity),
    controllerCallback<decltype(primaryFactory.setEnabled)>(&setEnabled),
    controllerCallback<decltype(primaryFactory.vehicle)>(&vehicle),
    controllerCallback<decltype(primaryFactory.queryValue)>(&boostValue),
};
const NativePhysicalSecondaryControllerMethods secondaryBase = {
    reinterpret_cast<decltype(secondaryBase.writeBounds)>(&_purecall),
    reinterpret_cast<decltype(secondaryBase.queryState)>(&_purecall),
    reinterpret_cast<decltype(secondaryBase.writePresentation)>(&_purecall),
    reinterpret_cast<decltype(secondaryBase.submit)>(&_purecall),
    controllerCallback<decltype(secondaryBase.field04IsSet)>(&hasField),
    controllerCallback<decltype(secondaryBase.setField04)>(&setField),
};
const NativePhysicalSecondaryControllerMethods secondaryCar = {
    controllerCallback<decltype(secondaryCar.writeBounds)>(&writeBounds),
    controllerCallback<decltype(secondaryCar.queryState)>(&queryState),
    controllerCallback<decltype(secondaryCar.writePresentation)>(&writePresentation),
    controllerCallback<decltype(secondaryCar.submit)>(&submit),
    controllerCallback<decltype(secondaryCar.field04IsSet)>(&hasField),
    controllerCallback<decltype(secondaryCar.setField04)>(&setField),
};
const VehicleScoreDamageMethods factoryDamage = {
    controllerCallback<decltype(factoryDamage.destroy)>(&DestroyFactoryVehicleDamage),
    controllerCallback<decltype(factoryDamage.setDeformEnabled)>(&bindVisual),
};

int physicalArrayUnwindFilter(std::uint32_t code) {
    if (code == 0xe06d7363u) std::terminate(); //007be382→007c4ee1
    return EXCEPTION_CONTINUE_SEARCH; //native filter returns0 for all other exceptions
}
void __stdcall physicalArrayUnwind(void* position, std::int32_t stride,
    std::int32_t count, NativePhysicalElementDestructor destroy) {
    //007be32a gets the address of the failed element and count already decremented
    //by007be388. It skips that element and unwinds the remaining ones backwards.
    __try {
        while (--count >= 0) {
            position = static_cast<unsigned char*>(position) - stride;
            destroy(position);
        }
    } __except (physicalArrayUnwindFilter(GetExceptionCode())) {
        //The original EXCEPTION_EXECUTE_HANDLER continuation is unreachable:
        //the C++ exception case calls terminate; all other cases continue search.
    }
}
}

namespace lrc::game {

const NativePhysicalPrimaryControllerMethods& PhysicalPrimaryBaseMethods() { return primaryBase; }
const NativePhysicalPrimaryControllerMethods& PhysicalPrimaryCarMethods() { return primaryCar; }
const NativePhysicalPrimaryControllerMethods& PhysicalPrimaryFactoryMethods() { return primaryFactory; }
const NativePhysicalSecondaryControllerMethods& PhysicalSecondaryBaseMethods() { return secondaryBase; }
const NativePhysicalSecondaryControllerMethods& PhysicalSecondaryCarMethods() { return secondaryCar; }
const NativePhysicalSecondaryControllerMethods& PhysicalSecondaryFactoryMethods() { return secondaryCar; }
const VehicleScoreDamageMethods& PhysicalFactoryDamageMethods() { return factoryDamage; }

void BindPhysicalLifecycleOwners() {
    deviceNames = &GamePlayerServices::Required().names;
}

void __stdcall DestroyPhysicalArray(void* position, std::int32_t stride,
    std::int32_t count, NativePhysicalElementDestructor destroy) {
    //007be388 performs DWORD multiply/add, including the native wrapping behavior.
    auto address = reinterpret_cast<std::uintptr_t>(position);
    address += static_cast<std::uint32_t>(stride) * static_cast<std::uint32_t>(count);
    position = reinterpret_cast<void*>(address);
    std::uint32_t completed = 0;
    __try {
        while (--count >= 0) {
            position = static_cast<unsigned char*>(position) - stride;
            destroy(position);
        }
        completed = 1;
    } __finally {
        if (!completed) physicalArrayUnwind(position, stride, count, destroy);
    }
}

void __fastcall DestroyPhysicalObjectMembers(NativePhysicalObjectStorage* self) {
    self->methods = &PhysicalObjectMethods();
    Member positions{[&] { releaseTable(self->initialBodyPositions); }};
    Member first{[&] { DestroyPhysicalScratch(&self->scratchB4); }};
    Member second{[&] { DestroyPhysicalScratch(&self->scratchD4); }};
    Member name{[&] { releaseText(self->name); }};
    Member bodies{[&] { releaseTable(self->bodies); }};
    Member fixed{[&] { releaseTable(self->fixedPoints); }};
    Member constraints{[&] { releaseTable(self->constraints); }};
    Member segments{[&] { releaseSegments(self->segments); }};

    if (auto* owner = self->collisionOwner) {
        using Release = void (__thiscall*)(NativeScoreModifierOwner*);
        reinterpret_cast<Release>(owner->methods->unknown00[1])(owner);
        self->collisionOwner = nullptr;
    }
    if (self->ground) {
        auto* clone = &self->ground->base;
        clone->methods->destroy(clone, 1);
        self->ground = nullptr;
    }
    destroyScene(self->setup);
    for (auto& sound : self->objectSounds) destroyOwned(sound);
}

void __fastcall DestroyPhysicalMaterialControlMembers(NativePhysicalMaterialControl* self) {
    Member first{[&] { DestroyPhysicalMaterialSelector(&self->selectors[0]); }};
    Member second{[&] { DestroyPhysicalMaterialSelector(&self->selectors[1]); }};
    Member third{[&] { DestroyPhysicalMaterialSelector(&self->selectors[2]); }};
    releaseTable(self->storage);
}

void __fastcall DestroyPhysicalVehicleMembers(NativePhysicalVehicleStorage* self) {
    self->base.methods = &PhysicalVehicleBaseMethods();
    Member base{[&] { DestroyPhysicalObjectMembers(&self->base); }};
    Member samples{[&] { releaseMemory(self->scratchValues); }};
    Member angles{[&] { releaseMemory(self->wheelAngleSamples); }};
    Member first{[&] { DestroyPhysicalMaterialSelector(&self->selector394); }};
    Member second{[&] { DestroyPhysicalMaterialSelector(&self->selector3ac); }};
    Member scratch{[&] {
        for (int i = 0; i < self->classScratch.count; ++i)
            DestroyPhysicalScratch(&self->classScratch.entries[i]);
        releaseTable(self->classScratch);
    }};
    Member fields{[&] { releaseTable(self->peakImpacts); }};
    Member materials{[&] { DestroyPhysicalMaterialControlMembers(&self->materialControl); }};
    Member helpers{[&] { releaseTable(self->helpers); }};
    Member transfer{[&] { releaseTable(self->transferNodes); }};
    Member wheels{[&] { releaseWheelNames(*self); }};
    Member working{[&] { releaseTable(self->working); }};

    for (int i = 0; i < self->wheels.count; ++i) {
        ReleasePhysicalWheelEffect(wheelAt(*self, i).effect);
        destroyScene(wheelAt(*self, i).scene);
    }
    auto& sounds = self->sounds;
    destroyOwned(sounds.horn);
    destroyOwned(sounds.alarm);
    destroyOwned(sounds.upshift);
    destroyOwned(sounds.downshift);
    releaseSound(sounds.engine);
    releaseSound(sounds.exhaust);
    for (int i = 0; i < self->helpers.count; ++i)
        lrc_score_host::releaseAnyMemory(self->helpers.entries[i]);
}

void __fastcall DestroyPhysicalCarMembers(NativePhysicalCarStorage* self) {
    const auto& dispatch = PhysicalCarConstructionDispatch();
    self->base.base.methods = &dispatch.car;
    self->controller.methods = &dispatch.controller;
    self->secondaryController.methods = &dispatch.secondary;

    Member base{[&] { DestroyPhysicalVehicleMembers(&self->base); }};
    Member names{[&] { releaseArray(self->deviceNames, releaseName); }};
    Member primary{[&] { self->controller.methods = &dispatch.controllerBase; }};
    Member parameters{[&] { releaseTable(self->parameters); }};
    Member values{[&] { releaseTable(self->sourceValues); }};
    Member overrideNames{[&] {
        for (int i = 0; i < self->overrideNames.count; ++i)
            releaseText(self->overrideNames.entries[i]);
        releaseTable(self->overrideNames);
    }};
    Member overrides{[&] { releaseTable(self->overrideValues); }};
    Member additional{[&] { releaseReference(self->additionalResource); }};
    Member resource{[&] { releaseReference(self->resource); }};
    Member source{[&] { releaseReference(self->parameterSource); }};
    Member bindings{[&] { releaseArray(self->bindings, releaseBinding); }};
    Member events{[&] { releaseReference(self->eventSink); }};
    Member steering{[&] { releaseSteering(self->steering); }};
    Member scratch{[&] { releaseMemory(self->scratchValues); }};
    Member camera{[&] { releaseText(self->cameraConfig); }};

    releaseMemory(self->field9b8);
    self->gameOwner = nullptr;
    if (self->property) {
        DestroyPhysicalCarProperty(self->property, 1);
        self->property = nullptr;
    }
    destroyScene(self->alternateScene);
    if (self->contacts) {
        self->contacts->destroy();
        releaseMemory(self->contacts);
    }
    destroyOwned(self->damage);
    if (auto* effects = self->effects) effects->methods->destroy(effects, 1);
    destroyScene(self->scene);
}

void __fastcall DestroyPhysicalDamageGroup(NativeVehicleDamageGroup* self, void*, std::uint32_t flags) {
    {
        Member name{[&] { releaseText(self->name); }};
        releaseTable(self->nodes);
    }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}

void __fastcall DestroyPhysicalDamageMembers(VehicleScoreDamage* self) {
    self->methods = &BaseVehicleDamageMethods();
    Member contacts{[&] { releaseBuffer(self->contactAllocator, self->contacts); }};
    Member damage{[&] { releaseBuffer(self->nodeDamageAllocator, self->nodeDamage); }};
    Member profile{[&] { VehicleDamageProfile(*self).~DataBlock(); }};
    Member groups{[&] { releaseTable(self->groups); }};

    if (self->contacts)
        for (int i = 0; i < self->contactCount; ++i)
            lrc_score_host::releaseAnyMemory(self->contacts[i].entries);
    for (int i = 0; i < self->groups.count; ++i)
        if (auto* group = self->groups.entries[i]) DestroyPhysicalDamageGroup(group, nullptr, 1);
    self->groups.release();
}

void __fastcall DestroyPhysicalAttachedEffectMembers(NativeVehicleImpactEffects* self) {
    self->methods = &PhysicalAttachedEffectMethods();
    Member effects{[&] { releaseTable(self->effects); }};
    Member shadows{[&] { releaseTable(self->shadows); }};
    Member transforms{[&] { releaseTable(self->exhaustTransforms); }};
    Member flames{[&] { releaseTable(self->wheelFlameCounters); }};
    ReleaseVehicleAttachedTrash(self);
    ReleaseVehicleAttachedParticles(self);
    for (int i = 0; i < self->effects.count; ++i)
        if (auto* effect = self->effects.entries[i]) effect->methods->destroy(effect, 1);
}

void __fastcall DestroyPhysicalObject(NativeScoreVehicle* self, void*, std::uint32_t flags) {
    DestroyPhysicalObjectMembers(reinterpret_cast<NativePhysicalObjectStorage*>(self));
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall DestroyPhysicalVehicle(NativeScoreVehicle* self, void*, std::uint32_t flags) {
    DestroyPhysicalVehicleMembers(reinterpret_cast<NativePhysicalVehicleStorage*>(self));
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall DestroyPhysicalCar(NativeScoreVehicle* self, void*, std::uint32_t flags) {
    DestroyPhysicalCarMembers(reinterpret_cast<NativePhysicalCarStorage*>(self));
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall DestroyPhysicalFactoryCar(NativeScoreVehicle* self, void*, std::uint32_t flags) {
    auto& car = *reinterpret_cast<NativePhysicalFactoryCar*>(self);
    car.base.base.base.methods = &PhysicalFactoryCarMethods();
    car.base.controller.methods =
        reinterpret_cast<const NativeScoreVehicleControllerMethods*>(&PhysicalPrimaryFactoryMethods());
    car.base.secondaryController.methods =
        reinterpret_cast<const NativeScoreVehicleControllerMethods*>(&PhysicalSecondaryFactoryMethods());
    {
        Member base{[&] { DestroyPhysicalCarMembers(&car.base); }};
        Member mesh{[&] { releaseReference(car.mesh); }};
        // A zero handle is also broadcast to the registered resource factories.
        GameVehicleFactory::Required().Resources().Release(reinterpret_cast<resources::ResourceHandle>(car.resource));
    }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall DestroyFactoryVehicleDamage(VehicleScoreDamage* self, void*, std::uint32_t flags) {
    DestroyVehicleScoreDamage(self, flags);
}
void __fastcall DestroyFactoryVehicleEffects(NativeVehicleImpactEffects* self, void*, std::uint32_t flags) {
    DestroyPhysicalAttachedEffectMembers(self);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}

} // namespace lrc::game
