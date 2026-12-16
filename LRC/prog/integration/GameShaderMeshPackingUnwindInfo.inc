//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcMeshPackingHandler0069b4cc();
static const NativeVehicleUnwindEntry32 lrcMeshPackingMap0069b4cc[1] = {
    {-1, lrcMeshPackingAction008d4ef8},
};
extern const NativeVehicleFunctionInfo32 lrcMeshPackingInfo0069b4cc = {
    0x19930520u, 1, lrcMeshPackingMap0069b4cc, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcMeshPackingHandler0069f48c();
static const NativeVehicleUnwindEntry32 lrcMeshPackingMap0069f48c[3] = {
    {-1, lrcMeshPackingAction008d5034},
    {-1, lrcMeshPackingAction008d5024},
    {-1, lrcMeshPackingAction008d5025},
};
extern const NativeVehicleFunctionInfo32 lrcMeshPackingInfo0069f48c = {
    0x19930520u, 3, lrcMeshPackingMap0069f48c, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcMeshPackingHandler0069f3e8();
static const NativeVehicleUnwindEntry32 lrcMeshPackingMap0069f3e8[1] = {
    {-1, lrcMeshPackingAction008d5008},
};
extern const NativeVehicleFunctionInfo32 lrcMeshPackingInfo0069f3e8 = {
    0x19930520u, 1, lrcMeshPackingMap0069f3e8, 0, nullptr, 0, nullptr, nullptr, 0
};
}
