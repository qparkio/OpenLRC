//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcMaterialSourceHandler006971d4();
static const NativeVehicleUnwindEntry32 lrcMaterialSourceMap006971d4[1] = {
    {-1, lrcMaterialSourceAction008d4bf0},
};
extern const NativeVehicleFunctionInfo32 lrcMaterialSourceInfo006971d4 = {
    0x19930520u, 1, lrcMaterialSourceMap006971d4, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcMaterialSourceHandler00697278();
static const NativeVehicleUnwindEntry32 lrcMaterialSourceMap00697278[2] = {
    {-1, lrcMaterialSourceAction008d4c1e},
    {0, lrcMaterialSourceAction008d4c0c},
};
extern const NativeVehicleFunctionInfo32 lrcMaterialSourceInfo00697278 = {
    0x19930520u, 2, lrcMaterialSourceMap00697278, 0, nullptr, 0, nullptr, nullptr, 0
};
}
