//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcSparkHandler00419ad4();
static const NativeVehicleUnwindEntry32 lrcSparkMap00419ad4[2] = {
    {-1, lrcSparkAction008a4b74},
    {-1, lrcSparkAction008a4b83},
};
extern const NativeVehicleFunctionInfo32 lrcSparkInfo00419ad4 = {
    0x19930520u, 2, lrcSparkMap00419ad4, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcSparkHandler00419c80();
static const NativeVehicleUnwindEntry32 lrcSparkMap00419c80[1] = {
    {-1, lrcSparkAction008a4b9c},
};
extern const NativeVehicleFunctionInfo32 lrcSparkInfo00419c80 = {
    0x19930520u, 1, lrcSparkMap00419c80, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcSparkHandler00419f74();
static const NativeVehicleUnwindEntry32 lrcSparkMap00419f74[7] = {
    {-1, lrcSparkAction008a4bf8},
    {0, lrcSparkAction008a4c07},
    {0, lrcSparkAction008a4c26},
    {0, lrcSparkAction008a4c35},
    {0, lrcSparkAction008a4bb8},
    {0, lrcSparkAction008a4bc7},
    {0, lrcSparkAction008a4bd6},
};
extern const NativeVehicleFunctionInfo32 lrcSparkInfo00419f74 = {
    0x19930520u, 7, lrcSparkMap00419f74, 0, nullptr, 0, nullptr, nullptr, 0
};
}
