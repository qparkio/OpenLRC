//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcVehicleWheelEffectAction008accf4() {
    __asm {
    lrcVehicleWheelEffectLocal008accf4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleWheelEffectLocal008accfb:
        mov ECX, dword ptr [EBP - 0x60]
    lrcVehicleWheelEffectLocal008accfe:
        JMP wheelUnwindBase
    }
}
