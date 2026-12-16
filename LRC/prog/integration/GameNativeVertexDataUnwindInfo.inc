//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcVertexDataHandler00647178();
static const NativeVehicleUnwindEntry32 lrcVertexDataMap00647178[1] = {
    {-1, lrcVertexDataAction008cf778},
};
extern const NativeVehicleFunctionInfo32 lrcVertexDataInfo00647178 = {
    0x19930520u, 1, lrcVertexDataMap00647178, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcVertexDataHandler00647a18();
static const NativeVehicleUnwindEntry32 lrcVertexDataMap00647a18[5] = {
    {-1, lrcVertexDataAction008cf7a6},
    {0, lrcVertexDataAction008cf7c7},
    {1, lrcVertexDataAction008cf7d9},
    {2, lrcVertexDataAction008cf7b5},
    {3, lrcVertexDataAction008cf794},
};
extern const NativeVehicleFunctionInfo32 lrcVertexDataInfo00647a18 = {
    0x19930520u, 5, lrcVertexDataMap00647a18, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcVertexDataHandler00647074();
static const NativeVehicleUnwindEntry32 lrcVertexDataMap00647074[5] = {
    {-1, lrcVertexDataAction008cf75c},
    {0, lrcVertexDataAction008cf714},
    {1, lrcVertexDataAction008cf726},
    {2, lrcVertexDataAction008cf738},
    {3, lrcVertexDataAction008cf74a},
};
extern const NativeVehicleFunctionInfo32 lrcVertexDataInfo00647074 = {
    0x19930520u, 5, lrcVertexDataMap00647074, 0, nullptr, 0, nullptr, nullptr, 0
};
}
