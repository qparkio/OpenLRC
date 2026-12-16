#pragma once

#include "car/VehicleScoreDamage.h"

namespace lrc::game {

// Native placement construction does not clear the allocation. Only observed
// constructor stores are performed; profileStorage owns an Engine DataBlock.
VehicleScoreDamage* ConstructVehicleScoreDamage(VehicleScoreDamage*,
    std::uint32_t deformEnabled, NativeScoreModifierOwner*); // 004c7488
void DestroyVehicleScoreDamage(VehicleScoreDamage*, std::uint32_t flags); // 004c72e8
void DestroyVehicleDamageGroup(NativeVehicleDamageGroup*, std::uint32_t flags); // 004c7244
foundation::DataBlock& VehicleDamageProfile(VehicleScoreDamage&) noexcept;
const VehicleScoreDamageMethods& BaseVehicleDamageMethods() noexcept; // 009cbd60
void BuildVehicleDamageGroups(VehicleScoreDamage*); //004c8688

}
