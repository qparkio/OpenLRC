//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcRenderCacheAction008d0168() {
    __asm {
    lrcRenderCacheLocal008d0168:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcRenderCacheLocal008d016f:
        mov ECX, dword ptr [EBP - 0x20]
    lrcRenderCacheLocal008d0172:
        JMP cacheReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcRenderCacheAction008d0184() {
    __asm {
    lrcRenderCacheLocal008d0184:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcRenderCacheLocal008d018b:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcRenderCacheLocal008d018e:
        JMP cacheReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcRenderCacheAction008d0193() {
    __asm {
    lrcRenderCacheLocal008d0193:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcRenderCacheLocal008d019a:
        mov ECX, dword ptr [EBP - 0x24]
    lrcRenderCacheLocal008d019d:
        add ECX, 0x40
    lrcRenderCacheLocal008d01a0:
        JMP cacheNative0064f364
    }
}
__declspec(naked) void __cdecl lrcRenderCacheAction008d01b0() {
    __asm {
    lrcRenderCacheLocal008d01b0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcRenderCacheLocal008d01b7:
        mov ECX, dword ptr [EBP - 0x20]
    lrcRenderCacheLocal008d01ba:
        JMP cacheReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcRenderCacheAction008d1058() {
    __asm {
    lrcRenderCacheLocal008d1058:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcRenderCacheLocal008d105f:
        mov ECX, dword ptr [EBP - 0x20]
    lrcRenderCacheLocal008d1062:
        JMP cacheReleaseReferenceSlot
    }
}
