//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcGeneralSaveAction008e30dc() {
    __asm {
    lrcGeneralSaveLocal008e30dc:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcGeneralSaveLocal008e30e3:
        mov ECX, dword ptr [EBP - 0x20]
    lrcGeneralSaveLocal008e30e6:
        add ECX, 4
    lrcGeneralSaveLocal008e30e9:
        JMP generalSaveReleaseTable
    }
}
__declspec(naked) void __cdecl lrcGeneralSaveAction008e3124() {
    __asm {
    lrcGeneralSaveLocal008e3124:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcGeneralSaveLocal008e312b:
        mov ECX, dword ptr [EBP - 0x20]
    lrcGeneralSaveLocal008e312e:
        JMP generalSaveNative007a1890
    }
}
__declspec(naked) void __cdecl lrcGeneralSaveAction008e31c0() {
    __asm {
    lrcGeneralSaveLocal008e31c0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcGeneralSaveLocal008e31c7:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcGeneralSaveLocal008e31ca:
        JMP generalSaveNative007a1890
    }
}
