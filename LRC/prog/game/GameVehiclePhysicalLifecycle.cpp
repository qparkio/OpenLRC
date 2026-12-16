#include "GameVehiclePhysicalLifecycle.h"
#include "GameVehiclePhysicalMethods.h"
#include "GameVehicleFactory.h"
#include "GameVehicleDamageOwners.h"
#include "GameVehicleWheelEffects.h"
#include "GameVehicleNativeException.h"
#include "GamePlayer.h"
#include "ScoreContactEvents.h"
#include "ScoreReplayServices.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_global_names.h"
#include "recovery/game_resources.h"
#include <windows.h>
#include <exception>

extern "C" int __cdecl _purecall();

namespace {
using namespace lrc;
using namespace lrc::game;
#include "GameVehiclePhysicalLifecycleConstants.inc"
#include "GameVehiclePhysicalLifecycleDeclarations.inc"

void __fastcall physicalLifetimeRawTable(const NativePhysicalRawTable* table) {
    if (table->entries) table->allocator->methods->release(table->allocator, table->entries);
    //00402470/0044301c do not clear the released table's four header words.
}
void __fastcall physicalLifetimeReleaseMemory(void* memory) {
    lrc_score_host::releaseAnyMemory(memory); //007a792c,ECX receiver
}
void __fastcall physicalLifetimeReleaseReference(NativeActorReferenceObject* object) {
    ReleaseActorReference(object); //00688104,canonical registry owner
}
void __fastcall physicalLifetimeReferenceMember(NativeActorReferenceObject** reference) {
    auto* object = *reference;
    *reference = nullptr; //005a3534 publishes null before invoking Release
    if (object) ReleaseActorReference(object);
}
void __fastcall physicalLifetimeProperty(NativePhysicalCarPropertyStorage* property, void*,
    std::uint32_t flags) { DestroyPhysicalCarProperty(property, flags); }
void __fastcall physicalLifetimeMaterialSelector(NativePhysicalMaterialSelector* selector) {
    DestroyPhysicalMaterialSelector(selector); //006911a4,existing physical storage owner
}
void __fastcall physicalLifetimeMaterialControl(NativePhysicalMaterialControl* control) {
    DestroyPhysicalMaterialControlMembers(control);
}
void __fastcall physicalLifetimeDamageGroup(NativeVehicleDamageGroup* group, void*,
    std::uint32_t flags) { DestroyPhysicalDamageGroup(group, nullptr, flags); }
void __fastcall physicalLifetimeDamageGroups(VehicleScoreDamage* owner) {
    BuildVehicleDamageGroups(owner); //004c8688
}
void __fastcall physicalLifetimeContactMembers(ScoreContactEvents* owner) {
    owner->destroy(); //004cf8ac,secondary array then primary
}
void __fastcall physicalLifetimeTrash(NativeVehicleImpactEffects* owner) { ReleaseVehicleAttachedTrash(owner); }
void __fastcall physicalLifetimeParticles(NativeVehicleImpactEffects* owner) { ReleaseVehicleAttachedParticles(owner); }
void __fastcall physicalLifetimeDataBlock(foundation::DataBlock* block) {
    block->~DataBlock(); //00680464,actual semantic object in the native+28 placement storage
}
void __fastcall physicalLifetimeResource(NativeVehicleFactoryResource* resource) {
    //006c05e0 broadcasts even a zero resource to every registered factory.
    GameVehicleFactory::Required().Resources().Release(reinterpret_cast<resources::ResourceHandle>(resource));
}
void __fastcall physicalLifetimeReleaseName(foundation::GlobalNameMap* names, void*,
    std::int32_t handle) { names->Release(handle); } //006dfa3c,RET04
NativeScoreVector* __fastcall physicalLifetimePosition(NativeScoreVehicle* vehicle, void*,
    NativeScoreVector* result) { return ModifierVehiclePosition(vehicle, result); } //0048297c,RET04

#include "GameVehiclePhysicalLifecycleUnwindActions.inc"
}

#include "GameVehiclePhysicalLifecycleUnwindInfo.inc"

