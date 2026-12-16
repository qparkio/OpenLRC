//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcFrameCaptureHandler0068f204();
static const NativeVehicleUnwindEntry32 lrcFrameCaptureMap0068f204[12] = {
    {-1, lrcFrameCaptureAction008d45b3},
    {-1, lrcFrameCaptureAction008d4649},
    {1, lrcFrameCaptureAction008d4658},
    {2, lrcFrameCaptureAction008d467a},
    {1, lrcFrameCaptureAction008d4690},
    {-1, lrcFrameCaptureAction008d45a4},
    {-1, lrcFrameCaptureAction008d45c9},
    {-1, lrcFrameCaptureAction008d45e5},
    {7, lrcFrameCaptureAction008d45f7},
    {7, lrcFrameCaptureAction008d4613},
    {7, lrcFrameCaptureAction008d4625},
    {-1, lrcFrameCaptureAction008d4637},
};
extern const NativeVehicleFunctionInfo32 lrcFrameCaptureInfo0068f204 = {
    0x19930520u, 12, lrcFrameCaptureMap0068f204, 0, nullptr, 0, nullptr, nullptr, 0
};
void __cdecl lrcFrameCaptureHandler0068f950();
static const NativeVehicleUnwindEntry32 lrcFrameCaptureMap0068f950[13] = {
    {-1, lrcFrameCaptureAction008d473e},
    {-1, lrcFrameCaptureAction008d471a},
    {-1, lrcFrameCaptureAction008d472c},
    {-1, lrcFrameCaptureAction008d46be},
    {-1, lrcFrameCaptureAction008d46ac},
    {4, lrcFrameCaptureAction008d46ec},
    {4, lrcFrameCaptureAction008d46fe},
    {4, lrcFrameCaptureAction008d475a},
    {4, lrcFrameCaptureAction008d46da},
    {4, lrcFrameCaptureAction008d476c},
    {4, lrcFrameCaptureAction008d4788},
    {4, lrcFrameCaptureAction008d479a},
    {-1, lrcFrameCaptureAction008d47ac},
};
extern const NativeVehicleFunctionInfo32 lrcFrameCaptureInfo0068f950 = {
    0x19930520u, 13, lrcFrameCaptureMap0068f950, 0, nullptr, 0, nullptr, nullptr, 0
};
}
