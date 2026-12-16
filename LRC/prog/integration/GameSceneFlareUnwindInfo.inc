//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcSceneFlareHandler0069fb1c();
static const NativeVehicleUnwindEntry32 lrcSceneFlareMap0069fb1c[4] = {
    {-1, lrcSceneFlareAction008d5062},
    {0, lrcSceneFlareAction008d5050},
    {1, lrcSceneFlareAction008d5071},
    {0, nullptr},
};
extern const NativeVehicleFunctionInfo32 lrcSceneFlareInfo0069fb1c = {
    0x19930520u, 4, lrcSceneFlareMap0069fb1c, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcSceneFlareHandler006a0564();
static const NativeVehicleUnwindEntry32 lrcSceneFlareMap006a0564[1] = {
    {-1, lrcSceneFlareAction008d50b4},
};
extern const NativeVehicleFunctionInfo32 lrcSceneFlareInfo006a0564 = {
    0x19930520u, 1, lrcSceneFlareMap006a0564, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcSceneFlareHandler006a08c8();
static const NativeVehicleUnwindEntry32 lrcSceneFlareMap006a08c8[9] = {
    {-1, lrcSceneFlareAction008d50d0},
    {-1, lrcSceneFlareAction008d50f5},
    {-1, lrcSceneFlareAction008d511a},
    {2, lrcSceneFlareAction008d512c},
    {2, lrcSceneFlareAction008d514e},
    {4, lrcSceneFlareAction008d514d},
    {4, flareNative006a08c8},
    {6, flareNative006a08c8},
    {2, lrcSceneFlareAction008d513e},
};
extern const NativeVehicleFunctionInfo32 lrcSceneFlareInfo006a08c8 = {
    0x19930520u, 9, lrcSceneFlareMap006a08c8, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcSceneFlareHandler006a1544();
static const NativeVehicleUnwindEntry32 lrcSceneFlareMap006a1544[26] = {
    {-1, lrcSceneFlareAction008d5169},
    {0, lrcSceneFlareAction008d5191},
    {1, lrcSceneFlareAction008d51a3},
    {2, lrcSceneFlareAction008d51b8},
    {2, lrcSceneFlareAction008d52b5},
    {4, lrcSceneFlareAction008d5168},
    {4, flareNative006a1544},
    {6, flareNative006a1544},
    {2, lrcSceneFlareAction008d51ca},
    {-1, lrcSceneFlareAction008d51ef},
    {9, lrcSceneFlareAction008d5217},
    {10, lrcSceneFlareAction008d5229},
    {11, lrcSceneFlareAction008d523e},
    {11, lrcSceneFlareAction008d51dc},
    {13, lrcSceneFlareAction008d51ee},
    {13, flareNative006a1544},
    {15, flareNative006a1544},
    {11, lrcSceneFlareAction008d5250},
    {-1, lrcSceneFlareAction008d5262},
    {-1, lrcSceneFlareAction008d52e5},
    {19, lrcSceneFlareAction008d52f4},
    {-1, lrcSceneFlareAction008d52d6},
    {-1, lrcSceneFlareAction008d529c},
    {-1, lrcSceneFlareAction008d5278},
    {23, lrcSceneFlareAction008d528a},
    {-1, lrcSceneFlareAction008d52c7},
};
extern const NativeVehicleFunctionInfo32 lrcSceneFlareInfo006a1544 = {
    0x19930520u, 26, lrcSceneFlareMap006a1544, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcSceneFlareHandler006a1fd4();
static const NativeVehicleUnwindEntry32 lrcSceneFlareMap006a1fd4[28] = {
    {-1, lrcSceneFlareAction008d5311},
    {0, lrcSceneFlareAction008d5339},
    {1, lrcSceneFlareAction008d534b},
    {2, lrcSceneFlareAction008d5360},
    {2, lrcSceneFlareAction008d5451},
    {4, lrcSceneFlareAction008d5310},
    {4, flareNative006a1fd4},
    {6, flareNative006a1fd4},
    {2, lrcSceneFlareAction008d5372},
    {-1, lrcSceneFlareAction008d5397},
    {9, lrcSceneFlareAction008d53bf},
    {10, lrcSceneFlareAction008d53d1},
    {11, lrcSceneFlareAction008d53e6},
    {11, lrcSceneFlareAction008d5384},
    {13, lrcSceneFlareAction008d5396},
    {13, flareNative006a1fd4},
    {15, flareNative006a1fd4},
    {11, lrcSceneFlareAction008d53f8},
    {-1, lrcSceneFlareAction008d5484},
    {-1, lrcSceneFlareAction008d54a2},
    {19, lrcSceneFlareAction008d541d},
    {-1, lrcSceneFlareAction008d5472},
    {-1, lrcSceneFlareAction008d540a},
    {22, lrcSceneFlareAction008d540b},
    {-1, lrcSceneFlareAction008d5493},
    {-1, lrcSceneFlareAction008d5463},
    {-1, lrcSceneFlareAction008d542f},
    {-1, lrcSceneFlareAction008d54a3},
};
extern const NativeVehicleFunctionInfo32 lrcSceneFlareInfo006a1fd4 = {
    0x19930520u, 28, lrcSceneFlareMap006a1fd4, 0, nullptr, 0, nullptr, nullptr, 0
};
}
