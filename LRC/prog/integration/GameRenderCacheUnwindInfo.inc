//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcRenderCacheHandler0064f188();
static const NativeVehicleUnwindEntry32 lrcRenderCacheMap0064f188[1] = {
    {-1, nullptr},
};
extern const NativeVehicleFunctionInfo32 lrcRenderCacheInfo0064f188 = {
    0x19930520u, 1, lrcRenderCacheMap0064f188, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcRenderCacheHandler0064f364();
static const NativeVehicleUnwindEntry32 lrcRenderCacheMap0064f364[1] = {
    {-1, lrcRenderCacheAction008d0168},
};
extern const NativeVehicleFunctionInfo32 lrcRenderCacheInfo0064f364 = {
    0x19930520u, 1, lrcRenderCacheMap0064f364, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcRenderCacheHandler00650058();
static const NativeVehicleUnwindEntry32 lrcRenderCacheMap00650058[2] = {
    {-1, lrcRenderCacheAction008d0193},
    {-1, lrcRenderCacheAction008d0184},
};
extern const NativeVehicleFunctionInfo32 lrcRenderCacheInfo00650058 = {
    0x19930520u, 2, lrcRenderCacheMap00650058, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcRenderCacheHandler00650114();
static const NativeVehicleUnwindEntry32 lrcRenderCacheMap00650114[1] = {
    {-1, lrcRenderCacheAction008d01b0},
};
extern const NativeVehicleFunctionInfo32 lrcRenderCacheInfo00650114 = {
    0x19930520u, 1, lrcRenderCacheMap00650114, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcRenderCacheHandler0065cbb0();
static const NativeVehicleUnwindEntry32 lrcRenderCacheMap0065cbb0[1] = {
    {-1, lrcRenderCacheAction008d1058},
};
extern const NativeVehicleFunctionInfo32 lrcRenderCacheInfo0065cbb0 = {
    0x19930520u, 1, lrcRenderCacheMap0065cbb0, 0, nullptr, 0, nullptr, nullptr, 0
};
}
