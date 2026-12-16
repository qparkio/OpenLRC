//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcGaussianAction008d0e24() {
    __asm {
    lrcGaussianLocal008d0e24:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcGaussianLocal008d0e2b:
        mov ECX, dword ptr [EBP - 0x20]
    lrcGaussianLocal008d0e2e:
        add ECX, 8
    lrcGaussianLocal008d0e31:
        JMP gaussianNative00659ed8
    }
}
__declspec(naked) void __cdecl lrcGaussianAction008d0e40() {
    __asm {
    lrcGaussianLocal008d0e40:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcGaussianLocal008d0e47:
        lea ECX, [EBP - 0x40]
    lrcGaussianLocal008d0e4a:
        JMP gaussianReleaseTable
    }
}
__declspec(naked) void __cdecl lrcGaussianAction008d0e4f() {
    __asm {
    lrcGaussianLocal008d0e4f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcGaussianLocal008d0e56:
        lea ECX, [EBP - 0x80]
    lrcGaussianLocal008d0e59:
        JMP gaussianReleaseTable
    }
}
