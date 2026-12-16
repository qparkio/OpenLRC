//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcMaterialSourceAction008d4bf0() {
    __asm {
    lrcMaterialSourceLocal008d4bf0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialSourceLocal008d4bf7:
        mov ECX, dword ptr [EBP - 0x20]
    lrcMaterialSourceLocal008d4bfa:
        JMP materialSourceNative00697244
    }
}
__declspec(naked) void __cdecl lrcMaterialSourceAction008d4c0c() {
    __asm {
    lrcMaterialSourceLocal008d4c0c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialSourceLocal008d4c13:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcMaterialSourceLocal008d4c16:
        add ECX, 0x14
    lrcMaterialSourceLocal008d4c19:
        JMP sourceReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcMaterialSourceAction008d4c1e() {
    __asm {
    lrcMaterialSourceLocal008d4c1e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialSourceLocal008d4c25:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcMaterialSourceLocal008d4c28:
        JMP materialSourceNative00697244
    }
}
