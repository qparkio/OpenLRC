#include "GameVehicleCarStorage.h"
#include "GameVehicleFactory.h"
#include "GameVehicleDamageOwners.h"
#include "GameVehiclePhysicalLifecycle.h"
#include "GamePlayer.h"
#include "ScoreContactEvents.h"
#include "integration/GameIniFiles.h"
#include <algorithm>
#include <cstring>

#include "GameVehicleCarConstants.inc"

namespace lrc::game {
namespace {

constexpr const char* deviceNames[12] = {
    nullptr, "two_wheel", "two_wheel", "braked_overturn", "fly_rotate", "turbo",
    "force_field", "air_auto_adjust", "attack1", "attack2", "shock_wave", "regeneration"
};

float storedFloat(std::uint32_t bits) noexcept {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

__declspec(naked) void __fastcall rotateInitialCarTransform(NativePhysicalCarStorage*) {
    __asm {
        PUSH EBP
        PUSH EBX
        PUSH ESI
        PUSH EDI
        SUB ESP,0xc0
        LEA EBP,[ESP + 0xc0]
        MOV dword ptr [EBP - 0x28],ECX
        XOR ECX,ECX
#include "GameVehicleCarRotation.inc"
        ADD ESP,0xc0
        POP EDI
        POP ESI
        POP EBX
        POP EBP
        RET
    }
}

}

void LoadPhysicalCarDriftConfiguration(NativePhysicalCarStorage* self) {
    auto& factory = GameVehicleFactory::Required();
    factory.PhysicsConfiguration().SelectSection("car"); //PE009bc694
    self->driftEnabled = factory.PhysicsConfiguration().GetBool("ctrl_drift_enable", false) != 0;
    self->driftParameters[0] = static_cast<float>(ScoreIniReal(factory.PhysicsConfiguration(), "ctrl_drift_sidespeed", 0));
    self->driftParameters[1] = static_cast<float>(ScoreIniReal(factory.PhysicsConfiguration(), "ctrl_drift_wheelang", 0));
    self->driftParameters[2] = static_cast<float>(ScoreIniReal(factory.PhysicsConfiguration(), "ctrl_drift_wvel_fall_to", 0));
    self->driftParameters[3] = static_cast<float>(ScoreIniReal(factory.PhysicsConfiguration(), "ctrl_drift_fric_k", 0));
    self->driftParameters[4] = static_cast<float>(ScoreIniReal(factory.PhysicsConfiguration(), "ctrl_drift_return_k", 0));
    self->driftParameters[5] = static_cast<float>(ScoreIniReal(factory.PhysicsConfiguration(), "ctrl_drift_gasfactor", 0));
    self->driftParameters[6] = static_cast<float>(ScoreIniReal(factory.PhysicsConfiguration(), "ctrl_drift_max_world_impulse", 1));
    self->base.field4dc = static_cast<float>(ScoreIniReal(factory.PhysicsConfiguration(), "wheel_axial_fric_mul", 1));
}

NativePhysicalCarStorage* ConstructPhysicalCarStorage(NativePhysicalCarStorage* self,
    std::uint8_t mode, const NativePhysicalCarDispatch& dispatch,
    physics::PhysicalMaterials& materials) {
    ConstructPhysicalVehicleStorage(&self->base, dispatch.physicalBase, dispatch.vehicleBase, materials);
    std::fill_n(self->deviceNames, 12, -1);
    std::fill_n(self->fields5ec + 4, 6, 0u);
    try {
        for (std::int32_t index = 1; index < 12; ++index) {
            const auto old = self->deviceNames[index];
            self->deviceNames[index] = GamePlayerServices::Required().names->Acquire(deviceNames[index]);
            if (old != -1) GamePlayerServices::Required().names->Release(old);
        }
    } catch (...) {
        //004a2591 state0 owns the completed BaseVehicle;004a25b7 state1
        //owns all twelve ClassIds. An exception inside006df4d0 unwinds
        //the ClassId array backwards before the BaseVehicle members.
        for (std::int32_t index = 11; index >= 0; --index)
            if (self->deviceNames[index] != -1)
                GamePlayerServices::Required().names->Release(self->deviceNames[index]);
        DestroyPhysicalVehicleMembers(&self->base);
        throw;
    }
    //The original FH states4..38 own initialized Tabs/reference wrappers,
    //steering/scratch/name storage before the raw attached members exist.
    //Track these construction stages without reading unpublished pointers.
    bool tablesInitialized = false, scratchInitialized = false;
    bool nameInitialized = false, memberStorageInitialized = false;
    ScoreContactEvents* contacts = nullptr;
    VehicleScoreDamage* damage = nullptr;
    NativeVehicleImpactEffects* effects = nullptr;
    NativePhysicalCarPropertyStorage* property = nullptr;
    try {
    self->controller.methods = &dispatch.controllerBase;
    self->secondaryController.methods = &dispatch.secondaryBase;
    self->field5b8 = 0;
    self->base.base.methods = &dispatch.car;
    self->controller.methods = &dispatch.controller;
    self->secondaryController.methods = &dispatch.secondary;
    self->parameters.initialize(lrc_score_host::scoreAllocator);
    self->sourceValues.initialize(lrc_score_host::scoreAllocator);
    self->overrideNames.initialize(lrc_score_host::scoreAllocator);
    self->overrideValues.initialize(lrc_score_host::scoreAllocator);
    tablesInitialized = true;
    self->additionalResource = nullptr;
    self->resource = nullptr;
    self->parameterSource = nullptr;
    self->scene = nullptr;
    self->field664 = 0;
    for (auto& binding : self->bindings) binding = {-1, 1, nullptr};
    self->eventSink = nullptr;
    self->soundEnabled = 0;
    self->gameOwner = nullptr;
    self->steering.speedSamples = nullptr;
    self->steering.firstKeySamples = self->steering.secondKeySamples = nullptr;
    const auto limit = storedFloat(0x7f7fffff), negativeLimit = storedFloat(0xff7fffff);
    self->resetBlock.minimum = {limit, limit, limit};
    self->resetBlock.maximum = {negativeLimit, negativeLimit, negativeLimit};
    self->scratchValues = nullptr;
    scratchInitialized = true;
    auto* allocator = lrc_score_host::requiredScoreAllocator();
    self->scratchValues = static_cast<float*>(allocator->methods->allocate(allocator, 0x78));
    // The original dereferences this allocation without a null check.
    std::fill_n(self->scratchValues, 30, 0.0f);
    self->scratchCapacity = 30;
    self->scratchFields[0] = self->scratchFields[1] = 0;
    self->driverResourceName = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (!lrc_score_host::stringAllocator)
        self->driverResourceName.allocator = lrc_score_host::requiredStringAllocator();
    nameInitialized = true;
    self->field9b8 = 0;
    self->driverTransform = nullptr;
    self->driver = nullptr;
    self->resetAttacker = nullptr;
    self->alternateScene = nullptr;
    self->fielda1c = 0;
    self->base.base.constructionMode = mode;
    std::fill_n(self->transform9dc.columns, 12, 0.0f);
    self->transform9dc.columns[8] = self->transform9dc.columns[4] = 1;
    self->transform9dc.columns[0] = -1;
    rotateInitialCarTransform(self);
    memberStorageInitialized = true;
    auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(self);
    GamePlayerCarServices::Required().RegisterConstructedVehicle(vehicle);
    allocator = lrc_score_host::scoreAllocator;
    contacts = static_cast<ScoreContactEvents*>(allocator->methods->allocate(allocator, 0x54));
    if (contacts) contacts->initialize();
    self->contacts = contacts;
    allocator = lrc_score_host::scoreAllocator;
    damage = static_cast<VehicleScoreDamage*>(allocator->methods->allocate(allocator, 0x9c));
    if (damage) {
        try { ConstructVehicleScoreDamage(damage, 0, nullptr); }
        catch (...) { lrc_score_host::releaseAnyMemory(damage); damage = nullptr; throw; }
    }
    self->damage = damage;
    allocator = lrc_score_host::scoreAllocator;
    effects = static_cast<NativeVehicleImpactEffects*>(allocator->methods->allocate(allocator, 0x144));
    if (effects) {
        try { ConstructVehicleAttachedEffects(effects, vehicle, dispatch.effects); }
        catch (...) { lrc_score_host::releaseAnyMemory(effects); effects = nullptr; throw; }
    }
    self->effects = effects;
    self->resetting = 0;
    self->resetTimer = self->resetTimerLimit = 0;
    // These stores deliberately overwrite the earlier reset bounds with zero.
    std::memset(&self->resetBlock, 0, 0xf4);
    std::memset(&self->driftEnabled, 0, 0x24);
    std::memset(self->driverFields954, 0, 0x50);
    self->wheelAngleParameter = -1;
    self->field99c = storedFloat(0x3f000000);
    std::fill_n(self->fields5ec, 4, 0u);
    self->fields934[0] = self->fields934[1] = 0;
    self->fieldsA10[0] = self->fieldsA10[1] = storedFloat(0x3fc00000);
    LoadPhysicalCarDriftConfiguration(self);
    self->field940 = self->field941 = self->fielda1d = 0;
    self->fields934[2] = 0;
    allocator = lrc_score_host::scoreAllocator;
    property = static_cast<NativePhysicalCarPropertyStorage*>(allocator->methods->allocate(allocator, 0xa4));
    if (property) property->vehicle = vehicle; //004c98e8, remaining0xa0 bytes untouched
    self->property = property;
    self->field9d0 = self->field9c0 = 0;
    self->field9bc = -1;
    self->minimum9c4 = {limit, limit, limit};
    return self;
    } catch (...) {
        if (memberStorageInitialized) {
            //These pointers may not yet have been published by their native
            //stores. Only completed attached members are now destroyed; no
            //uninitialized property/effects pointer enters0048e104.
            self->contacts = contacts;
            self->damage = damage;
            self->effects = effects;
            self->property = property;
            GamePlayerCarServices::Required().RemoveConstructedVehicleStorage(
                reinterpret_cast<NativeScoreVehicle*>(self));
            DestroyPhysicalCarMembers(self);
        } else {
            //The earlier native FH chain has no completed Car destructor.
            //All initialized Car wrappers are empty at this stage; unwind
            //their real owned allocation, twelve ClassIds and BaseVehicle.
            if (nameInitialized && self->driverResourceName.characters)
                self->driverResourceName.allocator->methods->release(
                    self->driverResourceName.allocator, self->driverResourceName.characters);
            if (scratchInitialized && self->scratchValues)
                lrc_score_host::releaseAnyMemory(self->scratchValues);
            if (tablesInitialized) {
                self->overrideValues.release();
                self->overrideNames.release();
                self->sourceValues.release();
                self->parameters.release();
            }
            for (std::int32_t index = 11; index >= 0; --index)
                if (self->deviceNames[index] != -1)
                    GamePlayerServices::Required().names->Release(self->deviceNames[index]);
            DestroyPhysicalVehicleMembers(&self->base);
        }
        throw;
    }
}

}
