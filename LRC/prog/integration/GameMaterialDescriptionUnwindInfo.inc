//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcMaterialDescriptionHandler00652ad8();
static const NativeVehicleUnwindEntry32 lrcMaterialDescriptionMap00652ad8[4] = {
    {-1, lrcMaterialDescriptionAction008d0624},
    {-1, lrcMaterialDescriptionAction008d0633},
    {1, lrcMaterialDescriptionAction008d0651},
    {-1, lrcMaterialDescriptionAction008d0642},
};
extern const NativeVehicleFunctionInfo32 lrcMaterialDescriptionInfo00652ad8 = {
    0x19930520u, 4, lrcMaterialDescriptionMap00652ad8, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcMaterialDescriptionHandler00650dd4();
static const NativeVehicleUnwindEntry32 lrcMaterialDescriptionMap00650dd4[3] = {
    {-1, lrcMaterialDescriptionAction008d0420},
    {0, lrcMaterialDescriptionAction008d03ec},
    {-1, lrcMaterialDescriptionAction008d040b},
};
extern const NativeVehicleFunctionInfo32 lrcMaterialDescriptionInfo00650dd4 = {
    0x19930520u, 3, lrcMaterialDescriptionMap00650dd4, 0, nullptr, 0, nullptr, nullptr, 0
};
}
