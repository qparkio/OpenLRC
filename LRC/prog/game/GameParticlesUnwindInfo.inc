//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcParticleHandler00417134();
static const NativeVehicleUnwindEntry32 lrcParticleMap00417134[4] = {
    {-1, lrcParticleAction008a4a34},
    {-1, lrcParticleAction008a4a43},
    {-1, lrcParticleAction008a4a52},
    {-1, lrcParticleAction008a4a61},
};
extern const NativeVehicleFunctionInfo32 lrcParticleInfo00417134 = {
    0x19930520u, 4, lrcParticleMap00417134, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcParticleHandler00417328();
static const NativeVehicleUnwindEntry32 lrcParticleMap00417328[1] = {
    {-1, lrcParticleAction008a4a7c},
};
extern const NativeVehicleFunctionInfo32 lrcParticleInfo00417328 = {
    0x19930520u, 1, lrcParticleMap00417328, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcParticleHandler0041797c();
static const NativeVehicleUnwindEntry32 lrcParticleMap0041797c[11] = {
    {-1, lrcParticleAction008a4b36},
    {0, lrcParticleAction008a4ab9},
    {0, lrcParticleAction008a4ad8},
    {0, lrcParticleAction008a4ae7},
    {0, lrcParticleAction008a4b57},
    {0, lrcParticleAction008a4a98},
    {0, lrcParticleAction008a4b45},
    {0, lrcParticleAction008a4aa7},
    {0, lrcParticleAction008a4af6},
    {0, lrcParticleAction008a4b05},
    {0, lrcParticleAction008a4b14},
};
extern const NativeVehicleFunctionInfo32 lrcParticleInfo0041797c = {
    0x19930520u, 11, lrcParticleMap0041797c, 0, nullptr, 0, nullptr, nullptr, 0
};
}
