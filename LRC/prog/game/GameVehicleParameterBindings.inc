//005666c4 exact native order; garage_parameter_bindings.py.
static constexpr NativeVehicleParameterDescriptor vehicleParameterDescriptors[] = {
    {"Mass", ParameterDestination::Vehicle, 0x220}, //00566710
    {"EngineFrictionX", ParameterDestination::Vehicle, 0x560}, //00566886
    {"EngineFrictionY", ParameterDestination::Vehicle, 0x564}, //005669f3
    {"EngineRPM_Limit", ParameterDestination::Vehicle, 0x53c}, //00566b60
    {"EngineMinRPM", ParameterDestination::Vehicle, 0x510}, //00566ccd
    {"EngineMaxRPM", ParameterDestination::Vehicle, 0x514}, //00566e3a
    {"EngineStartTorque", ParameterDestination::Vehicle, 0x524}, //00566fa7
    {"EngineMinTorque", ParameterDestination::Vehicle, 0x518}, //00567114
    {"EngineMaxTorque", ParameterDestination::Vehicle, 0x51c}, //00567281
    {"EngineBestRPM", ParameterDestination::Vehicle, 0x538}, //005673ee
    {"GearboxFrictionX", ParameterDestination::Vehicle, 0x568}, //0056755b
    {"GearboxFrictionY", ParameterDestination::Vehicle, 0x56c}, //005676c8
    {"GearboxSwitchTime", ParameterDestination::Vehicle, 0x4fc}, //00567835
    {"GearboxMinTransK", ParameterDestination::Vehicle, 0x52c}, //005679a5
    {"GearboxMaxTransK", ParameterDestination::Vehicle, 0x530}, //00567b15
    {"GearboxTransKSpeed", ParameterDestination::Vehicle, 0x534}, //00567c85
    {"limitGear", ParameterDestination::Vehicle, 0x2a4}, //00567df5
    {"AeroCX0", ParameterDestination::Vehicle, 0x278}, //00567f65
    {"AeroCXa", ParameterDestination::Vehicle, 0x270}, //005680d5
    {"AeroCY0", ParameterDestination::Vehicle, 0x274}, //00568245
    {"AeroCYa", ParameterDestination::Vehicle, 0x26c}, //005683b5
    {"AeroCY0_far", ParameterDestination::Vehicle, 0x280}, //00568525
    {"AeroCYa_far", ParameterDestination::Vehicle, 0x27c}, //00568695
    {"WheelsMobility", ParameterDestination::FirstWheel, 0xc0}, //00568805
    {"WheelsFrictionMul", ParameterDestination::Vehicle, 0x4e0}, //0056897b
    {"WheelsFrictionAdd", ParameterDestination::Vehicle, 0x4e4}, //00568aeb
    {"maxNitro", ParameterDestination::Vehicle, 0x308}, //00568c5b
};
static_assert(sizeof(vehicleParameterDescriptors) / sizeof(vehicleParameterDescriptors[0]) ==27);