namespace {
#include "GameVehiclePhysicalLifecycleBodies.inc"

template<class Function> Function physicalLifetimeCallback(void (__cdecl* source)()) {
    //Source kernels have their original ECX/stack convention and RET byte count.
    return reinterpret_cast<Function>(source);
}
const NativePhysicalPrimaryControllerMethods primaryBase = {
    physicalLifetimeCallback<decltype(primaryBase.destroy)>(&physicalLifetimeNative0048e010),
    reinterpret_cast<decltype(primaryBase.writeTransform)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.writeVelocity)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.writeAngularVelocity)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.setEnabled)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.vehicle)>(&_purecall),
    reinterpret_cast<decltype(primaryBase.queryValue)>(&_purecall),
};
const NativePhysicalPrimaryControllerMethods primaryCar = {
    physicalLifetimeCallback<decltype(primaryCar.destroy)>(&physicalLifetimeNative0049dacc),
    physicalLifetimeCallback<decltype(primaryCar.writeTransform)>(&physicalLifetimeNative004a8bc0),
    physicalLifetimeCallback<decltype(primaryCar.writeVelocity)>(&physicalLifetimeNative004a8bd8),
    physicalLifetimeCallback<decltype(primaryCar.writeAngularVelocity)>(&physicalLifetimeNative004a8bfc),
    physicalLifetimeCallback<decltype(primaryCar.setEnabled)>(&physicalLifetimeNative004a8c2c),
    physicalLifetimeCallback<decltype(primaryCar.vehicle)>(&physicalLifetimeNative004a8c20),
    physicalLifetimeCallback<decltype(primaryCar.queryValue)>(&physicalLifetimeNative004a8c3c),
};
const NativePhysicalPrimaryControllerMethods primaryFactory = {
    physicalLifetimeCallback<decltype(primaryFactory.destroy)>(&physicalLifetimeNative0055e4b4),
    physicalLifetimeCallback<decltype(primaryFactory.writeTransform)>(&physicalLifetimeNative004a8bc0),
    physicalLifetimeCallback<decltype(primaryFactory.writeVelocity)>(&physicalLifetimeNative004a8bd8),
    physicalLifetimeCallback<decltype(primaryFactory.writeAngularVelocity)>(&physicalLifetimeNative004a8bfc),
    physicalLifetimeCallback<decltype(primaryFactory.setEnabled)>(&physicalLifetimeNative004a8c2c),
    physicalLifetimeCallback<decltype(primaryFactory.vehicle)>(&physicalLifetimeNative004a8c20),
    physicalLifetimeCallback<decltype(primaryFactory.queryValue)>(&physicalLifetimeNative004a8c3c),
};
const NativePhysicalSecondaryControllerMethods secondaryBase = {
    reinterpret_cast<decltype(secondaryBase.writeBounds)>(&_purecall),
    reinterpret_cast<decltype(secondaryBase.queryState)>(&_purecall),
    reinterpret_cast<decltype(secondaryBase.writePresentation)>(&_purecall),
    reinterpret_cast<decltype(secondaryBase.submit)>(&_purecall),
    physicalLifetimeCallback<decltype(secondaryBase.field04IsSet)>(&physicalLifetimeNative00424e30),
    physicalLifetimeCallback<decltype(secondaryBase.setField04)>(&physicalLifetimeNative00772858),
};
const NativePhysicalSecondaryControllerMethods secondaryCar = {
    physicalLifetimeCallback<decltype(secondaryCar.writeBounds)>(&physicalLifetimeNative004a93d8),
    physicalLifetimeCallback<decltype(secondaryCar.queryState)>(&physicalLifetimeNative004a9420),
    physicalLifetimeCallback<decltype(secondaryCar.writePresentation)>(&physicalLifetimeNative004a9434),
    physicalLifetimeCallback<decltype(secondaryCar.submit)>(&physicalLifetimeNative0049dad8),
    physicalLifetimeCallback<decltype(secondaryCar.field04IsSet)>(&physicalLifetimeNative00424e30),
    physicalLifetimeCallback<decltype(secondaryCar.setField04)>(&physicalLifetimeNative00772858),
};
const VehicleScoreDamageMethods factoryDamage = {
    physicalLifetimeCallback<decltype(factoryDamage.destroy)>(&physicalLifetimeNative0054ba7c),
    physicalLifetimeCallback<decltype(factoryDamage.setDeformEnabled)>(&physicalLifetimeNative0055ee50),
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
    physicalLifetimeTable009c7d60 = &PhysicalObjectMethods();
    physicalLifetimeTable009c9460 = &PhysicalVehicleBaseMethods();
    physicalLifetimeTable009c9520 = &PhysicalCarMethods();
    physicalLifetimeTable009dc400 = &PhysicalFactoryCarMethods();
    physicalLifetimeTable009c9388 = &PhysicalPrimaryBaseMethods();
    physicalLifetimeTable009c9600 = &PhysicalPrimaryCarMethods();
    physicalLifetimeTable009dc4e0 = &PhysicalPrimaryFactoryMethods();
    physicalLifetimeTable009c96e0 = &PhysicalSecondaryCarMethods();
    physicalLifetimeTable009dc5c0 = &PhysicalSecondaryFactoryMethods();
    physicalLifetimeTable009c6b88 = &PhysicalAttachedEffectMethods();
    physicalLifetimeTable009dc6a0 = &PhysicalFactoryEffectMethods();
    physicalLifetimeTable009dc6b0 = &PhysicalFactoryDamageMethods();
    physicalLifetimeTable009cbd60 = &BaseVehicleDamageMethods();
    physicalLifetimeNames = &GamePlayerServices::Required().names;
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

__declspec(naked) void __fastcall DestroyPhysicalObject(NativeScoreVehicle*, void*, std::uint32_t) {
    __asm { JMP physicalLifetimeNative00471aa8 }
}
__declspec(naked) void __fastcall DestroyPhysicalVehicle(NativeScoreVehicle*, void*, std::uint32_t) {
    __asm { JMP physicalLifetimeNative0048e0c4 }
}
__declspec(naked) void __fastcall DestroyPhysicalCar(NativeScoreVehicle*, void*, std::uint32_t) {
    __asm { JMP physicalLifetimeNative0048e0e4 }
}
__declspec(naked) void __fastcall DestroyPhysicalFactoryCar(NativeScoreVehicle*, void*, std::uint32_t) {
    __asm { JMP physicalLifetimeNative0054b9bc }
}
__declspec(naked) void __fastcall DestroyFactoryVehicleDamage(VehicleScoreDamage*, void*, std::uint32_t) {
    __asm { JMP physicalLifetimeNative0054ba7c }
}
__declspec(naked) void __fastcall DestroyFactoryVehicleEffects(NativeVehicleImpactEffects*, void*, std::uint32_t) {
    __asm { JMP physicalLifetimeNative0054badc }
}
__declspec(naked) void __fastcall DestroyPhysicalCarMembers(NativePhysicalCarStorage*) {
    __asm { JMP physicalLifetimeNative0048e104 }
}
__declspec(naked) void __fastcall DestroyPhysicalVehicleMembers(NativePhysicalVehicleStorage*) {
    __asm { JMP physicalLifetimeNative0048eb44 }
}
__declspec(naked) void __fastcall DestroyPhysicalObjectMembers(NativePhysicalObjectStorage*) {
    __asm { JMP physicalLifetimeNative00471ac8 }
}
__declspec(naked) void __fastcall DestroyPhysicalDamageMembers(VehicleScoreDamage*) {
    __asm { JMP physicalLifetimeNative004c759c }
}
__declspec(naked) void __fastcall DestroyPhysicalAttachedEffectMembers(NativeVehicleImpactEffects*) {
    __asm { JMP physicalLifetimeNative00462a10 }
}
__declspec(naked) void __fastcall DestroyPhysicalDamageGroup(NativeVehicleDamageGroup*, void*, std::uint32_t) {
    __asm { JMP physicalLifetimeNative004c7244 }
}
__declspec(naked) void __fastcall DestroyPhysicalMaterialControlMembers(NativePhysicalMaterialControl*) {
    __asm { JMP physicalLifetimeNative004a221c }
}

}
#include "GameVehiclePhysicalLifecycle.lifted_thunks.inc"
