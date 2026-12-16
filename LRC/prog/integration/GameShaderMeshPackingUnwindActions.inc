//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcMeshPackingAction008d4ef8() {
    __asm {
    lrcMeshPackingLocal008d4ef8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMeshPackingLocal008d4eff:
        cmp dword ptr [EBP - 0x4c], 0
    lrcMeshPackingLocal008d4f03:
        JNE lrcMeshPackingLocal008d4f06
    lrcMeshPackingLocal008d4f05:
        ret 
    lrcMeshPackingLocal008d4f06:
        lea ECX, [EBP - 0x48]
    lrcMeshPackingLocal008d4f09:
        JMP packingReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcMeshPackingAction008d5008() {
    __asm {
    lrcMeshPackingLocal008d5008:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMeshPackingLocal008d500f:
        mov ECX, dword ptr [EBP - 0x28]
    lrcMeshPackingLocal008d5012:
        JMP packingReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcMeshPackingAction008d5024() {
    __asm {
    lrcMeshPackingLocal008d5024:
        ret 
    }
}
__declspec(naked) void __cdecl lrcMeshPackingAction008d5025() {
    __asm {
    lrcMeshPackingLocal008d5025:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMeshPackingLocal008d502c:
        mov ECX, dword ptr [EBP - 0x40]
    lrcMeshPackingLocal008d502f:
        JMP packingReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcMeshPackingAction008d5034() {
    __asm {
    lrcMeshPackingLocal008d5034:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMeshPackingLocal008d503b:
        mov ECX, dword ptr [EBP - 0x38]
    lrcMeshPackingLocal008d503e:
        JMP packingReleaseCaptured
    }
}
