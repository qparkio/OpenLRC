//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcParticleAction008a4a34() {
    __asm {
    lrcParticleLocal008a4a34:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4a3b:
        lea ECX, [EBP - 0x20]
    lrcParticleLocal008a4a3e:
        JMP particleReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4a43() {
    __asm {
    lrcParticleLocal008a4a43:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4a4a:
        lea ECX, [EBP - 0x24]
    lrcParticleLocal008a4a4d:
        JMP particleReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4a52() {
    __asm {
    lrcParticleLocal008a4a52:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4a59:
        lea ECX, [EBP - 0x28]
    lrcParticleLocal008a4a5c:
        JMP particleReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4a61() {
    __asm {
    lrcParticleLocal008a4a61:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4a68:
        lea ECX, [EBP - 0x2c]
    lrcParticleLocal008a4a6b:
        JMP particleReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4a7c() {
    __asm {
    lrcParticleLocal008a4a7c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4a83:
        lea ECX, [EBP - 0x4c]
    lrcParticleLocal008a4a86:
        JMP particleDestroyBlock
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4a98() {
    __asm {
    lrcParticleLocal008a4a98:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4a9f:
        mov ECX, dword ptr [EBP - 0x80]
    lrcParticleLocal008a4aa2:
        JMP particleReleaseTable
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4aa7() {
    __asm {
    lrcParticleLocal008a4aa7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4aae:
        mov ECX, dword ptr [EBP - 0x88]
    lrcParticleLocal008a4ab4:
        JMP particleReleaseTable
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4ab9() {
    __asm {
    lrcParticleLocal008a4ab9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4ac0:
        cmp dword ptr [EBP - 0x3c], 0
    lrcParticleLocal008a4ac4:
        JE lrcParticleLocal008a4acf
    lrcParticleLocal008a4ac6:
        mov EAX, dword ptr [EBP - 0x38]
    lrcParticleLocal008a4ac9:
        cmp EAX, 1
    lrcParticleLocal008a4acc:
        JE lrcParticleLocal008a4ad0
    lrcParticleLocal008a4ace:
        ret 
    lrcParticleLocal008a4acf:
        ret 
    lrcParticleLocal008a4ad0:
        mov ECX, dword ptr [EBP - 0x48]
    lrcParticleLocal008a4ad3:
        JMP particleReleaseRegisterMemory
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4ad8() {
    __asm {
    lrcParticleLocal008a4ad8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4adf:
        lea ECX, [EBP - 0x28]
    lrcParticleLocal008a4ae2:
        JMP particleReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4ae7() {
    __asm {
    lrcParticleLocal008a4ae7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4aee:
        lea ECX, [EBP - 0x2c]
    lrcParticleLocal008a4af1:
        JMP particleReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4af6() {
    __asm {
    lrcParticleLocal008a4af6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4afd:
        lea ECX, [EBP - 0x30]
    lrcParticleLocal008a4b00:
        JMP particleReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4b05() {
    __asm {
    lrcParticleLocal008a4b05:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4b0c:
        lea ECX, [EBP - 0x34]
    lrcParticleLocal008a4b0f:
        JMP particleReleaseReferenceHandle
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4b14() {
    __asm {
    lrcParticleLocal008a4b14:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4b1b:
        cmp dword ptr [EBP - 0x40], 0
    lrcParticleLocal008a4b1f:
        JE lrcParticleLocal008a4b2a
    lrcParticleLocal008a4b21:
        mov EAX, dword ptr [EBP - 0x44]
    lrcParticleLocal008a4b24:
        cmp EAX, 1
    lrcParticleLocal008a4b27:
        JE lrcParticleLocal008a4b2b
    lrcParticleLocal008a4b29:
        ret 
    lrcParticleLocal008a4b2a:
        ret 
    lrcParticleLocal008a4b2b:
        push dword ptr [EBP - 0x4c]
    lrcParticleLocal008a4b2e:
        CALL particleReleaseStackMemory
    lrcParticleLocal008a4b33:
        pop ECX
    lrcParticleLocal008a4b34:
        JMP lrcParticleLocal008a4b29
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4b36() {
    __asm {
    lrcParticleLocal008a4b36:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4b3d:
        lea ECX, [EBP - 0x7c]
    lrcParticleLocal008a4b40:
        JMP particleDestroyBlock
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4b45() {
    __asm {
    lrcParticleLocal008a4b45:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4b4c:
        lea ECX, [EBP - 0xa8]
    lrcParticleLocal008a4b52:
        JMP particleReleaseTable
    }
}
__declspec(naked) void __cdecl lrcParticleAction008a4b57() {
    __asm {
    lrcParticleLocal008a4b57:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcParticleLocal008a4b5e:
        lea ECX, [EBP - 0x98]
    lrcParticleLocal008a4b64:
        JMP particleReleaseTable
    }
}
