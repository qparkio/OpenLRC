//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcSparkAction008a4b74() {
    __asm {
    lrcSparkLocal008a4b74:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4b7b:
        lea ECX, [EBP - 0x20]
    lrcSparkLocal008a4b7e:
        JMP sparkReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcSparkAction008a4b83() {
    __asm {
    lrcSparkLocal008a4b83:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4b8a:
        lea ECX, [EBP - 0x24]
    lrcSparkLocal008a4b8d:
        JMP sparkReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcSparkAction008a4b9c() {
    __asm {
    lrcSparkLocal008a4b9c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4ba3:
        lea ECX, [EBP - 0x50]
    lrcSparkLocal008a4ba6:
        JMP sparkDestroyBlock
    }
}
__declspec(naked) void __cdecl lrcSparkAction008a4bb8() {
    __asm {
    lrcSparkLocal008a4bb8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4bbf:
        mov ECX, dword ptr [EBP - 0x7c]
    lrcSparkLocal008a4bc2:
        JMP sparkReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcSparkAction008a4bc7() {
    __asm {
    lrcSparkLocal008a4bc7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4bce:
        lea ECX, [EBP - 0x30]
    lrcSparkLocal008a4bd1:
        JMP sparkReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcSparkAction008a4bd6() {
    __asm {
    lrcSparkLocal008a4bd6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4bdd:
        cmp dword ptr [EBP - 0x3c], 0
    lrcSparkLocal008a4be1:
        JE lrcSparkLocal008a4bec
    lrcSparkLocal008a4be3:
        mov EAX, dword ptr [EBP - 0x40]
    lrcSparkLocal008a4be6:
        cmp EAX, 1
    lrcSparkLocal008a4be9:
        JE lrcSparkLocal008a4bed
    lrcSparkLocal008a4beb:
        ret 
    lrcSparkLocal008a4bec:
        ret 
    lrcSparkLocal008a4bed:
        push dword ptr [EBP - 0x48]
    lrcSparkLocal008a4bf0:
        CALL sparkDeleteStackMemory
    lrcSparkLocal008a4bf5:
        pop ECX
    lrcSparkLocal008a4bf6:
        JMP lrcSparkLocal008a4beb
    }
}
__declspec(naked) void __cdecl lrcSparkAction008a4bf8() {
    __asm {
    lrcSparkLocal008a4bf8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4bff:
        lea ECX, [EBP - 0x78]
    lrcSparkLocal008a4c02:
        JMP sparkDestroyBlock
    }
}
__declspec(naked) void __cdecl lrcSparkAction008a4c07() {
    __asm {
    lrcSparkLocal008a4c07:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4c0e:
        cmp dword ptr [EBP - 0x38], 0
    lrcSparkLocal008a4c12:
        JE lrcSparkLocal008a4c1d
    lrcSparkLocal008a4c14:
        mov EAX, dword ptr [EBP - 0x34]
    lrcSparkLocal008a4c17:
        cmp EAX, 1
    lrcSparkLocal008a4c1a:
        JE lrcSparkLocal008a4c1e
    lrcSparkLocal008a4c1c:
        ret 
    lrcSparkLocal008a4c1d:
        ret 
    lrcSparkLocal008a4c1e:
        mov ECX, dword ptr [EBP - 0x44]
    lrcSparkLocal008a4c21:
        JMP sparkDeleteRegisterMemory
    }
}
__declspec(naked) void __cdecl lrcSparkAction008a4c26() {
    __asm {
    lrcSparkLocal008a4c26:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4c2d:
        lea ECX, [EBP - 0x2c]
    lrcSparkLocal008a4c30:
        JMP sparkReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcSparkAction008a4c35() {
    __asm {
    lrcSparkLocal008a4c35:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSparkLocal008a4c3c:
        lea ECX, [EBP - 0x8c]
    lrcSparkLocal008a4c42:
        JMP sparkReleaseCaptured
    }
}
