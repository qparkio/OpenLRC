//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcGeneralSaveHandler007a1890();
static const NativeVehicleUnwindEntry32 lrcGeneralSaveMap007a1890[1] = {
    {-1, lrcGeneralSaveAction008e30dc},
};
extern const NativeVehicleFunctionInfo32 lrcGeneralSaveInfo007a1890 = {
    0x19930520u, 1, lrcGeneralSaveMap007a1890, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcGeneralSaveHandler007a19bc();
static const NativeVehicleUnwindEntry32 lrcGeneralSaveMap007a19bc[1] = {
    {-1, lrcGeneralSaveAction008e3124},
};
extern const NativeVehicleFunctionInfo32 lrcGeneralSaveInfo007a19bc = {
    0x19930520u, 1, lrcGeneralSaveMap007a19bc, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcGeneralSaveHandler007a2550();
static const NativeVehicleUnwindEntry32 lrcGeneralSaveMap007a2550[1] = {
    {-1, lrcGeneralSaveAction008e31c0},
};
extern const NativeVehicleFunctionInfo32 lrcGeneralSaveInfo007a2550 = {
    0x19930520u, 1, lrcGeneralSaveMap007a2550, 0, nullptr, 0, nullptr, nullptr, 0
};
}
