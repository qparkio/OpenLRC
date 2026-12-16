//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcMaterialDescriptionAction008d03ec() {
    __asm {
    lrcMaterialDescriptionLocal008d03ec:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialDescriptionLocal008d03f3:
        cmp dword ptr [EBP - 0x2c], 0
    lrcMaterialDescriptionLocal008d03f7:
        JE lrcMaterialDescriptionLocal008d0402
    lrcMaterialDescriptionLocal008d03f9:
        mov EAX, dword ptr [EBP - 0x28]
    lrcMaterialDescriptionLocal008d03fc:
        cmp EAX, 1
    lrcMaterialDescriptionLocal008d03ff:
        JE lrcMaterialDescriptionLocal008d0403
    lrcMaterialDescriptionLocal008d0401:
        ret 
    lrcMaterialDescriptionLocal008d0402:
        ret 
    lrcMaterialDescriptionLocal008d0403:
        mov ECX, dword ptr [EBP - 0x34]
    lrcMaterialDescriptionLocal008d0406:
        JMP descriptorFreeAny
    }
}
__declspec(naked) void __cdecl lrcMaterialDescriptionAction008d040b() {
    __asm {
    lrcMaterialDescriptionLocal008d040b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialDescriptionLocal008d0412:
        mov ECX, dword ptr [EBP - 0x30]
    lrcMaterialDescriptionLocal008d0415:
        add ECX, 0x94
    lrcMaterialDescriptionLocal008d041b:
        JMP descriptorReleaseStaticStorage
    }
}
__declspec(naked) void __cdecl lrcMaterialDescriptionAction008d0420() {
    __asm {
    lrcMaterialDescriptionLocal008d0420:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialDescriptionLocal008d0427:
        lea ECX, [EBP - 0xd0]
    lrcMaterialDescriptionLocal008d042d:
        JMP descriptorDestroy
    }
}
__declspec(naked) void __cdecl lrcMaterialDescriptionAction008d0624() {
    __asm {
    lrcMaterialDescriptionLocal008d0624:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialDescriptionLocal008d062b:
        mov ECX, dword ptr [EBP - 0x40]
    lrcMaterialDescriptionLocal008d062e:
        JMP descriptorReleaseString
    }
}
__declspec(naked) void __cdecl lrcMaterialDescriptionAction008d0633() {
    __asm {
    lrcMaterialDescriptionLocal008d0633:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialDescriptionLocal008d063a:
        lea ECX, [EBP - 0x38]
    lrcMaterialDescriptionLocal008d063d:
        JMP descriptorReleaseString
    }
}
__declspec(naked) void __cdecl lrcMaterialDescriptionAction008d0642() {
    __asm {
    lrcMaterialDescriptionLocal008d0642:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialDescriptionLocal008d0649:
        mov ECX, dword ptr [EBP - 0x28]
    lrcMaterialDescriptionLocal008d064c:
        JMP descriptorReleaseString
    }
}
__declspec(naked) void __cdecl lrcMaterialDescriptionAction008d0651() {
    __asm {
    lrcMaterialDescriptionLocal008d0651:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcMaterialDescriptionLocal008d0658:
        lea ECX, [EBP - 0x78]
    lrcMaterialDescriptionLocal008d065b:
        JMP DestroyPhysicalIni
    }
}
