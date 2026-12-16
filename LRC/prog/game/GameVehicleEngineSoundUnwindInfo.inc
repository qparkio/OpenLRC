//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcVehicleEngineSoundHandler0045d094();
static const NativeVehicleUnwindEntry32 lrcVehicleEngineSoundMap0045d094[3] = {
    {-1, lrcVehicleEngineSoundAction008a92fb},
    {0, lrcVehicleEngineSoundAction008a930d},
    {-1, lrcVehicleEngineSoundAction008a92ec},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleEngineSoundInfo0045d094 = {
    0x19930520u, 3, lrcVehicleEngineSoundMap0045d094, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcVehicleEngineSoundHandler0045d3b0();
static const NativeVehicleUnwindEntry32 lrcVehicleEngineSoundMap0045d3b0[4] = {
    {-1, lrcVehicleEngineSoundAction008a933e},
    {0, lrcVehicleEngineSoundAction008a9372},
    {0, lrcVehicleEngineSoundAction008a9360},
    {2, lrcVehicleEngineSoundAction008a932c},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleEngineSoundInfo0045d3b0 = {
    0x19930520u, 4, lrcVehicleEngineSoundMap0045d3b0, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcVehicleEngineSoundHandler0045d740();
static const NativeVehicleUnwindEntry32 lrcVehicleEngineSoundMap0045d740[4] = {
    {-1, lrcVehicleEngineSoundAction008a939e},
    {0, lrcVehicleEngineSoundAction008a93d2},
    {0, lrcVehicleEngineSoundAction008a93c0},
    {2, lrcVehicleEngineSoundAction008a938c},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleEngineSoundInfo0045d740 = {
    0x19930520u, 4, lrcVehicleEngineSoundMap0045d740, 0, nullptr, 0, nullptr, nullptr, 0
};
}
