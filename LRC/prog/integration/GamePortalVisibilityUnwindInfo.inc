//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcPortalVisibilityHandler006a8920();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006a8920[4] = {
    {-1, lrcPortalVisibilityAction008d5bea},
    {0, lrcPortalVisibilityAction008d5bd8},
    {1, lrcPortalVisibilityAction008d5bb4},
    {2, lrcPortalVisibilityAction008d5bc6},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006a8920 = {
    0x19930520u, 4, lrcPortalVisibilityMap006a8920, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006a8d64();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006a8d64[2] = {
    {-1, lrcPortalVisibilityAction008d5c1a},
    {0, lrcPortalVisibilityAction008d5c08},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006a8d64 = {
    0x19930520u, 2, lrcPortalVisibilityMap006a8d64, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006a8e94();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006a8e94[1] = {
    {-1, lrcPortalVisibilityAction008d5c38},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006a8e94 = {
    0x19930520u, 1, lrcPortalVisibilityMap006a8e94, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006a8ef4();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006a8ef4[2] = {
    {-1, lrcPortalVisibilityAction008d5c54},
    {-1, lrcPortalVisibilityAction008d5c63},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006a8ef4 = {
    0x19930520u, 2, lrcPortalVisibilityMap006a8ef4, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006aaff0();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006aaff0[6] = {
    {-1, lrcPortalVisibilityAction008d5c9b},
    {-1, lrcPortalVisibilityAction008d5c8b},
    {1, lrcPortalVisibilityAction008d5c9a},
    {1, portalNative006aaff0},
    {3, portalNative006aaff0},
    {-1, lrcPortalVisibilityAction008d5c7c},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006aaff0 = {
    0x19930520u, 6, lrcPortalVisibilityMap006aaff0, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006ab8f0();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006ab8f0[1] = {
    {-1, lrcPortalVisibilityAction008d5cb4},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006ab8f0 = {
    0x19930520u, 1, lrcPortalVisibilityMap006ab8f0, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006ac0ac();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006ac0ac[1] = {
    {-1, lrcPortalVisibilityAction008d5cd0},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006ac0ac = {
    0x19930520u, 1, lrcPortalVisibilityMap006ac0ac, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006ac278();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006ac278[32] = {
    {-1, lrcPortalVisibilityAction008d5fa7},
    {0, lrcPortalVisibilityAction008d5f52},
    {1, lrcPortalVisibilityAction008d5f3d},
    {2, lrcPortalVisibilityAction008d5ed1},
    {3, nullptr},
    {3, lrcPortalVisibilityAction008d5e17},
    {3, lrcPortalVisibilityAction008d5e56},
    {3, lrcPortalVisibilityAction008d5dfb},
    {3, lrcPortalVisibilityAction008d5e2c},
    {3, lrcPortalVisibilityAction008d5e41},
    {3, lrcPortalVisibilityAction008d5e86},
    {10, lrcPortalVisibilityAction008d5de6},
    {11, lrcPortalVisibilityAction008d5f67},
    {3, lrcPortalVisibilityAction008d5f13},
    {13, lrcPortalVisibilityAction008d5fe6},
    {14, lrcPortalVisibilityAction008d5cfc},
    {15, lrcPortalVisibilityAction008d5d1f},
    {16, lrcPortalVisibilityAction008d5d44},
    {17, lrcPortalVisibilityAction008d5d5f},
    {18, lrcPortalVisibilityAction008d5d7a},
    {19, lrcPortalVisibilityAction008d5d95},
    {20, lrcPortalVisibilityAction008d5db0},
    {21, lrcPortalVisibilityAction008d5dcb},
    {22, lrcPortalVisibilityAction008d5e6b},
    {23, lrcPortalVisibilityAction008d5eb6},
    {24, lrcPortalVisibilityAction008d5e9b},
    {24, lrcPortalVisibilityAction008d5ee6},
    {26, lrcPortalVisibilityAction008d5efb},
    {17, lrcPortalVisibilityAction008d5fbc},
    {2, lrcPortalVisibilityAction008d5fd1},
    {1, lrcPortalVisibilityAction008d5f28},
    {0, lrcPortalVisibilityAction008d5f92},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006ac278 = {
    0x19930520u, 32, lrcPortalVisibilityMap006ac278, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006ae8b8();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006ae8b8[18] = {
    {-1, lrcPortalVisibilityAction008d605a},
    {-1, lrcPortalVisibilityAction008d60c8},
    {1, lrcPortalVisibilityAction008d60da},
    {1, lrcPortalVisibilityAction008d60f6},
    {1, lrcPortalVisibilityAction008d6108},
    {-1, lrcPortalVisibilityAction008d611a},
    {-1, lrcPortalVisibilityAction008d6076},
    {-1, lrcPortalVisibilityAction008d602c},
    {7, lrcPortalVisibilityAction008d603e},
    {7, lrcPortalVisibilityAction008d6092},
    {7, lrcPortalVisibilityAction008d60a4},
    {-1, lrcPortalVisibilityAction008d60b6},
    {-1, lrcPortalVisibilityAction008d6162},
    {-1, lrcPortalVisibilityAction008d617e},
    {13, lrcPortalVisibilityAction008d6010},
    {13, lrcPortalVisibilityAction008d612c},
    {13, lrcPortalVisibilityAction008d613e},
    {-1, lrcPortalVisibilityAction008d6150},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006ae8b8 = {
    0x19930520u, 18, lrcPortalVisibilityMap006ae8b8, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b0078();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b0078[5] = {
    {-1, lrcPortalVisibilityAction008d619c},
    {0, lrcPortalVisibilityAction008d61d8},
    {0, lrcPortalVisibilityAction008d61c9},
    {2, lrcPortalVisibilityAction008d61ab},
    {-1, lrcPortalVisibilityAction008d61ba},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b0078 = {
    0x19930520u, 5, lrcPortalVisibilityMap006b0078, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b05ac();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b05ac[1] = {
    {-1, lrcPortalVisibilityAction008d61f4},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b05ac = {
    0x19930520u, 1, lrcPortalVisibilityMap006b05ac, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b0658();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b0658[1] = {
    {-1, lrcPortalVisibilityAction008d6210},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b0658 = {
    0x19930520u, 1, lrcPortalVisibilityMap006b0658, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b06b4();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b06b4[12] = {
    {-1, lrcPortalVisibilityAction008d62c4},
    {0, lrcPortalVisibilityAction008d633b},
    {1, lrcPortalVisibilityAction008d6350},
    {2, lrcPortalVisibilityAction008d622c},
    {3, lrcPortalVisibilityAction008d6241},
    {4, lrcPortalVisibilityAction008d6256},
    {5, lrcPortalVisibilityAction008d6275},
    {6, lrcPortalVisibilityAction008d628a},
    {7, lrcPortalVisibilityAction008d629f},
    {8, lrcPortalVisibilityAction008d62ec},
    {9, lrcPortalVisibilityAction008d62fe},
    {-1, lrcPortalVisibilityAction008d6313},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b06b4 = {
    0x19930520u, 12, lrcPortalVisibilityMap006b06b4, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b16cc();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b16cc[5] = {
    {-1, lrcPortalVisibilityAction008d6394},
    {0, lrcPortalVisibilityAction008d63a6},
    {1, lrcPortalVisibilityAction008d63b8},
    {2, lrcPortalVisibilityAction008d6370},
    {3, lrcPortalVisibilityAction008d6382},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b16cc = {
    0x19930520u, 5, lrcPortalVisibilityMap006b16cc, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b1c3c();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b1c3c[1] = {
    {-1, lrcPortalVisibilityAction008d63d4},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b1c3c = {
    0x19930520u, 1, lrcPortalVisibilityMap006b1c3c, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b3358();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b3358[3] = {
    {-1, lrcPortalVisibilityAction008d6424},
    {0, lrcPortalVisibilityAction008d6436},
    {1, lrcPortalVisibilityAction008d6408},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b3358 = {
    0x19930520u, 3, lrcPortalVisibilityMap006b3358, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b3ff8();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b3ff8[2] = {
    {-1, lrcPortalVisibilityAction008d6485},
    {0, lrcPortalVisibilityAction008d646c},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b3ff8 = {
    0x19930520u, 2, lrcPortalVisibilityMap006b3ff8, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b504c();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b504c[3] = {
    {-1, lrcPortalVisibilityAction008d64c4},
    {0, lrcPortalVisibilityAction008d64d6},
    {1, lrcPortalVisibilityAction008d64a8},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b504c = {
    0x19930520u, 3, lrcPortalVisibilityMap006b504c, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006b7234();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006b7234[18] = {
    {-1, lrcPortalVisibilityAction008d65c0},
    {0, lrcPortalVisibilityAction008d659f},
    {-1, lrcPortalVisibilityAction008d6581},
    {2, lrcPortalVisibilityAction008d65ae},
    {3, lrcPortalVisibilityAction008d65f1},
    {4, lrcPortalVisibilityAction008d65d2},
    {5, lrcPortalVisibilityAction008d660e},
    {6, lrcPortalVisibilityAction008d6623},
    {7, lrcPortalVisibilityAction008d6638},
    {8, lrcPortalVisibilityAction008d664d},
    {9, lrcPortalVisibilityAction008d6662},
    {10, lrcPortalVisibilityAction008d650c},
    {11, lrcPortalVisibilityAction008d6521},
    {12, lrcPortalVisibilityAction008d6536},
    {13, lrcPortalVisibilityAction008d654b},
    {13, lrcPortalVisibilityAction008d6560},
    {15, lrcPortalVisibilityAction008d656f},
    {6, lrcPortalVisibilityAction008d6590},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006b7234 = {
    0x19930520u, 18, lrcPortalVisibilityMap006b7234, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006a8710();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006a8710[3] = {
    {-1, lrcPortalVisibilityAction008d5b07},
    {0, lrcPortalVisibilityAction008d5b16},
    {-1, lrcPortalVisibilityAction008d5af8},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006a8710 = {
    0x19930520u, 3, lrcPortalVisibilityMap006a8710, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006a880c();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006a880c[5] = {
    {-1, lrcPortalVisibilityAction008d5b86},
    {0, lrcPortalVisibilityAction008d5b98},
    {1, lrcPortalVisibilityAction008d5b50},
    {2, lrcPortalVisibilityAction008d5b62},
    {3, lrcPortalVisibilityAction008d5b74},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006a880c = {
    0x19930520u, 5, lrcPortalVisibilityMap006a880c, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcPortalVisibilityHandler006a87b0();
static const NativeVehicleUnwindEntry32 lrcPortalVisibilityMap006a87b0[1] = {
    {-1, lrcPortalVisibilityAction008d5b34},
};
extern const NativeVehicleFunctionInfo32 lrcPortalVisibilityInfo006a87b0 = {
    0x19930520u, 1, lrcPortalVisibilityMap006a87b0, 0, nullptr, 0, nullptr, nullptr, 0
};
}
