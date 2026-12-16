//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5af8() {
    __asm {
    lrcPortalVisibilityLocal008d5af8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5aff:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5b02:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5b07() {
    __asm {
    lrcPortalVisibilityLocal008d5b07:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5b0e:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcPortalVisibilityLocal008d5b11:
        JMP portalNative006a87b0
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5b16() {
    __asm {
    lrcPortalVisibilityLocal008d5b16:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5b1d:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcPortalVisibilityLocal008d5b20:
        add ECX, 0x10
    lrcPortalVisibilityLocal008d5b23:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5b34() {
    __asm {
    lrcPortalVisibilityLocal008d5b34:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5b3b:
        mov ECX, dword ptr [EBP - 0x20]
    lrcPortalVisibilityLocal008d5b3e:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5b50() {
    __asm {
    lrcPortalVisibilityLocal008d5b50:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5b57:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5b5a:
        add ECX, 0x28
    lrcPortalVisibilityLocal008d5b5d:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5b62() {
    __asm {
    lrcPortalVisibilityLocal008d5b62:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5b69:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5b6c:
        add ECX, 0x38
    lrcPortalVisibilityLocal008d5b6f:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5b74() {
    __asm {
    lrcPortalVisibilityLocal008d5b74:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5b7b:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5b7e:
        add ECX, 0x48
    lrcPortalVisibilityLocal008d5b81:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5b86() {
    __asm {
    lrcPortalVisibilityLocal008d5b86:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5b8d:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5b90:
        add ECX, 8
    lrcPortalVisibilityLocal008d5b93:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5b98() {
    __asm {
    lrcPortalVisibilityLocal008d5b98:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5b9f:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5ba2:
        add ECX, 0x18
    lrcPortalVisibilityLocal008d5ba5:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5bb4() {
    __asm {
    lrcPortalVisibilityLocal008d5bb4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5bbb:
        mov ECX, dword ptr [EBP - 0x38]
    lrcPortalVisibilityLocal008d5bbe:
        add ECX, 0x28
    lrcPortalVisibilityLocal008d5bc1:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5bc6() {
    __asm {
    lrcPortalVisibilityLocal008d5bc6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5bcd:
        mov ECX, dword ptr [EBP - 0x38]
    lrcPortalVisibilityLocal008d5bd0:
        add ECX, 0x38
    lrcPortalVisibilityLocal008d5bd3:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5bd8() {
    __asm {
    lrcPortalVisibilityLocal008d5bd8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5bdf:
        mov ECX, dword ptr [EBP - 0x38]
    lrcPortalVisibilityLocal008d5be2:
        add ECX, 0x18
    lrcPortalVisibilityLocal008d5be5:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5bea() {
    __asm {
    lrcPortalVisibilityLocal008d5bea:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5bf1:
        mov ECX, dword ptr [EBP - 0x38]
    lrcPortalVisibilityLocal008d5bf4:
        add ECX, 8
    lrcPortalVisibilityLocal008d5bf7:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5c08() {
    __asm {
    lrcPortalVisibilityLocal008d5c08:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5c0f:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5c12:
        add ECX, 0x38
    lrcPortalVisibilityLocal008d5c15:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5c1a() {
    __asm {
    lrcPortalVisibilityLocal008d5c1a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5c21:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5c24:
        add ECX, 0x28
    lrcPortalVisibilityLocal008d5c27:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5c38() {
    __asm {
    lrcPortalVisibilityLocal008d5c38:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5c3f:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5c42:
        JMP DestroyGameNativeConsoleProcessorBase
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5c54() {
    __asm {
    lrcPortalVisibilityLocal008d5c54:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5c5b:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPortalVisibilityLocal008d5c5e:
        JMP DestroyGameNativeModuleBase
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5c63() {
    __asm {
    lrcPortalVisibilityLocal008d5c63:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5c6a:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcPortalVisibilityLocal008d5c6d:
        JMP DestroyGameNativeModuleBase
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5c7c() {
    __asm {
    lrcPortalVisibilityLocal008d5c7c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5c83:
        mov ECX, dword ptr [EBP - 0x34]
    lrcPortalVisibilityLocal008d5c86:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5c8b() {
    __asm {
    lrcPortalVisibilityLocal008d5c8b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5c92:
        lea ECX, [EBP - 0x4c]
    lrcPortalVisibilityLocal008d5c95:
        JMP portalReleaseString
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5c9a() {
    __asm {
    lrcPortalVisibilityLocal008d5c9a:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5c9b() {
    __asm {
    lrcPortalVisibilityLocal008d5c9b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5ca2:
        mov ECX, dword ptr [EBP - 0x54]
    lrcPortalVisibilityLocal008d5ca5:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5cb4() {
    __asm {
    lrcPortalVisibilityLocal008d5cb4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5cbb:
        lea ECX, [EBP - 0x78]
    lrcPortalVisibilityLocal008d5cbe:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5cd0() {
    __asm {
    lrcPortalVisibilityLocal008d5cd0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5cd7:
        cmp dword ptr [EBP - 0x30], 0
    lrcPortalVisibilityLocal008d5cdb:
        JE lrcPortalVisibilityLocal008d5ce6
    lrcPortalVisibilityLocal008d5cdd:
        mov EAX, dword ptr [EBP - 0x2c]
    lrcPortalVisibilityLocal008d5ce0:
        cmp EAX, 1
    lrcPortalVisibilityLocal008d5ce3:
        JE lrcPortalVisibilityLocal008d5ce7
    lrcPortalVisibilityLocal008d5ce5:
        ret 
    lrcPortalVisibilityLocal008d5ce6:
        ret 
    lrcPortalVisibilityLocal008d5ce7:
        mov ECX, dword ptr [EBP - 0x34]
    lrcPortalVisibilityLocal008d5cea:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5cfc() {
    __asm {
    lrcPortalVisibilityLocal008d5cfc:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5cff:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5d06:
        mov EAX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5d0c:
        add EAX, 0x20
    lrcPortalVisibilityLocal008d5d0f:
        push 0x4279f8
    lrcPortalVisibilityLocal008d5d14:
        push 0xa
    lrcPortalVisibilityLocal008d5d16:
        push 0x10
    lrcPortalVisibilityLocal008d5d18:
        push EAX
    lrcPortalVisibilityLocal008d5d19:
        CALL DestroyPhysicalArray
    lrcPortalVisibilityLocal008d5d1e:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5d1f() {
    __asm {
    lrcPortalVisibilityLocal008d5d1f:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5d22:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5d29:
        mov EAX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5d2f:
        add EAX, 0xc0
    lrcPortalVisibilityLocal008d5d34:
        PUSH offset postfxSource00428f4c
    lrcPortalVisibilityLocal008d5d39:
        push 0xa
    lrcPortalVisibilityLocal008d5d3b:
        push 0x10
    lrcPortalVisibilityLocal008d5d3d:
        push EAX
    lrcPortalVisibilityLocal008d5d3e:
        CALL DestroyPhysicalArray
    lrcPortalVisibilityLocal008d5d43:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5d44() {
    __asm {
    lrcPortalVisibilityLocal008d5d44:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5d47:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5d4e:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5d54:
        add ECX, 0x160
    lrcPortalVisibilityLocal008d5d5a:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5d5f() {
    __asm {
    lrcPortalVisibilityLocal008d5d5f:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5d62:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5d69:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5d6f:
        add ECX, 0x170
    lrcPortalVisibilityLocal008d5d75:
        JMP postfxSource00428f4c
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5d7a() {
    __asm {
    lrcPortalVisibilityLocal008d5d7a:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5d7d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5d84:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5d8a:
        add ECX, 0x180
    lrcPortalVisibilityLocal008d5d90:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5d95() {
    __asm {
    lrcPortalVisibilityLocal008d5d95:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5d98:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5d9f:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5da5:
        add ECX, 0x190
    lrcPortalVisibilityLocal008d5dab:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5db0() {
    __asm {
    lrcPortalVisibilityLocal008d5db0:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5db3:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5dba:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5dc0:
        add ECX, 0x1a0
    lrcPortalVisibilityLocal008d5dc6:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5dcb() {
    __asm {
    lrcPortalVisibilityLocal008d5dcb:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5dce:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5dd5:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5ddb:
        add ECX, 0x1b0
    lrcPortalVisibilityLocal008d5de1:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5de6() {
    __asm {
    lrcPortalVisibilityLocal008d5de6:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5de9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5df0:
        lea ECX, [EBP - 0x108]
    lrcPortalVisibilityLocal008d5df6:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5dfb() {
    __asm {
    lrcPortalVisibilityLocal008d5dfb:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5dfe:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5e05:
        cmp dword ptr [EBP - 0x74], 0
    lrcPortalVisibilityLocal008d5e09:
        JNE lrcPortalVisibilityLocal008d5e0c
    lrcPortalVisibilityLocal008d5e0b:
        ret 
    lrcPortalVisibilityLocal008d5e0c:
        mov ECX, dword ptr [EBP - 0xa0]
    lrcPortalVisibilityLocal008d5e12:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5e17() {
    __asm {
    lrcPortalVisibilityLocal008d5e17:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5e1a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5e21:
        lea ECX, [EBP - 0xc4]
    lrcPortalVisibilityLocal008d5e27:
        JMP portalReleaseString
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5e2c() {
    __asm {
    lrcPortalVisibilityLocal008d5e2c:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5e2f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5e36:
        lea ECX, [EBP - 0xb0]
    lrcPortalVisibilityLocal008d5e3c:
        JMP portalReleaseString
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5e41() {
    __asm {
    lrcPortalVisibilityLocal008d5e41:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5e44:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5e4b:
        mov ECX, dword ptr [EBP - 0x88]
    lrcPortalVisibilityLocal008d5e51:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5e56() {
    __asm {
    lrcPortalVisibilityLocal008d5e56:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5e59:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5e60:
        mov ECX, dword ptr [EBP - 0xc8]
    lrcPortalVisibilityLocal008d5e66:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5e6b() {
    __asm {
    lrcPortalVisibilityLocal008d5e6b:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5e6e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5e75:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5e7b:
        add ECX, 0x1c0
    lrcPortalVisibilityLocal008d5e81:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5e86() {
    __asm {
    lrcPortalVisibilityLocal008d5e86:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5e89:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5e90:
        lea ECX, [EBP - 0x338]
    lrcPortalVisibilityLocal008d5e96:
        JMP DestroyGameMeshPacking
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5e9b() {
    __asm {
    lrcPortalVisibilityLocal008d5e9b:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5e9e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5ea5:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5eab:
        add ECX, 0x1e0
    lrcPortalVisibilityLocal008d5eb1:
        JMP postfxSource00428fa8
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5eb6() {
    __asm {
    lrcPortalVisibilityLocal008d5eb6:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5eb9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5ec0:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5ec6:
        add ECX, 0x1d0
    lrcPortalVisibilityLocal008d5ecc:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5ed1() {
    __asm {
    lrcPortalVisibilityLocal008d5ed1:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5ed4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5edb:
        lea ECX, [EBP - 0x84]
    lrcPortalVisibilityLocal008d5ee1:
        JMP portalNative006b0658
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5ee6() {
    __asm {
    lrcPortalVisibilityLocal008d5ee6:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5ee9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5ef0:
        mov ECX, dword ptr [EBP - 0x120]
    lrcPortalVisibilityLocal008d5ef6:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5efb() {
    __asm {
    lrcPortalVisibilityLocal008d5efb:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5efe:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5f05:
        mov ECX, dword ptr [EBP - 0x120]
    lrcPortalVisibilityLocal008d5f0b:
        add ECX, 0x10
    lrcPortalVisibilityLocal008d5f0e:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5f13() {
    __asm {
    lrcPortalVisibilityLocal008d5f13:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5f16:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5f1d:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5f23:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5f28() {
    __asm {
    lrcPortalVisibilityLocal008d5f28:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5f2b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5f32:
        mov ECX, dword ptr [EBP - 0x378]
    lrcPortalVisibilityLocal008d5f38:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5f3d() {
    __asm {
    lrcPortalVisibilityLocal008d5f3d:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5f40:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5f47:
        lea ECX, [EBP - 0x118]
    lrcPortalVisibilityLocal008d5f4d:
        JMP portalNative006b0658
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5f52() {
    __asm {
    lrcPortalVisibilityLocal008d5f52:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5f55:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5f5c:
        lea ECX, [EBP - 0x138]
    lrcPortalVisibilityLocal008d5f62:
        JMP portalNative006b05ac
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5f67() {
    __asm {
    lrcPortalVisibilityLocal008d5f67:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5f6a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5f71:
        cmp dword ptr [EBP - 0x33c], 0
    lrcPortalVisibilityLocal008d5f78:
        JE lrcPortalVisibilityLocal008d5f86
    lrcPortalVisibilityLocal008d5f7a:
        mov EAX, dword ptr [EBP - 0x128]
    lrcPortalVisibilityLocal008d5f80:
        cmp EAX, 1
    lrcPortalVisibilityLocal008d5f83:
        JE lrcPortalVisibilityLocal008d5f87
    lrcPortalVisibilityLocal008d5f85:
        ret 
    lrcPortalVisibilityLocal008d5f86:
        ret 
    lrcPortalVisibilityLocal008d5f87:
        mov ECX, dword ptr [EBP - 0x344]
    lrcPortalVisibilityLocal008d5f8d:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5f92() {
    __asm {
    lrcPortalVisibilityLocal008d5f92:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5f95:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5f9c:
        mov ECX, dword ptr [EBP - 0x340]
    lrcPortalVisibilityLocal008d5fa2:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5fa7() {
    __asm {
    lrcPortalVisibilityLocal008d5fa7:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5faa:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5fb1:
        lea ECX, [EBP - 0xe0]
    lrcPortalVisibilityLocal008d5fb7:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5fbc() {
    __asm {
    lrcPortalVisibilityLocal008d5fbc:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5fbf:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5fc6:
        mov ECX, dword ptr [EBP - 0x368]
    lrcPortalVisibilityLocal008d5fcc:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5fd1() {
    __asm {
    lrcPortalVisibilityLocal008d5fd1:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5fd4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5fdb:
        mov ECX, dword ptr [EBP - 0x370]
    lrcPortalVisibilityLocal008d5fe1:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d5fe6() {
    __asm {
    lrcPortalVisibilityLocal008d5fe6:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d5fe9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d5ff0:
        mov ECX, dword ptr [EBP - 0x348]
    lrcPortalVisibilityLocal008d5ff6:
        add ECX, 0x10
    lrcPortalVisibilityLocal008d5ff9:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6010() {
    __asm {
    lrcPortalVisibilityLocal008d6010:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6017:
        cmp dword ptr [EBP - 0xc4], 0
    lrcPortalVisibilityLocal008d601e:
        JNE lrcPortalVisibilityLocal008d6021
    lrcPortalVisibilityLocal008d6020:
        ret 
    lrcPortalVisibilityLocal008d6021:
        mov ECX, dword ptr [EBP - 0x150]
    lrcPortalVisibilityLocal008d6027:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d602c() {
    __asm {
    lrcPortalVisibilityLocal008d602c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6033:
        lea ECX, [EBP - 0x110]
    lrcPortalVisibilityLocal008d6039:
        JMP portalReleaseString
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d603e() {
    __asm {
    lrcPortalVisibilityLocal008d603e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6045:
        cmp dword ptr [EBP - 0xbc], 0
    lrcPortalVisibilityLocal008d604c:
        JNE lrcPortalVisibilityLocal008d604f
    lrcPortalVisibilityLocal008d604e:
        ret 
    lrcPortalVisibilityLocal008d604f:
        mov ECX, dword ptr [EBP - 0x170]
    lrcPortalVisibilityLocal008d6055:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d605a() {
    __asm {
    lrcPortalVisibilityLocal008d605a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6061:
        cmp dword ptr [EBP - 0xb0], 0
    lrcPortalVisibilityLocal008d6068:
        JNE lrcPortalVisibilityLocal008d606b
    lrcPortalVisibilityLocal008d606a:
        ret 
    lrcPortalVisibilityLocal008d606b:
        mov ECX, dword ptr [EBP - 0x130]
    lrcPortalVisibilityLocal008d6071:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6076() {
    __asm {
    lrcPortalVisibilityLocal008d6076:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d607d:
        cmp dword ptr [EBP - 0xb8], 0
    lrcPortalVisibilityLocal008d6084:
        JNE lrcPortalVisibilityLocal008d6087
    lrcPortalVisibilityLocal008d6086:
        ret 
    lrcPortalVisibilityLocal008d6087:
        mov ECX, dword ptr [EBP - 0x180]
    lrcPortalVisibilityLocal008d608d:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6092() {
    __asm {
    lrcPortalVisibilityLocal008d6092:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6099:
        lea ECX, [EBP - 0x1a0]
    lrcPortalVisibilityLocal008d609f:
        JMP portalReleaseString
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d60a4() {
    __asm {
    lrcPortalVisibilityLocal008d60a4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d60ab:
        mov ECX, dword ptr [EBP - 0xd8]
    lrcPortalVisibilityLocal008d60b1:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d60b6() {
    __asm {
    lrcPortalVisibilityLocal008d60b6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d60bd:
        mov ECX, dword ptr [EBP - 0xe0]
    lrcPortalVisibilityLocal008d60c3:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d60c8() {
    __asm {
    lrcPortalVisibilityLocal008d60c8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d60cf:
        lea ECX, [EBP - 0x100]
    lrcPortalVisibilityLocal008d60d5:
        JMP portalReleaseString
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d60da() {
    __asm {
    lrcPortalVisibilityLocal008d60da:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d60e1:
        cmp dword ptr [EBP - 0xb4], 0
    lrcPortalVisibilityLocal008d60e8:
        JNE lrcPortalVisibilityLocal008d60eb
    lrcPortalVisibilityLocal008d60ea:
        ret 
    lrcPortalVisibilityLocal008d60eb:
        mov ECX, dword ptr [EBP - 0x140]
    lrcPortalVisibilityLocal008d60f1:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d60f6() {
    __asm {
    lrcPortalVisibilityLocal008d60f6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d60fd:
        lea ECX, [EBP - 0x190]
    lrcPortalVisibilityLocal008d6103:
        JMP portalReleaseString
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6108() {
    __asm {
    lrcPortalVisibilityLocal008d6108:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d610f:
        mov ECX, dword ptr [EBP - 0xc8]
    lrcPortalVisibilityLocal008d6115:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d611a() {
    __asm {
    lrcPortalVisibilityLocal008d611a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6121:
        mov ECX, dword ptr [EBP - 0xd0]
    lrcPortalVisibilityLocal008d6127:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d612c() {
    __asm {
    lrcPortalVisibilityLocal008d612c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6133:
        lea ECX, [EBP - 0x1b0]
    lrcPortalVisibilityLocal008d6139:
        JMP portalReleaseString
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d613e() {
    __asm {
    lrcPortalVisibilityLocal008d613e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6145:
        mov ECX, dword ptr [EBP - 0xe8]
    lrcPortalVisibilityLocal008d614b:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6150() {
    __asm {
    lrcPortalVisibilityLocal008d6150:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6157:
        mov ECX, dword ptr [EBP - 0xf0]
    lrcPortalVisibilityLocal008d615d:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6162() {
    __asm {
    lrcPortalVisibilityLocal008d6162:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6169:
        cmp dword ptr [EBP - 0xc0], 0
    lrcPortalVisibilityLocal008d6170:
        JNE lrcPortalVisibilityLocal008d6173
    lrcPortalVisibilityLocal008d6172:
        ret 
    lrcPortalVisibilityLocal008d6173:
        mov ECX, dword ptr [EBP - 0x160]
    lrcPortalVisibilityLocal008d6179:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d617e() {
    __asm {
    lrcPortalVisibilityLocal008d617e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6185:
        lea ECX, [EBP - 0x120]
    lrcPortalVisibilityLocal008d618b:
        JMP portalReleaseString
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d619c() {
    __asm {
    lrcPortalVisibilityLocal008d619c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d61a3:
        lea ECX, [EBP - 0x54]
    lrcPortalVisibilityLocal008d61a6:
        JMP DestroyGameMeshVertexFaceMap
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d61ab() {
    __asm {
    lrcPortalVisibilityLocal008d61ab:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d61b2:
        lea ECX, [EBP - 0x80]
    lrcPortalVisibilityLocal008d61b5:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d61ba() {
    __asm {
    lrcPortalVisibilityLocal008d61ba:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d61c1:
        mov ECX, dword ptr [EBP - 0x60]
    lrcPortalVisibilityLocal008d61c4:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d61c9() {
    __asm {
    lrcPortalVisibilityLocal008d61c9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d61d0:
        lea ECX, [EBP - 0x70]
    lrcPortalVisibilityLocal008d61d3:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d61d8() {
    __asm {
    lrcPortalVisibilityLocal008d61d8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d61df:
        mov ECX, dword ptr [EBP - 0x58]
    lrcPortalVisibilityLocal008d61e2:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d61f4() {
    __asm {
    lrcPortalVisibilityLocal008d61f4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d61fb:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPortalVisibilityLocal008d61fe:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6210() {
    __asm {
    lrcPortalVisibilityLocal008d6210:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6217:
        mov ECX, dword ptr [EBP - 0x20]
    lrcPortalVisibilityLocal008d621a:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d622c() {
    __asm {
    lrcPortalVisibilityLocal008d622c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6233:
        mov ECX, dword ptr [EBP - 0xec]
    lrcPortalVisibilityLocal008d6239:
        add ECX, 0x28
    lrcPortalVisibilityLocal008d623c:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6241() {
    __asm {
    lrcPortalVisibilityLocal008d6241:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6248:
        mov ECX, dword ptr [EBP - 0xec]
    lrcPortalVisibilityLocal008d624e:
        add ECX, 0x38
    lrcPortalVisibilityLocal008d6251:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6256() {
    __asm {
    lrcPortalVisibilityLocal008d6256:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d625d:
        cmp dword ptr [EBP - 0x4c], 0
    lrcPortalVisibilityLocal008d6261:
        JE lrcPortalVisibilityLocal008d626c
    lrcPortalVisibilityLocal008d6263:
        mov EAX, dword ptr [EBP - 0x48]
    lrcPortalVisibilityLocal008d6266:
        cmp EAX, 1
    lrcPortalVisibilityLocal008d6269:
        JE lrcPortalVisibilityLocal008d626d
    lrcPortalVisibilityLocal008d626b:
        ret 
    lrcPortalVisibilityLocal008d626c:
        ret 
    lrcPortalVisibilityLocal008d626d:
        mov ECX, dword ptr [EBP - 0x6c]
    lrcPortalVisibilityLocal008d6270:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6275() {
    __asm {
    lrcPortalVisibilityLocal008d6275:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d627c:
        mov ECX, dword ptr [EBP - 0x9c]
    lrcPortalVisibilityLocal008d6282:
        add ECX, 0x28
    lrcPortalVisibilityLocal008d6285:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d628a() {
    __asm {
    lrcPortalVisibilityLocal008d628a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6291:
        mov ECX, dword ptr [EBP - 0x9c]
    lrcPortalVisibilityLocal008d6297:
        add ECX, 0x38
    lrcPortalVisibilityLocal008d629a:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d629f() {
    __asm {
    lrcPortalVisibilityLocal008d629f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d62a6:
        cmp dword ptr [EBP - 0x8c], 0
    lrcPortalVisibilityLocal008d62ad:
        JE lrcPortalVisibilityLocal008d62b8
    lrcPortalVisibilityLocal008d62af:
        mov EAX, dword ptr [EBP - 0x70]
    lrcPortalVisibilityLocal008d62b2:
        cmp EAX, 1
    lrcPortalVisibilityLocal008d62b5:
        JE lrcPortalVisibilityLocal008d62b9
    lrcPortalVisibilityLocal008d62b7:
        ret 
    lrcPortalVisibilityLocal008d62b8:
        ret 
    lrcPortalVisibilityLocal008d62b9:
        mov ECX, dword ptr [EBP - 0xdc]
    lrcPortalVisibilityLocal008d62bf:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d62c4() {
    __asm {
    lrcPortalVisibilityLocal008d62c4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d62cb:
        cmp dword ptr [EBP - 0xa0], 0
    lrcPortalVisibilityLocal008d62d2:
        JE lrcPortalVisibilityLocal008d62e0
    lrcPortalVisibilityLocal008d62d4:
        mov EAX, dword ptr [EBP - 0x90]
    lrcPortalVisibilityLocal008d62da:
        cmp EAX, 1
    lrcPortalVisibilityLocal008d62dd:
        JE lrcPortalVisibilityLocal008d62e1
    lrcPortalVisibilityLocal008d62df:
        ret 
    lrcPortalVisibilityLocal008d62e0:
        ret 
    lrcPortalVisibilityLocal008d62e1:
        mov ECX, dword ptr [EBP - 0xe0]
    lrcPortalVisibilityLocal008d62e7:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d62ec() {
    __asm {
    lrcPortalVisibilityLocal008d62ec:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d62f3:
        mov ECX, dword ptr [EBP - 0xfc]
    lrcPortalVisibilityLocal008d62f9:
        JMP portalNative006a87b0
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d62fe() {
    __asm {
    lrcPortalVisibilityLocal008d62fe:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6305:
        mov ECX, dword ptr [EBP - 0xfc]
    lrcPortalVisibilityLocal008d630b:
        add ECX, 0x10
    lrcPortalVisibilityLocal008d630e:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6313() {
    __asm {
    lrcPortalVisibilityLocal008d6313:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d631a:
        cmp dword ptr [EBP - 0xe4], 0
    lrcPortalVisibilityLocal008d6321:
        JE lrcPortalVisibilityLocal008d632f
    lrcPortalVisibilityLocal008d6323:
        mov EAX, dword ptr [EBP - 0xd8]
    lrcPortalVisibilityLocal008d6329:
        cmp EAX, 1
    lrcPortalVisibilityLocal008d632c:
        JE lrcPortalVisibilityLocal008d6330
    lrcPortalVisibilityLocal008d632e:
        ret 
    lrcPortalVisibilityLocal008d632f:
        ret 
    lrcPortalVisibilityLocal008d6330:
        mov ECX, dword ptr [EBP - 0xf4]
    lrcPortalVisibilityLocal008d6336:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d633b() {
    __asm {
    lrcPortalVisibilityLocal008d633b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6342:
        mov ECX, dword ptr [EBP - 0xec]
    lrcPortalVisibilityLocal008d6348:
        add ECX, 8
    lrcPortalVisibilityLocal008d634b:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6350() {
    __asm {
    lrcPortalVisibilityLocal008d6350:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6357:
        mov ECX, dword ptr [EBP - 0xec]
    lrcPortalVisibilityLocal008d635d:
        add ECX, 0x18
    lrcPortalVisibilityLocal008d6360:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6370() {
    __asm {
    lrcPortalVisibilityLocal008d6370:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6377:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPortalVisibilityLocal008d637a:
        add ECX, 0x38
    lrcPortalVisibilityLocal008d637d:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6382() {
    __asm {
    lrcPortalVisibilityLocal008d6382:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6389:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPortalVisibilityLocal008d638c:
        add ECX, 0x48
    lrcPortalVisibilityLocal008d638f:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6394() {
    __asm {
    lrcPortalVisibilityLocal008d6394:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d639b:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPortalVisibilityLocal008d639e:
        add ECX, 8
    lrcPortalVisibilityLocal008d63a1:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d63a6() {
    __asm {
    lrcPortalVisibilityLocal008d63a6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d63ad:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPortalVisibilityLocal008d63b0:
        add ECX, 0x18
    lrcPortalVisibilityLocal008d63b3:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d63b8() {
    __asm {
    lrcPortalVisibilityLocal008d63b8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d63bf:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPortalVisibilityLocal008d63c2:
        add ECX, 0x28
    lrcPortalVisibilityLocal008d63c5:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d63d4() {
    __asm {
    lrcPortalVisibilityLocal008d63d4:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d63d7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d63de:
        lea ECX, [EBP - 0x90]
    lrcPortalVisibilityLocal008d63e4:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6408() {
    __asm {
    lrcPortalVisibilityLocal008d6408:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d640f:
        cmp dword ptr [EBP - 0xac], 0
    lrcPortalVisibilityLocal008d6416:
        JNE lrcPortalVisibilityLocal008d6419
    lrcPortalVisibilityLocal008d6418:
        ret 
    lrcPortalVisibilityLocal008d6419:
        lea ECX, [EBP - 0x94]
    lrcPortalVisibilityLocal008d641f:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6424() {
    __asm {
    lrcPortalVisibilityLocal008d6424:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d642b:
        lea ECX, [EBP - 0xa4]
    lrcPortalVisibilityLocal008d6431:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6436() {
    __asm {
    lrcPortalVisibilityLocal008d6436:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d643d:
        cmp dword ptr [EBP - 0xa8], 0
    lrcPortalVisibilityLocal008d6444:
        JNE lrcPortalVisibilityLocal008d6447
    lrcPortalVisibilityLocal008d6446:
        ret 
    lrcPortalVisibilityLocal008d6447:
        lea ECX, [EBP - 0x7c]
    lrcPortalVisibilityLocal008d644a:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d646c() {
    __asm {
    lrcPortalVisibilityLocal008d646c:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d646f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6476:
        cmp dword ptr [EBP - 0x68], 0
    lrcPortalVisibilityLocal008d647a:
        JNE lrcPortalVisibilityLocal008d647d
    lrcPortalVisibilityLocal008d647c:
        ret 
    lrcPortalVisibilityLocal008d647d:
        lea ECX, [EBP - 0x3c]
    lrcPortalVisibilityLocal008d6480:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6485() {
    __asm {
    lrcPortalVisibilityLocal008d6485:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPortalVisibilityLocal008d6488:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d648f:
        cmp dword ptr [EBP - 0x64], 0
    lrcPortalVisibilityLocal008d6493:
        JNE lrcPortalVisibilityLocal008d6496
    lrcPortalVisibilityLocal008d6495:
        ret 
    lrcPortalVisibilityLocal008d6496:
        lea ECX, [EBP - 0x4c]
    lrcPortalVisibilityLocal008d6499:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d64a8() {
    __asm {
    lrcPortalVisibilityLocal008d64a8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d64af:
        cmp dword ptr [EBP - 0xa8], 0
    lrcPortalVisibilityLocal008d64b6:
        JNE lrcPortalVisibilityLocal008d64b9
    lrcPortalVisibilityLocal008d64b8:
        ret 
    lrcPortalVisibilityLocal008d64b9:
        lea ECX, [EBP - 0x90]
    lrcPortalVisibilityLocal008d64bf:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d64c4() {
    __asm {
    lrcPortalVisibilityLocal008d64c4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d64cb:
        lea ECX, [EBP - 0xa0]
    lrcPortalVisibilityLocal008d64d1:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d64d6() {
    __asm {
    lrcPortalVisibilityLocal008d64d6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d64dd:
        cmp dword ptr [EBP - 0xa4], 0
    lrcPortalVisibilityLocal008d64e4:
        JNE lrcPortalVisibilityLocal008d64e7
    lrcPortalVisibilityLocal008d64e6:
        ret 
    lrcPortalVisibilityLocal008d64e7:
        lea ECX, [EBP - 0x78]
    lrcPortalVisibilityLocal008d64ea:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d650c() {
    __asm {
    lrcPortalVisibilityLocal008d650c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6513:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d6516:
        add ECX, 0x1b0
    lrcPortalVisibilityLocal008d651c:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6521() {
    __asm {
    lrcPortalVisibilityLocal008d6521:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6528:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d652b:
        add ECX, 0x1c0
    lrcPortalVisibilityLocal008d6531:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6536() {
    __asm {
    lrcPortalVisibilityLocal008d6536:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d653d:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d6540:
        add ECX, 0x1d0
    lrcPortalVisibilityLocal008d6546:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d654b() {
    __asm {
    lrcPortalVisibilityLocal008d654b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6552:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d6555:
        add ECX, 0x1e0
    lrcPortalVisibilityLocal008d655b:
        JMP postfxSource00428fa8
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6560() {
    __asm {
    lrcPortalVisibilityLocal008d6560:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6567:
        mov ECX, dword ptr [EBP - 0x44]
    lrcPortalVisibilityLocal008d656a:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d656f() {
    __asm {
    lrcPortalVisibilityLocal008d656f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6576:
        mov ECX, dword ptr [EBP - 0x44]
    lrcPortalVisibilityLocal008d6579:
        add ECX, 0x10
    lrcPortalVisibilityLocal008d657c:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6581() {
    __asm {
    lrcPortalVisibilityLocal008d6581:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6588:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d658b:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6590() {
    __asm {
    lrcPortalVisibilityLocal008d6590:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6597:
        mov ECX, dword ptr [EBP - 0x54]
    lrcPortalVisibilityLocal008d659a:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d659f() {
    __asm {
    lrcPortalVisibilityLocal008d659f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d65a6:
        lea ECX, [EBP - 0x40]
    lrcPortalVisibilityLocal008d65a9:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d65ae() {
    __asm {
    lrcPortalVisibilityLocal008d65ae:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d65b5:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d65b8:
        add ECX, 0x10
    lrcPortalVisibilityLocal008d65bb:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d65c0() {
    __asm {
    lrcPortalVisibilityLocal008d65c0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d65c7:
        lea ECX, [EBP - 0x244]
    lrcPortalVisibilityLocal008d65cd:
        JMP DestroyGameMeshPacking
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d65d2() {
    __asm {
    lrcPortalVisibilityLocal008d65d2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d65d9:
        mov EAX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d65dc:
        add EAX, 0xc0
    lrcPortalVisibilityLocal008d65e1:
        PUSH offset postfxSource00428f4c
    lrcPortalVisibilityLocal008d65e6:
        push 0xa
    lrcPortalVisibilityLocal008d65e8:
        push 0x10
    lrcPortalVisibilityLocal008d65ea:
        push EAX
    lrcPortalVisibilityLocal008d65eb:
        CALL DestroyPhysicalArray
    lrcPortalVisibilityLocal008d65f0:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d65f1() {
    __asm {
    lrcPortalVisibilityLocal008d65f1:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d65f8:
        mov EAX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d65fb:
        add EAX, 0x20
    lrcPortalVisibilityLocal008d65fe:
        push 0x4279f8
    lrcPortalVisibilityLocal008d6603:
        push 0xa
    lrcPortalVisibilityLocal008d6605:
        push 0x10
    lrcPortalVisibilityLocal008d6607:
        push EAX
    lrcPortalVisibilityLocal008d6608:
        CALL DestroyPhysicalArray
    lrcPortalVisibilityLocal008d660d:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d660e() {
    __asm {
    lrcPortalVisibilityLocal008d660e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6615:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d6618:
        add ECX, 0x160
    lrcPortalVisibilityLocal008d661e:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6623() {
    __asm {
    lrcPortalVisibilityLocal008d6623:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d662a:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d662d:
        add ECX, 0x170
    lrcPortalVisibilityLocal008d6633:
        JMP postfxSource00428f4c
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6638() {
    __asm {
    lrcPortalVisibilityLocal008d6638:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d663f:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d6642:
        add ECX, 0x180
    lrcPortalVisibilityLocal008d6648:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d664d() {
    __asm {
    lrcPortalVisibilityLocal008d664d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6654:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d6657:
        add ECX, 0x190
    lrcPortalVisibilityLocal008d665d:
        JMP portalReleaseTable
    }
}
__declspec(naked) void __cdecl lrcPortalVisibilityAction008d6662() {
    __asm {
    lrcPortalVisibilityLocal008d6662:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPortalVisibilityLocal008d6669:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPortalVisibilityLocal008d666c:
        add ECX, 0x1a0
    lrcPortalVisibilityLocal008d6672:
        JMP portalReleaseTable
    }
}
