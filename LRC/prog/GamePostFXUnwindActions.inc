//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcPostFXAction008a5ca8() {
    __asm {
    lrcPostFXLocal008a5ca8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5caf:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPostFXLocal008a5cb2:
        add ECX, 4
    lrcPostFXLocal008a5cb5:
        JMP postfxNative004279b8
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5cba() {
    __asm {
    lrcPostFXLocal008a5cba:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5cc1:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPostFXLocal008a5cc4:
        add ECX, 0xcc
    lrcPostFXLocal008a5cca:
        JMP postfxReleaseMaterialPointer
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5cdc() {
    __asm {
    lrcPostFXLocal008a5cdc:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5ce3:
        mov ECX, dword ptr [EBP - 0x20]
    lrcPostFXLocal008a5ce6:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5cf8() {
    __asm {
    lrcPostFXLocal008a5cf8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5cff:
        lea ECX, [EBP - 0x24]
    lrcPostFXLocal008a5d02:
        JMP postfxReleaseMaterialPointer
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5d14() {
    __asm {
    lrcPostFXLocal008a5d14:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5d1b:
        lea ECX, [EBP - 0x48]
    lrcPostFXLocal008a5d1e:
        JMP postfxIniDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5d30() {
    __asm {
    lrcPostFXLocal008a5d30:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5d37:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPostFXLocal008a5d3a:
        add ECX, 4
    lrcPostFXLocal008a5d3d:
        JMP postfxNative004279b8
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5d4c() {
    __asm {
    lrcPostFXLocal008a5d4c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5d53:
        cmp dword ptr [EBP - 0x64], 0
    lrcPostFXLocal008a5d57:
        JE lrcPostFXLocal008a5d62
    lrcPostFXLocal008a5d59:
        mov EAX, dword ptr [EBP - 0x60]
    lrcPostFXLocal008a5d5c:
        cmp EAX, 1
    lrcPostFXLocal008a5d5f:
        JE lrcPostFXLocal008a5d63
    lrcPostFXLocal008a5d61:
        ret 
    lrcPostFXLocal008a5d62:
        ret 
    lrcPostFXLocal008a5d63:
        push dword ptr [EBP - 0x98]
    lrcPostFXLocal008a5d69:
        CALL postfxDeleteTemporary
    lrcPostFXLocal008a5d6e:
        pop ECX
    lrcPostFXLocal008a5d6f:
        JMP lrcPostFXLocal008a5d61
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5d71() {
    __asm {
    lrcPostFXLocal008a5d71:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5d78:
        lea ECX, [EBP - 0xd0]
    lrcPostFXLocal008a5d7e:
        JMP postfxIniDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5d83() {
    __asm {
    lrcPostFXLocal008a5d83:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5d8a:
        lea ECX, [EBP - 0x100]
    lrcPostFXLocal008a5d90:
        JMP postfxDataBlockDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5da0() {
    __asm {
    lrcPostFXLocal008a5da0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5da7:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPostFXLocal008a5daa:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5dbc() {
    __asm {
    lrcPostFXLocal008a5dbc:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5dc3:
        mov ECX, dword ptr [EBP - 0x20]
    lrcPostFXLocal008a5dc6:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5dd8() {
    __asm {
    lrcPostFXLocal008a5dd8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5ddf:
        mov EAX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5de2:
        add EAX, 0x20
    lrcPostFXLocal008a5de5:
        PUSH offset postfxNative004279f8
    lrcPostFXLocal008a5dea:
        push 0xa
    lrcPostFXLocal008a5dec:
        push 0x10
    lrcPostFXLocal008a5dee:
        push EAX
    lrcPostFXLocal008a5def:
        CALL postfxVectorDestroy
    lrcPostFXLocal008a5df4:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5df5() {
    __asm {
    lrcPostFXLocal008a5df5:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5dfc:
        mov EAX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5dff:
        add EAX, 0xc0
    lrcPostFXLocal008a5e04:
        PUSH offset postfxNative00428f4c
    lrcPostFXLocal008a5e09:
        push 0xa
    lrcPostFXLocal008a5e0b:
        push 0x10
    lrcPostFXLocal008a5e0d:
        push EAX
    lrcPostFXLocal008a5e0e:
        CALL postfxVectorDestroy
    lrcPostFXLocal008a5e13:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5e14() {
    __asm {
    lrcPostFXLocal008a5e14:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5e1b:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5e1e:
        add ECX, 0x160
    lrcPostFXLocal008a5e24:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5e29() {
    __asm {
    lrcPostFXLocal008a5e29:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5e30:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5e33:
        add ECX, 0x170
    lrcPostFXLocal008a5e39:
        JMP postfxNative00428f4c
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5e3e() {
    __asm {
    lrcPostFXLocal008a5e3e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5e45:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5e48:
        add ECX, 0x180
    lrcPostFXLocal008a5e4e:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5e53() {
    __asm {
    lrcPostFXLocal008a5e53:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5e5a:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5e5d:
        add ECX, 0x190
    lrcPostFXLocal008a5e63:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5e68() {
    __asm {
    lrcPostFXLocal008a5e68:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5e6f:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5e72:
        add ECX, 0x1a0
    lrcPostFXLocal008a5e78:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5e7d() {
    __asm {
    lrcPostFXLocal008a5e7d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5e84:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5e87:
        add ECX, 0x1b0
    lrcPostFXLocal008a5e8d:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5e92() {
    __asm {
    lrcPostFXLocal008a5e92:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5e99:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5e9c:
        add ECX, 0x1c0
    lrcPostFXLocal008a5ea2:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5ea7() {
    __asm {
    lrcPostFXLocal008a5ea7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5eae:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5eb1:
        add ECX, 0x1d0
    lrcPostFXLocal008a5eb7:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5ebc() {
    __asm {
    lrcPostFXLocal008a5ebc:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5ec3:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5ec6:
        add ECX, 0x1e0
    lrcPostFXLocal008a5ecc:
        JMP postfxNative00428fa8
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5ed1() {
    __asm {
    lrcPostFXLocal008a5ed1:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5ed8:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcPostFXLocal008a5edb:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5ee0() {
    __asm {
    lrcPostFXLocal008a5ee0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5ee7:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcPostFXLocal008a5eea:
        add ECX, 0x10
    lrcPostFXLocal008a5eed:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5ef2() {
    __asm {
    lrcPostFXLocal008a5ef2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5ef9:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5efc:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5f01() {
    __asm {
    lrcPostFXLocal008a5f01:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5f08:
        mov ECX, dword ptr [EBP - 0x34]
    lrcPostFXLocal008a5f0b:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5f10() {
    __asm {
    lrcPostFXLocal008a5f10:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5f17:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5f1a:
        add ECX, 0x10
    lrcPostFXLocal008a5f1d:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5f2c() {
    __asm {
    lrcPostFXLocal008a5f2c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5f33:
        mov ECX, dword ptr [EBP - 0x20]
    lrcPostFXLocal008a5f36:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5f48() {
    __asm {
    lrcPostFXLocal008a5f48:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5f4f:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5f52:
        add ECX, 0x10
    lrcPostFXLocal008a5f55:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5f5a() {
    __asm {
    lrcPostFXLocal008a5f5a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5f61:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a5f64:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5f74() {
    __asm {
    lrcPostFXLocal008a5f74:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5f7b:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a5f7e:
        add ECX, 0x10
    lrcPostFXLocal008a5f81:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5f86() {
    __asm {
    lrcPostFXLocal008a5f86:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5f8d:
        mov EAX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a5f90:
        add EAX, 0x20
    lrcPostFXLocal008a5f93:
        PUSH offset postfxNative004279f8
    lrcPostFXLocal008a5f98:
        push 0xa
    lrcPostFXLocal008a5f9a:
        push 0x10
    lrcPostFXLocal008a5f9c:
        push EAX
    lrcPostFXLocal008a5f9d:
        CALL postfxVectorDestroy
    lrcPostFXLocal008a5fa2:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5fa3() {
    __asm {
    lrcPostFXLocal008a5fa3:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5faa:
        mov EAX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a5fad:
        add EAX, 0xc0
    lrcPostFXLocal008a5fb2:
        PUSH offset postfxNative00428f4c
    lrcPostFXLocal008a5fb7:
        push 0xa
    lrcPostFXLocal008a5fb9:
        push 0x10
    lrcPostFXLocal008a5fbb:
        push EAX
    lrcPostFXLocal008a5fbc:
        CALL postfxVectorDestroy
    lrcPostFXLocal008a5fc1:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5fc2() {
    __asm {
    lrcPostFXLocal008a5fc2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5fc9:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a5fcc:
        add ECX, 0x160
    lrcPostFXLocal008a5fd2:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5fd7() {
    __asm {
    lrcPostFXLocal008a5fd7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5fde:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a5fe1:
        add ECX, 0x170
    lrcPostFXLocal008a5fe7:
        JMP postfxNative00428f4c
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a5fec() {
    __asm {
    lrcPostFXLocal008a5fec:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a5ff3:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a5ff6:
        add ECX, 0x180
    lrcPostFXLocal008a5ffc:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a6001() {
    __asm {
    lrcPostFXLocal008a6001:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6008:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a600b:
        add ECX, 0x190
    lrcPostFXLocal008a6011:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a6016() {
    __asm {
    lrcPostFXLocal008a6016:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a601d:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a6020:
        add ECX, 0x1a0
    lrcPostFXLocal008a6026:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a602b() {
    __asm {
    lrcPostFXLocal008a602b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6032:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a6035:
        add ECX, 0x1b0
    lrcPostFXLocal008a603b:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a6040() {
    __asm {
    lrcPostFXLocal008a6040:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6047:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a604a:
        add ECX, 0x1c0
    lrcPostFXLocal008a6050:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a6055() {
    __asm {
    lrcPostFXLocal008a6055:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a605c:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a605f:
        add ECX, 0x1d0
    lrcPostFXLocal008a6065:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a606a() {
    __asm {
    lrcPostFXLocal008a606a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6071:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a6074:
        add ECX, 0x1e0
    lrcPostFXLocal008a607a:
        JMP postfxNative00428fa8
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a607f() {
    __asm {
    lrcPostFXLocal008a607f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6086:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a6089:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a608e() {
    __asm {
    lrcPostFXLocal008a608e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6095:
        mov ECX, dword ptr [EBP - 0x28]
    lrcPostFXLocal008a6098:
        add ECX, 0x10
    lrcPostFXLocal008a609b:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a60a0() {
    __asm {
    lrcPostFXLocal008a60a0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a60a7:
        cmp dword ptr [EBP - 0x40], 0
    lrcPostFXLocal008a60ab:
        JE lrcPostFXLocal008a60b6
    lrcPostFXLocal008a60ad:
        mov EAX, dword ptr [EBP - 0x38]
    lrcPostFXLocal008a60b0:
        cmp EAX, 1
    lrcPostFXLocal008a60b3:
        JE lrcPostFXLocal008a60b7
    lrcPostFXLocal008a60b5:
        ret 
    lrcPostFXLocal008a60b6:
        ret 
    lrcPostFXLocal008a60b7:
        mov ECX, dword ptr [EBP - 0x54]
    lrcPostFXLocal008a60ba:
        JMP postfxFreeAny
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a60bf() {
    __asm {
    lrcPostFXLocal008a60bf:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a60c6:
        mov ECX, dword ptr [EBP - 0x48]
    lrcPostFXLocal008a60c9:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a60ce() {
    __asm {
    lrcPostFXLocal008a60ce:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a60d5:
        lea ECX, [EBP - 0x34]
    lrcPostFXLocal008a60d8:
        JMP postfxReleaseMaterialPointer
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a60dd() {
    __asm {
    lrcPostFXLocal008a60dd:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a60e4:
        lea ECX, [EBP - 0x268]
    lrcPostFXLocal008a60ea:
        JMP postfxNative00428c7c
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a60ef() {
    __asm {
    lrcPostFXLocal008a60ef:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a60f6:
        lea ECX, [EBP - 0x78]
    lrcPostFXLocal008a60f9:
        JMP postfxDependency00647e68
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a60fe() {
    __asm {
    lrcPostFXLocal008a60fe:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6105:
        cmp dword ptr [EBP - 0x44], 0
    lrcPostFXLocal008a6109:
        JE lrcPostFXLocal008a6114
    lrcPostFXLocal008a610b:
        mov EAX, dword ptr [EBP - 0x3c]
    lrcPostFXLocal008a610e:
        cmp EAX, 1
    lrcPostFXLocal008a6111:
        JE lrcPostFXLocal008a6115
    lrcPostFXLocal008a6113:
        ret 
    lrcPostFXLocal008a6114:
        ret 
    lrcPostFXLocal008a6115:
        mov ECX, dword ptr [EBP - 0x58]
    lrcPostFXLocal008a6118:
        JMP postfxFreeAny
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a611d() {
    __asm {
    lrcPostFXLocal008a611d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6124:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPostFXLocal008a6127:
        JMP postfxRawTabDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a6138() {
    __asm {
    lrcPostFXLocal008a6138:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPostFXLocal008a613b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6142:
        lea ECX, [EBP - 0x128]
    lrcPostFXLocal008a6148:
        JMP postfxIniDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a614d() {
    __asm {
    lrcPostFXLocal008a614d:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPostFXLocal008a6150:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6157:
        lea ECX, [EBP - 0x158]
    lrcPostFXLocal008a615d:
        JMP postfxDataBlockDestroy
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a6162() {
    __asm {
    lrcPostFXLocal008a6162:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPostFXLocal008a6165:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a616c:
        cmp dword ptr [EBP - 0x40], 0
    lrcPostFXLocal008a6170:
        JE lrcPostFXLocal008a617b
    lrcPostFXLocal008a6172:
        mov EAX, dword ptr [EBP - 0x3c]
    lrcPostFXLocal008a6175:
        cmp EAX, 1
    lrcPostFXLocal008a6178:
        JE lrcPostFXLocal008a617c
    lrcPostFXLocal008a617a:
        ret 
    lrcPostFXLocal008a617b:
        ret 
    lrcPostFXLocal008a617c:
        push dword ptr [EBP - 0x54]
    lrcPostFXLocal008a617f:
        CALL postfxDeleteTemporary
    lrcPostFXLocal008a6184:
        pop ECX
    lrcPostFXLocal008a6185:
        JMP lrcPostFXLocal008a617a
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a6187() {
    __asm {
    lrcPostFXLocal008a6187:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPostFXLocal008a618a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a6191:
        cmp dword ptr [EBP - 0x44], 0
    lrcPostFXLocal008a6195:
        JE lrcPostFXLocal008a61a0
    lrcPostFXLocal008a6197:
        mov EAX, dword ptr [EBP - 0x48]
    lrcPostFXLocal008a619a:
        cmp EAX, 1
    lrcPostFXLocal008a619d:
        JE lrcPostFXLocal008a61a1
    lrcPostFXLocal008a619f:
        ret 
    lrcPostFXLocal008a61a0:
        ret 
    lrcPostFXLocal008a61a1:
        push dword ptr [EBP - 0x58]
    lrcPostFXLocal008a61a4:
        CALL postfxDeleteTemporary
    lrcPostFXLocal008a61a9:
        pop ECX
    lrcPostFXLocal008a61aa:
        JMP lrcPostFXLocal008a619f
    }
}
__declspec(naked) void __cdecl lrcPostFXAction008a61ac() {
    __asm {
    lrcPostFXLocal008a61ac:
        mov EBX, dword ptr [EBP - 0x14]
    lrcPostFXLocal008a61af:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPostFXLocal008a61b6:
        lea ECX, [EBP - 0x100]
    lrcPostFXLocal008a61bc:
        JMP postfxIniDestroy
    }
}
