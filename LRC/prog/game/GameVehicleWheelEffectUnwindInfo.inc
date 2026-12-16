//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcVehicleWheelEffectHandler004c9e50();
static const NativeVehicleUnwindEntry32 lrcVehicleWheelEffectMap004c9e50[1] = {
    {-1, lrcVehicleWheelEffectAction008accf4},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleWheelEffectInfo004c9e50 = {
    0x19930520u, 1, lrcVehicleWheelEffectMap004c9e50, 0, nullptr, 0, nullptr, nullptr, 0
};
}
