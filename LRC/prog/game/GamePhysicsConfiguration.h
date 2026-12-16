#pragma once

#include "GameVehicleFactoryParameters.h"
#include "recovery/foundation_ini.h"

namespace lrc::game {
//These are references to the one Factory/Controls/World storage. This loader
//does not create a second rest-class table or a second gravity/mode cell.
struct NativePhysicsConfigurationState {
    NativePhysicalClasses& classes; //009312c0..cc
    std::int32_t& physicalMode; //0092a768
    std::int32_t& substepCount; //0092a76c
    NativeScoreVector& gravity; //009312d0/d4/d8; loader writes y only
    float& cellSize; //0092a74c
};

//0048dbbc, ECX was the full local IniReader. Class names use009b6a2c;
//the Tab captures the score allocator007a7e44 at CRT0048a126..0048a13f.
void LoadPhysicalWorldConfiguration(foundation::IniReader&,
    NativePhysicsConfigurationState, NativeScoreAllocator& nameAllocator);
void ReleasePhysicalWorldClasses(NativePhysicalClasses&, NativeScoreAllocator& nameAllocator);
}
