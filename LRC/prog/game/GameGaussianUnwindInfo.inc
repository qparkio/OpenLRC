//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcGaussianHandler00659f54();
static const NativeVehicleUnwindEntry32 lrcGaussianMap00659f54[1] = {
    {-1, lrcGaussianAction008d0e24},
};
extern const NativeVehicleFunctionInfo32 lrcGaussianInfo00659f54 = {
    0x19930520u, 1, lrcGaussianMap00659f54, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcGaussianHandler0065a354();
static const NativeVehicleUnwindEntry32 lrcGaussianMap0065a354[2] = {
    {-1, lrcGaussianAction008d0e40},
    {0, lrcGaussianAction008d0e4f},
};
extern const NativeVehicleFunctionInfo32 lrcGaussianInfo0065a354 = {
    0x19930520u, 2, lrcGaussianMap0065a354, 0, nullptr, 0, nullptr, nullptr, 0
};
}
