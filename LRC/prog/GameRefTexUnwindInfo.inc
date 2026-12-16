//Source ownership maps and SafeSEH thunks for the original x86 frames.
extern "C" {
void __cdecl lrcRefTexHandler0042b210();
static const NativeVehicleUnwindEntry32 lrcRefTexMap0042b210[1] = {
    {-1, lrcRefTexAction008a61cc},
};
extern const NativeVehicleFunctionInfo32 lrcRefTexInfo0042b210 = {
    0x19930520u, 1, lrcRefTexMap0042b210, 0, nullptr, 0, nullptr, nullptr, 0
};
}
