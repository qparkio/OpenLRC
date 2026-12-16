//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcVehicleLoaderHandler005602c0();
static const NativeVehicleUnwindEntry32 loaderUnwindMap005602c0[15] = {
    {-1, loaderUnwindAction008bb4aa},
    {-1, loaderUnwindAction008bb480},
    {-1, loaderUnwindAction008bb444},
    {-1, loaderUnwindAction008bb41a},
    {-1, loaderUnwindAction008bb3de},
    {-1, loaderUnwindAction008bb3ba},
    {-1, loaderUnwindAction008bb3cc},
    {-1, loaderUnwindAction008bb3f0},
    {-1, loaderUnwindAction008bb390},
    {-1, loaderUnwindAction008bb3a8},
    {-1, loaderUnwindAction008bb498},
    {10, loaderUnwindAction008bb45c},
    {10, loaderUnwindAction008bb408},
    {10, loaderUnwindAction008bb432},
    {-1, loaderUnwindAction008bb46e},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleLoaderInfo005602c0 = {
    0x19930520u, 15, loaderUnwindMap005602c0, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcVehicleLoaderHandler00561d24();
static const NativeVehicleUnwindEntry32 loaderUnwindMap00561d24[40] = {
    {-1, loaderUnwindAction008bb7a8},
    {-1, loaderUnwindAction008bb6c7},
    {-1, loaderUnwindAction008bb5cb},
    {2, loaderUnwindAction008bb5dd},
    {2, loaderUnwindAction008bb601},
    {4, loaderUnwindAction008bb613},
    {4, loaderUnwindAction008bb625},
    {2, loaderUnwindAction008bb637},
    {2, loaderUnwindAction008bb76c},
    {2, loaderUnwindAction008bb649},
    {2, loaderUnwindAction008bb66d},
    {10, loaderUnwindAction008bb67f},
    {10, loaderUnwindAction008bb6a3},
    {10, loaderUnwindAction008bb6b5},
    {10, loaderUnwindAction008bb529},
    {10, loaderUnwindAction008bb796},
    {10, loaderUnwindAction008bb504},
    {10, nullptr},
    {10, loaderUnwindAction008bb516},
    {18, loaderUnwindAction008bb517},
    {10, loaderUnwindAction008bb691},
    {10, loaderUnwindAction008bb736},
    {10, loaderUnwindAction008bb53b},
    {10, loaderUnwindAction008bb583},
    {10, loaderUnwindAction008bb6d9},
    {10, loaderUnwindAction008bb6eb},
    {10, loaderUnwindAction008bb6fd},
    {10, loaderUnwindAction008bb748},
    {10, loaderUnwindAction008bb75a},
    {10, loaderUnwindAction008bb784},
    {10, loaderUnwindAction008bb54d},
    {10, loaderUnwindAction008bb55f},
    {10, loaderUnwindAction008bb571},
    {10, loaderUnwindAction008bb595},
    {10, loaderUnwindAction008bb5a7},
    {10, loaderUnwindAction008bb70f},
    {10, loaderUnwindAction008bb724},
    {2, loaderUnwindAction008bb5b9},
    {-1, loaderUnwindAction008bb5ef},
    {-1, loaderUnwindAction008bb65b},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleLoaderInfo00561d24 = {
    0x19930520u, 40, loaderUnwindMap00561d24, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcVehicleLoaderHandler00561a9c();
static const NativeVehicleUnwindEntry32 loaderUnwindMap00561a9c[3] = {
    {-1, loaderUnwindAction008bb4ea},
    {-1, loaderUnwindAction008bb4cc},
    {-1, loaderUnwindAction008bb4db},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleLoaderInfo00561a9c = {
    0x19930520u, 3, loaderUnwindMap00561a9c, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcVehicleLoaderHandler00564460();
static const NativeVehicleUnwindEntry32 loaderUnwindMap00564460[3] = {
    {-1, loaderUnwindAction008bb7d8},
    {-1, loaderUnwindAction008bb7ea},
    {-1, loaderUnwindAction008bb7f9},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleLoaderInfo00564460 = {
    0x19930520u, 3, loaderUnwindMap00564460, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcVehicleLoaderHandler00564800();
static const NativeVehicleUnwindEntry32 loaderUnwindMap00564800[2] = {
    {-1, loaderUnwindAction008bb82c},
    {-1, loaderUnwindAction008bb814},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleLoaderInfo00564800 = {
    0x19930520u, 2, loaderUnwindMap00564800, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcVehicleLoaderHandler00565840();
static const NativeVehicleUnwindEntry32 loaderUnwindMap00565840[15] = {
    {-1, loaderUnwindAction008bb9a8},
    {0, loaderUnwindAction008bb9cc},
    {0, loaderUnwindAction008bb984},
    {2, loaderUnwindAction008bb91e},
    {2, loaderUnwindAction008bb9de},
    {4, loaderUnwindAction008bb90c},
    {4, loaderUnwindAction008bb8e8},
    {4, loaderUnwindAction008bb8fa},
    {4, loaderUnwindAction008bb92d},
    {8, loaderUnwindAction008bb93f},
    {8, loaderUnwindAction008bb951},
    {4, loaderUnwindAction008bb963},
    {2, loaderUnwindAction008bb975},
    {0, loaderUnwindAction008bb996},
    {0, loaderUnwindAction008bb9ba},
};
extern const NativeVehicleFunctionInfo32 lrcVehicleLoaderInfo00565840 = {
    0x19930520u, 15, loaderUnwindMap00565840, 0, nullptr, 0, nullptr, nullptr, 0
};
}
