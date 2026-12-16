//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcSceneShadowAction008d1c58() {
    __asm {
    lrcSceneShadowLocal008d1c58:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1c5f:
        mov ECX, dword ptr [EBP - 0x24]
    lrcSceneShadowLocal008d1c62:
        JMP shadowReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1c74() {
    __asm {
    lrcSceneShadowLocal008d1c74:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1c7b:
        mov ECX, dword ptr [EBP - 0x24]
    lrcSceneShadowLocal008d1c7e:
        add ECX, 0x1c
    lrcSceneShadowLocal008d1c81:
        JMP shadowNative0066a698
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1c90() {
    __asm {
    lrcSceneShadowLocal008d1c90:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1c97:
        mov ECX, dword ptr [EBP - 0x28]
    lrcSceneShadowLocal008d1c9a:
        add ECX, 0x14
    lrcSceneShadowLocal008d1c9d:
        JMP shadowReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1ca2() {
    __asm {
    lrcSceneShadowLocal008d1ca2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1ca9:
        mov ECX, dword ptr [EBP - 0x30]
    lrcSceneShadowLocal008d1cac:
        add ECX, 0x18
    lrcSceneShadowLocal008d1caf:
        JMP shadowNative0066a7dc
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1cc0() {
    __asm {
    lrcSceneShadowLocal008d1cc0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1cc7:
        mov ECX, dword ptr [EBP - 0x28]
    lrcSceneShadowLocal008d1cca:
        add ECX, 0x14
    lrcSceneShadowLocal008d1ccd:
        JMP shadowReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1d50() {
    __asm {
    lrcSceneShadowLocal008d1d50:
        ret 
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1d51() {
    __asm {
    lrcSceneShadowLocal008d1d51:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1d58:
        cmp dword ptr [EBP - 0x64], 0
    lrcSceneShadowLocal008d1d5c:
        JE lrcSceneShadowLocal008d1d67
    lrcSceneShadowLocal008d1d5e:
        mov EAX, dword ptr [EBP - 0x60]
    lrcSceneShadowLocal008d1d61:
        cmp EAX, 1
    lrcSceneShadowLocal008d1d64:
        JE lrcSceneShadowLocal008d1d68
    lrcSceneShadowLocal008d1d66:
        ret 
    lrcSceneShadowLocal008d1d67:
        ret 
    lrcSceneShadowLocal008d1d68:
        push dword ptr [EBP - 0x70]
    lrcSceneShadowLocal008d1d6b:
        CALL shadowReleaseStackMemory
    lrcSceneShadowLocal008d1d70:
        pop ECX
    lrcSceneShadowLocal008d1d71:
        JMP lrcSceneShadowLocal008d1d66
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1d73() {
    __asm {
    lrcSceneShadowLocal008d1d73:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1d7a:
        cmp dword ptr [EBP - 0x68], 0
    lrcSceneShadowLocal008d1d7e:
        JNE lrcSceneShadowLocal008d1d81
    lrcSceneShadowLocal008d1d80:
        ret 
    lrcSceneShadowLocal008d1d81:
        lea ECX, [EBP - 0x58]
    lrcSceneShadowLocal008d1d84:
        JMP shadowReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1d94() {
    __asm {
    lrcSceneShadowLocal008d1d94:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1d9b:
        mov ECX, dword ptr [EBP - 0x24]
    lrcSceneShadowLocal008d1d9e:
        JMP shadowReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1da3() {
    __asm {
    lrcSceneShadowLocal008d1da3:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1daa:
        mov ECX, dword ptr [EBP - 0x20]
    lrcSceneShadowLocal008d1dad:
        add ECX, 0x44
    lrcSceneShadowLocal008d1db0:
        JMP DestroyGameDrawCall
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1dc0() {
    __asm {
    lrcSceneShadowLocal008d1dc0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1dc7:
        cmp dword ptr [EBP - 0x40], 0
    lrcSceneShadowLocal008d1dcb:
        JE lrcSceneShadowLocal008d1dd6
    lrcSceneShadowLocal008d1dcd:
        mov EAX, dword ptr [EBP - 0x34]
    lrcSceneShadowLocal008d1dd0:
        cmp EAX, 1
    lrcSceneShadowLocal008d1dd3:
        JE lrcSceneShadowLocal008d1dd7
    lrcSceneShadowLocal008d1dd5:
        ret 
    lrcSceneShadowLocal008d1dd6:
        ret 
    lrcSceneShadowLocal008d1dd7:
        mov ECX, dword ptr [EBP - 0x30]
    lrcSceneShadowLocal008d1dda:
        JMP shadowReleaseMemory
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1ddf() {
    __asm {
    lrcSceneShadowLocal008d1ddf:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1de6:
        cmp dword ptr [EBP - 0x44], 0
    lrcSceneShadowLocal008d1dea:
        JE lrcSceneShadowLocal008d1df5
    lrcSceneShadowLocal008d1dec:
        mov EAX, dword ptr [EBP - 0x38]
    lrcSceneShadowLocal008d1def:
        cmp EAX, 1
    lrcSceneShadowLocal008d1df2:
        JE lrcSceneShadowLocal008d1df6
    lrcSceneShadowLocal008d1df4:
        ret 
    lrcSceneShadowLocal008d1df5:
        ret 
    lrcSceneShadowLocal008d1df6:
        mov ECX, dword ptr [EBP - 0x54]
    lrcSceneShadowLocal008d1df9:
        JMP shadowReleaseMemory
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1dfe() {
    __asm {
    lrcSceneShadowLocal008d1dfe:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1e05:
        cmp dword ptr [EBP - 0x48], 0
    lrcSceneShadowLocal008d1e09:
        JE lrcSceneShadowLocal008d1e14
    lrcSceneShadowLocal008d1e0b:
        mov EAX, dword ptr [EBP - 0x3c]
    lrcSceneShadowLocal008d1e0e:
        cmp EAX, 1
    lrcSceneShadowLocal008d1e11:
        JE lrcSceneShadowLocal008d1e15
    lrcSceneShadowLocal008d1e13:
        ret 
    lrcSceneShadowLocal008d1e14:
        ret 
    lrcSceneShadowLocal008d1e15:
        mov ECX, dword ptr [EBP - 0x30]
    lrcSceneShadowLocal008d1e18:
        JMP shadowReleaseMemory
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1e1d() {
    __asm {
    lrcSceneShadowLocal008d1e1d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1e24:
        lea ECX, [EBP - 0x2c]
    lrcSceneShadowLocal008d1e27:
        JMP shadowReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1e2c() {
    __asm {
    lrcSceneShadowLocal008d1e2c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1e33:
        mov ECX, dword ptr [EBP - 0x24]
    lrcSceneShadowLocal008d1e36:
        add ECX, 0x44
    lrcSceneShadowLocal008d1e39:
        JMP DestroyGameDrawCall
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1e3e() {
    __asm {
    lrcSceneShadowLocal008d1e3e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1e45:
        lea ECX, [EBP - 0x88]
    lrcSceneShadowLocal008d1e4b:
        JMP shadowDestroyBlock
    }
}
__declspec(naked) void __cdecl lrcSceneShadowAction008d1e5c() {
    __asm {
    lrcSceneShadowLocal008d1e5c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneShadowLocal008d1e63:
        cmp dword ptr [EBP - 0x24], 0
    lrcSceneShadowLocal008d1e67:
        JE lrcSceneShadowLocal008d1e72
    lrcSceneShadowLocal008d1e69:
        mov EAX, dword ptr [EBP - 0x28]
    lrcSceneShadowLocal008d1e6c:
        cmp EAX, 1
    lrcSceneShadowLocal008d1e6f:
        JE lrcSceneShadowLocal008d1e73
    lrcSceneShadowLocal008d1e71:
        ret 
    lrcSceneShadowLocal008d1e72:
        ret 
    lrcSceneShadowLocal008d1e73:
        push dword ptr [EBP - 0x2c]
    lrcSceneShadowLocal008d1e76:
        CALL shadowReleaseStackMemory
    lrcSceneShadowLocal008d1e7b:
        pop ECX
    lrcSceneShadowLocal008d1e7c:
        JMP lrcSceneShadowLocal008d1e71
    }
}
